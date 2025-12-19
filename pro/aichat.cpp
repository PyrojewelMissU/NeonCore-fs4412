#include "aichat.h"
#include <QNetworkAccessManager>
#include <QNetworkRequest>
#include <QNetworkReply>
#include <QEventLoop>
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonArray>
#include <QDebug>
#include <QUrlQuery>

AIChat::AIChat(QObject *parent)
    : QObject(parent)
{
    // 不再需要设置默认的bce-v3 API Key
}

void AIChat::setApiKey(const QString &apiKey)
{
    m_apiKey = apiKey;
}

QString AIChat::getAccessToken()
{
    // 如果已经有缓存的token，直接返回
    if (!m_accessToken.isEmpty()) {
        return m_accessToken;
    }

    // 构建获取token的URL
    QString url = QString("%1?grant_type=client_credentials&client_id=%2&client_secret=%3")
                      .arg(BAIDU_TOKEN_URL)
                      .arg(BAIDU_API_KEY)
                      .arg(BAIDU_SECRET_KEY);

    qDebug() << "获取access_token...";

    QByteArray replyData;
    QMap<QString, QString> headers;
    headers.insert("Content-Type", "application/json");

    if (!postRequest(url, headers, QByteArray(), replyData)) {
        qWarning() << "获取access_token失败";
        return "";
    }

    // 解析token
    QJsonDocument doc = QJsonDocument::fromJson(replyData);
    if (!doc.isNull() && doc.isObject()) {
        m_accessToken = doc.object().value("access_token").toString();
        qDebug() << "access_token获取成功";
        return m_accessToken;
    }

    qWarning() << "解析access_token失败:" << replyData;
    return "";
}

QString AIChat::sendMessage(const QString &userMessage)
{
    // 获取access_token
    QString accessToken = getAccessToken();
    if (accessToken.isEmpty()) {
        return "错误：无法获取access_token，请检查API Key和Secret Key";
    }

    // 添加用户消息到历史
    ChatMessage userMsg;
    userMsg.role = "user";
    userMsg.content = userMessage;
    m_chatHistory.append(userMsg);

    // 构建请求URL（使用access_token）
    QString url = ERNIE_CHAT_URL + "?access_token=" + accessToken;

    // 构建请求体
    QJsonObject requestJson;
    QJsonArray messages;

    // 添加对话历史（保持上下文，最多保留最近10轮对话）
    int startIndex = qMax(0, m_chatHistory.size() - 20); // 10轮对话=20条消息
    for (int i = startIndex; i < m_chatHistory.size(); i++) {
        QJsonObject msg;
        msg["role"] = m_chatHistory[i].role;
        msg["content"] = m_chatHistory[i].content;
        messages.append(msg);
    }

    requestJson["messages"] = messages;
    requestJson["temperature"] = 0.7;  // 温度参数，控制创造性
    requestJson["top_p"] = 0.9;

    QJsonDocument requestDoc(requestJson);

    // 调试输出
    qDebug() << "发送请求到:" << url;
    qDebug() << "请求内容:" << requestDoc.toJson(QJsonDocument::Compact);

    // 发送请求
    QByteArray replyData;
    QMap<QString, QString> headers;
    headers.insert("Content-Type", "application/json");

    if (!postRequest(url, headers, requestDoc.toJson(QJsonDocument::Compact), replyData)) {
        emit errorOccurred("AI请求失败");
        return "错误：AI服务请求失败，请检查网络连接";
    }

    // 调试输出响应
    qDebug() << "收到响应:" << replyData;

    // 解析AI回复
    QJsonDocument replyDoc = QJsonDocument::fromJson(replyData);
    if (!replyDoc.isNull() && replyDoc.isObject()) {
        QJsonObject replyObj = replyDoc.object();

        // 检查是否有错误
        if (replyObj.contains("error_code")) {
            QString errorMsg = replyObj.value("error_msg").toString();
            int errorCode = replyObj.value("error_code").toInt();

            // 如果是token过期，清空缓存的token
            if (errorCode == 110 || errorCode == 111) {
                m_accessToken.clear();
            }

            emit errorOccurred("API错误: " + errorMsg);
            return QString("错误[%1]: %2").arg(errorCode).arg(errorMsg);
        }

        // 提取AI回复内容
        QString aiResponse = replyObj.value("result").toString();

        if (aiResponse.isEmpty()) {
            emit errorOccurred("AI回复内容为空");
            return "错误：AI返回了空回复";
        }

        // 添加AI回复到历史
        ChatMessage aiMsg;
        aiMsg.role = "assistant";
        aiMsg.content = aiResponse;
        m_chatHistory.append(aiMsg);

        return aiResponse;
    }

    emit errorOccurred("解析AI回复失败");
    return "错误：无法解析AI回复，响应格式不正确";
}

void AIChat::clearHistory()
{
    m_chatHistory.clear();
}

bool AIChat::postRequest(const QString &url, const QMap<QString, QString> &headers,
                         const QByteArray &requestData, QByteArray &replyData)
{
    QNetworkAccessManager manager;
    QNetworkRequest request(url);

    // 设置请求头
    for (auto it = headers.begin(); it != headers.end(); ++it) {
        request.setRawHeader(it.key().toUtf8(), it.value().toUtf8());
    }

    // 发送POST请求
    QNetworkReply *reply;
    if (requestData.isEmpty()) {
        reply = manager.post(request, QByteArray());
    } else {
        reply = manager.post(request, requestData);
    }

    // 等待响应
    QEventLoop loop;
    connect(reply, &QNetworkReply::finished, &loop, &QEventLoop::quit);
    loop.exec();

    // 检查错误
    if (reply->error() != QNetworkReply::NoError) {
        qWarning() << "网络请求错误:" << reply->errorString();
        reply->deleteLater();
        return false;
    }

    replyData = reply->readAll();
    reply->deleteLater();
    return true;
}
