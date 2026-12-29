// ============================================================
// settingsdialog.cpp
// نافذة إعدادات التطبيق
// ============================================================

#include "settingsdialog.h"
#include "ui_settingsdialog.h"
#include "mainwindow.h"
#include "languagemanager.h"

#include <QCheckBox>
#include <QComboBox>
#include <QEvent>
#include <QSettings>

namespace {
const char *const kOrganization = "NGF76";
const char *const kApplication = "FlatExtract";
}

// ============================================================
// المُنشئ
// ============================================================

SettingsDialog::SettingsDialog(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::SettingsDialog)
{
    ui->setupUi(this);

    populateLanguages();
    loadSettings();

    // ربط الأزرار
    connect(ui->back, &QPushButton::clicked, this, &SettingsDialog::onBackClicked);
    connect(ui->apply, &QPushButton::clicked, this, &SettingsDialog::onApplyClicked);
    connect(ui->resetDefaults, &QPushButton::clicked, this, &SettingsDialog::onResetClicked);
    connect(ui->darkMode, &QCheckBox::clicked, this, &SettingsDialog::toggleNightMode);
    connect(ui->languageCombo, QOverload<int>::of(&QComboBox::currentIndexChanged),
            this, &SettingsDialog::onLanguageChanged);
    connect(ui->fontSizeCombo, QOverload<int>::of(&QComboBox::currentIndexChanged),
            this, &SettingsDialog::updateFooterNote);
}

// ============================================================
// المُدمّر
// ============================================================

SettingsDialog::~SettingsDialog()
{
    delete ui;
}

// ============================================================
// تعبئة قائمة اللغات
// ============================================================

void SettingsDialog::populateLanguages()
{
    ui->languageCombo->clear();
    ui->languageCombo->addItem(tr("System default (automatic)"),
                               QStringLiteral("system"));

    const QList<LanguageOption> languages = LanguageManager::availableLanguages();
    for (const LanguageOption &language : languages) {
        ui->languageCombo->addItem(language.nativeName, language.code);
    }
}

// ============================================================
// دوال خاصة
// ============================================================

void SettingsDialog::loadSettings()
{
    QSettings settings(kOrganization, kApplication);

    const bool nightMode = settings.value("NightMode", true).toBool();
    ui->darkMode->setChecked(nightMode);

    const int fontSizeIndex = settings.value("FontSizeIndex", 1).toInt();
    ui->fontSizeCombo->setCurrentIndex(qBound(0, fontSizeIndex, 2));

    const bool debugConsole = settings.value("DebugConsoleOnStartup", false).toBool();
    ui->debugConsoleOnStartup->setChecked(debugConsole);

    const bool rememberDest = settings.value("RememberDestination", true).toBool();
    ui->rememberDestination->setChecked(rememberDest);

    const int overwriteBehavior = settings.value("OverwriteBehavior", 0).toInt();
    ui->overwriteBehaviorCombo->setCurrentIndex(qBound(0, overwriteBehavior, 3));

    const bool createSubfolder = settings.value("CreateSubfolderPerArchive", true).toBool();
    ui->createSubfolderPerArchive->setChecked(createSubfolder);

    m_initialLanguage = settings.value("Language", "system").toString();
    const int languageIndex = ui->languageCombo->findData(m_initialLanguage);
    ui->languageCombo->setCurrentIndex(languageIndex >= 0 ? languageIndex : 0);

    updateFooterNote();
}

void SettingsDialog::saveSettings()
{
    QSettings settings(kOrganization, kApplication);
    settings.setValue("NightMode", ui->darkMode->isChecked());
    settings.setValue("FontSizeIndex", ui->fontSizeCombo->currentIndex());
    settings.setValue("DebugConsoleOnStartup", ui->debugConsoleOnStartup->isChecked());
    settings.setValue("RememberDestination", ui->rememberDestination->isChecked());
    settings.setValue("OverwriteBehavior", ui->overwriteBehaviorCombo->currentIndex());
    settings.setValue("CreateSubfolderPerArchive", ui->createSubfolderPerArchive->isChecked());
    settings.sync();

    LanguageManager::instance().applyLanguage(selectedLanguageCode(), true);
}

// ============================================================
// فتحات الأزرار (Slots)
// ============================================================

void SettingsDialog::onApplyClicked()
{
    saveSettings();

    emit settingsApplied();

    accept();
}

void SettingsDialog::onBackClicked()
{
    reject();
}

void SettingsDialog::onResetClicked()
{
    ui->darkMode->setChecked(true);
    ui->fontSizeCombo->setCurrentIndex(1);
    ui->debugConsoleOnStartup->setChecked(false);
    ui->rememberDestination->setChecked(true);
    ui->createSubfolderPerArchive->setChecked(true);
    ui->overwriteBehaviorCombo->setCurrentIndex(0);

    const int systemIndex = ui->languageCombo->findData(QStringLiteral("system"));
    ui->languageCombo->setCurrentIndex(systemIndex >= 0 ? systemIndex : 0);

    applyNightModeToMainWindow();
    updateFooterNote();
    update();
}

void SettingsDialog::onLanguageChanged()
{
    applyLanguagePreview();
}

void SettingsDialog::reject()
{
    loadSettings();                 // استرجاع الإعدادات القديمة
    applyNightModeToMainWindow();   // إلغاء المعاينة المؤقتة للسمة
    LanguageManager::instance().applyLanguage(m_initialLanguage, false);
    QDialog::reject();              // إغلاق بدون حفظ
}

void SettingsDialog::changeEvent(QEvent *event)
{
    if (event->type() == QEvent::LanguageChange && ui) {
        ui->retranslateUi(this);

        // عنصر "لغة النظام" مُضاف برمجياً، لذلك نحدّث نصه يدوياً.
        if (ui->languageCombo->count() > 0
                && ui->languageCombo->itemData(0).toString() == QLatin1String("system")) {
            ui->languageCombo->setItemText(0, tr("System default (automatic)"));
        }

        updateFooterNote();
    }

    QDialog::changeEvent(event);
}

// ============================================================
// دوال عامة
// ============================================================

bool SettingsDialog::isNightMode() const
{
    return ui->darkMode->isChecked();
}

int SettingsDialog::fontSizeIndex() const
{
    return ui->fontSizeCombo->currentIndex();
}

bool SettingsDialog::showDebugConsoleOnStartup() const
{
    return ui->debugConsoleOnStartup->isChecked();
}

bool SettingsDialog::rememberDestination() const
{
    return ui->rememberDestination->isChecked();
}

int SettingsDialog::overwriteBehavior() const
{
    return ui->overwriteBehaviorCombo->currentIndex();
}

bool SettingsDialog::createSubfolderPerArchive() const
{
    return ui->createSubfolderPerArchive->isChecked();
}

QString SettingsDialog::languageCode() const
{
    return selectedLanguageCode();
}

QString SettingsDialog::selectedLanguageCode() const
{
    const QString code = ui->languageCombo->currentData().toString();
    return code.isEmpty() ? QStringLiteral("system") : code;
}

// ============================================================
// تبديل الوضع الليلي (داخل النافذة)
// ============================================================

void SettingsDialog::toggleNightMode()
{
    applyNightModeToMainWindow();
}

// ============================================================
// معاينة اللغة المختارة دون حفظها
// ============================================================

void SettingsDialog::applyLanguagePreview()
{
    LanguageManager::instance().applyLanguage(selectedLanguageCode(), false);
}

// ============================================================
// تحديث ملاحظة أسفل النافذة
// ============================================================

void SettingsDialog::updateFooterNote()
{
    const int pointSize = ui->fontSizeCombo->currentIndex() == 0
            ? 10
            : (ui->fontSizeCombo->currentIndex() == 2 ? 14 : 12);
    ui->settingsFooterNote->setText(
                tr("Changes preview instantly. Font size changes from %1 pt after applying.")
                .arg(pointSize));
}

// ============================================================
// تطبيق الوضع الليلي على MainWindow
// ============================================================

void SettingsDialog::applyNightModeToMainWindow()
{
    MainWindow *mainWindow = qobject_cast<MainWindow*>(parentWidget());
    if (!mainWindow) return;

    mainWindow->enableNightMode(ui->darkMode->isChecked());
}
