#ifndef AICHAT_H
#define AICHAT_H

#include <QObject>
#include <QString>
#include <QList>
#include <QMap>

// 对话消息结构
struct ChatMessage {
    QString role;    // "user" 或 "assistant"
    QString content; // 消息内容
};

class AIChat : public QObject
{
    Q_OBJECT
public:
    explicit AIChat(QObject *parent = nullptr);

    // 发送消息并获取AI回复
    QString sendMessage(const QString &userMessage);

    // 清空对话历史
    void clearHistory();

    // 设置API密钥（新版本只需要一个API Key）
    void setApiKey(const QString &apiKey);

private:
    // 百度文心一言API配置
    const QString ERNIE_CHAT_URL = "https://aip.baidubce.com/rpc/2.0/ai_custom/v1/wenxinworkshop/chat/ernie-4.0-turbo-8k";

    // 百度API认证信息（用于获取access_token）
    const QString BAIDU_TOKEN_URL = "https://aip.baidubce.com/oauth/2.0/token";
    const QString BAIDU_API_KEY = "1YgEuaPQjPzcqa08tYmktEFZ";
    const QString BAIDU_SECRET_KEY = "Lzraz9JTwp8IYn6j1x5nn6GHCPynajsv";

    QString m_apiKey;
    QString m_accessToken;  // 缓存的access_token

    // 对话历史（保持上下文）
    QList<ChatMessage> m_chatHistory;

    // HTTP POST请求封装
    bool postRequest(const QString &url, const QMap<QString, QString> &headers,
                     const QByteArray &requestData, QByteArray &replyData);

    // 获取access_token
    QString getAccessToken();

signals:
    void errorOccurred(const QString &error);
};

#endif // AICHAT_H
