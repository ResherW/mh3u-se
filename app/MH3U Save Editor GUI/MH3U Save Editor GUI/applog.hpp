#ifndef MH3U_APPLOG_HPP
#define MH3U_APPLOG_HPP

#include <QString>

// Lightweight diagnostic logging for the Windows GUI build.
// - Writes Qt messages and application events to:
//     %LOCALAPPDATA%\MH3U Save Editor\logs\mh3u-se.log
//   (falls back to <exe dir>\logs\mh3u-se.log when LOCALAPPDATA is unavailable).
// - Installs an unhandled-exception filter on Windows so native crashes
//   (access violations, heap corruption, etc.) leave a readable trace.
namespace MH3U_Log
{
void install(const QString &appDir);
void info(const QString &message);
void warn(const QString &message);
void error(const QString &message);
QString logFilePath();
} // namespace MH3U_Log

#endif // MH3U_APPLOG_HPP
