#ifndef MH3U_VERSION_HPP
#define MH3U_VERSION_HPP

// Application metadata shared by the UI, About dialog and Windows resources.
#define MH3U_APP_NAME "MH3U 存档编辑器"
#define MH3U_APP_NAME_EN "MH3U Save Editor"
#define MH3U_APP_VERSION "1.5.0"
#define MH3U_APP_VERSION_FULL "1.5.0.0"
#define MH3U_APP_DESCRIPTION "《怪物猎人3G HD》存档编辑器简体中文版"

// Original author and upstream project.
#define MH3U_APP_ORIGINAL_AUTHOR "gocario"
#define MH3U_APP_UPSTREAM_URL "https://github.com/gocario/mh3u-se"

// Simplified Chinese localization, macOS SwiftUI / Windows 11 UI and packaging maintainer.
#define MH3U_APP_MAINTAINER "Resher"
#define MH3U_APP_REPO_URL "https://gitea.resher.top/Resher/mh3u-se"
#define MH3U_APP_GITHUB_URL "https://github.com/ResherW/mh3u-se"

#define MH3U_APP_LICENSE "GPL-3.0-or-later"

#if defined(_M_ARM64) || defined(__aarch64__)
#define MH3U_APP_ARCH "ARM64"
#elif defined(_M_X64) || defined(__x86_64__) || defined(__amd64__)
#define MH3U_APP_ARCH "x64"
#else
#define MH3U_APP_ARCH "x86"
#endif

#endif // MH3U_VERSION_HPP
