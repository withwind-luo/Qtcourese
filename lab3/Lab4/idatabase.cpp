#include "idatabase.h"
#include <QCoreApplication>
#include <QDebug>
#include <QUuid>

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

bool IDatabase::initPatientModel()
{
    patientTabModel = new QSqlTableModel(this, database);
    patientTabModel->setTable("patient");
    patientTabModel->setEditStrategy(QSqlTableModel::OnManualSubmit); //数据保存方式，OnManualSubmit , OnRowChange
    patientTabModel->setSort(patientTabModel->fieldIndex("name"), Qt::AscendingOrder); //排序
    if (!(patientTabModel->select())) //查询数据
        return false;

    thePatientSelection = new QItemSelectionModel(patientTabModel);
    return true;

}

bool IDatabase::searchPatient(QString filter)
{
    patientTabModel->setFilter(filter);
    return patientTabModel->select();
}

void IDatabase::deleteCurrentPatient()
{
    QModelIndex curIndex = thePatientSelection->currentIndex(); //获取当前选择单元格的模型索引
    patientTabModel->removeRow(curIndex.row());
    patientTabModel->submitAll();
    patientTabModel->select();
}

bool IDatabase::submitPatientEdit()
{
    return patientTabModel->submitAll();
}

void IDatabase::revertPatientEdit()
{
    patientTabModel->revertAll();
}

int IDatabase::addNewPatient()
{
    patientTabModel->insertRow(patientTabModel->rowCount()); //在末尾添加一个记录
    QModelIndex curIndex = patientTabModel->index(patientTabModel->rowCount() - 1, 1); //创建最后一行的ModelIndex
    int curRecNo = curIndex.row();
    QSqlRecord curRec = patientTabModel->record(curRecNo); // 获取当前记录
    curRec.setValue("CREATEDTIMESTAMP", QDateTime::currentDateTime().toString("yyyy-MM-dd"));
    curRec.setValue("ID", QUuid::createUuid().toString(QUuid::WithoutBraces));
    patientTabModel->setRecord(curRecNo, curRec);

    return curIndex.row();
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
