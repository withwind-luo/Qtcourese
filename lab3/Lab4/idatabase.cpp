#include "idatabase.h"
#include <QCoreApplication>
#include <QDebug>

void IDatabase::initDatabase()
{
    database=QSqlDatabase::addDatabase("QSQLITE");

    // Lab4.db 位于 lab3/ 目录；可执行文件位于 lab3/Lab4/build/<Kit>/ 目录，
    // 用 applicationDirPath() 定位，避免依赖运行时的工作目录
    QString aFile = QCoreApplication::applicationDirPath() + "/../../../Lab4.db";
    database.setDatabaseName(aFile);

    if (!database.open()) { //打开数据库
        qDebug() << "failed to open database:" << database.lastError().text()
                 << "path:" << aFile;
    } else
        qDebug() << "open database is ok:" << aFile;
}

QString IDatabase::userLogin(QString userName, QString password)
{
    QSqlQuery query; //查询出当前记录的所有字段
    query.prepare("select username,password from user where username = :USER");
    query.bindValue(":USER", userName);
    if (!query.exec()) {
        qDebug() << "query failed:" << query.lastError().text();
        return "wrongUsername";
    }
    if (query.first() && query.value("username").isValid()) {
        QString passwd = query.value("password").toString();
        if (passwd == password) {
            return "loginOk";
        } else {
            return "wrongPassword";
        }
    } else {
        qDebug() << "no such user";
        return "wrongUsername";
    }

}

IDatabase::IDatabase(QObject *parent): QObject{parent}
{
    initDatabase();
}
