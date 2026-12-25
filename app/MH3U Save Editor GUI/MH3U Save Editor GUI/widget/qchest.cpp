#include "qchest.hpp"
#include "lookup.hpp"
#include "win11theme.hpp"

#include <QFrame>
#include <QGridLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QPushButton>
#include <QTabWidget>
#include <QVBoxLayout>

QChest::QChest(MH3U_SE *mh3u, QWidget *parent) : QWidget(parent)
{
    this->mh3u = mh3u;

    setObjectName(QStringLiteral("appRoot"));
    setAttribute(Qt::WA_StyledBackground, true);
    setWindowTitle(QStringLiteral("物品箱编辑"));
    setMinimumSize(780, 640);

    QVBoxLayout *root = new QVBoxLayout(this);
    root->setContentsMargins(24, 20, 24, 20);
    root->setSpacing(12);
    root->addWidget(Win11::makeTitle(QStringLiteral("物品箱编辑"), this));
    root->addWidget(Win11::makeCaption(QStringLiteral("点击格子可编辑对应道具；物品箱共 10 页 × 100 格。"), this));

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
            const item_t &it = mh3u->savedata->chest[i][j];
            m_buttons[i][j] = new QPushButton(QString::number(it.id), tab);
            m_buttons[i][j]->setObjectName(QStringLiteral("slotButton"));
            m_buttons[i][j]->setFixedSize(36, 36);
            m_buttons[i][j]->setCursor(Qt::PointingHandCursor);
            m_buttons[i][j]->setToolTip(MH3U_Lookup::itemTooltip(it.id));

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

QChest::~QChest()
{
    this->mh3u = NULL;
}

void QChest::buttonClicked(int id)
{
    item_t &it = this->mh3u->savedata->chest[id / 100][id % 100];
    QItem qitem(&it, this);
    qitem.setModal(true);
    qitem.exec();

    m_buttons[id / 100][id % 100]->setText(QString::number(it.id));
    m_buttons[id / 100][id % 100]->setToolTip(MH3U_Lookup::itemTooltip(it.id));
}
