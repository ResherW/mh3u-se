#include "qoption.hpp"
#include "win11theme.hpp"

#include <QFrame>
#include <QGridLayout>
#include <QLabel>
#include <QPushButton>
#include <QVBoxLayout>

QOption::QOption(QWidget *parent) : QDialog(parent)
{
    m_originalLang = MH3U_DS::lang();

    QVBoxLayout *root = Win11::createDialogLayout(this,
        QStringLiteral("选项"),
        QStringLiteral("配置游戏数据语言，并查看当前 Windows 11 界面主题信息。"));

    // Card: data language
    QFrame *langCard = Win11::makeCard(this);
    QGridLayout *langGrid = new QGridLayout(langCard);
    langGrid->setContentsMargins(20, 18, 20, 18);
    langGrid->setHorizontalSpacing(16);
    langGrid->setVerticalSpacing(10);
    langGrid->setColumnStretch(1, 1);

    m_languageButton = new QComboBox(langCard);
    m_languageButton->addItem(QStringLiteral("简体中文"), LANG_ZH);
    m_languageButton->addItem(QStringLiteral("English"), LANG_EN);
    m_languageButton->addItem(QStringLiteral("Français"), LANG_FR);

    langGrid->addWidget(Win11::makeFieldLabel(QStringLiteral("语言"), langCard), 0, 0);
    langGrid->addWidget(m_languageButton, 0, 1);
    QLabel *langHint = Win11::makeCaption(
        QStringLiteral("切换语言后需重新打开编辑窗口生效；程序界面保持简体中文。"), langCard);
    langGrid->addWidget(langHint, 1, 0, 1, 2);
    root->addWidget(langCard);

    // Card: appearance information (follows Windows 11 system theme)
    QFrame *themeCard = Win11::makeCard(this);
    QGridLayout *themeGrid = new QGridLayout(themeCard);
    themeGrid->setContentsMargins(20, 18, 20, 18);
    themeGrid->setHorizontalSpacing(16);
    themeGrid->setVerticalSpacing(10);
    themeGrid->setColumnStretch(1, 1);

    themeGrid->addWidget(Win11::makeFieldLabel(QStringLiteral("界面风格"), themeCard), 0, 0);
    themeGrid->addWidget(Win11::makeValueLabel(QStringLiteral("Windows 11 Fluent Design (WinUI 3)"), themeCard), 0, 1);
    themeGrid->addWidget(Win11::makeFieldLabel(QStringLiteral("颜色模式"), themeCard), 1, 0);
    themeGrid->addWidget(Win11::makeValueLabel(QStringLiteral("跟随 Windows 11 系统（浅色 / 深色自动切换）"), themeCard), 1, 1);
    themeGrid->addWidget(Win11::makeFieldLabel(QStringLiteral("字体"), themeCard), 2, 0);
    themeGrid->addWidget(Win11::makeValueLabel(QStringLiteral("Segoe UI Variable / Microsoft YaHei UI"), themeCard), 2, 1);
    root->addWidget(themeCard);

    Win11::DialogButtons buttons = Win11::addDialogButtons(this, QStringLiteral("保存"));
    connect(buttons.save, &QPushButton::clicked, this, &QOption::accept);
    connect(buttons.cancel, &QPushButton::clicked, this, &QOption::reject);

    this->setFixedWidth(520);
    this->load();
}

void QOption::load()
{
    m_languageButton->setCurrentIndex(m_languageButton->findData(MH3U_DS::lang()));
}

void QOption::save()
{
    const lang_t lang = (lang_t) m_languageButton->currentData().toUInt();
    if (lang != MH3U_DS::lang())
        MH3U_DS::readData(lang);
}

void QOption::accept()
{
    save();
    QDialog::accept();
}

void QOption::reject()
{
    if (MH3U_DS::items() != NULL && MH3U_DS::lang() != m_originalLang)
        MH3U_DS::readData(m_originalLang);
    QDialog::reject();
}
