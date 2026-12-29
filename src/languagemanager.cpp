// ============================================================
// languagemanager.cpp
// Installs Qt translators and keeps the layout direction in sync.
// ============================================================

#include "languagemanager.h"

#include <QApplication>
#include <QCoreApplication>
#include <QDebug>
#include <QLibraryInfo>
#include <QLocale>
#include <QSettings>

namespace {
const char *const kOrganization = "NGF76";
const char *const kApplication = "FlatExtract";
}

LanguageManager &LanguageManager::instance()
{
    static LanguageManager manager;
    return manager;
}

QList<LanguageOption> LanguageManager::availableLanguages()
{
    return {
        {QStringLiteral("en"), QStringLiteral("English"), false},
        {QStringLiteral("ar"), QStringLiteral("العربية"), true},
        {QStringLiteral("de"), QStringLiteral("Deutsch"), false},
        {QStringLiteral("es"), QStringLiteral("Español"), false},
        {QStringLiteral("fr"), QStringLiteral("Français"), false},
        {QStringLiteral("ru"), QStringLiteral("Русский"), false},
        {QStringLiteral("tr"), QStringLiteral("Türkçe"), false}
    };
}

QString LanguageManager::systemLanguageCode()
{
    const QList<LanguageOption> languages = availableLanguages();

    const QStringList uiLanguages = QLocale::system().uiLanguages();
    for (const QString &uiLanguage : uiLanguages) {
        QString normalized = uiLanguage;
        normalized.replace(QLatin1Char('-'), QLatin1Char('_'));
        for (const LanguageOption &option : languages) {
            if (normalized == option.code
                || normalized.startsWith(option.code + QLatin1Char('_'))) {
                return option.code;
            }
        }
    }

    QString name = QLocale::system().name();
    name.replace(QLatin1Char('-'), QLatin1Char('_'));
    for (const LanguageOption &option : languages) {
        if (name == option.code || name.startsWith(option.code + QLatin1Char('_'))) {
            return option.code;
        }
    }

    return QStringLiteral("en");
}

bool LanguageManager::isRightToLeft(const QString &code)
{
    for (const LanguageOption &option : availableLanguages()) {
        if (option.code == code) {
            return option.rightToLeft;
        }
    }
    return false;
}

QString LanguageManager::currentLanguage() const
{
    return m_currentCode;
}

QString LanguageManager::requestedLanguage() const
{
    return m_requestedCode;
}

QStringList LanguageManager::translationDirectories()
{
    QStringList directories;
    const QString appDir = QCoreApplication::applicationDirPath();

    if (!appDir.isEmpty()) {
        directories << appDir + QStringLiteral("/translations")
                    << appDir + QStringLiteral("/../share/flatextract/translations")
                    << appDir + QStringLiteral("/share/flatextract/translations");
    }

    directories << QStringLiteral("/usr/share/flatextract/translations")
                << QStringLiteral("/usr/local/share/flatextract/translations");
    directories.removeDuplicates();
    return directories;
}

QStringList LanguageManager::qtTranslationDirectories()
{
    QStringList directories;
#if QT_VERSION >= QT_VERSION_CHECK(6, 0, 0)
    directories << QLibraryInfo::path(QLibraryInfo::TranslationsPath);
#else
    directories << QLibraryInfo::location(QLibraryInfo::TranslationsPath);
#endif
    directories << QStringLiteral("/usr/share/qt5/translations")
                << QStringLiteral("/usr/share/qt6/translations")
                << QStringLiteral("/usr/share/qt/translations");
    directories.removeDuplicates();
    return directories;
}

bool LanguageManager::loadFromDirectories(QTranslator &translator,
                                          const QStringList &directories,
                                          const QStringList &fileNames)
{
    for (const QString &fileName : fileNames) {
        for (const QString &directory : directories) {
            if (translator.load(fileName, directory)) {
                return true;
            }
        }
        // Let QTranslator search its default locations as a last resort.
        if (translator.load(fileName)) {
            return true;
        }
    }
    return false;
}

void LanguageManager::removeTranslators()
{
    if (m_appTranslatorInstalled) {
        QCoreApplication::removeTranslator(&m_appTranslator);
        m_appTranslatorInstalled = false;
    }
    if (m_qtTranslatorInstalled) {
        QCoreApplication::removeTranslator(&m_qtTranslator);
        m_qtTranslatorInstalled = false;
    }
}

void LanguageManager::initialize()
{
    QSettings settings(kOrganization, kApplication);
    const QString saved = settings.value(QStringLiteral("Language"),
                                         QStringLiteral("system")).toString();
    applyLanguage(saved, false);
}

void LanguageManager::applyLanguage(const QString &requestedCode, bool persist)
{
    QString requested = requestedCode.trimmed();
    if (requested.isEmpty()) {
        requested = QStringLiteral("system");
    }

    const QString resolved = requested == QLatin1String("system")
            ? systemLanguageCode()
            : requested;

    removeTranslators();

    if (resolved != QLatin1String("en")) {
        const QStringList appDirs = translationDirectories();
        const QStringList appFiles = {
            QStringLiteral("flatextract_%1.qm").arg(resolved)
        };
        if (loadFromDirectories(m_appTranslator, appDirs, appFiles)) {
            QCoreApplication::installTranslator(&m_appTranslator);
            m_appTranslatorInstalled = true;
        } else {
            qWarning() << "Could not load application translation" << appFiles.first()
                       << "from" << appDirs;
        }

        const QStringList qtFiles = {
            QStringLiteral("qtbase_%1.qm").arg(resolved),
            QStringLiteral("qt_%1.qm").arg(resolved)
        };
        if (loadFromDirectories(m_qtTranslator, qtTranslationDirectories(), qtFiles)) {
            QCoreApplication::installTranslator(&m_qtTranslator);
            m_qtTranslatorInstalled = true;
        }
    }

    m_currentCode = resolved;
    m_requestedCode = requested;

    QApplication::setLayoutDirection(isRightToLeft(resolved)
                                     ? Qt::RightToLeft
                                     : Qt::LeftToRight);

    if (persist) {
        QSettings settings(kOrganization, kApplication);
        settings.setValue(QStringLiteral("Language"), requested);
        settings.sync();
    }

    emit languageChanged(resolved);
}
