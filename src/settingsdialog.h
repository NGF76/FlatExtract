// ============================================================
// settingsdialog.h
// نافذة إعدادات التطبيق
// ============================================================

#ifndef SETTINGSDIALOG_H
#define SETTINGSDIALOG_H

#include <QDialog>
#include <QString>

// ============================================================
// إعلان مسبق لـ Ui::SettingsDialog
// ============================================================

namespace Ui {
class SettingsDialog;
}

// ============================================================
// كلاس SettingsDialog
// ============================================================

class SettingsDialog : public QDialog
{
    Q_OBJECT

public:
    // ─── المُنشئ والمُدمّر ───
    explicit SettingsDialog(QWidget *parent = nullptr);
    ~SettingsDialog();

    // ─── دوال عامة للوصول إلى الإعدادات ───
    bool isNightMode() const;
    int fontSizeIndex() const;               // 0 = Small (10pt), 1 = Medium (12pt), 2 = Large (14pt)
    bool showDebugConsoleOnStartup() const;
    bool rememberDestination() const;
    int overwriteBehavior() const;           // 0 = Ask, 1 = Overwrite, 2 = Skip, 3 = Rename
    bool createSubfolderPerArchive() const;
    QString languageCode() const;            // "system" أو رمز اللغة مثل "ar"

    // ─── تبديل الوضع الليلي (داخل النافذة) ───
    void toggleNightMode();

signals:
    // ─── إشارة عند تطبيق الإعدادات ───
    void settingsApplied();

private slots:
    // ─── فتحات الأزرار ───
    void onApplyClicked();
    void onBackClicked();
    void onResetClicked();
    void onLanguageChanged();

protected:
    // ─── إلغاء النافذة (زر Cancel أو Esc) ───
    void reject() override;

    // ─── إعادة ترجمة نصوص النافذة عند تغيير اللغة ───
    void changeEvent(QEvent *event) override;

private:
    // ─── عناصر الواجهة ───
    Ui::SettingsDialog *ui;

    // ─── اللغة التي كانت مفعّلة عند فتح النافذة ───
    QString m_initialLanguage;

    // ─── دوال خاصة ───
    void populateLanguages();
    void loadSettings();
    void saveSettings();

    void applyNightModeToMainWindow();
    void applyLanguagePreview();
    void updateFooterNote();

    QString selectedLanguageCode() const;
};

#endif // SETTINGSDIALOG_H
