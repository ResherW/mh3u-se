#include "qcharm.hpp"
#include "lookup.hpp"
#include "win11theme.hpp"

#include <QFrame>
#include <QGridLayout>
#include <QLabel>
#include <QPushButton>
#include <QVBoxLayout>

QCharm::QCharm(charm_t *charm, QWidget *parent) : QEquipment(NULL, parent)
{
    this->charm = charm;
    if (charm)
    {
        m_original = *charm;
        m_hasOriginal = true;
    }

    QVBoxLayout *root = Win11::createDialogLayout(this,
        QStringLiteral("单个护石编辑"),
        QStringLiteral("修改护石类型、孔数、技能、装饰珠与高级字节字段。"));

    m_equipmentType = new QComboBox(this);
    m_equipmentType->addItem(QStringLiteral("(无)"), 0);
    const dataset_t *equipmentTypes = MH3U_Lookup::nonNull(MH3U_DS::equipmentTypes());
    for (uint32_t i = 0; i < equipmentTypes->size(); i++)
    {
        m_equipmentType->addItem(QString::fromUtf8(equipmentTypes->at(i).identifier.c_str()), equipmentTypes->at(i).count);
    }

    m_slotsCount = new QSpinBox(this);
    m_slotsCount->setMinimum(0x00);
    m_slotsCount->setMaximum(0xff);

    m_identifier = new QComboBox(this);
    m_identifier->setSizeAdjustPolicy(QComboBox::AdjustToMinimumContentsLengthWithIcon);
    m_identifier->setMinimumContentsLength(16);
    m_identifier->addItem(QStringLiteral("(无)"), 0);
    const dataset_t *charms = MH3U_Lookup::nonNull(MH3U_DS::charms());
    for (uint32_t i = 0; i < charms->size(); i++)
    {
        m_identifier->addItem(QString::fromUtf8(charms->at(i).identifier.c_str()), charms->at(i).count);
    }

    m_firstSkillIdentifier = new QComboBox(this);
    m_secondSkillIdentifier = new QComboBox(this);
    m_firstSkillIdentifier->addItem(QStringLiteral("(无)"), 0);
    m_secondSkillIdentifier->addItem(QStringLiteral("(无)"), 0);
    const dataset_t *skills = MH3U_Lookup::nonNull(MH3U_DS::skills());
    for (uint32_t i = 0; i < skills->size(); i++)
    {
        m_firstSkillIdentifier->addItem(QString::fromUtf8(skills->at(i).identifier.c_str()), skills->at(i).count);
        m_secondSkillIdentifier->addItem(QString::fromUtf8(skills->at(i).identifier.c_str()), skills->at(i).count);
    }
    m_firstSkillValue = new QSpinBox(this);
    m_firstSkillValue->setMinimum(0x00);
    m_firstSkillValue->setMaximum(0xff);
    m_secondSkillValue = new QSpinBox(this);
    m_secondSkillValue->setMinimum(0x00);
    m_secondSkillValue->setMaximum(0xff);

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

    // Card 1: charm details
    QFrame *card = Win11::makeCard(this);
    QGridLayout *layout = new QGridLayout(card);
    layout->setContentsMargins(20, 18, 20, 18);
    layout->setHorizontalSpacing(16);
    layout->setVerticalSpacing(10);
    layout->setColumnStretch(0, 1);
    layout->setColumnStretch(1, 1);
    layout->setColumnStretch(2, 1);
    layout->setColumnStretch(3, 1);

    layout->addWidget(Win11::makeFieldLabel(QStringLiteral("装备类型"), card), 0, 0);
    layout->addWidget(Win11::makeFieldLabel(QStringLiteral("护石名称"), card), 0, 1, 1, 2);
    layout->addWidget(Win11::makeFieldLabel(QStringLiteral("孔数"), card), 0, 3);
    layout->addWidget(m_equipmentType, 1, 0);
    layout->addWidget(m_identifier, 1, 1, 1, 2);
    layout->addWidget(m_slotsCount, 1, 3);

    layout->addWidget(Win11::makeFieldLabel(QStringLiteral("第1技能"), card), 2, 0);
    layout->addWidget(Win11::makeFieldLabel(QStringLiteral("第1技能值"), card), 2, 1);
    layout->addWidget(Win11::makeFieldLabel(QStringLiteral("第2技能"), card), 2, 2);
    layout->addWidget(Win11::makeFieldLabel(QStringLiteral("第2技能值"), card), 2, 3);
    layout->addWidget(m_firstSkillIdentifier, 3, 0);
    layout->addWidget(m_firstSkillValue, 3, 1);
    layout->addWidget(m_secondSkillIdentifier, 3, 2);
    layout->addWidget(m_secondSkillValue, 3, 3);

    layout->addWidget(Win11::makeFieldLabel(QStringLiteral("第1装饰珠"), card), 4, 0);
    layout->addWidget(Win11::makeFieldLabel(QStringLiteral("第2装饰珠"), card), 4, 1);
    layout->addWidget(Win11::makeFieldLabel(QStringLiteral("第3装饰珠"), card), 4, 2);
    layout->addWidget(m_firstJewelIdentifier, 5, 0);
    layout->addWidget(m_secondJewelIdentifier, 5, 1);
    layout->addWidget(m_thirdJewelIdentifier, 5, 2);
    root->addWidget(card);

    // Card 2: advanced raw bytes
    QFrame *advCard = Win11::makeCard(this);
    QGridLayout *adv = new QGridLayout(advCard);
    adv->setContentsMargins(20, 18, 20, 18);
    adv->setHorizontalSpacing(16);
    adv->setVerticalSpacing(10);
    adv->setColumnStretch(0, 1);
    adv->setColumnStretch(1, 1);
    adv->addWidget(Win11::makeFieldLabel(QStringLiteral("未知 1"), advCard), 0, 0);
    adv->addWidget(Win11::makeFieldLabel(QStringLiteral("未知 2"), advCard), 0, 1);
    adv->addWidget(m_foo81, 1, 0);
    adv->addWidget(m_foo82, 1, 1);
    root->addWidget(advCard);

    Win11::DialogButtons buttons = Win11::addDialogButtons(this, QStringLiteral("保存"));
    connect(buttons.save, &QPushButton::clicked, this, &QCharm::accept);
    connect(buttons.cancel, &QPushButton::clicked, this, &QCharm::reject);

    this->setMinimumWidth(740);
    this->load();
}

void QCharm::load()
{
    if (!charm)
        return;

    m_equipmentType->setCurrentIndex(m_equipmentType->findData(charm->equipmentType));
    m_slotsCount->setValue(charm->slotsCount);
    m_identifier->setCurrentIndex(m_identifier->findData(charm->identifier));
    m_firstSkillIdentifier->setCurrentIndex(m_firstSkillIdentifier->findData(charm->firstSkillIdentifier));
    m_firstSkillValue->setValue(charm->firstSkillValue);
    m_secondSkillIdentifier->setCurrentIndex(m_secondSkillIdentifier->findData(charm->secondSkillIdentifier));
    m_secondSkillValue->setValue(charm->secondSkillValue);
    m_firstJewelIdentifier->setCurrentIndex(m_firstJewelIdentifier->findData(charm->firstJewelIdentifier));
    m_secondJewelIdentifier->setCurrentIndex(m_secondJewelIdentifier->findData(charm->secondJewelIdentifier));
    m_thirdJewelIdentifier->setCurrentIndex(m_thirdJewelIdentifier->findData(charm->thirdJewelIdentifier));
    m_foo81->setValue(charm->foo81);
    m_foo82->setValue(charm->foo82);
}

void QCharm::save()
{
    charm->equipmentType = (uint8_t) m_equipmentType->currentData().toInt();
    charm->slotsCount = m_slotsCount->value();
    charm->identifier = (uint16_t) m_identifier->currentData().toInt();
    charm->firstSkillIdentifier = (uint8_t) m_firstSkillIdentifier->currentData().toInt();
    charm->firstSkillValue = m_firstSkillValue->value();
    charm->secondSkillIdentifier = (uint8_t) m_secondSkillIdentifier->currentData().toInt();
    charm->secondSkillValue = m_secondSkillValue->value();
    charm->firstJewelIdentifier = (uint16_t) m_firstJewelIdentifier->currentData().toInt();
    charm->secondJewelIdentifier = (uint16_t) m_secondJewelIdentifier->currentData().toInt();
    charm->thirdJewelIdentifier = (uint16_t) m_thirdJewelIdentifier->currentData().toInt();
    charm->foo81 = m_foo81->value();
    charm->foo82 = m_foo82->value();
}

void QCharm::accept()
{
    save();
    QDialog::accept();
}

void QCharm::reject()
{
    if (charm && m_hasOriginal)
        *charm = m_original;
    QDialog::reject();
}
