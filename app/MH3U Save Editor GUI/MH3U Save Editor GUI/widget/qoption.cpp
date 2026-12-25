#include "qoption.hpp"
#include "applog.hpp"
#include "win11theme.hpp"

#include <QFrame>
#include <QGridLayout>
#include <QLabel>
#include <QMessageBox>
#include <QPushButton>
#include <QVBoxLayout>

QOption::QOption(QWidget *parent) : QDialog(parent)
{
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
        QStringLiteral("切换语言后立即刷新概览；已打开的编辑窗口需重新打开以加载新语言数据。"), langCard);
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
    themeGrid->addWidget(Win11::makeValueLabel(Win11::platformThemeName(), themeCard), 0, 1);
    themeGrid->addWidget(Win11::makeFieldLabel(QStringLiteral("颜色模式"), themeCard), 1, 0);
    themeGrid->addWidget(Win11::makeValueLabel(
        Win11::isWindows11() ? QStringLiteral("跟随 Windows 11 系统（浅色 / 深色自动切换）")
                             : QStringLiteral("跟随 Windows 系统（浅色 / 深色自动切换）"),
        themeCard), 1, 1);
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
    int index = m_languageButton->findData(MH3U_DS::lang());
    if (index < 0)
        index = m_languageButton->findData(LANG_ZH);
    if (index >= 0)
        m_languageButton->setCurrentIndex(index);
}

bool QOption::save()
{
    const QVariant data = m_languageButton->currentData();
    if (!data.isValid())
        return true;

    const lang_t lang = static_cast<lang_t>(data.toUInt());
    if (lang == LANG_NONE || lang == MH3U_DS::lang())
        return true;

    MH3U_Log::info(QStringLiteral("Switching dataset language to %1").arg((int)lang));
    if (!MH3U_DS::readData(lang))
    {
        MH3U_Log::warn(QStringLiteral("Failed to load dataset language %1; keeping previous language %2")
                           .arg((int)lang)
                           .arg((int)MH3U_DS::lang()));
        return false;
    }
    MH3U_Log::info(QStringLiteral("Dataset language switched to %1").arg((int)MH3U_DS::lang()));
    return true;
}

void QOption::accept()
{
    if (!save())
    {
        QMessageBox::warning(this, QStringLiteral("语言切换失败"),
            QStringLiteral("无法加载所选语言的数据文件，已保留当前语言。\n"
                           "请确认程序目录下 data/ 文件夹完整（包含 zh、en、fr 子目录）。"));
        load();
        return;
    }
    QDialog::accept();
}

void QOption::reject()
{
    QDialog::reject();
}
