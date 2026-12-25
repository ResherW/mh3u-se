#include "qitem.hpp"
#include "lookup.hpp"
#include "win11theme.hpp"

#include <QGridLayout>
#include <QLabel>
#include <QPushButton>

QItem::QItem(item_t *item, QWidget *parent) : QDialog(parent)
{
    this->item = item;
    this->m_original = *item;

    QVBoxLayout *root = Win11::createDialogLayout(this,
        QStringLiteral("单个道具编辑"),
        QStringLiteral("选择道具并设置持有数量。"));

    QFrame *card = Win11::makeCard(this);
    QGridLayout *layout = new QGridLayout(card);
    layout->setContentsMargins(20, 18, 20, 18);
    layout->setHorizontalSpacing(16);
    layout->setVerticalSpacing(10);
    layout->setColumnStretch(1, 1);

    m_id = new QComboBox(card);
    m_id->setSizeAdjustPolicy(QComboBox::AdjustToMinimumContentsLengthWithIcon);
    m_id->setMinimumContentsLength(22);
    m_id->addItem(QStringLiteral("(无)"), 0);
    const dataset_t *items = MH3U_Lookup::nonNull(MH3U_DS::items());
    for (uint32_t i = 0; i < items->size(); i++)
    {
        m_id->addItem(QString::fromUtf8(items->at(i).identifier.c_str()), items->at(i).count);
    }

    m_count = new QSpinBox(card);
    m_count->setMinimum(0x0000);
    m_count->setMaximum(0xffff);
    m_count->setMaximumWidth(180);

    layout->addWidget(Win11::makeFieldLabel(QStringLiteral("道具名称"), card), 0, 0);
    layout->addWidget(m_id, 0, 1);
    layout->addWidget(Win11::makeFieldLabel(QStringLiteral("数量"), card), 1, 0);
    layout->addWidget(m_count, 1, 1, Qt::AlignLeft);

    root->addWidget(card);

    Win11::DialogButtons buttons = Win11::addDialogButtons(this, QStringLiteral("保存"));
    connect(buttons.save, &QPushButton::clicked, this, &QItem::accept);
    connect(buttons.cancel, &QPushButton::clicked, this, &QItem::reject);

    this->load();
}

void QItem::load()
{
    m_id->setCurrentIndex(m_id->findData(item->id));
    m_count->setValue(item->count);
}

void QItem::save()
{
    item->id = (uint16_t) m_id->currentData().toInt();
    item->count = m_count->value();
}

void QItem::accept()
{
    save();
    QDialog::accept();
}

void QItem::reject()
{
    if (item)
        *item = m_original;
    QDialog::reject();
}
