#include "main.hpp"

#include "applog.hpp"
#include "version.hpp"
#include "win11theme.hpp"
#include "mh3u_sv.hpp"
#include "widget/qinventory.hpp"
#include "widget/qpouch.hpp"
#include "widget/qchest.hpp"
#include "widget/qbox.hpp"

#include <QApplication>
#include <QCoreApplication>
#include <QDebug>
#include <QDir>
#include <QSysInfo>

#include <iostream>
#include <string>

int main(int argc, char *argv[])
{
    for (int i = 1; i < argc; ++i)
    {
        const std::string arg(argv[i]);
        if (arg == "--version")
        {
            std::cout << MH3U_APP_NAME_EN << " " MH3U_APP_VERSION " (" MH3U_APP_ARCH ")" << std::endl;
            std::cout << "Original author: " MH3U_APP_ORIGINAL_AUTHOR " (" MH3U_APP_UPSTREAM_URL ")" << std::endl;
            std::cout << "Simplified Chinese localization & Windows maintenance: " MH3U_APP_MAINTAINER " (" MH3U_APP_REPO_URL ")" << std::endl;
            std::cout << "License: " MH3U_APP_LICENSE << std::endl;
            return 0;
        }
        if (arg == "--check")
        {
            QCoreApplication app(argc, argv);
            const QString appDir = QCoreApplication::applicationDirPath();
            if (QDir(appDir + QStringLiteral("/data")).exists())
            {
                QDir::setCurrent(appDir);
            }

            const bool ok = MH3U_DS::readData(LANG_ZH);
            const size_t itemCount = ok && MH3U_DS::items() ? MH3U_DS::items()->size() : 0;
            MH3U_DS::deleteData();
            return (ok && itemCount == 1532) ? 0 : 1;
        }
    }

    QApplication a(argc, argv);
    a.setApplicationName(QStringLiteral("MH3U Save Editor"));
    a.setApplicationDisplayName(QString::fromUtf8(MH3U_APP_NAME));
    a.setApplicationVersion(QString::fromUtf8(MH3U_APP_VERSION));
    a.setOrganizationName(QString::fromUtf8(MH3U_APP_MAINTAINER));
    a.setOrganizationDomain(QStringLiteral("resher.top"));
    a.setWindowIcon(Win11::appIcon());

    const QString appDir = QCoreApplication::applicationDirPath();
    if (QDir(appDir + QStringLiteral("/data")).exists())
    {
        QDir::setCurrent(appDir);
    }

    MH3U_Log::install(appDir);
    qInfo().noquote() << QStringLiteral("%1 %2 (%3) starting | Qt %4 | %5 | kernel %6")
                             .arg(QString::fromUtf8(MH3U_APP_NAME_EN),
                                  QString::fromUtf8(MH3U_APP_VERSION),
                                  QString::fromUtf8(MH3U_APP_ARCH),
                                  QString::fromLatin1(qVersion()),
                                  QSysInfo::prettyProductName(),
                                  QSysInfo::kernelVersion());
    qInfo().noquote() << QStringLiteral("Log file: %1").arg(QDir::toNativeSeparators(MH3U_Log::logFilePath()));
    qInfo().noquote() << QStringLiteral("Application directory: %1")
                             .arg(QDir::toNativeSeparators(appDir));

    Win11::installTheme(a);

    MH3U_SV w;
    w.show();

    return a.exec();
}
