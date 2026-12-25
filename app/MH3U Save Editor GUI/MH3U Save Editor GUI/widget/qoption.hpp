#ifndef QOPTION_H
#define QOPTION_H

#include <QDialog>
#include <QComboBox>

#include "../../MH3U Save Editor/MH3U Save Editor/mh3u_ds.hpp"

class QOption : public QDialog
{
    Q_OBJECT
public:
    explicit QOption(QWidget *parent = 0);

public slots:
    void accept() override;
    void reject() override;

private:
    QComboBox *m_languageButton;
    lang_t m_originalLang;

    void load();
    void save();
};

#endif // QOPTION_H
