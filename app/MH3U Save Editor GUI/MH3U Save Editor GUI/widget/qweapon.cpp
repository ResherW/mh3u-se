#include "qweapon.hpp"
#include "lookup.hpp"
#include "win11theme.hpp"

#include <QFrame>
#include <QGridLayout>
#include <QLabel>
#include <QPushButton>
#include <QVBoxLayout>

QWeapon::QWeapon(weapon_t *weapon, QWidget *parent) : QEquipment(NULL, parent)
{
    this->weapon = weapon;
    if (weapon)
    {
        m_original = *weapon;
        m_hasOriginal = true;
    }

    QVBoxLayout *root = Win11::createDialogLayout(this,
        QStringLiteral("单件武器编辑"),
        QStringLiteral("修改武器类型、名称、装饰珠与高级字节字段。"));

    m_equipmentType = new QComboBox(this);
    m_equipmentType->addItem(QStringLiteral("(无)"), 0);
    const dataset_t *equipmentTypes = MH3U_Lookup::nonNull(MH3U_DS::equipmentTypes());
    for (uint32_t i = 0; i < equipmentTypes->size(); i++)
    {
        m_equipmentType->addItem(QString::fromUtf8(equipmentTypes->at(i).identifier.c_str()), equipmentTypes->at(i).count);
    }

    m_foo12 = new QSpinBox(this);
    m_foo12->setMinimum(0x00);
    m_foo12->setMaximum(0xff);

    const dataset_t *identifier = NULL;
    switch ((equipment_type_e) weapon->equipmentType)
    {
        case MH3U_Type::GSType:
        {
            identifier = MH3U_DS::gsWeapons();
            break;
        }
        case MH3U_Type::SNSType:
        {
            identifier = MH3U_DS::snsWeapons();
            break;
        }
        case MH3U_Type::HType:
        {
            identifier = MH3U_DS::hWeapons();
            break;
        }
        case MH3U_Type::LType:
        {
            identifier = MH3U_DS::lWeapons();
            break;
        }
        case MH3U_Type::HBGType:
        {
            identifier = MH3U_DS::hbgWeapons();
            break;
        }
        case MH3U_Type::LBGType:
        {
            identifier = MH3U_DS::lbgWeapons();
            break;
        }
        case MH3U_Type::LSType:
        {
            identifier = MH3U_DS::lsWeapons();
            break;
        }
        case MH3U_Type::SAType:
        {
            identifier = MH3U_DS::saWeapons();
            break;
        }
        case MH3U_Type::GLType:
        {
            identifier = MH3U_DS::glWeapons();
            break;
        }
        case MH3U_Type::BowType:
        {
            identifier = MH3U_DS::bowWeapons();
            break;
        }
        case MH3U_Type::DBType:
        {
            identifier = MH3U_DS::dbWeapons();
            break;
        }
        case MH3U_Type::HHType:
        {
            identifier = MH3U_DS::hhWeapons();
            break;
        }
        default:
        {
            identifier = MH3U_DS::charms();
            break;
        }
    }

    m_identifier = new QComboBox(this);
    m_identifier->setSizeAdjustPolicy(QComboBox::AdjustToMinimumContentsLengthWithIcon);
    m_identifier->setMinimumContentsLength(16);
    m_identifier->addItem(QStringLiteral("(无)"), 0);
    identifier = MH3U_Lookup::nonNull(identifier);
    for (uint32_t i = 0; i < identifier->size(); i++)
    {
        m_identifier->addItem(QString::fromUtf8(identifier->at(i).identifier.c_str()), identifier->at(i).count);
    }
    identifier = NULL;

    m_foo31 = new QSpinBox(this);
    m_foo31->setMinimum(0x00);
    m_foo31->setMaximum(0xff);
    m_foo32 = new QSpinBox(this);
    m_foo32->setMinimum(0x00);
    m_foo32->setMaximum(0xff);
    m_foo41 = new QSpinBox(this);
    m_foo41->setMinimum(0x00);
    m_foo41->setMaximum(0xff);
    m_foo42 = new QSpinBox(this);
    m_foo42->setMinimum(0x00);
    m_foo42->setMaximum(0xff);

    m_firstJewelIdentifier = new QComboBox(this);
    m_secondJewelIdentifier = new QComboBox(this);
    m_thirdJewelIdentifier = new QComboBox(this);
    for (QComboBox *combo : {m_firstJewelIdentifier, m_secondJewelIdentifier, m_thirdJewelIdentifier})
    {
        combo->setSizeAdjustPolicy(QComboBox::AdjustToMinimumContentsLengthWithIcon);
        combo->setMinimumContentsLength(12);
    }
    m_firstJewelIdentifier->addItem(QStringLiteral("(无)"), 0);
    m_secondJewelIdentifier->addItem(QStringLiteral("(无)"), 0);
    m_thirdJewelIdentifier->addItem(QStringLiteral("(无)"), 0);
    const dataset_t *jewels = MH3U_Lookup::nonNull(MH3U_DS::jewels());
    for (uint32_t i = 0; i < jewels->size(); i++)
    {
        m_firstJewelIdentifier->addItem(QString::fromUtf8(jewels->at(i).identifier.c_str()), jewels->at(i).count);
        m_secondJewelIdentifier->addItem(QString::fromUtf8(jewels->at(i).identifier.c_str()), jewels->at(i).count);
        m_thirdJewelIdentifier->addItem(QString::fromUtf8(jewels->at(i).identifier.c_str()), jewels->at(i).count);
    }

    m_foo81 = new QSpinBox(this);
    m_foo81->setMinimum(0x00);
    m_foo81->setMaximum(0xff);
    m_foo82 = new QSpinBox(this);
    m_foo82->setMinimum(0x00);
    m_foo82->setMaximum(0xff);

    // Card 1: basic information and decorations
    QFrame *card = Win11::makeCard(this);
    QGridLayout *layout = new QGridLayout(card);
    layout->setContentsMargins(20, 18, 20, 18);
    layout->setHorizontalSpacing(16);
    layout->setVerticalSpacing(10);
    layout->setColumnStretch(0, 1);
    layout->setColumnStretch(1, 2);
    layout->setColumnStretch(2, 1);

    layout->addWidget(Win11::makeFieldLabel(QStringLiteral("装备类型"), card), 0, 0);
    layout->addWidget(Win11::makeFieldLabel(QStringLiteral("武器名称"), card), 0, 1);
    layout->addWidget(Win11::makeFieldLabel(QStringLiteral("未知 1"), card), 0, 2);
    layout->addWidget(m_equipmentType, 1, 0);
    layout->addWidget(m_identifier, 1, 1);
    layout->addWidget(m_foo12, 1, 2);

    layout->addWidget(Win11::makeFieldLabel(QStringLiteral("第1装饰珠"), card), 2, 0);
    layout->addWidget(Win11::makeFieldLabel(QStringLiteral("第2装饰珠"), card), 2, 1);
    layout->addWidget(Win11::makeFieldLabel(QStringLiteral("第3装饰珠"), card), 2, 2);
    layout->addWidget(m_firstJewelIdentifier, 3, 0);
    layout->addWidget(m_secondJewelIdentifier, 3, 1);
    layout->addWidget(m_thirdJewelIdentifier, 3, 2);
    root->addWidget(card);

    // Card 2: advanced raw bytes
    QFrame *advCard = Win11::makeCard(this);
    QGridLayout *adv = new QGridLayout(advCard);
    adv->setContentsMargins(20, 18, 20, 18);
    adv->setHorizontalSpacing(16);
    adv->setVerticalSpacing(10);
    adv->setColumnStretch(0, 1);
    adv->setColumnStretch(1, 1);
    adv->setColumnStretch(2, 1);

    adv->addWidget(Win11::makeFieldLabel(QStringLiteral("未知 2"), advCard), 0, 0);
    adv->addWidget(Win11::makeFieldLabel(QStringLiteral("未知 3"), advCard), 0, 1);
    adv->addWidget(Win11::makeFieldLabel(QStringLiteral("未知 4"), advCard), 0, 2);
    adv->addWidget(m_foo31, 1, 0);
    adv->addWidget(m_foo32, 1, 1);
    adv->addWidget(m_foo41, 1, 2);

    adv->addWidget(Win11::makeFieldLabel(QStringLiteral("未知 5"), advCard), 2, 0);
    adv->addWidget(Win11::makeFieldLabel(QStringLiteral("未知 6"), advCard), 2, 1);
    adv->addWidget(Win11::makeFieldLabel(QStringLiteral("未知 7"), advCard), 2, 2);
    adv->addWidget(m_foo42, 3, 0);
    adv->addWidget(m_foo81, 3, 1);
    adv->addWidget(m_foo82, 3, 2);
    root->addWidget(advCard);

    Win11::DialogButtons buttons = Win11::addDialogButtons(this, QStringLiteral("保存"));
    connect(buttons.save, &QPushButton::clicked, this, &QWeapon::accept);
    connect(buttons.cancel, &QPushButton::clicked, this, &QWeapon::reject);

    this->setMinimumWidth(700);
    this->load();
}

void QWeapon::load()
{
    if (!weapon)
        return;

    m_equipmentType->setCurrentIndex(m_equipmentType->findData(weapon->equipmentType));
    m_foo12->setValue(weapon->foo12);
    m_identifier->setCurrentIndex(m_identifier->findData(weapon->identifier));
    m_foo31->setValue(weapon->foo31);
    m_foo32->setValue(weapon->foo32);
    m_foo41->setValue(weapon->foo41);
    m_foo42->setValue(weapon->foo42);
    m_firstJewelIdentifier->setCurrentIndex(m_firstJewelIdentifier->findData(weapon->firstJewelIdentifier));
    m_secondJewelIdentifier->setCurrentIndex(m_secondJewelIdentifier->findData(weapon->secondJewelIdentifier));
    m_thirdJewelIdentifier->setCurrentIndex(m_thirdJewelIdentifier->findData(weapon->thirdJewelIdentifier));
    m_foo81->setValue(weapon->foo81);
    m_foo82->setValue(weapon->foo82);
}

void QWeapon::save()
{
    weapon->equipmentType = (uint8_t) m_equipmentType->currentData().toInt();
    weapon->foo12 = m_foo12->value();
    weapon->identifier = (uint16_t) m_identifier->currentData().toInt();
    weapon->foo31 = m_foo31->value();
    weapon->foo32 = m_foo32->value();
    weapon->foo41 = m_foo41->value();
    weapon->foo42 = m_foo42->value();
    weapon->firstJewelIdentifier = (uint16_t) m_firstJewelIdentifier->currentData().toInt();
    weapon->secondJewelIdentifier = (uint16_t) m_secondJewelIdentifier->currentData().toInt();
    weapon->thirdJewelIdentifier = (uint16_t) m_thirdJewelIdentifier->currentData().toInt();
    weapon->foo81 = m_foo81->value();
    weapon->foo82 = m_foo82->value();
}

void QWeapon::accept()
{
    save();
    QDialog::accept();
}

void QWeapon::reject()
{
    if (weapon && m_hasOriginal)
        *weapon = m_original;
    QDialog::reject();
}
