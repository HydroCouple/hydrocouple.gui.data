/**
 * @file UsgsExtension.cpp
 * @brief The observations component: preview sites and download USGS time series.
 * @author Caleb Buahin <caleb.buahin@gmail.com>
 * @date 2026
 * @copyright Copyright (c) 2026 Caleb Buahin. All rights reserved.
 * @license GPL-3.0-or-later
 */
#include "DataExtension.hpp"
#include "PreviewPanel.hpp"

using namespace OpenSWMM::Sdk;
using namespace OpenSWMM::Data;

/** @brief USGS monitoring sites and observation downloads as an independent component. */
class UsgsExtension final : public DataExtension
{
    Q_OBJECT
    Q_PLUGIN_METADATA(IID OPENSWMM_GUI_EXTENSION_IID FILE "plugin.json")
    Q_INTERFACES(OpenSWMM::Sdk::IGuiExtension)
public:
    /** @brief Return the identity matching the embedded metadata. @return Owning plugin metadata. */
    ExtensionInfo info() const override
    {
        return {"org.hydrocouple.swmmvis.data.usgs",
                "USGS observations",
                "Preview USGS monitoring sites and download their time series",
                OPENSWMM_DATA_VERSION,
                "OpenSWMM",
                "https://github.com/HydroCouple/hydrocouple.gui.data",
                "GPL-3.0-or-later",
                {"data", "observations", "streamgages"}};
    }

protected:
    bool hasServices(QObject *lifetime) const override { return PreviewPanel::isSupported(lifetime); }
    /** @brief Describe the monitoring sites tool.
     * @param[in] host Initialized host.
     * @return Owning tool descriptions. */
    QList<DataTool> tools([[maybe_unused]] ExtensionHost *host) override
    {
        return {{{"sites", "sites", tr("Preview and download USGS observations"), {},
                  {"download", "usgs", "streamgages", "time-series"}, info().caption},
                 tr("USGS time series…"), CommandIcon::MonitoringSites,
                 [this](ExtensionHost *owner) {
                     return mPanel = new PreviewPanel(owner, Source::Sites, "sites");
                 }}};
    }
    QString ribbonGroup() const override { return tr("Observations"); }
    bool hasPreviewLimit() const override { return true; }
    void stop() override
    {
        if (mPanel)
            mPanel->cancel();
    }

private:
    QPointer<PreviewPanel> mPanel; ///< Host-owned preview and download dock.
};
#include "UsgsExtension.moc"
