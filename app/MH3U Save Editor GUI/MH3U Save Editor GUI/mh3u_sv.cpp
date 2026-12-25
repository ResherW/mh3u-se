#include "mh3u_sv.hpp"
#include "aboutdialog.hpp"
#include "applog.hpp"
#include "version.hpp"
#include "win11theme.hpp"

#include <QDir>
#include <QFileDialog>
#include <QFrame>
#include <QGridLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QList>
#include <QLocale>
#include <QMessageBox>
#include <QPushButton>
#include <QStyle>
#include <QVBoxLayout>

//#define DEBUG

namespace
{
QString datasetName(const dataset_t *ds, uint32_t oneBasedId)
{
    if (!ds)
        return QString::number(oneBasedId);
    for (uint32_t i = 0; i < ds->size(); ++i)
    {
        if (ds->at(i).count == oneBasedId)
            return QString::fromUtf8(ds->at(i).identifier.c_str());
    }
    return QString::number(oneBasedId);
}

QString storedCharacterName(const save_t *save)
{
    QByteArray bytes(reinterpret_cast<const char *>(save->name), NAME_SIZE);
    const int nul = bytes.indexOf('\0');
    if (nul >= 0)
        bytes.truncate(nul);
    return QString::fromUtf8(bytes);
}

QString formatNumber(uint32_t value)
{
    return QLocale(QLocale::Chinese, QLocale::China).toString(static_cast<qlonglong>(value));
}

QString richLink(const QString &label, const QString &url)
{
    const QString color = Win11::colors().accent.name();
    return QStringLiteral("<a href=\"%1\" style=\"color:%2; text-decoration:none;\">%3</a>")
        .arg(url.toHtmlEscaped(), color, label.toHtmlEscaped());
}

QLabel *makeRichLabel(const QString &html, QWidget *parent)
{
    QLabel *label = new QLabel(html, parent);
    label->setTextFormat(Qt::RichText);
    label->setWordWrap(true);
    label->setOpenExternalLinks(true);
    label->setTextInteractionFlags(Qt::TextBrowserInteraction);
    return label;
}
} // namespace

MH3U_SV::MH3U_SV(QWidget *parent) : QWidget(parent)
{
    this->mh3u = new MH3U_SE();

#ifdef DEBUG
    this->mh3u->load("H:/Users/Gocario/Documents/Monster Hunter/Monster Hunter 3 Ultimate/save/analyse/user3_eq_2");
#endif

    setObjectName(QStringLiteral("appRoot"));
    setAttribute(Qt::WA_StyledBackground, true);
    setWindowTitle(QString::fromUtf8(MH3U_APP_NAME) + QStringLiteral(" v") +
                   QString::fromUtf8(MH3U_APP_VERSION) + QStringLiteral(" - 简体中文版"));
    setMinimumSize(1000, 680);
    resize(1080, 720);

    // ---------- Left navigation sidebar (WinUI NavigationView style) ----------
    QFrame *sidebar = new QFrame(this);
    sidebar->setObjectName(QStringLiteral("sidebar"));
    sidebar->setAttribute(Qt::WA_StyledBackground, true);
    sidebar->setFixedWidth(256);

    QVBoxLayout *sideLayout = new QVBoxLayout(sidebar);
    sideLayout->setContentsMargins(16, 20, 16, 16);
    sideLayout->setSpacing(4);

    QHBoxLayout *brandRow = new QHBoxLayout();
    brandRow->setSpacing(10);
    QLabel *brandIcon = new QLabel(sidebar);
    brandIcon->setFixedSize(40, 40);
    brandIcon->setPixmap(Win11::appIcon().pixmap(40, 40));
    brandIcon->setScaledContents(true);
    brandRow->addWidget(brandIcon);

    QVBoxLayout *brandText = new QVBoxLayout();
    brandText->setSpacing(0);
    QLabel *brandName = new QLabel(QString::fromUtf8(MH3U_APP_NAME), sidebar);
    brandName->setObjectName(QStringLiteral("bodyStrong"));
    QLabel *brandVersion = new QLabel(
        QStringLiteral("v%1 · 简体中文").arg(QString::fromUtf8(MH3U_APP_VERSION)), sidebar);
    brandVersion->setObjectName(QStringLiteral("caption"));
    brandText->addWidget(brandName);
    brandText->addWidget(brandVersion);
    brandRow->addLayout(brandText, 1);
    sideLayout->addLayout(brandRow);
    sideLayout->addSpacing(14);

    auto addSectionLabel = [&](const QString &text) {
        QLabel *label = new QLabel(text, sidebar);
        label->setObjectName(QStringLiteral("caption"));
        label->setContentsMargins(12, 8, 0, 2);
        sideLayout->addWidget(label);
    };
    auto addDivider = [&]() {
        QFrame *line = new QFrame(sidebar);
        line->setObjectName(QStringLiteral("divider"));
        line->setFixedHeight(1);
        sideLayout->addSpacing(8);
        sideLayout->addWidget(line);
        sideLayout->addSpacing(8);
    };

    addSectionLabel(QStringLiteral("存档管理"));
    loadButton = Win11::makeNavButton(QStringLiteral("读取存档"), QStringLiteral("folder"), sidebar);
    saveButton = Win11::makeNavButton(QStringLiteral("保存存档"), QStringLiteral("save"), sidebar);
    sideLayout->addWidget(loadButton);
    sideLayout->addWidget(saveButton);

    addSectionLabel(QStringLiteral("编辑内容"));
    characterButton = Win11::makeNavButton(QStringLiteral("角色信息"), QStringLiteral("person"), sidebar);
    inventoryButton = Win11::makeNavButton(QStringLiteral("剑士背包"), QStringLiteral("backpack"), sidebar);
    pouchButton = Win11::makeNavButton(QStringLiteral("枪手背包"), QStringLiteral("pouch"), sidebar);
    chestButton = Win11::makeNavButton(QStringLiteral("物品箱"), QStringLiteral("chest"), sidebar);
    boxButton = Win11::makeNavButton(QStringLiteral("装备箱"), QStringLiteral("box"), sidebar);
    sideLayout->addWidget(characterButton);
    sideLayout->addWidget(inventoryButton);
    sideLayout->addWidget(pouchButton);
    sideLayout->addWidget(chestButton);
    sideLayout->addWidget(boxButton);

    sideLayout->addStretch(1);
    addDivider();
    optButton = Win11::makeNavButton(QStringLiteral("选项"), QStringLiteral("settings"), sidebar);
    aboutButton = Win11::makeNavButton(QStringLiteral("关于"), QStringLiteral("info"), sidebar);
    sideLayout->addWidget(optButton);
    sideLayout->addWidget(aboutButton);

    sideLayout->addSpacing(10);
    QLabel *credit = new QLabel(
        QStringLiteral("原版：gocario\n汉化 / Windows：Resher"), sidebar);
    credit->setObjectName(QStringLiteral("caption"));
    credit->setContentsMargins(12, 0, 0, 0);
    sideLayout->addWidget(credit);

    // ---------- Right content area ----------
    QWidget *content = new QWidget(this);
    content->setObjectName(QStringLiteral("contentArea"));
    content->setAttribute(Qt::WA_StyledBackground, true);
    QVBoxLayout *contentLayout = new QVBoxLayout(content);
    contentLayout->setContentsMargins(28, 24, 28, 18);
    contentLayout->setSpacing(16);

    // Page header
    QHBoxLayout *headerRow = new QHBoxLayout();
    QVBoxLayout *headerText = new QVBoxLayout();
    headerText->setSpacing(2);
    QLabel *pageTitle = new QLabel(QStringLiteral("概览"), content);
    pageTitle->setObjectName(QStringLiteral("h1"));
    QLabel *pageSubtitle = new QLabel(
        QStringLiteral("管理《怪物猎人3G HD》存档的角色信息、背包、物品箱与装备"), content);
    pageSubtitle->setObjectName(QStringLiteral("caption"));
    headerText->addWidget(pageTitle);
    headerText->addWidget(pageSubtitle);
    headerRow->addLayout(headerText, 1);

    statusPill = new QLabel(QStringLiteral("未读取存档"), content);
    statusPill->setObjectName(QStringLiteral("statusPill"));
    statusPill->setProperty("state", QStringLiteral("idle"));
    statusPill->setAlignment(Qt::AlignCenter);
    headerRow->addWidget(statusPill, 0, Qt::AlignVCenter);
    contentLayout->addLayout(headerRow);

    // Cards grid
    QGridLayout *cards = new QGridLayout();
    cards->setHorizontalSpacing(16);
    cards->setVerticalSpacing(16);
    cards->setColumnStretch(0, 1);
    cards->setColumnStretch(1, 1);

    // Card: current save
    QFrame *saveCard = Win11::makeCard(content);
    QVBoxLayout *saveLayout = new QVBoxLayout(saveCard);
    saveLayout->setContentsMargins(20, 18, 20, 18);
    saveLayout->setSpacing(12);
    saveLayout->addWidget(Win11::makeSectionTitle(QStringLiteral("当前存档"), saveCard));

    QGridLayout *saveGrid = new QGridLayout();
    saveGrid->setHorizontalSpacing(16);
    saveGrid->setVerticalSpacing(10);
    saveGrid->setColumnStretch(1, 1);

    savePathValue = Win11::makeValueLabel(QStringLiteral("—"), saveCard);
    savePathValue->setWordWrap(true);
    charNameValue = Win11::makeValueLabel(QStringLiteral("—"), saveCard);
    moneyValue = Win11::makeValueLabel(QStringLiteral("—"), saveCard);
    mogaValue = Win11::makeValueLabel(QStringLiteral("—"), saveCard);
    charDetailValue = Win11::makeValueLabel(QStringLiteral("—"), saveCard);
    charDetailValue->setWordWrap(true);

    int row = 0;
    saveGrid->addWidget(Win11::makeFieldLabel(QStringLiteral("存档文件"), saveCard), row, 0, Qt::AlignTop);
    saveGrid->addWidget(savePathValue, row++, 1);
    saveGrid->addWidget(Win11::makeFieldLabel(QStringLiteral("角色名称"), saveCard), row, 0, Qt::AlignTop);
    saveGrid->addWidget(charNameValue, row++, 1);
    saveGrid->addWidget(Win11::makeFieldLabel(QStringLiteral("持有金钱"), saveCard), row, 0, Qt::AlignTop);
    saveGrid->addWidget(moneyValue, row++, 1);
    saveGrid->addWidget(Win11::makeFieldLabel(QStringLiteral("莫加点数"), saveCard), row, 0, Qt::AlignTop);
    saveGrid->addWidget(mogaValue, row++, 1);
    saveGrid->addWidget(Win11::makeFieldLabel(QStringLiteral("角色外观"), saveCard), row, 0, Qt::AlignTop);
    saveGrid->addWidget(charDetailValue, row++, 1);
    saveLayout->addLayout(saveGrid);

    hintLabel = Win11::makeCaption(QString(), saveCard);
    saveLayout->addWidget(hintLabel);
    saveLayout->addStretch(1);
    cards->addWidget(saveCard, 0, 0);

    // Card: quick actions
    QFrame *actionCard = Win11::makeCard(content);
    QVBoxLayout *actionLayout = new QVBoxLayout(actionCard);
    actionLayout->setContentsMargins(20, 18, 20, 18);
    actionLayout->setSpacing(12);
    actionLayout->addWidget(Win11::makeSectionTitle(QStringLiteral("快捷操作"), actionCard));

    QGridLayout *quickGrid = new QGridLayout();
    quickGrid->setHorizontalSpacing(8);
    quickGrid->setVerticalSpacing(8);
    quickLoadButton = Win11::makeButton(QStringLiteral("读取存档"), true, actionCard);
    quickSaveButton = Win11::makeButton(QStringLiteral("保存存档"), false, actionCard);
    quickCharacterButton = Win11::makeButton(QStringLiteral("角色信息"), false, actionCard);
    quickBoxButton = Win11::makeButton(QStringLiteral("装备箱"), false, actionCard);
    const QList<QPushButton *> quickButtons{quickLoadButton, quickSaveButton, quickCharacterButton, quickBoxButton};
    for (QPushButton *b : quickButtons)
    {
        b->setMinimumHeight(38);
        b->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
    }
    quickGrid->addWidget(quickLoadButton, 0, 0);
    quickGrid->addWidget(quickSaveButton, 0, 1);
    quickGrid->addWidget(quickCharacterButton, 1, 0);
    quickGrid->addWidget(quickBoxButton, 1, 1);
    actionLayout->addLayout(quickGrid);
    actionLayout->addWidget(Win11::makeCaption(
        QStringLiteral("也可以使用左侧导航打开各个编辑页面。"), actionCard));
    actionLayout->addStretch(1);
    cards->addWidget(actionCard, 0, 1);

    // Card: developer information
    QFrame *devCard = Win11::makeCard(content);
    QVBoxLayout *devLayout = new QVBoxLayout(devCard);
    devLayout->setContentsMargins(20, 18, 20, 18);
    devLayout->setSpacing(10);
    devLayout->addWidget(Win11::makeSectionTitle(QStringLiteral("开发者信息"), devCard));

    QGridLayout *devGrid = new QGridLayout();
    devGrid->setHorizontalSpacing(16);
    devGrid->setVerticalSpacing(8);
    devGrid->setColumnStretch(1, 1);

    devGrid->addWidget(Win11::makeFieldLabel(QStringLiteral("原始开发者"), devCard), 0, 0, Qt::AlignTop);
    devGrid->addWidget(makeRichLabel(
        QStringLiteral("%1 · %2").arg(
            QString::fromUtf8(MH3U_APP_ORIGINAL_AUTHOR),
            richLink(QStringLiteral("github.com/gocario/mh3u-se"), QStringLiteral(MH3U_APP_UPSTREAM_URL))),
        devCard), 0, 1);

    devGrid->addWidget(Win11::makeFieldLabel(QStringLiteral("简体中文汉化 / macOS 与 Windows 维护"), devCard), 1, 0, Qt::AlignTop);
    devGrid->addWidget(makeRichLabel(
        QStringLiteral("%1 · %2").arg(
            QString::fromUtf8(MH3U_APP_MAINTAINER),
            richLink(QStringLiteral("gitea.resher.top/Resher/mh3u-se"), QStringLiteral(MH3U_APP_REPO_URL))),
        devCard), 1, 1);

    devGrid->addWidget(Win11::makeFieldLabel(QStringLiteral("版本与许可"), devCard), 2, 0, Qt::AlignTop);
    devGrid->addWidget(Win11::makeValueLabel(
        QStringLiteral("v%1 · GPL-3.0-or-later").arg(QString::fromUtf8(MH3U_APP_VERSION)), devCard), 2, 1);

    devGrid->addWidget(Win11::makeFieldLabel(QStringLiteral("界面规范"), devCard), 3, 0, Qt::AlignTop);
    devGrid->addWidget(Win11::makeValueLabel(Win11::platformThemeName(), devCard), 3, 1);

    devLayout->addLayout(devGrid);
    QPushButton *aboutLink = Win11::makeLinkButton(QStringLiteral("查看完整关于与致谢 →"), devCard);
    devLayout->addWidget(aboutLink, 0, Qt::AlignLeft);
    cards->addWidget(devCard, 1, 0);

    // Card: tips
    QFrame *tipsCard = Win11::makeCard(content);
    QVBoxLayout *tipsLayout = new QVBoxLayout(tipsCard);
    tipsLayout->setContentsMargins(20, 18, 20, 18);
    tipsLayout->setSpacing(10);
    tipsLayout->addWidget(Win11::makeSectionTitle(QStringLiteral("使用提示"), tipsCard));
    QLabel *steps = new QLabel(
        QStringLiteral(
            "<ol style=\"margin-left:-18px; margin-top:0px; margin-bottom:0px;\">"
            "<li><b>读取存档</b>：选择 3DS / Wii U 存档中的 user1 / user2 / user3 文件。</li>"
            "<li><b>编辑内容</b>：在左侧打开角色信息、背包、物品箱或装备箱。</li>"
            "<li><b>保存存档</b>：修改完成后点击「保存存档」写回文件。</li>"
            "</ol>"),
        tipsCard);
    steps->setTextFormat(Qt::RichText);
    steps->setWordWrap(true);
    tipsLayout->addWidget(steps);
    tipsLayout->addWidget(Win11::makeCaption(
        QStringLiteral("提示：建议在修改前备份原始存档文件，避免数据丢失。"), tipsCard));
    tipsLayout->addStretch(1);
    cards->addWidget(tipsCard, 1, 1);

    contentLayout->addLayout(cards);
    contentLayout->addStretch(1);

    // Footer
    QHBoxLayout *footer = new QHBoxLayout();
    footer->setSpacing(8);
    QLabel *footerLeft = new QLabel(
        QStringLiteral("基于 gocario/mh3u-se · 简体中文汉化与 Windows 维护：Resher"), content);
    footerLeft->setObjectName(QStringLiteral("caption"));
    QLabel *footerRight = new QLabel(
        QStringLiteral("%1 · Qt 6.9.3 · %2")
            .arg(Win11::platformThemeName(), QString::fromUtf8(MH3U_APP_ARCH)), content);
    footerRight->setObjectName(QStringLiteral("caption"));
    footer->addWidget(footerLeft);
    footer->addStretch(1);
    footer->addWidget(footerRight);
    contentLayout->addLayout(footer);

    // Root layout
    QHBoxLayout *root = new QHBoxLayout(this);
    root->setContentsMargins(0, 0, 0, 0);
    root->setSpacing(0);
    root->addWidget(sidebar);
    root->addWidget(content, 1);
    setLayout(root);

    // Connections
    connect(characterButton, &QPushButton::clicked, this, &MH3U_SV::openQCharacter);
    connect(inventoryButton, &QPushButton::clicked, this, &MH3U_SV::openQInventory);
    connect(pouchButton, &QPushButton::clicked, this, &MH3U_SV::openQPouch);
    connect(chestButton, &QPushButton::clicked, this, &MH3U_SV::openQChest);
    connect(boxButton, &QPushButton::clicked, this, &MH3U_SV::openQBox);
    connect(optButton, &QPushButton::clicked, this, &MH3U_SV::openQOptions);
    connect(aboutButton, &QPushButton::clicked, this, &MH3U_SV::openQAbout);
    connect(loadButton, &QPushButton::clicked, this, &MH3U_SV::loadFile);
    connect(saveButton, &QPushButton::clicked, this, &MH3U_SV::saveFile);
    connect(quickLoadButton, &QPushButton::clicked, this, &MH3U_SV::loadFile);
    connect(quickSaveButton, &QPushButton::clicked, this, &MH3U_SV::saveFile);
    connect(quickCharacterButton, &QPushButton::clicked, this, &MH3U_SV::openQCharacter);
    connect(quickBoxButton, &QPushButton::clicked, this, &MH3U_SV::openQBox);
    connect(aboutLink, &QPushButton::clicked, this, &MH3U_SV::openQAbout);

    const bool dataOk = MH3U_DS::readData(LANG_ZH);
    if (dataOk)
        MH3U_Log::info(QStringLiteral("Datasets loaded (zh): items=%1 sexs=%2")
                           .arg(MH3U_DS::items() ? MH3U_DS::items()->size() : 0)
                           .arg(MH3U_DS::sexs() ? MH3U_DS::sexs()->size() : 0));
    else
        MH3U_Log::error(QStringLiteral("Failed to load zh datasets from data/zh"));
    this->refresh();

    if (!dataOk)
    {
        QMessageBox::critical(this, QStringLiteral("数据加载失败"),
            QStringLiteral("无法加载中文数据文件，请确认 data/zh/ 文件夹与程序位于同一目录。"));
    }
}

MH3U_SV::~MH3U_SV()
{
    MH3U_DS::deleteData();
    cdelete(mh3u);
}

void MH3U_SV::refresh()
{
    const bool dataReady = (MH3U_DS::items() != NULL);
    const bool loaded = dataReady && this->mh3u->loaded() && this->mh3u->savedata != NULL;

    characterButton->setDisabled(!loaded);
    inventoryButton->setDisabled(!loaded);
    pouchButton->setDisabled(!loaded);
    chestButton->setDisabled(!loaded);
    boxButton->setDisabled(!loaded);
    optButton->setDisabled(!dataReady);
    loadButton->setDisabled(!dataReady);
    saveButton->setDisabled(!loaded);

    quickLoadButton->setDisabled(!dataReady);
    quickSaveButton->setDisabled(!loaded);
    quickCharacterButton->setDisabled(!loaded);
    quickBoxButton->setDisabled(!loaded);

    updateDashboard();
}

void MH3U_SV::updateDashboard()
{
    const bool loaded = this->mh3u->loaded() && this->mh3u->savedata != NULL;

    statusPill->setProperty("state", loaded ? QStringLiteral("loaded") : QStringLiteral("idle"));
    statusPill->setText(loaded ? QStringLiteral("已读取存档") : QStringLiteral("未读取存档"));
    statusPill->style()->unpolish(statusPill);
    statusPill->style()->polish(statusPill);
    statusPill->update();

    if (!loaded)
    {
        savePathValue->setText(QStringLiteral("—"));
        charNameValue->setText(QStringLiteral("—"));
        moneyValue->setText(QStringLiteral("—"));
        mogaValue->setText(QStringLiteral("—"));
        charDetailValue->setText(QStringLiteral("—"));
        hintLabel->setText(QStringLiteral(
            "尚未读取存档。点击「读取存档」选择 3DS / Wii U 存档中的 user1、user2 或 user3 文件（35328 字节）。"));
        return;
    }

    const save_t *save = this->mh3u->savedata;
    savePathValue->setText(QDir::toNativeSeparators(QString::fromStdString(this->mh3u->getFilename())));

    const QString name = storedCharacterName(save);
    charNameValue->setText(name.isEmpty() ? QStringLiteral("（未命名）") : name);
    moneyValue->setText(QStringLiteral("%1 z").arg(formatNumber(save->money)));
    mogaValue->setText(QStringLiteral("%1 pt").arg(formatNumber(save->mogapoint)));

    const QString sex = datasetName(MH3U_DS::sexs(), save->sex + 1);
    const QString face = datasetName(MH3U_DS::faces(), save->face + 1);
    const QString hair = datasetName(MH3U_DS::hairs(), save->hair + 1);
    const QString voice = datasetName(MH3U_DS::voices(), save->voice + 1);
    charDetailValue->setText(
        QStringLiteral("性别：%1 · 脸型：%2 · 发型：%3 · 声线：%4").arg(sex, face, hair, voice));

    hintLabel->setText(QStringLiteral(
        "已读取存档，可开始编辑。修改完成后点击「保存存档」，并建议保留原始存档备份。"));
}

void MH3U_SV::openQCharacter()
{
    QCharacter *qView = new QCharacter(this->mh3u, this);
    qView->setAttribute(Qt::WA_DeleteOnClose);
    qView->setModal(true);
    qView->show();
}

void MH3U_SV::openQInventory()
{
    QInventory *qView = new QInventory(this->mh3u, this);
    qView->setAttribute(Qt::WA_DeleteOnClose);
    qView->show();
}

void MH3U_SV::openQPouch()
{
    QPouch *qView = new QPouch(this->mh3u, this);
    qView->setAttribute(Qt::WA_DeleteOnClose);
    qView->show();
}

void MH3U_SV::openQChest()
{
    QChest *qView = new QChest(this->mh3u, this);
    qView->setAttribute(Qt::WA_DeleteOnClose);
    qView->show();
}

void MH3U_SV::openQBox()
{
    QBox *qView = new QBox(this->mh3u, this);
    qView->setAttribute(Qt::WA_DeleteOnClose);
    qView->show();
}

void MH3U_SV::openQOptions()
{
    MH3U_Log::info(QStringLiteral("Opening options dialog"));
    QOption *qOption = new QOption(this);
    qOption->setAttribute(Qt::WA_DeleteOnClose);
    qOption->setModal(true);
    connect(qOption, &QDialog::accepted, this, &MH3U_SV::refresh);
    qOption->show();
}

void MH3U_SV::openQAbout()
{
    QAboutDialog dialog(this);
    dialog.exec();
}

void MH3U_SV::loadFile()
{
    QString startPath;
    if (this->mh3u->loaded() && !this->mh3u->getFilename().empty())
        startPath = QString::fromStdString(this->mh3u->getFilename());

    QString filename = QFileDialog::getOpenFileName(this,
        QStringLiteral("打开存档文件"), startPath,
        QStringLiteral("MH3U 存档文件 (user1 user2 user3);;所有文件 (*)"));

    if (!filename.isNull())
    {
        MH3U_Log::info(QStringLiteral("Loading save: %1").arg(QDir::toNativeSeparators(filename)));
        if (!mh3u->load(filename.toStdString()))
        {
            MH3U_Log::warn(QStringLiteral("Failed to load save: %1").arg(QDir::toNativeSeparators(filename)));
            QMessageBox::warning(this, QStringLiteral("读取失败"),
                QStringLiteral("无法读取存档文件，请确认文件为有效的 MH3U 存档（大小至少 35328 字节）。"));
        }
        else
        {
            const QString name = storedCharacterName(mh3u->savedata);
            MH3U_Log::info(QStringLiteral("Loaded save: %1 character=%2 money=%3")
                               .arg(QDir::toNativeSeparators(filename), name)
                               .arg(mh3u->savedata->money));
        }
    }

    this->refresh();
}

void MH3U_SV::saveFile()
{
    if (!this->mh3u->loaded())
    {
        this->refresh();
        return;
    }

    QString startPath = QString::fromStdString(this->mh3u->getFilename());
    QString filename = QFileDialog::getSaveFileName(this,
        QStringLiteral("保存存档文件"), startPath,
        QStringLiteral("MH3U 存档文件 (user1 user2 user3);;所有文件 (*)"));

    if (!filename.isNull())
    {
        MH3U_Log::info(QStringLiteral("Saving save: %1").arg(QDir::toNativeSeparators(filename)));
        if (!mh3u->save(filename.toStdString()))
        {
            MH3U_Log::error(QStringLiteral("Failed to save: %1").arg(QDir::toNativeSeparators(filename)));
            QMessageBox::warning(this, QStringLiteral("保存失败"),
                QStringLiteral("无法写入存档文件，请检查目标路径是否可写。"));
        }
        else
        {
            MH3U_Log::info(QStringLiteral("Saved save: %1").arg(QDir::toNativeSeparators(filename)));
            this->refresh();
            hintLabel->setText(QStringLiteral("存档已保存至：%1").arg(QDir::toNativeSeparators(filename)));
            return;
        }
    }

    this->refresh();
}
