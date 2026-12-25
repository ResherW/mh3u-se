#include "qcharacter.hpp"
#include "lookup.hpp"
#include "win11theme.hpp"

#include <QByteArray>
#include <QFrame>
#include <QGridLayout>
#include <QLabel>
#include <QPushButton>
#include <QVBoxLayout>

#include <cstring>

QCharacter::QCharacter(MH3U_SE *mh3u, QWidget *parent) : QDialog(parent)
{
    this->mh3u = mh3u;

    if (mh3u && mh3u->savedata)
    {
        m_origSex = mh3u->savedata->sex;
        m_origFace = mh3u->savedata->face;
        m_origHair = mh3u->savedata->hair;
        m_origVoice = mh3u->savedata->voice;
        memcpy(m_origName, mh3u->savedata->name, NAME_SIZE);
        m_origMoney = mh3u->savedata->money;
        m_origMoga = mh3u->savedata->mogapoint;
    }

    QVBoxLayout *root = Win11::createDialogLayout(this,
        QStringLiteral("角色数据编辑"),
        QStringLiteral("修改猎人的名字、外观、金钱、声线与莫加点数。角色名上限为 10 字节（约 3 个汉字或 10 个英文字符）。"));

    m_sexs = new QComboBox(this);
    const dataset_t *sexs = MH3U_Lookup::nonNull(MH3U_DS::sexs());
    for (uint32_t i = 0; i < sexs->size(); i++)
    {
        m_sexs->addItem(QString::fromUtf8(sexs->at(i).identifier.c_str()), sexs->at(i).count);
    }

    m_faces = new QComboBox(this);
    const dataset_t *faces = MH3U_Lookup::nonNull(MH3U_DS::faces());
    for (uint32_t i = 0; i < faces->size(); i++)
    {
        m_faces->addItem(QString::fromUtf8(faces->at(i).identifier.c_str()), faces->at(i).count);
    }

    m_hairs = new QComboBox(this);
    const dataset_t *hairs = MH3U_Lookup::nonNull(MH3U_DS::hairs());
    for (uint32_t i = 0; i < hairs->size(); i++)
    {
        m_hairs->addItem(QString::fromUtf8(hairs->at(i).identifier.c_str()), hairs->at(i).count);
    }

    m_name = new QLineEdit(this);
    m_name->setMaxLength(NAME_SIZE);
    m_name->setMinimumWidth(200);
    m_name->setToolTip(QStringLiteral("存档角色名上限为 10 字节（约 3 个汉字或 10 个英文字符）"));
    m_money = new QSpinBox(this);
    m_money->setMinimum(0x0000000);
    m_money->setMaximum(0xfffffff);

    m_voices = new QComboBox(this);
    const dataset_t *voices = MH3U_Lookup::nonNull(MH3U_DS::voices());
    for (uint32_t i = 0; i < voices->size(); i++)
    {
        m_voices->addItem(QString::fromUtf8(voices->at(i).identifier.c_str()), voices->at(i).count);
    }

    m_mogapoint = new QSpinBox(this);
    m_mogapoint->setMinimum(0x0000000);
    m_mogapoint->setMaximum(0xfffffff);

    QFrame *card = Win11::makeCard(this);
    QGridLayout *layout = new QGridLayout(card);
    layout->setContentsMargins(20, 18, 20, 18);
    layout->setHorizontalSpacing(16);
    layout->setVerticalSpacing(10);
    layout->setColumnStretch(0, 1);
    layout->setColumnStretch(1, 1);
    layout->setColumnStretch(2, 1);
    layout->setColumnStretch(3, 1);

    layout->addWidget(Win11::makeFieldLabel(QStringLiteral("名字"), card), 0, 0);
    layout->addWidget(Win11::makeFieldLabel(QStringLiteral("性别"), card), 0, 1);
    layout->addWidget(Win11::makeFieldLabel(QStringLiteral("脸型"), card), 0, 2);
    layout->addWidget(Win11::makeFieldLabel(QStringLiteral("发型"), card), 0, 3);
    layout->addWidget(m_name, 1, 0);
    layout->addWidget(m_sexs, 1, 1);
    layout->addWidget(m_faces, 1, 2);
    layout->addWidget(m_hairs, 1, 3);

    layout->addWidget(Win11::makeFieldLabel(QStringLiteral("金钱"), card), 2, 0);
    layout->addWidget(Win11::makeFieldLabel(QStringLiteral("莫加点数"), card), 2, 1);
    layout->addWidget(Win11::makeFieldLabel(QStringLiteral("声线"), card), 2, 2);
    layout->addWidget(m_money, 3, 0);
    layout->addWidget(m_mogapoint, 3, 1);
    layout->addWidget(m_voices, 3, 2);

    root->addWidget(card);

    Win11::DialogButtons buttons = Win11::addDialogButtons(this, QStringLiteral("保存"));
    connect(buttons.save, &QPushButton::clicked, this, &QCharacter::accept);
    connect(buttons.cancel, &QPushButton::clicked, this, &QCharacter::reject);

    this->setMinimumWidth(700);
    this->load();
}

QCharacter::~QCharacter()
{
    this->mh3u = NULL;
}

void QCharacter::load()
{
    m_sexs->setCurrentIndex(m_sexs->findData(mh3u->savedata->sex +1));
    m_faces->setCurrentIndex(m_faces->findData(mh3u->savedata->face +1));
    m_hairs->setCurrentIndex(m_hairs->findData(mh3u->savedata->hair +1));

    char nameBuf[NAME_SIZE + 1];
    memcpy(nameBuf, mh3u->savedata->name, NAME_SIZE);
    nameBuf[NAME_SIZE] = '\0';
    m_name->setText(QString::fromUtf8(nameBuf));

    m_money->setValue(mh3u->savedata->money);
    m_voices->setCurrentIndex(m_voices->findData(mh3u->savedata->voice +1));
    m_mogapoint->setValue(mh3u->savedata->mogapoint);
}

void QCharacter::save()
{
    mh3u->savedata->sex = m_sexs->currentData().toInt() -1;
    mh3u->savedata->face = m_faces->currentData().toInt() -1;
    mh3u->savedata->hair = m_hairs->currentData().toInt() -1;

    const QByteArray utf8 = m_name->text().toUtf8();
    int cut = 0;
    while (cut < utf8.size())
    {
        const unsigned char c = static_cast<unsigned char>(utf8[cut]);
        int charLen = 1;
        if ((c & 0x80) == 0) charLen = 1;
        else if ((c & 0xE0) == 0xC0) charLen = 2;
        else if ((c & 0xF0) == 0xE0) charLen = 3;
        else if ((c & 0xF8) == 0xF0) charLen = 4;

        if (cut + charLen > NAME_SIZE || cut + charLen > utf8.size())
            break;
        cut += charLen;
    }
    memset(mh3u->savedata->name, 0, NAME_SIZE);
    memcpy(mh3u->savedata->name, utf8.constData(), cut);

    mh3u->savedata->money = m_money->value();
    mh3u->savedata->voice = m_voices->currentData().toInt() -1;
    mh3u->savedata->mogapoint = m_mogapoint->value();
}

void QCharacter::accept()
{
    save();
    QDialog::accept();
}

void QCharacter::reject()
{
    if (mh3u && mh3u->savedata)
    {
        mh3u->savedata->sex = m_origSex;
        mh3u->savedata->face = m_origFace;
        mh3u->savedata->hair = m_origHair;
        mh3u->savedata->voice = m_origVoice;
        memcpy(mh3u->savedata->name, m_origName, NAME_SIZE);
        mh3u->savedata->money = m_origMoney;
        mh3u->savedata->mogapoint = m_origMoga;
    }
    QDialog::reject();
}
