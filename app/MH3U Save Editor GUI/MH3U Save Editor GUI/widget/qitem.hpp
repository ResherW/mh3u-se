#ifndef QITEM_HPP
#define QITEM_HPP

#include "main.hpp"

#include <QWidget>
#include <QDialog>
#include <QSpinBox>
#include <QComboBox>

class QItem : public QDialog
{
    Q_OBJECT
public:
    explicit QItem(item_t *item, QWidget *parent = 0);

public slots:
    void accept() override;
    void reject() override;

private:
    item_t *item;
    item_t m_original;
    QComboBox *m_id;
    QSpinBox *m_count;

    void load();
    void save();
};

#endif // QITEM_HPP
