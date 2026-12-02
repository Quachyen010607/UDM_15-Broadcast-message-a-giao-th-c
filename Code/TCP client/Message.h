#pragma once
#include <QByteArray>
#include <QDateTime>
#include <QJsonDocument>
#include <QJsonObject>
#include <QString>
#include <QUuid>

// Cau truc message chung: ID, noi dung, thoi gian gui, loai message
struct Message
{
    QString id;
    QString content;
    QDateTime sentTime;
    QString type;

    static Message create(const QString& content, const QString& type)
    {
        Message msg;
        msg.id = QUuid::createUuid().toString(QUuid::WithoutBraces).left(8);
        msg.content = content;
        msg.sentTime = QDateTime::currentDateTime();
        msg.type = type;
        return msg;
    }

    // JSON gon, 1 dong (TCP se them '\n' o cuoi de phan tach message)
    QByteArray toJson() const
    {
        QJsonObject obj;
        obj["id"] = id;
        obj["content"] = content;
        obj["sentTime"] = sentTime.toString("yyyy-MM-dd HH:mm:ss");
        obj["type"] = type;
        return QJsonDocument(obj).toJson(QJsonDocument::Compact);
    }

    static Message fromJson(const QByteArray& data)
    {
        Message msg;
        QJsonObject obj = QJsonDocument::fromJson(data).object();
        msg.id = obj["id"].toString();
        msg.content = obj["content"].toString();
        msg.sentTime = QDateTime::fromString(obj["sentTime"].toString(), "yyyy-MM-dd HH:mm:ss");
        msg.type = obj["type"].toString();
        return msg;
    }
};
