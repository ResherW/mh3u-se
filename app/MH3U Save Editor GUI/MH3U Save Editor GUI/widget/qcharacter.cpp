#include "qcharacter.hpp"

#include <QGridLayout>
#include <QLabel>
#include <QCloseEvent>
#include <QByteArray>

#include <cstring>

QCharacter::QCharacter(MH3U_SE *mh3u, QWidget *parent) : QDialog(parent)
{
    this->mh3u = mh3u;

    m_sexs = new QComboBox(this);
    for (uint32_t i = 0; i < MH3U_DS::sexs()->size(); i++)
    {
        m_sexs->addItem(QString::fromUtf8(MH3U_DS::sexs()->at(i).identifier.c_str()), MH3U_DS::sexs()->at(i).count);
    }

    m_faces = new QComboBox(this);
    for (uint32_t i = 0; i < MH3U_DS::faces()->size(); i++)
    {
        m_faces->addItem(QString::fromUtf8(MH3U_DS::faces()->at(i).identifier.c_str()), MH3U_DS::faces()->at(i).count);
    }

    m_hairs = new QComboBox(this);
    for (uint32_t i = 0; i < MH3U_DS::hairs()->size(); i++)
    {
        m_hairs->addItem(QString::fromUtf8(MH3U_DS::hairs()->at(i).identifier.c_str()), MH3U_DS::hairs()->at(i).count);
    }

    m_name = new QLineEdit(this);
    m_name->setMaxLength(NAME_SIZE);
    m_name->setToolTip(QStringLiteral("存档角色名上限为 10 字节（约 3 个汉字或 10 个英文字符）"));
    m_money = new QSpinBox(this);
    m_money->setMinimum(0x0000000);
    m_money->setMaximum(0xfffffff);

    m_voices = new QComboBox(this);
    for (uint32_t i = 0; i < MH3U_DS::voices()->size(); i++)
    {
        m_voices->addItem(QString::fromUtf8(MH3U_DS::voices()->at(i).identifier.c_str()), MH3U_DS::voices()->at(i).count);
    }

    m_mogapoint = new QSpinBox(this);
    m_mogapoint->setMinimum(0x0000000);
    m_mogapoint->setMaximum(0xfffffff);


    QGridLayout *layout = new QGridLayout(this);
    layout->addWidget(new QLabel(QStringLiteral("性别"), this), 0, 0);
    layout->addWidget(new QLabel(QStringLiteral("脸型"), this), 0, 1);
    layout->addWidget(new QLabel(QStringLiteral("发型"), this), 0, 2);
    layout->addWidget(new QLabel(QStringLiteral("名字"), this), 0, 3);
    layout->addWidget(new QLabel(QStringLiteral("金钱"), this), 0, 4);
    layout->addWidget(new QLabel(QStringLiteral("声线"), this), 0, 5);
    layout->addWidget(new QLabel(QStringLiteral("莫加点数"), this), 0, 6);
    layout->addWidget(m_sexs, 1, 0);
    layout->addWidget(m_faces, 1, 1);
    layout->addWidget(m_hairs, 1, 2);
    layout->addWidget(m_name, 1, 3);
    layout->addWidget(m_money, 1, 4);
    layout->addWidget(m_voices, 1, 5);
    layout->addWidget(m_mogapoint, 1, 6);
    this->setLayout(layout);
    this->setWindowTitle(QStringLiteral("角色数据编辑"));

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

void QCharacter::closeEvent(QCloseEvent *)
{
    save();
}
