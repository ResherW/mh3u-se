#include "qequipment.hpp"
#include "lookup.hpp"
#include "win11theme.hpp"

#include <QFrame>
#include <QGridLayout>
#include <QLabel>
#include <QPushButton>
#include <QVBoxLayout>

#include <cstring>

QEquipment::QEquipment(equipment_t *equipment, QWidget *parent) : QDialog(parent)
{
    this->equipment = equipment;
    if (equipment == NULL)
        return;

    memcpy(m_original, *equipment, EQUIPMENT_SIZE);
    m_hasOriginal = true;

    QVBoxLayout *root = Win11::createDialogLayout(this,
        QStringLiteral("单件装备通用编辑"),
        QStringLiteral("直接编辑装备的 16 个原始字节（高级操作，请谨慎修改）。"));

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
    m_foo21 = new QSpinBox(this);
    m_foo21->setMinimum(0x00);
    m_foo21->setMaximum(0xff);
    m_foo22 = new QSpinBox(this);
    m_foo22->setMinimum(0x00);
    m_foo22->setMaximum(0xff);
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
    m_foo51 = new QSpinBox(this);
    m_foo51->setMinimum(0x00);
    m_foo51->setMaximum(0xff);
    m_foo52 = new QSpinBox(this);
    m_foo52->setMinimum(0x00);
    m_foo52->setMaximum(0xff);
    m_foo61 = new QSpinBox(this);
    m_foo61->setMinimum(0x00);
    m_foo61->setMaximum(0xff);
    m_foo62 = new QSpinBox(this);
    m_foo62->setMinimum(0x00);
    m_foo62->setMaximum(0xff);
    m_foo71 = new QSpinBox(this);
    m_foo71->setMinimum(0x00);
    m_foo71->setMaximum(0xff);
    m_foo72 = new QSpinBox(this);
    m_foo72->setMinimum(0x00);
    m_foo72->setMaximum(0xff);
    m_foo81 = new QSpinBox(this);
    m_foo81->setMinimum(0x00);
    m_foo81->setMaximum(0xff);
    m_foo82 = new QSpinBox(this);
    m_foo82->setMinimum(0x00);
    m_foo82->setMaximum(0xff);

    QFrame *card = Win11::makeCard(this);
    QGridLayout *grid = new QGridLayout(card);
    grid->setContentsMargins(20, 18, 20, 18);
    grid->setHorizontalSpacing(10);
    grid->setVerticalSpacing(6);

    QWidget *spins[16] = {
        m_equipmentType, m_foo12, m_foo21, m_foo22,
        m_foo31, m_foo32, m_foo41, m_foo42,
        m_foo51, m_foo52, m_foo61, m_foo62,
        m_foo71, m_foo72, m_foo81, m_foo82
    };
    const QString labels[16] = {
        QStringLiteral("类型"), QStringLiteral("字节 1"), QStringLiteral("字节 2"), QStringLiteral("字节 3"),
        QStringLiteral("字节 4"), QStringLiteral("字节 5"), QStringLiteral("字节 6"), QStringLiteral("字节 7"),
        QStringLiteral("字节 8"), QStringLiteral("字节 9"), QStringLiteral("字节 10"), QStringLiteral("字节 11"),
        QStringLiteral("字节 12"), QStringLiteral("字节 13"), QStringLiteral("字节 14"), QStringLiteral("字节 15")
    };

    for (int i = 0; i < 16; ++i)
    {
        const int r = i / 8;
        const int c = i % 8;
        grid->addWidget(Win11::makeFieldLabel(labels[i], card), r * 2, c);
        spins[i]->setParent(card);
        spins[i]->setMinimumWidth(64);
        grid->addWidget(spins[i], r * 2 + 1, c);
    }

    root->addWidget(card);

    Win11::DialogButtons buttons = Win11::addDialogButtons(this, QStringLiteral("保存"));
    connect(buttons.save, &QPushButton::clicked, this, &QEquipment::accept);
    connect(buttons.cancel, &QPushButton::clicked, this, &QEquipment::reject);

    this->setMinimumWidth(680);
    this->load();
}

void QEquipment::load()
{
    if (!equipment)
        return;

    m_equipmentType->setCurrentIndex(m_equipmentType->findData((*equipment)[ 0]));
    m_foo12->setValue((*equipment)[ 1]);
    m_foo21->setValue((*equipment)[ 2]);
    m_foo22->setValue((*equipment)[ 3]);
    m_foo31->setValue((*equipment)[ 4]);
    m_foo32->setValue((*equipment)[ 5]);
    m_foo41->setValue((*equipment)[ 6]);
    m_foo42->setValue((*equipment)[ 7]);
    m_foo51->setValue((*equipment)[ 8]);
    m_foo52->setValue((*equipment)[ 9]);
    m_foo61->setValue((*equipment)[10]);
    m_foo62->setValue((*equipment)[11]);
    m_foo71->setValue((*equipment)[12]);
    m_foo72->setValue((*equipment)[13]);
    m_foo81->setValue((*equipment)[14]);
    m_foo82->setValue((*equipment)[15]);
}

void QEquipment::save()
{
    if (!equipment)
        return;

    (*equipment)[ 0] = (uint8_t) m_equipmentType->currentData().toInt();
    (*equipment)[ 1] = m_foo12->value();
    (*equipment)[ 2] = m_foo21->value();
    (*equipment)[ 3] = m_foo22->value();
    (*equipment)[ 4] = m_foo31->value();
    (*equipment)[ 5] = m_foo32->value();
    (*equipment)[ 6] = m_foo41->value();
    (*equipment)[ 7] = m_foo42->value();
    (*equipment)[ 8] = m_foo51->value();
    (*equipment)[ 9] = m_foo52->value();
    (*equipment)[10] = m_foo61->value();
    (*equipment)[11] = m_foo62->value();
    (*equipment)[12] = m_foo71->value();
    (*equipment)[13] = m_foo72->value();
    (*equipment)[14] = m_foo81->value();
    (*equipment)[15] = m_foo82->value();
}

void QEquipment::accept()
{
    save();
    QDialog::accept();
}

void QEquipment::reject()
{
    if (equipment && m_hasOriginal)
        memcpy(*equipment, m_original, EQUIPMENT_SIZE);
    QDialog::reject();
}
