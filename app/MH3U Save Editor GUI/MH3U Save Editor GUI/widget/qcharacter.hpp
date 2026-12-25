#ifndef QCHARACTER_HPP
#define QCHARACTER_HPP

#include "main.hpp"

#include <QDialog>
#include <QSpinBox>
#include <QComboBox>
#include <QLineEdit>

class QCharacter : public QDialog
{
    Q_OBJECT
public:
    explicit QCharacter(MH3U_SE *mh3u, QWidget *parent = 0);
    ~QCharacter();

public slots:
    void accept() override;
    void reject() override;

private:
    MH3U_SE *mh3u;
    QComboBox *m_sexs;
    QComboBox *m_faces;
    QComboBox *m_hairs;
    QLineEdit *m_name;
    QSpinBox *m_money;
    QComboBox *m_voices;
    QSpinBox *m_mogapoint;

    // Snapshot used to restore values when the dialog is cancelled.
    uint8_t m_origSex = 0;
    uint8_t m_origFace = 0;
    uint8_t m_origHair = 0;
    uint8_t m_origVoice = 0;
    name_t m_origName{};
    uint32_t m_origMoney = 0;
    uint32_t m_origMoga = 0;

    void load();
    void save();
};

#endif // QCHARACTER_HPP
