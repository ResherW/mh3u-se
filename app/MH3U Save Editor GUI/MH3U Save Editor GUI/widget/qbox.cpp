#include "qbox.hpp"
#include "lookup.hpp"
#include "win11theme.hpp"

#include <QFrame>
#include <QGridLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QPushButton>
#include <QTabWidget>
#include <QVBoxLayout>

QBox::QBox(MH3U_SE *mh3u, QWidget *parent) : QWidget(parent)
{
    this->mh3u = mh3u;

    setObjectName(QStringLiteral("appRoot"));
    setAttribute(Qt::WA_StyledBackground, true);
    setWindowTitle(QStringLiteral("装备箱编辑"));
    setMinimumSize(780, 680);

    QVBoxLayout *root = new QVBoxLayout(this);
    root->setContentsMargins(24, 20, 24, 20);
    root->setSpacing(12);
    root->addWidget(Win11::makeTitle(QStringLiteral("装备箱编辑"), this));
    root->addWidget(Win11::makeCaption(QStringLiteral("点击格子可编辑对应装备；装备箱共 10 页 × 100 格。"), this));

    QTabWidget *tabs = new QTabWidget(this);
    for (uint32_t i = 0; i < 10; i++)
    {
        QWidget *tab = new QWidget(tabs);
        tab->setObjectName(QStringLiteral("slotPage"));
        QGridLayout *tab_layout = new QGridLayout(tab);
        tab_layout->setContentsMargins(16, 16, 16, 16);
        tab_layout->setSpacing(6);

        tabs->addTab(tab, QStringLiteral("第 %1 页").arg(i + 1));

        for (uint32_t j = 0; j < 100; j++)
        {
            const equipment_t &eq = mh3u->savedata->box[i][j];
            const uint16_t id = (uint16_t)(eq[2] + eq[3] * 0x100);
            m_buttons[i][j] = new QPushButton(QString::number(id), tab);
            m_buttons[i][j]->setObjectName(QStringLiteral("slotButtonLarge"));
            m_buttons[i][j]->setFixedSize(44, 44);
            m_buttons[i][j]->setCursor(Qt::PointingHandCursor);
            m_buttons[i][j]->setToolTip(MH3U_Lookup::equipmentTooltip(eq));

            tab_layout->addWidget(m_buttons[i][j], j / 10, j % 10);

            connect(m_buttons[i][j], &QPushButton::clicked, this, [this, i, j]() {
                buttonClicked(i * 100 + j);
            });
        }
        tab_layout->setRowStretch(10, 1);
        tab_layout->setColumnStretch(10, 1);
    }
    root->addWidget(tabs, 1);

    QHBoxLayout *footer = new QHBoxLayout();
    footer->addStretch(1);
    QPushButton *closeButton = Win11::makeButton(QStringLiteral("关闭"), true, this);
    closeButton->setMinimumWidth(88);
    connect(closeButton, &QPushButton::clicked, this, &QWidget::close);
    footer->addWidget(closeButton);
    root->addLayout(footer);

    this->setLayout(root);
}

QBox::~QBox()
{
    this->mh3u = NULL;
}

void QBox::buttonClicked(int id)
{
    equipment_type_e newType(MH3U_Type::NoneType), oldType(MH3U_Type::NoneType);
    equipment_subtype_e subtype;

    do
    {
        oldType = (equipment_type_e) this->mh3u->savedata->box[id / 100][id % 100][0];
        subtype = MH3U_Armory::convertSubtype(oldType);

        switch (subtype)
        {
            case MH3U_Type::ArmorSubtype:
            {
                armor_t armor = MH3U_Armory::convertEquipmentToArmor(this->mh3u->savedata->box[id / 100][id % 100]);

                QArmor qarmor(&armor, this);
                qarmor.setModal(true);
                qarmor.exec();

                MH3U_Armory::convertArmorToEquipment(armor, this->mh3u->savedata->box[id / 100][id % 100]);
                break;
            }
            case MH3U_Type::CharmSubtype:
            {
                charm_t charm = MH3U_Armory::convertEquipmentToCharm(this->mh3u->savedata->box[id / 100][id % 100]);

                QCharm qcharm(&charm, this);
                qcharm.setModal(true);
                qcharm.exec();

                MH3U_Armory::convertCharmToEquipment(charm, this->mh3u->savedata->box[id / 100][id % 100]);
                break;
            }
            case MH3U_Type::WeaponSubtype:
            {
                weapon_t weapon = MH3U_Armory::convertEquipmentToWeapon(this->mh3u->savedata->box[id / 100][id % 100]);

                QWeapon qweapon(&weapon, this);
                qweapon.setModal(true);
                qweapon.exec();

                MH3U_Armory::convertWeaponToEquipment(weapon, this->mh3u->savedata->box[id / 100][id % 100]);

                break;
            }
            default:
            {
                QEquipment qequipment(&(this->mh3u->savedata->box[id / 100][id % 100]), this);
                qequipment.setModal(true);
                qequipment.exec();
                break;
            }
        }

        newType = (equipment_type_e) this->mh3u->savedata->box[id / 100][id % 100][0];

    } while (oldType != newType);

    const equipment_t &eq = this->mh3u->savedata->box[id / 100][id % 100];
    const uint16_t eqId = (uint16_t)(eq[2] + eq[3] * 0x100);
    m_buttons[id / 100][id % 100]->setText(QString::number(eqId));
    m_buttons[id / 100][id % 100]->setToolTip(MH3U_Lookup::equipmentTooltip(eq));
}
