#include "mh3u_sv.hpp"

#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QPushButton>
#include <QMessageBox>
#include <QFileDialog>

//#define DEBUG

MH3U_SV::MH3U_SV(QWidget *parent) : QWidget(parent)
{
    this->mh3u = new MH3U_SE();

#ifdef DEBUG
    this->mh3u->load("H:/Users/Gocario/Documents/Monster Hunter/Monster Hunter 3 Ultimate/save/analyse/user3_eq_2");
#endif

    characterButton = new QPushButton(QStringLiteral("角色信息"), this);
    connect(characterButton, SIGNAL(clicked(bool)), this, SLOT(openQCharacter()));
    inventoryButton = new QPushButton(QStringLiteral("剑士背包"), this);
    connect(inventoryButton, SIGNAL(clicked(bool)), this, SLOT(openQInventory()));
    pouchButton = new QPushButton(QStringLiteral("枪手背包"), this);
    connect(pouchButton, SIGNAL(clicked(bool)), this, SLOT(openQPouch()));
    chestButton = new QPushButton(QStringLiteral("物品箱"), this);
    connect(chestButton, SIGNAL(clicked(bool)), this, SLOT(openQChest()));
    boxButton = new QPushButton(QStringLiteral("装备箱"), this);
    connect(boxButton, SIGNAL(clicked(bool)), this, SLOT(openQBox()));

    optButton = new QPushButton(QStringLiteral("选项"), this);
    connect(optButton, SIGNAL(clicked(bool)), this, SLOT(openQOptions()));
    loadButton = new QPushButton(QStringLiteral("读取存档"), this);
    connect(loadButton, SIGNAL(clicked(bool)), this, SLOT(loadFile()));
    saveButton = new QPushButton(QStringLiteral("保存存档"), this);
    connect(saveButton, SIGNAL(clicked(bool)), this, SLOT(saveFile()));

    QHBoxLayout *saveloadLayout = new QHBoxLayout();
    saveloadLayout->addWidget(loadButton);
    saveloadLayout->addWidget(saveButton);

    QVBoxLayout *mainLayout = new QVBoxLayout(this);
    mainLayout->addWidget(characterButton);
    mainLayout->addWidget(inventoryButton);
    mainLayout->addWidget(pouchButton);
    mainLayout->addWidget(chestButton);
    mainLayout->addWidget(boxButton);
    mainLayout->addSpacing(10);
    mainLayout->addWidget(optButton);
    mainLayout->addLayout(saveloadLayout);
    this->setLayout(mainLayout);
    this->setWindowTitle(QStringLiteral("MH3U 存档查看/编辑器"));

    const bool dataOk = MH3U_DS::readData(LANG_ZH);
    this->refresh();

    if (!dataOk)
    {
        QMessageBox::critical(this, QStringLiteral("数据加载失败"),
            QStringLiteral("无法加载中文数据文件，请确认 data/zh/ 文件夹与程序位于同一目录。"));
    }
}

MH3U_SV::~MH3U_SV()
{
    MH3U_DS::deleteData();
    cdelete(mh3u);
}


void MH3U_SV::refresh()
{
    const bool dataReady = (MH3U_DS::items() != NULL);
    const bool loaded = dataReady && this->mh3u->loaded();

    characterButton->setDisabled(!loaded);
    inventoryButton->setDisabled(!loaded);
    pouchButton->setDisabled(!loaded);
    chestButton->setDisabled(!loaded);
    boxButton->setDisabled(!loaded);
    optButton->setDisabled(!dataReady);
    loadButton->setDisabled(!dataReady);
    saveButton->setDisabled(!loaded);
}


void MH3U_SV::openQCharacter()
{
    QCharacter *qView = new QCharacter(this->mh3u, this);
    qView->setAttribute(Qt::WA_DeleteOnClose);
    qView->setModal(true);
    qView->show();
}

void MH3U_SV::openQInventory()
{
    QInventory *qView = new QInventory(this->mh3u, this);
    qView->setAttribute(Qt::WA_DeleteOnClose);
    qView->show();
}

void MH3U_SV::openQPouch()
{
    QPouch *qView = new QPouch(this->mh3u, this);
    qView->setAttribute(Qt::WA_DeleteOnClose);
    qView->show();
}

void MH3U_SV::openQChest()
{
    QChest *qView = new QChest(this->mh3u, this);
    qView->setAttribute(Qt::WA_DeleteOnClose);
    qView->show();
}

void MH3U_SV::openQBox()
{
    QBox *qView = new QBox(this->mh3u, this);
    qView->setAttribute(Qt::WA_DeleteOnClose);
    qView->show();
}


void MH3U_SV::openQOptions()
{
    QOption *qOption = new QOption(this);
    qOption->setAttribute(Qt::WA_DeleteOnClose);
    qOption->setModal(true);
    qOption->show();
}

void MH3U_SV::loadFile()
{
    QString filename = QFileDialog::getOpenFileName(this,
        QStringLiteral("打开存档文件"), QString(),
        QStringLiteral("MH3U 存档文件 (user1 user2 user3);;所有文件 (*)"));

    if (!filename.isNull())
    {
        if (!mh3u->load(filename.toStdString()))
        {
            QMessageBox::warning(this, QStringLiteral("读取失败"),
                QStringLiteral("无法读取存档文件，请确认文件为有效的 MH3U 存档（大小至少 35328 字节）。"));
        }
    }

    this->refresh();
}

void MH3U_SV::saveFile()
{
    QString filename = QFileDialog::getSaveFileName(this,
        QStringLiteral("保存存档文件"), QString(),
        QStringLiteral("MH3U 存档文件 (user1 user2 user3);;所有文件 (*)"));

    if (!filename.isNull())
    {
        if (!mh3u->save(filename.toStdString()))
        {
            QMessageBox::warning(this, QStringLiteral("保存失败"),
                QStringLiteral("无法写入存档文件，请检查目标路径是否可写。"));
        }
    }

    this->refresh();
}
