/**
 * @file Catalog.cpp
 * @brief Bounded USGS/TNM decoding and exact polygon intersection for previews.
 * @details OGR geometries have local ownership; source geometries are never modified. Remote
 * bounding boxes only narrow the query. Holes and multipart structure govern the final results.
 * @author Caleb Buahin <caleb.buahin@gmail.com>
 * @date 2026
 * @copyright Copyright (c) 2026 Caleb Buahin. All rights reserved.
 * @license GPL-3.0-or-later
 */
#include "Catalog.hpp"
#include <QDateTime>
#include <QJsonArray>
#include <QJsonDocument>
#include <QSet>
#include <QUrlQuery>
#include <ogr_geometry.h>
#include <cmath>
#include <memory>

namespace OpenSWMM::Data
{
namespace
{
using Geometry = std::unique_ptr<OGRGeometry, decltype(&OGRGeometryFactory::destroyGeometry)>;
/** @brief Decode an owning OGR geometry from copied GeoJSON. */
Geometry geometry(const QJsonObject &value)
{
    const auto bytes = QJsonDocument(value).toJson(QJsonDocument::Compact);
    return {OGRGeometryFactory::createFromGeoJson(bytes.constData()),
            OGRGeometryFactory::destroyGeometry};
}
/** @brief Form a coverage rectangle in longitude/latitude order. */
QJsonObject rectangle(double x0, double y0, double x1, double y1)
{
    const QJsonArray ring{QJsonArray{x0, y0}, QJsonArray{x1, y0}, QJsonArray{x1, y1},
                          QJsonArray{x0, y1}, QJsonArray{x0, y0}};
    QJsonArray rings;
    rings.append(ring); // Not QJsonArray{ring}, which some compilers make a copy of ring.
    return {{"type", "Polygon"}, {"coordinates", rings}};
}
}

QRectF areaEnvelope(const QJsonObject &area, QString *error)
{
    auto shape = geometry(area);
    if (!shape || shape->IsEmpty() || !shape->IsValid() ||
        (wkbFlatten(shape->getGeometryType()) != wkbPolygon &&
         wkbFlatten(shape->getGeometryType()) != wkbMultiPolygon)) {
        if (error)
            *error = "Choose a valid polygon download area.";
        return {};
    }
    OGREnvelope extent;
    shape->getEnvelope(&extent);
    if (!std::isfinite(extent.MinX) || !std::isfinite(extent.MaxX) || !std::isfinite(extent.MinY) ||
        !std::isfinite(extent.MaxY) || extent.MinX < -180 || extent.MaxX > 180 ||
        extent.MinY < -90 || extent.MaxY > 90 || extent.MaxX <= extent.MinX ||
        extent.MaxY <= extent.MinY || extent.MaxX - extent.MinX > 180) {
        if (error)
            *error = "Use a smaller WGS84 area that does not cross the date line.";
        return {};
    }
    return {extent.MinX, extent.MinY, extent.MaxX - extent.MinX, extent.MaxY - extent.MinY};
}

QUrl catalogueUrl(Source source, const QJsonObject &area, const QString &dataset, int limit,
                  QString *error)
{
    const auto extent = areaEnvelope(area, error);
    if (extent.isEmpty())
        return {};
    QUrl url(source == Source::Sites
                 ? "https://api.waterdata.usgs.gov/ogcapi/v1/collections/monitoring-locations/items"
                 : "https://tnmaccess.nationalmap.gov/api/v1/products");
    QUrlQuery query;
    query.addQueryItem("bbox", QString("%1,%2,%3,%4")
                                   .arg(extent.left(), 0, 'g', 15)
                                   .arg(extent.top(), 0, 'g', 15)
                                   .arg(extent.right(), 0, 'g', 15)
                                   .arg(extent.bottom(), 0, 'g', 15));
    if (source == Source::Sites) {
        query.addQueryItem("limit", QString::number(qBound(1, limit, 5000)));
        query.addQueryItem("f", "json");
    } else {
        query.addQueryItem("datasets", dataset);
        query.addQueryItem("max", QString::number(qBound(1, limit, 5000)));
        query.addQueryItem("outputFormat", "JSON");
    }
    url.setQuery(query);
    return url;
}

QList<Item> parseCatalogue(Source source, const QJsonObject &document, const QJsonObject &area,
                           std::function<bool()> cancelled, QString *error)
{
    QList<Item> result;
    if (areaEnvelope(area, error).isEmpty())
        return result;
    auto boundary = geometry(area);
    if (source == Source::Terrain && !document.value("errors").toArray().isEmpty()) {
        if (error) {
            const auto detail = document.value("errors").toArray().first();
            *error = QStringLiteral("The elevation catalog reported an error: %1")
                         .arg(detail.isString() ? detail.toString().left(500)
                                                : QStringLiteral("request refused"));
        }
        return result;
    }
    const QString key = source == Source::Sites ? "features" : "items";
    if (!document.value(key).isArray()) {
        if (error)
            *error = "The service response has no supported catalog records.";
        return result;
    }
    const auto rows = document.value(key).toArray();
    if (rows.size() > 5000) {
        if (error)
            *error =
                "This catalog is too large for one preview. Narrow the area or use a smaller request.";
        return result;
    }
    QSet<QString> seen;
    for (const auto &entry : rows) {
        if (cancelled && cancelled())
            return {};
        const auto row = entry.toObject();
        Item item;
        if (source == Source::Sites) {
            item.metadata = row["properties"].toObject();
            item.id = row["id"].toVariant().toString();
            if (item.id.isEmpty())
                item.id = item.metadata["id"].toVariant().toString();
            item.title = item.metadata["monitoring_location_name"].toString();
            item.geometry = row["geometry"].toObject();
            if (item.geometry["type"] != "Point")
                continue;
        } else {
            item.metadata = row;
            item.id = row["sourceId"].toString();
            item.title = row["title"].toString();
            item.download = QUrl(row["downloadURL"].toString());
            if (item.id.isEmpty())
                item.id = item.download.toString();
            const auto box = row["boundingBox"].toObject();
            if (!box["minX"].isDouble() || !box["minY"].isDouble() || !box["maxX"].isDouble() ||
                !box["maxY"].isDouble())
                continue;
            item.geometry = rectangle(box["minX"].toDouble(), box["minY"].toDouble(),
                                      box["maxX"].toDouble(), box["maxY"].toDouble());
        }
        if (item.id.isEmpty() || seen.contains(item.id))
            continue;
        auto shape = geometry(item.geometry);
        if (!shape || shape->IsEmpty() || !shape->IsValid() || !boundary->Intersects(shape.get()))
            continue;
        seen.insert(item.id);
        result.append(std::move(item));
    }
    return result;
}

QJsonObject catalogueProperties(const Item &item)
{
    auto properties = item.metadata;
    properties["catalogue_id"] = item.id;
    properties["catalogue_title"] = item.title;
    return properties;
}
QJsonObject featureCollection(const QList<Item> &items)
{
    QJsonArray features;
    for (const auto &item : items) {
        features.append(QJsonObject{{"type", "Feature"},
                                    {"id", item.id},
                                    {"geometry", item.geometry},
                                    {"properties", catalogueProperties(item)}});
    }
    return {{"type", "FeatureCollection"}, {"features", features}};
}
QUrl recordPeriodUrl(const QStringList &siteIds, const QString &parameterCode, bool daily)
{
    QUrl url("https://api.waterdata.usgs.gov/ogcapi/v1/collections/time-series-metadata/items");
    QUrlQuery query;
    query.addQueryItem("monitoring_location_id", siteIds.join(','));
    query.addQueryItem("parameter_code", parameterCode);
    query.addQueryItem("computation_period_identifier", daily ? "Daily" : "Points");
    query.addQueryItem("limit", "1000");
    query.addQueryItem("f", "json");
    url.setQuery(query);
    return url;
}
bool mergeRecordPeriod(const QJsonObject &document, const QString &parameterCode, bool daily,
                       RecordPeriod *period, QString *error)
{
    if (document["type"].toString() != "FeatureCollection" || !document["features"].isArray()) {
        if (error)
            *error = QStringLiteral("The record listing is not a feature collection.");
        return false;
    }
    const auto interval = daily ? QStringLiteral("Daily") : QStringLiteral("Points");
    for (const auto &value : document["features"].toArray()) {
        const auto properties = value.toObject()["properties"].toObject();
        const auto site = properties["monitoring_location_id"].toString();
        const auto begin = QDateTime::fromString(properties["begin"].toString(), Qt::ISODate);
        const auto end = QDateTime::fromString(properties["end"].toString(), Qt::ISODate);
        if (site.isEmpty() || properties["parameter_code"].toString() != parameterCode ||
            properties["computation_period_identifier"].toString() != interval ||
            !begin.isValid() || !end.isValid() || end < begin)
            continue;
        // Observation requests name UTC days, so the record is compared in UTC too.
        const auto first = begin.toUTC().date(), last = end.toUTC().date();
        if (!period->begin.isValid() || first < period->begin)
            period->begin = first;
        if (!period->end.isValid() || last > period->end)
            period->end = last;
        if (!period->sites.contains(site)) {
            period->sites.append(site);
            period->sites.sort();
        }
    }
    return true;
}
}
