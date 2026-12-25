#include "qarmor.hpp"
#include "lookup.hpp"
#include "win11theme.hpp"

#include <QFrame>
#include <QGridLayout>
#include <QLabel>
#include <QPushButton>
#include <QVBoxLayout>

QArmor::QArmor(armor_t *armor, QWidget *parent) : QEquipment(NULL, parent)
{
    this->armor = armor;
    if (armor)
    {
        m_original = *armor;
        m_hasOriginal = true;
    }

    QVBoxLayout *root = Win11::createDialogLayout(this,
        QStringLiteral("单件防具编辑"),
        QStringLiteral("修改防具类型、名称、强化等级、装饰珠与颜色分量。"));

    m_equipmentType = new QComboBox(this);
    m_equipmentType->addItem(QStringLiteral("(无)"), 0);
    const dataset_t *equipmentTypes = MH3U_Lookup::nonNull(MH3U_DS::equipmentTypes());
    for (uint32_t i = 0; i < equipmentTypes->size(); i++)
    {
        m_equipmentType->addItem(QString::fromUtf8(equipmentTypes->at(i).identifier.c_str()), equipmentTypes->at(i).count);
    }

    m_upgradeLevel = new QSpinBox(this);
    m_upgradeLevel->setMinimum(0x00);
    m_upgradeLevel->setMaximum(0xff);

    const dataset_t *identifier = NULL;
    switch ((equipment_type_e) armor->equipmentType)
    {
        case MH3U_Type::ChestType:
        {
            identifier = MH3U_DS::chestArmors();
            break;
        }
        case MH3U_Type::ArmsType:
        {
            identifier = MH3U_DS::armsArmors();
            break;
        }
        case MH3U_Type::WaistType:
        {
            identifier = MH3U_DS::waistArmors();
            break;
        }
        case MH3U_Type::LegsType:
        {
            identifier = MH3U_DS::legsArmors();
            break;
        }
        case MH3U_Type::HeadType:
        {
            identifier = MH3U_DS::headArmors();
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
    m_blueComponent = new QSpinBox(this);
    m_blueComponent->setMinimum(0x00);
    m_blueComponent->setMaximum(0xff);
    m_greenComponent = new QSpinBox(this);
    m_greenComponent->setMinimum(0x00);
    m_greenComponent->setMaximum(0xff);
    m_redComponent = new QSpinBox(this);
    m_redComponent->setMinimum(0x00);
    m_redComponent->setMaximum(0xff);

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

    QFrame *card = Win11::makeCard(this);
    QGridLayout *layout = new QGridLayout(card);
    layout->setContentsMargins(20, 18, 20, 18);
    layout->setHorizontalSpacing(16);
    layout->setVerticalSpacing(10);
    layout->setColumnStretch(0, 1);
    layout->setColumnStretch(1, 1);
    layout->setColumnStretch(2, 2);

    layout->addWidget(Win11::makeFieldLabel(QStringLiteral("装备类型"), card), 0, 0);
    layout->addWidget(Win11::makeFieldLabel(QStringLiteral("强化等级"), card), 0, 1);
    layout->addWidget(Win11::makeFieldLabel(QStringLiteral("装备名称"), card), 0, 2);
    layout->addWidget(m_equipmentType, 1, 0);
    layout->addWidget(m_upgradeLevel, 1, 1);
    layout->addWidget(m_identifier, 1, 2);

    layout->addWidget(Win11::makeFieldLabel(QStringLiteral("第1装饰珠"), card), 2, 0);
    layout->addWidget(Win11::makeFieldLabel(QStringLiteral("第2装饰珠"), card), 2, 1);
    layout->addWidget(Win11::makeFieldLabel(QStringLiteral("第3装饰珠"), card), 2, 2);
    layout->addWidget(m_firstJewelIdentifier, 3, 0);
    layout->addWidget(m_secondJewelIdentifier, 3, 1);
    layout->addWidget(m_thirdJewelIdentifier, 3, 2);

    layout->addWidget(Win11::makeFieldLabel(QStringLiteral("红色分量"), card), 4, 0);
    layout->addWidget(Win11::makeFieldLabel(QStringLiteral("绿色分量"), card), 4, 1);
    layout->addWidget(Win11::makeFieldLabel(QStringLiteral("蓝色分量"), card), 4, 2);
    layout->addWidget(m_redComponent, 5, 0);
    layout->addWidget(m_greenComponent, 5, 1);
    layout->addWidget(m_blueComponent, 5, 2);

    layout->addWidget(Win11::makeFieldLabel(QStringLiteral("未知 1"), card), 6, 0);
    layout->addWidget(Win11::makeFieldLabel(QStringLiteral("未知 2"), card), 6, 1);
    layout->addWidget(Win11::makeFieldLabel(QStringLiteral("未知 3"), card), 6, 2);
    layout->addWidget(m_foo31, 7, 0);
    layout->addWidget(m_foo81, 7, 1);
    layout->addWidget(m_foo82, 7, 2);

    root->addWidget(card);

    Win11::DialogButtons buttons = Win11::addDialogButtons(this, QStringLiteral("保存"));
    connect(buttons.save, &QPushButton::clicked, this, &QArmor::accept);
    connect(buttons.cancel, &QPushButton::clicked, this, &QArmor::reject);

    this->setMinimumWidth(680);
    this->load();
}

void QArmor::load()
{
    if (!armor)
        return;

    m_equipmentType->setCurrentIndex(m_equipmentType->findData(armor->equipmentType));
    m_upgradeLevel->setValue(armor->upgradeLevel);
    m_identifier->setCurrentIndex(m_identifier->findData(armor->identifier));
    m_foo31->setValue(armor->foo31);
    m_blueComponent->setValue(armor->blueComponent);
    m_greenComponent->setValue(armor->greenComponent);
    m_redComponent->setValue(armor->redComponent);
    m_firstJewelIdentifier->setCurrentIndex(m_firstJewelIdentifier->findData(armor->firstJewelIdentifier));
    m_secondJewelIdentifier->setCurrentIndex(m_secondJewelIdentifier->findData(armor->secondJewelIdentifier));
    m_thirdJewelIdentifier->setCurrentIndex(m_thirdJewelIdentifier->findData(armor->thirdJewelIdentifier));
    m_foo81->setValue(armor->foo81);
    m_foo82->setValue(armor->foo82);
}

void QArmor::save()
{
    armor->equipmentType = (uint8_t) m_equipmentType->currentData().toInt();
    armor->upgradeLevel = m_upgradeLevel->value();
    armor->identifier = (uint16_t) m_identifier->currentData().toInt();
    armor->foo31 = m_foo31->value();
    armor->blueComponent = m_blueComponent->value();
    armor->greenComponent = m_greenComponent->value();
    armor->redComponent = m_redComponent->value();
    armor->firstJewelIdentifier = (uint16_t) m_firstJewelIdentifier->currentData().toInt();
    armor->secondJewelIdentifier = (uint16_t) m_secondJewelIdentifier->currentData().toInt();
    armor->thirdJewelIdentifier = (uint16_t) m_thirdJewelIdentifier->currentData().toInt();
    armor->foo81 = m_foo81->value();
    armor->foo82 = m_foo82->value();
}

void QArmor::accept()
{
    save();
    QDialog::accept();
}

void QArmor::reject()
{
    if (armor && m_hasOriginal)
        *armor = m_original;
    QDialog::reject();
}
