// ============================================================
// languagemanager.h
// Runtime language selection and Qt translation loading.
// ============================================================

#ifndef LANGUAGEMANAGER_H
#define LANGUAGEMANAGER_H

#include <QObject>
#include <QString>
#include <QStringList>
#include <QList>
#include <QTranslator>

struct LanguageOption
{
    QString code;
    QString nativeName;
    bool rightToLeft = false;
};

class LanguageManager : public QObject
{
    Q_OBJECT

public:
    static LanguageManager &instance();

    static QList<LanguageOption> availableLanguages();
    static QString systemLanguageCode();
    static bool isRightToLeft(const QString &code);

    // Resolved code actually used for the UI (for example "ar").
    QString currentLanguage() const;
    // User setting, which may be "system".
    QString requestedLanguage() const;

    // Load the saved language at startup.
    void initialize();
    // Apply a language code ("system" is allowed). Persist writes QSettings.
    void applyLanguage(const QString &requestedCode, bool persist);

signals:
    void languageChanged(const QString &resolvedCode);

private:
    LanguageManager() = default;
    Q_DISABLE_COPY(LanguageManager)

    static QStringList translationDirectories();
    static QStringList qtTranslationDirectories();
    static bool loadFromDirectories(QTranslator &translator,
                                    const QStringList &directories,
                                    const QStringList &fileNames);
    void removeTranslators();

    QTranslator m_appTranslator;
    QTranslator m_qtTranslator;
    bool m_appTranslatorInstalled = false;
    bool m_qtTranslatorInstalled = false;
    QString m_currentCode = QStringLiteral("en");
    QString m_requestedCode = QStringLiteral("system");
};

#endif // LANGUAGEMANAGER_H
