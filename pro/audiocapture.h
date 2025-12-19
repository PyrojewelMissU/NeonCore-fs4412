#ifndef AUDIOCAPTURE_H
#define AUDIOCAPTURE_H

#include <QObject>
#include <QAudioInput>
#include <QFile>
#include <QMessageBox>


class audiocapture : public QObject
{
    Q_OBJECT
public:
    explicit audiocapture(QObject *parent = nullptr);

    //开始录音
    void startCapture(QString filename);
    //结束录音
    void stopCapture();
    //析构函数
    ~audiocapture();

signals:

private:
    QAudioInput *myAudioInput;
    QFile *myfile;

};

#endif // AUDIOCAPTURE_H
