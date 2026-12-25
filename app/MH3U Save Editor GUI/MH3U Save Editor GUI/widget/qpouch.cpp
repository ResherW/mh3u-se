#include "qpouch.hpp"

#include <QGridLayout>
#include <QPushButton>
#include <QTabWidget>

QPouch::QPouch(MH3U_SE *mh3u, QWidget *parent) : QWidget(parent)
{
    this->mh3u = mh3u;

    QTabWidget *tabs = new QTabWidget(this);
    QWidget *tab;
    QGridLayout *tab_layout;
    for (uint32_t i = 0; i < 4; i++)
    {
        tab = new QWidget(this);
        tabs->addTab(tab, QStringLiteral("背包 %1").arg(i + 1));

        tab_layout = new QGridLayout(tab);
        tab->setLayout(tab_layout);

        for (uint32_t j = 0; j < 8; j++)
        {
            m_buttons[i][j] = new QPushButton(QString::number(mh3u->savedata->pouch[i][j].id), tab);
            m_buttons[i][j]->setFixedHeight(32);
            m_buttons[i][j]->setFixedWidth(32);

            tab_layout->addWidget(m_buttons[i][j]);

            connect(m_buttons[i][j], &QPushButton::clicked, this, [this, i, j]() {
                buttonClicked(i * 8 + j);
            });
        }
    }

    QLayout *main_layout = new QGridLayout(this);
    main_layout->addWidget(tabs);
    this->setLayout(main_layout);
    this->setWindowTitle(QStringLiteral("枪手背包编辑"));
}

QPouch::~QPouch()
{
    this->mh3u = NULL;
}


void QPouch::buttonClicked(int id)
{
    QItem *qitem = new QItem(&(this->mh3u->savedata->pouch[id / 8][id % 8]), this);
    qitem->setAttribute(Qt::WA_DeleteOnClose);
    qitem->setModal(true);
    qitem->exec();

    m_buttons[id / 8][id % 8]->setText(QString::number(this->mh3u->savedata->pouch[id / 8][id % 8].id));
}
