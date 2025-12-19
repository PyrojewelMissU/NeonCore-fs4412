#include "httppost.h"
#include <QNetworkAccessManager>
#include <QNetworkRequest>
#include <QNetworkReply>
#include <QEventLoop>
#include <QJsonDocument>
#include <QJsonObject>
#include <QDebug>

httppost::httppost(QObject *parent)
    : QObject(parent)
{
}

// 封装的 HTTP POST，同步方式
bool httppost::postMSG(QString url, QMap<QString, QString> headerdata, QByteArray requestData, QByteArray &replyData)
{
    QNetworkAccessManager manager;
    QNetworkRequest request(url);

    // 设置 header
    for (auto it = headerdata.begin(); it != headerdata.end(); ++it) {
        request.setRawHeader(it.key().toUtf8(), it.value().toUtf8());
    }

    QNetworkReply *reply = manager.post(request, requestData);

    QEventLoop loop;
    connect(reply, &QNetworkReply::finished, &loop, &QEventLoop::quit);
    loop.exec();

    if (reply->error() != QNetworkReply::NoError) {
        qWarning() << "HTTP POST 错误:" << reply->errorString();
        reply->deleteLater();
        return false;
    }

    replyData = reply->readAll();
    reply->deleteLater();
    return true;
}

// 获取 AccessToken
QString httppost::getAccessToken()
{
    QString url = baiduTokenUrl.arg(client_id).arg(client_secret);
    QByteArray replyData;
    QMap<QString, QString> headers;
    headers.insert("Content-Type", "application/json");

    if (!postMSG(url, headers, QByteArray(), replyData)) {
        return "";
    }

    QJsonDocument doc = QJsonDocument::fromJson(replyData);
    if (!doc.isNull() && doc.isObject()) {
        return doc.object().value("access_token").toString();
    }
    return "";
}

// 语音识别
QString httppost::speechRecognize(const QString &cuid, const QString &speechBase64, int len)
{
    QString token = getAccessToken();
    if (token.isEmpty()) {
        qWarning() << "获取 token 失败";
        return "";
    }

    QString url = baiduSpeechurl;

    QJsonObject json;
    json["format"] = "pcm";
    json["rate"] = 16000;
    json["channel"] = 1;
    json["cuid"] = cuid;
    json["token"] = token;
    json["speech"] = speechBase64;
    json["len"] = len;

    QJsonDocument doc(json);
    QByteArray requestData = doc.toJson(QJsonDocument::Compact);

    QByteArray replyData;
    QMap<QString, QString> headers;
    headers.insert("Content-Type", "application/json");

    if (!postMSG(url, headers, requestData, replyData)) {
        qWarning() << "语音识别请求失败";
        return "";
    }

    return QString::fromUtf8(replyData);
}
