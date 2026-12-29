// ============================================================
// mainwindow.h
// النافذة الرئيسية للتطبيق
// ============================================================

#ifndef MAINWINDOW_H
#define MAINWINDOW_H

// ============================================================
// 1. Includes (مكتبات Qt)
// ============================================================
#include <QMainWindow>
#include <QEvent>
#include <QStatusBar>
#include <QProgressBar>
#include <QDockWidget>
#include <QPlainTextEdit>

class QMenu;
class QStandardItemModel;
class QFileSystemModel;

// ============================================================
// 2. Includes (مكتبات المشروع)
// ============================================================
#include "tool.h"
#include "settingsdialog.h"

// ============================================================
// 3. إعلان Ui::MainWindow
// ============================================================
QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

// ============================================================
// 4. كلاس MainWindow
// ============================================================

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    // ─── المُنشئ والمُدمر ───
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

    // ─── دوال عامة ───
    QStatusBar* getStatusBar() const;
    QProgressBar* getProgressBar() const;

    // ─── دوال Night Mode (عامة) ───
    void enableNightMode(bool enable);
    void toggleNightMode();

private slots:
    // ─── فتحات الأزرار الرئيسية ───
    void onChooseFileClicked();
    void onChooseDestinationClicked();
    void onExtractClicked();
    void onSupportClicked();

    // ─── فتحات الإعدادات و Debug ───
    void onSettingsClicked();
    void applySettings();
    void appendDebugMessage(const QString &msg);

signals:
    void debugSignal(const QString &msg);

protected:
    // ─── إعادة ترجمة النصوص عند تغيير اللغة ───
    void changeEvent(QEvent *event) override;

private:
    // ─── عناصر الواجهة ───
    Ui::MainWindow *ui;

    // ─── نافذة Debug Console ───
    QDockWidget *debugDock;
    QPlainTextEdit *debugOutput;

    // ─── دوال خاصة ───
    void dropEvent(QDropEvent *event);
    void onRemoveClicked();
    void setupDebugConsole();
    void setupTreeViews();
    QString archiveFileFilter() const;
    void loadArchiveFile(const QString &filePath);
    void populateArchiveTree(const QString &archivePath, const QStringList &entries,
                             const QString &rootType = QString());
    void updateOutputExplorer(const QString &outputPath);
    void setupUI();
    void saveDestinationPreference();
    QString formatSize(qint64 size);

    // ─── نماذج شجرة الملفات ───
    QStandardItemModel *archiveContentsModel = nullptr;
    QFileSystemModel *outputFileSystemModel = nullptr;

    // ─── التخزين الخارجي ───
    void setupExternalStorageMenu();
    void refreshExternalStorageMenu();
    void applyExternalStorageDestination(const QString &path);
    void setupSourceStorageMenu();
    void refreshSourceStorageMenu();
    void chooseArchiveFromVolume(const QString &path);

    // ─── متغيرات الحالة ───
    QMenu *externalStorageMenu = nullptr;
    QMenu *sourceStorageMenu = nullptr;
    bool destinationUserSelected = false;
    bool isNightMode = false;
    bool m_extracting = false;
};

#endif // MAINWINDOW_H
