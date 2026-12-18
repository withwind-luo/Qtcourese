#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <QHostAddress>
#include <QJsonValue>
#include <QJsonObject>
#include <QMessageBox>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    ui->stackedWidget->setCurrentWidget(ui->loginPage);
    m_chatClient = new ChatClient(this);

    connect(m_chatClient, &ChatClient::connected, this, &MainWindow::connectedToServer);
    // connect(m_chatClient, &ChatClient::messageReceived, this, &MainWindow::messageReceived);
    connect(m_chatClient, &ChatClient::jsonReceived, this, &MainWindow::jsonReceived);
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::on_loginButtion_clicked()
{
    if (ui->usernameEdit->text().trimmed().isEmpty()) {
        QMessageBox::warning(this, "警告", "昵称不能为空");
        return;
    }
    m_chatClient->connectToServer(QHostAddress(ui->serverEdit->text()), 1967);
}

void MainWindow::on_sayButton_clicked()
{
    if (!ui->sayLineEdit->text().isEmpty())
        m_chatClient->sendMessage(ui->sayLineEdit->text());
}

void MainWindow::on_logoutButton_clicked()
{
    m_chatClient->disconnectFromHost();
    ui->stackedWidget->setCurrentWidget(ui->loginPage);
    for (auto aItem : ui->userListWidget->findItems(ui->usernameEdit->text(), Qt::MatchExactly))
    {
        qDebug("remove");
        ui->userListWidget->removeItemWidget(aItem);
        delete aItem;
    }
}

void MainWindow::connectedToServer()
{
    m_chatClient->sendMessage(ui->usernameEdit->text().trimmed(), "login");
}

void MainWindow::messageReceived(const QString &sender,const QString &text)
{
    ui->roomTextEdit->append(QString("%1: %2").arg(sender).arg(text));
}

void MainWindow::jsonReceived(const QJsonObject &docObj)
{
    // 取出 json 里面 key 为 "type" 的值
    const QJsonValue typeVal = docObj.value("type");
    // 校验：不存在，或者不是字符串 → 直接退出，不处理
    if (typeVal.isNull() || !typeVal.isString())
        return;

    // 不区分大小写比较 type 是不是 "message"
    if (typeVal.toString().compare("message", Qt::CaseInsensitive) == 0) {
        // 取出 "text" 字段（聊天内容）
        const QJsonValue textVal = docObj.value("text");
        const QJsonValue senderVal =docObj.value("sender");
        // 校验 text 合法
        if (textVal.isNull() || !textVal.isString())
            return;
        if (senderVal.isNull() || !senderVal.isString())
            return;

        messageReceived(senderVal.toString(), textVal.toString());

    }
    else if (typeVal.toString().compare("loginerror", Qt::CaseInsensitive) == 0) {
        const QString errText = docObj.value("text").toString("昵称已存在");
        m_chatClient->disconnectFromHost();
        QMessageBox::warning(this, "警告", errText);
    }
    else if (typeVal.toString().compare("newuser", Qt::CaseInsensitive) == 0) {
        const QJsonValue usernameVal = docObj.value("username");
        if (usernameVal.isNull() || !usernameVal.isString())
            return;

        userJoined(usernameVal.toString());
    }
    else if (typeVal.toString().compare("userdisconnected", Qt::CaseInsensitive) == 0) {
        const QJsonValue usernameVal = docObj.value("username");
        if (usernameVal.isNull() || !usernameVal.isString())
            return;

        userLeft(usernameVal.toString());
    }
    else if (typeVal.toString().compare("userlist", Qt::CaseInsensitive) == 0) { // user list
        const QJsonValue userlistVal = docObj.value(("userlist"));
        if (userlistVal.isNull() || !userlistVal.isArray())
            return;
        ui->stackedWidget->setCurrentWidget(ui->chatPage);
        userListReceived(userlistVal.toVariant().toStringList());
    }


}

void MainWindow::userJoined(const QString &user)
{
    ui->userListWidget->addItem(user);
}

void MainWindow::userLeft(const QString &user)
{
    for (auto aItem : ui->userListWidget->findItems(user, Qt::MatchExactly))
    {
        qDebug("remove");
        ui->userListWidget->removeItemWidget(aItem);
        delete aItem;
    }
}

void MainWindow::userListReceived(const QStringList &list)
{
    ui->userListWidget->clear();
    ui->userListWidget->addItems(list);

}
