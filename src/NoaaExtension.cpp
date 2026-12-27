/**
 * @file NoaaExtension.cpp
 * @brief The precipitation component: live NOAA Atlas 14 frequency and design storms.
 * @author Caleb Buahin <caleb.buahin@gmail.com>
 * @date 2026
 * @copyright Copyright (c) 2026 Caleb Buahin. All rights reserved.
 * @license GPL-3.0-or-later
 */
#include "DataExtension.hpp"
#include "StormPanel.hpp"
#include <sdk/IModelRainfall.hpp>
#include <sdk/IProgress.hpp>
#include <sdk/ISessionEvents.hpp>
#include <sdk/IToolPreviews.hpp>
#include <sdk/IToolRuns.hpp>

using namespace OpenSWMM::Sdk;
using namespace OpenSWMM::Data;

/** @brief Precipitation frequency and the design storm builder as an independent component. */
class NoaaExtension final : public DataExtension
{
    Q_OBJECT
    Q_PLUGIN_METADATA(IID OPENSWMM_GUI_EXTENSION_IID FILE "plugin.json")
    Q_INTERFACES(OpenSWMM::Sdk::IGuiExtension)
public:
    /** @brief Return the identity matching the embedded metadata. @return Owning plugin metadata. */
    ExtensionInfo info() const override
    {
        return {"org.hydrocouple.swmmvis.data.noaa",
                "Precipitation: NOAA Atlas 14 and design storms",
                "Live NOAA rainfall frequency, and design storms applied to the model",
                OPENSWMM_DATA_VERSION,
                "OpenSWMM",
                "https://github.com/HydroCouple/hydrocouple.gui.data",
                "GPL-3.0-or-later",
                {"data", "precipitation", "design-storm"}};
    }

protected:
    bool hasServices(QObject *lifetime) const override
    {
        return qobject_cast<ISessionEvents *>(lifetime) && qobject_cast<IProgress *>(lifetime) &&
               qobject_cast<IToolPreviews *>(lifetime) && qobject_cast<IToolRuns *>(lifetime) &&
               qobject_cast<IModelRainfall *>(lifetime);
    }
    /** @brief Describe the frequency and design storm tools, which share one workspace.
     * @param[in] host Initialized host.
     * @return Owning tool descriptions. */
    QList<DataTool> tools(ExtensionHost *host) override
    {
        mWorkspace = new StormWorkspace(host, host->lifetime());
        const auto panel = [this](StormPanel::Role role) {
            return [this, role](ExtensionHost *owner) { return new StormPanel(owner, role, mWorkspace); };
        };
        return {{{"precipitation", "precipitation", tr("Evaluate live NOAA Atlas 14 frequency curves"), {},
                  {"precipitation", "noaa", "frequency", "retrieval"}, tr("Precipitation")},
                 tr("NOAA precipitation frequency…"), CommandIcon::PrecipitationFrequency,
                 panel(StormPanel::Role::Frequency)},
                {{"design-storm", "design-storm", tr("Compare design storms and apply rainfall to the model"), {},
                  {"precipitation", "design-storm", "time-series"}, tr("Precipitation")},
                 tr("Design storm builder…"), CommandIcon::DesignStorm, panel(StormPanel::Role::Design)}};
    }
    QString ribbonGroup() const override { return tr("Precipitation"); }
    void stop() override
    {
        if (mWorkspace)
            mWorkspace->clear();
    }

private:
    QPointer<StormWorkspace> mWorkspace; ///< Session-only NOAA data shared by the two tools.
};
#include "NoaaExtension.moc"
