#ifndef HTTPPOST_H
#define HTTPPOST_H

#include <QObject>
#include <QMap>
#include <QString>

class httppost : public QObject
{
    Q_OBJECT
public:
    explicit httppost(QObject *parent = nullptr);
    //获取access_token相关
    const QString baiduTokenUrl = "https://aip.baidubce.com/oauth/2.0/token?grant_type=client_credentials&client_id=%1&client_secret=%2&";
    const QString client_id = "1YgEuaPQjPzcqa08tYmktEFZ";
    const QString client_secret = "Lzraz9JTwp8IYn6j1x5nn6GHCPynajsv";

    //普通话测试
    const QString baiduSpeechurl = "https://vop.baidu.com/server_api";

    // 获取 access_token
    QString getAccessToken();

    // 语音识别（speechBase64：音频文件的Base64字符串，len：原始字节长度）
    QString speechRecognize(const QString &cuid, const QString &speechBase64, int len);

    bool postMSG(QString url, QMap<QString, QString> headerdata, QByteArray requestData, QByteArray &replyData);

signals:

private:


};

#endif // HTTPPOST_H
