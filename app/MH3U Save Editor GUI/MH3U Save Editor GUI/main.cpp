#include "main.hpp"

#include "mh3u_sv.hpp"
#include "widget/qinventory.hpp"
#include "widget/qpouch.hpp"
#include "widget/qchest.hpp"
#include "widget/qbox.hpp"

#include <QApplication>
#include <QCoreApplication>
#include <QDir>

#include <string>

int main(int argc, char *argv[])
{
    if (argc > 1 && std::string(argv[1]) == "--check")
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

    QApplication a(argc, argv);
    a.setApplicationName(QStringLiteral("MH3U Save Editor"));

    const QString appDir = QCoreApplication::applicationDirPath();
    if (QDir(appDir + QStringLiteral("/data")).exists())
    {
        QDir::setCurrent(appDir);
    }

    MH3U_SV w;
    w.show();

    return a.exec();
}
