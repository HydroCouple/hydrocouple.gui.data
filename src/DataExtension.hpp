/**
 * @file DataExtension.hpp
 * @brief Shared shell of the Data components: tools, optional ribbon placement and preferences.
 * @details Each component is its own module with its own id, version and settings. This shell is
 * linked statically into every one of them, so components never depend on each other. Only the
 * installed SDK and Qt are used.
 * @author Caleb Buahin <caleb.buahin@gmail.com>
 * @date 2026
 * @copyright Copyright (c) 2026 Caleb Buahin. All rights reserved.
 * @license GPL-3.0-or-later
 */
#pragma once
#include "CommandIcons.hpp"
#include <sdk/ExtensionHost.hpp>
#include <sdk/IGuiExtension.hpp>
#include <sdk/IToolbox.hpp>
#include <QObject>
#include <QPointer>
#include <functional>

class QComboBox;
class QSpinBox;

namespace OpenSWMM::Data
{
/** @brief One Analysis Toolbox tool and the command that opens it. */
struct DataTool {
    Sdk::ToolSpec spec;  ///< Toolbox registration; its action id names the command.
    QString caption;     ///< Translated command caption.
    CommandIcon icon;    ///< Palette-aware command glyph.
    std::function<QWidget *(Sdk::ExtensionHost *)> create; ///< Builds the panel on first use.
};

/** @brief Base of the terrain, USGS and NOAA components. */
class DataExtension : public QObject,
                      public Sdk::IGuiExtension,
                      public Sdk::IPreferencesPageFactory
{
    Q_OBJECT
public:
    /** @brief Register the component's tools, preferences page and saved ribbon placement.
     * @param[in] host Borrowed service facade, valid until shutdown.
     * @param[out] error Optional registration diagnostic.
     * @return False if a required service is missing or a contribution was refused. */
    bool initialize(Sdk::ExtensionHost *host, QString *error) override;
    /** @brief Stop the component's work before host-owned widgets are destroyed. */
    void shutdown() override;
    /** @brief Enumerate contribution families. @return Owning capability captions. */
    QStringList contributions() const override { return {"ribbon", "toolbox", "dock", "preferences"}; }
    /** @brief Identify the preferences page within this component. @return Stable local identity. */
    QString id() const override { return "data"; }
    /** @brief Supply the preferences caption. @return The component's caption. */
    QString title() const override { return info().caption; }
    /** @brief Create this component's preferences page.
     * @param[in] settings Borrowed namespaced storage.
     * @return New widget transferred to the Preferences dialog. */
    QWidget *create(Sdk::ISettings *settings) override;
    /** @brief Apply ribbon placement immediately and persist the accepted preferences. */
    void apply() override;
    /** @brief Restore the default preview limit and toolbox-only placement in the page. */
    void reset() override;

protected:
    /** @brief Check the services this component needs beyond the toolbox and shared ribbon.
     * @param[in] lifetime Host object on which services are discovered.
     * @return True when all of them are present. */
    virtual bool hasServices(QObject *lifetime) const = 0;
    /** @brief Describe the component's tools, once per initialization.
     * @param[in] host Initialized host.
     * @return Owning tool descriptions. */
    virtual QList<DataTool> tools(Sdk::ExtensionHost *host) = 0;
    /** @brief Caption the component's group on the shared Data tab. @return Translated caption. */
    virtual QString ribbonGroup() const = 0;
    /** @brief Tell whether the preferences page offers the catalog record limit. @return True to show it. */
    virtual bool hasPreviewLimit() const { return false; }
    /** @brief Cancel the component's own pending work during shutdown. */
    virtual void stop() = 0;

private:
    /** @brief Add or remove the component's group on the shared Data tab.
     * @param[in] shared True to show it; false keeps the tools in the toolbox only.
     * @param[out] error Optional refusal detail, cleared on entry.
     * @return True after applying the placement; a refusal keeps the previous one. */
    bool setOnRibbon(bool shared, QString *error);

    Sdk::ExtensionHost *mHost = nullptr;
    Sdk::ISettings *mSettings = nullptr;
    QStringList mActions;             ///< Registered command ids, in ribbon order.
    QPointer<QSpinBox> mLimit;        ///< Dialog-owned record limit, when offered.
    QPointer<QComboBox> mRibbonChoice; ///< Dialog-owned staged ribbon placement.
    bool mOnRibbon = false;           ///< Currently mounted placement, independent of a live page.
};
}
