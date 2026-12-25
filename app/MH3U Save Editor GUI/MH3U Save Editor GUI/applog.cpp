#include "applog.hpp"

#include <QDateTime>
#include <QDir>
#include <QFile>
#include <QFileInfo>
#include <QMutex>
#include <QMutexLocker>
#include <QStandardPaths>

#include <cstdint>
#include <cstdlib>
#include <exception>

#ifdef Q_OS_WIN
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#endif

namespace
{
QMutex g_logMutex;
QString g_logPath;

#ifdef Q_OS_WIN
wchar_t g_crashLogPathW[1024] = {0};
bool g_crashLogPathReady = false;

void crashAppend(char *buf, int &len, int cap, const char *text)
{
    if (!text)
        return;
    while (*text && len < cap - 1)
        buf[len++] = *text++;
    buf[len] = '\0';
}

void crashAppendHex(char *buf, int &len, int cap, unsigned long long value)
{
    char digits[32];
    int n = 0;
    if (value == 0)
        digits[n++] = '0';
    while (value != 0 && n < (int)sizeof(digits))
    {
        const unsigned int d = (unsigned int)(value & 0xF);
        digits[n++] = (char)(d < 10 ? ('0' + d) : ('A' + d - 10));
        value >>= 4;
    }
    while (n > 0 && len < cap - 1)
        buf[len++] = digits[--n];
    buf[len] = '\0';
}

void crashAppendDec(char *buf, int &len, int cap, unsigned long long value)
{
    char digits[32];
    int n = 0;
    if (value == 0)
        digits[n++] = '0';
    while (value != 0 && n < (int)sizeof(digits))
    {
        digits[n++] = (char)('0' + (value % 10));
        value /= 10;
    }
    while (n > 0 && len < cap - 1)
        buf[len++] = digits[--n];
    buf[len] = '\0';
}

void crashWriteRaw(const char *text, int len)
{
    if (!g_crashLogPathReady || !text || len <= 0)
        return;
    HANDLE h = CreateFileW(g_crashLogPathW, FILE_APPEND_DATA,
                           FILE_SHARE_READ | FILE_SHARE_WRITE, NULL,
                           OPEN_ALWAYS, FILE_ATTRIBUTE_NORMAL, NULL);
    if (h == INVALID_HANDLE_VALUE)
        return;
    DWORD written = 0;
    WriteFile(h, text, (DWORD)len, &written, NULL);
    FlushFileBuffers(h);
    CloseHandle(h);
}

void crashWriteText(const char *text)
{
    if (!text)
        return;
    int len = 0;
    while (text[len])
        ++len;
    crashWriteRaw(text, len);
}

void crashLogAddress(const void *address)
{
    char line[768];
    int len = 0;
    HMODULE module = NULL;
    if (address && GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS |
                                          GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                                      reinterpret_cast<LPCWSTR>(address), &module) &&
        module != NULL)
    {
        wchar_t modulePath[MAX_PATH * 2] = {0};
        if (GetModuleFileNameW(module, modulePath, (DWORD)(MAX_PATH * 2)) > 0)
        {
            const wchar_t *baseName = modulePath;
            for (const wchar_t *p = modulePath; *p; ++p)
            {
                if (*p == L'\\' || *p == L'/')
                    baseName = p + 1;
            }
            char nameUtf8[MAX_PATH * 2] = {0};
            WideCharToMultiByte(CP_UTF8, 0, baseName, -1, nameUtf8, sizeof(nameUtf8), NULL, NULL);
            const unsigned long long offset =
                (unsigned long long)(reinterpret_cast<const char *>(address) -
                                     reinterpret_cast<const char *>(module));
            crashAppend(line, len, (int)sizeof(line), "  module=");
            crashAppend(line, len, (int)sizeof(line), nameUtf8);
            crashAppend(line, len, (int)sizeof(line), "+0x");
            crashAppendHex(line, len, (int)sizeof(line), offset);
        }
    }
    else
    {
        crashAppend(line, len, (int)sizeof(line), "  address=0x");
        crashAppendHex(line, len, (int)sizeof(line),
                       (unsigned long long)(uintptr_t)address);
    }
    crashAppend(line, len, (int)sizeof(line), "\r\n");
    crashWriteRaw(line, len);
}

LONG WINAPI unhandledExceptionFilter(EXCEPTION_POINTERS *info)
{
    char line[768];
    int len = 0;

    crashWriteText("\r\n===== FATAL: unhandled Windows exception =====\r\n");

    const unsigned long code =
        (info && info->ExceptionRecord) ? (unsigned long)info->ExceptionRecord->ExceptionCode : 0;
    const void *address =
        (info && info->ExceptionRecord) ? info->ExceptionRecord->ExceptionAddress : NULL;

    crashAppend(line, len, (int)sizeof(line), "exception=0x");
    crashAppendHex(line, len, (int)sizeof(line), code);
    crashAppend(line, len, (int)sizeof(line), " thread=");
    crashAppendDec(line, len, (int)sizeof(line), (unsigned long long)GetCurrentThreadId());
    crashAppend(line, len, (int)sizeof(line), "\r\n");
    crashWriteRaw(line, len);

    crashLogAddress(address);

    void *frames[48];
    const USHORT frameCount = CaptureStackBackTrace(0, 48, frames, NULL);
    len = 0;
    crashAppend(line, len, (int)sizeof(line), "stack:\r\n");
    crashWriteRaw(line, len);
    for (USHORT i = 0; i < frameCount; ++i)
        crashLogAddress(frames[i]);

    crashWriteText("===== END FATAL =====\r\n");
    return EXCEPTION_CONTINUE_SEARCH;
}

void terminateHandler()
{
    crashWriteText("\r\n===== FATAL: std::terminate called =====\r\n");
    std::abort();
}
#endif

QString pickLogDirectory(const QString &appDir)
{
#ifdef Q_OS_WIN
    const QString localAppData = qEnvironmentVariable("LOCALAPPDATA");
    if (!localAppData.isEmpty())
    {
        const QString dir = QDir(localAppData).filePath(QStringLiteral("MH3U Save Editor/logs"));
        if (QDir().mkpath(dir))
        {
            QFile probe(QDir(dir).filePath(QStringLiteral(".write_probe")));
            if (probe.open(QIODevice::WriteOnly))
            {
                probe.close();
                probe.remove();
                return dir;
            }
        }
    }
#endif
    const QString fallback = QDir(appDir).filePath(QStringLiteral("logs"));
    QDir().mkpath(fallback);
    return fallback;
}

void writeLine(const QString &level, const QString &message)
{
    if (g_logPath.isEmpty())
        return;

    QMutexLocker locker(&g_logMutex);
    const QString stamp = QDateTime::currentDateTime().toString(
        QStringLiteral("yyyy-MM-dd HH:mm:ss.zzz"));
    QByteArray data = QStringLiteral("%1 [%2] %3\n").arg(stamp, level, message).toUtf8();

    QFile file(g_logPath);
    if (!file.open(QIODevice::WriteOnly | QIODevice::Append))
        return;
    file.write(data);
    file.flush();
}

void qtMessageHandler(QtMsgType type, const QMessageLogContext &context, const QString &message)
{
    QString level;
    switch (type)
    {
        case QtDebugMsg: level = QStringLiteral("DEBUG"); break;
        case QtInfoMsg: level = QStringLiteral("INFO"); break;
        case QtWarningMsg: level = QStringLiteral("WARN"); break;
        case QtCriticalMsg: level = QStringLiteral("ERROR"); break;
        case QtFatalMsg: level = QStringLiteral("FATAL"); break;
    }
    QString text = message;
    if (context.file && *context.file)
    {
        text += QStringLiteral(" (%1:%2)")
                    .arg(QString::fromUtf8(context.file))
                    .arg(context.line);
    }
    writeLine(level, text);

    if (type == QtFatalMsg)
    {
#ifdef Q_OS_WIN
        const QByteArray fatalText = text.toUtf8();
        crashWriteRaw(fatalText.constData(), fatalText.size());
#endif
        std::abort();
    }
}
} // namespace

namespace MH3U_Log
{
void install(const QString &appDir)
{
    static bool installed = false;
    if (installed)
        return;
    installed = true;

    const QString logDir = pickLogDirectory(appDir);
    g_logPath = QDir(logDir).filePath(QStringLiteral("mh3u-se.log"));

    // Rotate the log if it grows beyond ~2 MB.
    const QFileInfo info(g_logPath);
    if (info.exists() && info.size() > 2 * 1024 * 1024)
    {
        const QString oldPath = g_logPath + QStringLiteral(".1");
        QFile::remove(oldPath);
        QFile::rename(g_logPath, oldPath);
    }

#ifdef Q_OS_WIN
    const QString nativePath = QDir::toNativeSeparators(g_logPath);
    if (nativePath.size() < (int)(sizeof(g_crashLogPathW) / sizeof(g_crashLogPathW[0])))
    {
        nativePath.toWCharArray(g_crashLogPathW);
        g_crashLogPathW[nativePath.size()] = L'\0';
        g_crashLogPathReady = true;
    }
    SetUnhandledExceptionFilter(unhandledExceptionFilter);
    std::set_terminate(terminateHandler);
#endif

    qInstallMessageHandler(qtMessageHandler);
}

void info(const QString &message)
{
    writeLine(QStringLiteral("INFO"), message);
}

void warn(const QString &message)
{
    writeLine(QStringLiteral("WARN"), message);
}

void error(const QString &message)
{
    writeLine(QStringLiteral("ERROR"), message);
}

QString logFilePath()
{
    return g_logPath;
}
} // namespace MH3U_Log
