/**
 * @file test_modules.cpp
 * @brief The built modules load together, keep separate identities and refuse an unsuitable host.
 * @author Caleb Buahin <caleb.buahin@gmail.com>
 * @date 2026
 * @copyright Copyright (c) 2026 Caleb Buahin. All rights reserved.
 * @license GPL-3.0-or-later
 */
#include <sdk/ExtensionHost.hpp>
#include <sdk/IGuiExtension.hpp>
#include <QJsonObject>
#include <QPluginLoader>
#include <QtTest>

using namespace OpenSWMM::Sdk;

/** @brief Checks on the three modules as files, in the order SWMMVis finds them. */
class TestModules : public QObject
{
    Q_OBJECT
private slots:
    void loadTogetherWithTheirOwnIdentities()
    {
        const QList<QPair<QString, QString>> modules{
            {"org.hydrocouple.swmmvis.data.noaa", DATA_NOAA},
            {"org.hydrocouple.swmmvis.data.terrain", DATA_TERRAIN},
            {"org.hydrocouple.swmmvis.data.usgs", DATA_USGS}};
        QSet<const QMetaObject *> shells;
        for (const auto &[id, path] : modules) {
            QPluginLoader loader(path);
            loader.setLoadHints(QLibrary::PreventUnloadHint);
            const auto metadata = loader.metaData().value("MetaData").toObject();
            QCOMPARE(metadata.value("id").toString(), id);
            auto *object = loader.instance();
            QVERIFY2(object, qPrintable(loader.errorString()));
            auto *extension = qobject_cast<IGuiExtension *>(object);
            QVERIFY(extension);
            const auto info = extension->info();
            QCOMPARE(info.id, id);
            QCOMPARE(info.version, QString(DATA_VERSION));
            QCOMPARE(metadata.value("version").toString(), info.version);
            QCOMPARE(metadata.value("caption").toString(), info.caption);
            QVERIFY(!info.description.contains("NOAA") || id.endsWith("noaa"));
            // A shared copy of the shell would mean one module runs another module's code.
            shells.insert(object->metaObject()->superClass());
            QString error;
            QVERIFY(!extension->initialize(nullptr, &error));
            QVERIFY2(error.contains("SDK 1.14"), qPrintable(error));
        }
        QCOMPARE(shells.size(), 3);
    }
};
QTEST_MAIN(TestModules)
#include "test_modules.moc"
