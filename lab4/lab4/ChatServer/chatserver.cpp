#include "chatserver.h"
#include "serverworker.h"
#include <QJsonValue>
#include <QJsonObject>
#include <QJsonArray>

ChatServer::ChatServer(QObject *parent):
    QTcpServer(parent)
{

}

void ChatServer::incomingConnection(qintptr socketDescriptor)
{
    ServerWorker* worker = new ServerWorker(this);
    if (!worker->setSocketDescriptor(socketDescriptor)) {
        worker->deleteLater();
        return;
    }
    connect(worker, &ServerWorker::logMessage, this, &ChatServer::logMessage);
    connect(worker, &ServerWorker::jsonReceived, this, &ChatServer::jsonReceived);
    connect(worker, &ServerWorker::disconnectedFromClient, this,
            std::bind(&ChatServer::userDisconnected, this, worker));

    m_clients.append(worker);
    emit logMessage("新的用户连接上了");

}

void ChatServer::broadcast(const QJsonObject &message, ServerWorker *exclude)
{
    for (ServerWorker *worker : m_clients) {
        worker->sendJson(message);
    }

}

void ChatServer::stopServer()
{
    close();
}

void ChatServer::jsonReceived(ServerWorker *sender, const QJsonObject &docObj)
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
        // 校验 text 合法
        if (textVal.isNull() || !textVal.isString())
            return;

        // 转成字符串，trimmed() 去掉前后空格、换行
        const QString text = textVal.toString().trimmed();
        // 去掉空白之后是空消息，直接 return
        if (text.isEmpty())
            return;

        // 新建一个 JSON 对象，用来广播给所有人
        QJsonObject message;
        message[("type")] = "message";
        message[("text")] = text;
        message[("sender")] = sender->userName(); // 获取发送者用户名

        // 广播：把这条 json 发给其他客户端，sender 自己一般不重复发给自己
        broadcast(message, sender);
    }
    else if (typeVal.toString().compare("login", Qt::CaseInsensitive) == 0) {
        const QJsonValue usernameVal = docObj.value("text");
        if (usernameVal.isNull() || !usernameVal.isString())
            return;

        const QString username = usernameVal.toString().trimmed();
        if (username.isEmpty()) {
            QJsonObject errMsg;
            errMsg["type"] = "loginerror";
            errMsg["text"] = "昵称不能为空";
            sender->sendJson(errMsg);
            return;
        }

        for (ServerWorker *worker : m_clients) {
            if (worker != sender && worker->userName() == username) {
                QJsonObject errMsg;
                errMsg["type"] = "loginerror";
                errMsg["text"] = "昵称已存在，请更换昵称";
                sender->sendJson(errMsg);
                emit logMessage("拒绝重复昵称登录: " + username);
                return;
            }
        }

        sender->setUserName(username);
        QJsonObject connectedMessage;
        connectedMessage["type"] = "newuser";
        connectedMessage["username"] = username;
        broadcast(connectedMessage, sender);

        //send user list to new logined user
        QJsonObject userListMessage;
        userListMessage["type"] = "userlist";
        QJsonArray userlist;
        for (ServerWorker *worker : m_clients) {
            if (worker->userName().isEmpty())
                continue;
            if (worker == sender)
                userlist.append(worker->userName() + "*");
            else
                userlist.append(worker->userName());
        }
        userListMessage["userlist"] = userlist;
        sender->sendJson(userListMessage);

    }
}

void ChatServer::userDisconnected(ServerWorker *sender)
{
    m_clients.removeAll(sender);
    const QString userName = sender->userName();
    if (!userName.isEmpty()) {
        QJsonObject disconnectedMessage;
        disconnectedMessage["type"] = "userdisconnected";
        disconnectedMessage["username"] = userName;
        broadcast(disconnectedMessage, nullptr);
        emit logMessage(userName + " disconnected");
    }
    sender->deleteLater();
}

