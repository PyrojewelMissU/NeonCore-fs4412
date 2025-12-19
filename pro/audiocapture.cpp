#include "audiocapture.h"

audiocapture::audiocapture(QObject *parent) : QObject(parent)
{
    //初始化
    myAudioInput = nullptr;
    myfile = nullptr;

}

audiocapture::~audiocapture()
{
    //释放资源
       if(myAudioInput != nullptr)
       {
           delete myAudioInput;
           myAudioInput = nullptr;
       }

       if(myfile != nullptr)
       {
           delete myfile;
           myfile = nullptr;
       }
}

void audiocapture::startCapture(QString filename)
{
    //打开默认的音频输入设备
    QAudioDeviceInfo audioDev = QAudioDeviceInfo::defaultInputDevice();
    if(audioDev.isNull() == false)
    {
        //创建文件并打开
        myfile = new QFile;
        myfile->setFileName(filename);
        myfile->open(QIODevice::WriteOnly | QIODevice::Truncate);

        //设置音频文件格式
        QAudioFormat format;

        //设置采样频率:16000,44100,48000
        format.setSampleRate(16000);
        //设置通道数，单声道，双声道，5.1声道
        format.setChannelCount(1);
        //设置采样数据位置
        format.setSampleSize(16);
        //设置编码方法
        format.setCodec("audio/pcm");
        //判断当前设备设置是否支持该音频格式
        if(audioDev.isFormatSupported(format) == NULL)
        {
            format = audioDev.nearestFormat(format);
        }
        //创建录音对象
        myAudioInput = new QAudioInput(format, this);

        //开始录音
        myAudioInput->start(myfile);
    }
    else
    {
        QMessageBox::information(NULL,"notice","no such device for capture","ok");
    }
}

void audiocapture::stopCapture()
{
    if(myAudioInput != NULL)
    {
        //停止录音
        myAudioInput->stop();
    }

    if(myfile != NULL)
    {
        myfile->close();
        delete myfile;
        myfile = nullptr;
    }

}


