#include "aboutdialog.hpp"
#include "version.hpp"
#include "win11theme.hpp"

#include <QDesktopServices>
#include <QGridLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QPushButton>
#include <QUrl>
#include <QVBoxLayout>

namespace
{
QString linkHtml(const QString &text, const QString &url)
{
    const QString color = Win11::colors().accent.name();
    return QStringLiteral("<a href=\"%1\" style=\"color:%2; text-decoration:none;\">%3</a>")
        .arg(url.toHtmlEscaped(), color, text.toHtmlEscaped());
}

QLabel *makeRichLabel(const QString &html, QWidget *parent)
{
    QLabel *label = new QLabel(html, parent);
    label->setWordWrap(true);
    label->setTextFormat(Qt::RichText);
    label->setTextInteractionFlags(Qt::TextBrowserInteraction);
    label->setOpenExternalLinks(true);
    return label;
}
} // namespace

QAboutDialog::QAboutDialog(QWidget *parent) : QDialog(parent)
{
    setWindowTitle(QStringLiteral("关于 %1").arg(QString::fromUtf8(MH3U_APP_NAME)));
    setAttribute(Qt::WA_StyledBackground, true);
    setFixedWidth(620);

    QVBoxLayout *root = new QVBoxLayout(this);
    root->setContentsMargins(24, 24, 24, 24);
    root->setSpacing(16);

    // Header: app icon + name + version
    QHBoxLayout *header = new QHBoxLayout();
    header->setSpacing(16);

    QLabel *iconLabel = new QLabel(this);
    iconLabel->setFixedSize(64, 64);
    iconLabel->setPixmap(Win11::appIcon().pixmap(64, 64));
    iconLabel->setScaledContents(true);
    header->addWidget(iconLabel, 0, Qt::AlignTop);

    QVBoxLayout *titleBox = new QVBoxLayout();
    titleBox->setSpacing(2);
    QLabel *title = new QLabel(QString::fromUtf8(MH3U_APP_NAME), this);
    title->setObjectName(QStringLiteral("h1"));
    titleBox->addWidget(title);
    QLabel *subtitle = new QLabel(
        QStringLiteral("v%1 · 简体中文汉化版 · Windows %2")
            .arg(QStringLiteral(MH3U_APP_VERSION), QStringLiteral(MH3U_APP_ARCH)),
        this);
    subtitle->setObjectName(QStringLiteral("caption"));
    titleBox->addWidget(subtitle);
    header->addLayout(titleBox, 1);
    root->addLayout(header);

    // Developer information card (standard credits format)
    QFrame *devCard = Win11::makeCard(this);
    QVBoxLayout *devLayout = new QVBoxLayout(devCard);
    devLayout->setContentsMargins(20, 18, 20, 18);
    devLayout->setSpacing(12);
    devLayout->addWidget(Win11::makeSectionTitle(QStringLiteral("开发者信息"), devCard));

    QGridLayout *grid = new QGridLayout();
    grid->setContentsMargins(0, 0, 0, 0);
    grid->setHorizontalSpacing(20);
    grid->setVerticalSpacing(12);
    grid->setColumnStretch(1, 1);

    const QString nameStyle = QStringLiteral("<span style=\"font-weight:600\">%1</span><br>%2");

    grid->addWidget(Win11::makeFieldLabel(QStringLiteral("原始开发者 / Original Author"), devCard), 0, 0, Qt::AlignTop);
    grid->addWidget(makeRichLabel(
        nameStyle.arg(QString::fromUtf8(MH3U_APP_ORIGINAL_AUTHOR),
                      linkHtml(QStringLiteral("https://github.com/gocario/mh3u-se"),
                               QStringLiteral(MH3U_APP_UPSTREAM_URL))),
        devCard), 0, 1);

    grid->addWidget(Win11::makeFieldLabel(QStringLiteral("简体中文汉化 / macOS 与 Windows 维护"), devCard), 1, 0, Qt::AlignTop);
    grid->addWidget(makeRichLabel(
        nameStyle.arg(QString::fromUtf8(MH3U_APP_MAINTAINER),
                      linkHtml(QStringLiteral("https://gitea.resher.top/Resher/mh3u-se"),
                               QStringLiteral(MH3U_APP_REPO_URL))),
        devCard), 1, 1);

    grid->addWidget(Win11::makeFieldLabel(QStringLiteral("开源许可证 / License"), devCard), 2, 0, Qt::AlignTop);
    grid->addWidget(Win11::makeValueLabel(QStringLiteral("GNU General Public License v3.0 or later (GPL-3.0-or-later)"), devCard), 2, 1);

    grid->addWidget(Win11::makeFieldLabel(QStringLiteral("界面设计 / UI"), devCard), 3, 0, Qt::AlignTop);
    grid->addWidget(Win11::makeValueLabel(QStringLiteral("Windows 11 Fluent Design (WinUI 3) · Qt 6.9.3 · %1").arg(QStringLiteral(MH3U_APP_ARCH)), devCard), 3, 1);

    devLayout->addLayout(grid);
    root->addWidget(devCard);

    // Copyright / notice card
    QFrame *noticeCard = Win11::makeCard(this);
    QVBoxLayout *noticeLayout = new QVBoxLayout(noticeCard);
    noticeLayout->setContentsMargins(20, 18, 20, 18);
    noticeLayout->setSpacing(8);
    noticeLayout->addWidget(Win11::makeSectionTitle(QStringLiteral("版权与致谢"), noticeCard));

    QLabel *copyright = Win11::makeCaption(
        QStringLiteral("MH3U Save Editor 原版由 gocario 开发并以 GPL-3.0 许可发布；本简体中文版由 Resher 在相同许可下完成全量汉化、Qt6 兼容性修复、Windows 11 Fluent 界面重构、macOS 27 原生 SwiftUI 界面与 Universal 版本开发，以及 Windows x64 / ARM64 版本打包。\n\n本软件是第三方存档编辑工具，与 CAPCOM / Nintendo 无任何关联；《怪物猎人》相关商标与版权归其各自权利人所有。"),
        noticeCard);
    copyright->setTextInteractionFlags(Qt::TextSelectableByMouse);
    noticeLayout->addWidget(copyright);
    root->addWidget(noticeCard);

    // Footer buttons
    QHBoxLayout *footer = new QHBoxLayout();
    footer->setSpacing(8);

    QPushButton *upstreamBtn = Win11::makeButton(QStringLiteral("上游 GitHub 仓库"), false, this);
    QPushButton *repoBtn = Win11::makeButton(QStringLiteral("本地化 Gitea 仓库"), false, this);
    QPushButton *githubBtn = Win11::makeButton(QStringLiteral("GitHub 仓库"), false, this);
    QPushButton *closeBtn = Win11::makeButton(QStringLiteral("关闭"), true, this);
    closeBtn->setDefault(true);
    closeBtn->setMinimumWidth(88);

    connect(upstreamBtn, &QPushButton::clicked, this, []() {
        QDesktopServices::openUrl(QUrl(QStringLiteral(MH3U_APP_UPSTREAM_URL)));
    });
    connect(repoBtn, &QPushButton::clicked, this, []() {
        QDesktopServices::openUrl(QUrl(QStringLiteral(MH3U_APP_REPO_URL)));
    });
    connect(githubBtn, &QPushButton::clicked, this, []() {
        QDesktopServices::openUrl(QUrl(QStringLiteral(MH3U_APP_GITHUB_URL)));
    });
    connect(closeBtn, &QPushButton::clicked, this, &QDialog::accept);

    footer->addWidget(upstreamBtn);
    footer->addWidget(repoBtn);
    footer->addWidget(githubBtn);
    footer->addStretch(1);
    footer->addWidget(closeBtn);
    root->addLayout(footer);
}
