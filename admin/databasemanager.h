#ifndef DATABASEMANAGER_H
#define DATABASEMANAGER_H

#pragma once
#include <QSqlDatabase>
#include <QSqlError>
#include <QDebug>

class DatabaseManager
{
public:
    static QSqlDatabase getDatabase()
    {
        // 새 연결 생성
        QSqlDatabase db = QSqlDatabase::addDatabase("QMYSQL");
        db.setHostName("localhost");
        db.setDatabaseName("ticket_system");
        db.setUserName("user1");   // MySQL 계정
        db.setPassword("1234");    // MySQL 비밀번호

        if (!db.open())
            qDebug() << "DB 연결 실패:" << db.lastError().text();
        else
            qDebug() << "DB 연결 성공";

        return db;
    }
};

#endif // DATABASEMANAGER_H
