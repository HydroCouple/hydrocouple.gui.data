/**
 * @file DataExtension.cpp
 * @brief Registration, ribbon placement and preferences shared by the Data components.
 * @details Host ownership and QObject guards govern all UI callbacks.
 * @author Caleb Buahin <caleb.buahin@gmail.com>
 * @date 2026
 * @copyright Copyright (c) 2026 Caleb Buahin. All rights reserved.
 * @license GPL-3.0-or-later
 */
#include "DataExtension.hpp"
#include <sdk/ISharedRibbon.hpp>
#include <QAction>
#include <QComboBox>
#include <QFormLayout>
#include <QLabel>
#include <QSpinBox>

using namespace OpenSWMM::Sdk;

namespace OpenSWMM::Data
{
bool DataExtension::initialize(ExtensionHost *host, QString *error)
{
    auto *lifetime = host ? host->lifetime() : nullptr;
    auto *toolbox = qobject_cast<IToolbox *>(lifetime);
    if (!toolbox || !qobject_cast<ISharedRibbon *>(lifetime) || !hasServices(lifetime)) {
        if (error)
            *error = tr("%1 requires GUI SDK 1.14 or a compatible later version.").arg(info().caption);
        return false;
    }
    mHost = host;
    mSettings = host->settings();
    mOnRibbon = false;
    mActions.clear();
    bool registered = true;
    for (const auto &tool : tools(host)) {
        auto *action = new QAction(tool.caption, lifetime);
        setCommandIcon(action, tool.icon);
        mActions.append(tool.spec.actionId);
        registered = registered && host->ui()->registerAction(tool.spec.actionId, action) &&
                     toolbox->registerTool(tool.spec, lifetime, tool.create, error);
    }
    if (!registered || !host->ui()->registerPreferencesPage(this)) {
        if (error && error->isEmpty())
            *error = tr("Could not register the Data interface.");
        return false;
    }
    // The combined Data Sources plugin also offered a tab of its own ("separate"). The three
    // components share one tab, so that choice now means the shared tab.
    const auto placement = mSettings ? mSettings->value("ribbonPlacement", "toolbox").toString()
                                     : QStringLiteral("toolbox");
    QString ribbonError;
    if (!setOnRibbon(placement == "shared" || placement == "separate", &ribbonError))
        host->console()->append("warning", ribbonError);
    return true;
}
void DataExtension::shutdown()
{
    stop();
    mHost = nullptr;
    mSettings = nullptr;
    mOnRibbon = false;
}
QWidget *DataExtension::create(ISettings *settings)
{
    mSettings = settings;
    auto *page = new QWidget;
    auto *form = new QFormLayout(page);
    const auto note = [form, page](const QString &text) {
        auto *label = new QLabel(text, page);
        label->setWordWrap(true);
        form->addRow(label);
    };
    if (hasPreviewLimit()) {
        mLimit = new QSpinBox(page);
        mLimit->setRange(1, 5000);
        mLimit->setValue(settings->value("previewLimit", 500).toInt());
        form->addRow(tr("Maximum catalog records per preview"), mLimit);
    }
    mRibbonChoice = new QComboBox(page);
    mRibbonChoice->setObjectName("dataRibbonPlacement");
    mRibbonChoice->addItem(tr("Toolbox only"), "toolbox");
    mRibbonChoice->addItem(tr("Shared Data tab"), "shared");
    mRibbonChoice->setCurrentIndex(mOnRibbon ? 1 : 0);
    form->addRow(tr("Ribbon placement"), mRibbonChoice);
    note(tr("Ribbon changes apply immediately. The tools are always available in the Analysis Toolbox."));
    if (hasPreviewLimit())
        note(tr("Large areas may contain more records. The preview reports when more catalog results are available."));
    return page;
}
void DataExtension::apply()
{
    if (mSettings && mLimit)
        mSettings->setValue("previewLimit", mLimit->value());
    if (!mHost || !mSettings || !mRibbonChoice)
        return;
    QString error;
    const QPointer<QObject> lifetime(mHost->lifetime());
    const bool changed = setOnRibbon(mRibbonChoice->currentData() == "shared", &error);
    if (!lifetime || !mHost || !mSettings || !mRibbonChoice)
        return;
    if (changed) {
        mSettings->setValue("ribbonPlacement", mOnRibbon ? "shared" : "toolbox");
        return;
    }
    mRibbonChoice->setCurrentIndex(mOnRibbon ? 1 : 0);
    mHost->console()->append("warning", error);
    if (lifetime && mHost)
        mHost->ui()->statusMessage(error);
}
void DataExtension::reset()
{
    if (mLimit)
        mLimit->setValue(500);
    if (mRibbonChoice)
        mRibbonChoice->setCurrentIndex(0);
}
bool DataExtension::setOnRibbon(bool shared, QString *error)
{
    if (error)
        error->clear();
    if (!mHost)
        return false;
    if (shared == mOnRibbon)
        return true;
    const QPointer<QObject> lifetime(mHost->lifetime());
    auto *ribbon = qobject_cast<ISharedRibbon *>(lifetime.data());
    if (!shared) {
        mOnRibbon = false;
        ribbon->unregisterSharedRibbonTab("data");
        return lifetime && mHost;
    }
    const bool mounted = ribbon->registerSharedRibbonTab(
        {"data", "data", tr("Data"), {{ribbonGroup(), mActions}}}, error);
    if (!lifetime || !mHost)
        return false;
    if (!mounted && error && error->isEmpty())
        *error = tr("Could not add the tools to the Data tab.");
    mOnRibbon = mounted;
    return mounted;
}
}
