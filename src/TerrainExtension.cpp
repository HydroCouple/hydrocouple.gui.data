/**
 * @file TerrainExtension.cpp
 * @brief The elevation component: preview and download USGS 3DEP rasters.
 * @author Caleb Buahin <caleb.buahin@gmail.com>
 * @date 2026
 * @copyright Copyright (c) 2026 Caleb Buahin. All rights reserved.
 * @license GPL-3.0-or-later
 */
#include "DataExtension.hpp"
#include "PreviewPanel.hpp"

using namespace OpenSWMM::Sdk;
using namespace OpenSWMM::Data;

/** @brief Elevation footprints and GeoTIFF downloads as an independent component. */
class TerrainExtension final : public DataExtension
{
    Q_OBJECT
    Q_PLUGIN_METADATA(IID OPENSWMM_GUI_EXTENSION_IID FILE "plugin.json")
    Q_INTERFACES(OpenSWMM::Sdk::IGuiExtension)
public:
    /** @brief Return the identity matching the embedded metadata. @return Owning plugin metadata. */
    ExtensionInfo info() const override
    {
        return {"org.hydrocouple.swmmvis.data.terrain",
                "Elevation data",
                "Preview and download USGS 3DEP elevation rasters",
                OPENSWMM_DATA_VERSION,
                "OpenSWMM",
                "https://github.com/HydroCouple/hydrocouple.gui.data",
                "GPL-3.0-or-later",
                {"data", "elevation", "terrain"}};
    }

protected:
    bool hasServices(QObject *lifetime) const override { return PreviewPanel::isSupported(lifetime); }
    /** @brief Describe the elevation tool.
     * @param[in] host Initialized host.
     * @return Owning tool descriptions. */
    QList<DataTool> tools([[maybe_unused]] ExtensionHost *host) override
    {
        return {{{"terrain", "terrain", tr("Preview and download elevation rasters"), {},
                  {"download", "usgs", "elevation", "raster"}, info().caption},
                 tr("Elevation raster…"), CommandIcon::ElevationFootprints,
                 [this](ExtensionHost *owner) {
                     return mPanel = new PreviewPanel(owner, Source::Terrain, "terrain");
                 }}};
    }
    QString ribbonGroup() const override { return tr("Elevation"); }
    bool hasPreviewLimit() const override { return true; }
    void stop() override
    {
        if (mPanel)
            mPanel->cancel();
    }

private:
    QPointer<PreviewPanel> mPanel; ///< Host-owned preview and download dock.
};
#include "TerrainExtension.moc"
