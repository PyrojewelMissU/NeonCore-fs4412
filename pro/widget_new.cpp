#include "widget.h"
#include "ui_widget.h"
#include <QDebug>
#include <QFile>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QMessageBox>

Widget::Widget(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::Widget)
{
    ui->setupUi(this);

    // 加载赛博朋克样式表
    loadStyleSheet();

    // 实例化功能对象
    myser = new Serialport(this);
    myser->openser();

    paudio = new audiocapture(this);
    myhttp = new httppost(this);
    aichat = new AIChat(this);

    // 设置AI API密钥（请替换为您自己的API Key）
    // aichat->setApiKey("your_api_key");

    // 建立信号槽连接
    setupConnections();

    // 设置窗口标题
    setWindowTitle("赛博朋克控制台 - Cyber Control Panel");
}

Widget::~Widget()
{
    delete ui;
}

void Widget::loadStyleSheet()
{
    QFile styleFile(":/cyberpunk.qss");
    if (styleFile.open(QFile::ReadOnly)) {
        QString styleSheet = QLatin1String(styleFile.readAll());
        this->setStyleSheet(styleSheet);
        styleFile.close();
    } else {
        qWarning() << "无法加载样式表文件";
    }
}

void Widget::setupConnections()
{
    // 连接串口数据接收信号
    connect(myser->pserial, &QSerialPort::readyRead,
            this, &Widget::onSerialDataReceived);
}

// ========== 原有功能槽函数 ==========

void Widget::on_pushButton_clicked()
{
    myser->writetoA9("1");
}

void Widget::on_pushButton_2_clicked()
{
    myser->writetoA9("2");
}

void Widget::on_pushButton_3_clicked()
{
    myser->writetoA9("3");
}

void Widget::on_PB_audio_Sel_pressed()
{
    ui->PB_audio_Sel->setText("松开结束");
    paudio->startCapture("F://1.pcm");
}

void Widget::on_PB_audio_Sel_released()
{
    ui->PB_audio_Sel->setText("按下录音");
    paudio->stopCapture();

    QString path = "F://1.pcm";
    if(path.isEmpty()) {
        QMessageBox::information(this,"notice","open file null","ok");
        return;
    }

    QFile file(path);
    if(!file.open(QIODevice::ReadOnly)) {
        QMessageBox::warning(this, "notice", "failed to open file", "ok");
        return;
    }

    QByteArray pcmData = file.readAll();
    QString speechBase64 = pcmData.toBase64();
    int len = pcmData.size();
    QString result = myhttp->speechRecognize("FDpBlcgaAt3sBGuPEb8Qk92D8vnkJwII", speechBase64, len);
    qDebug() << result;

    QByteArray data = result.toUtf8();
    QJsonDocument doc = QJsonDocument::fromJson(data);
    QJsonObject obj = doc.object();
    QJsonArray array = obj["result"].toArray();
    QString res = array.at(0).toString();
    ui->textEdit->append(res);
}

// ========== AI聊天槽函数 ==========

void Widget::on_btn_ai_send_clicked()
{
    QString userInput = ui->lineEdit_ai_input->text().trimmed();
    if (userInput.isEmpty()) {
        return;
    }

    // 显示用户消息
    ui->textEdit_ai_chat->append("<b style='color:#ff00ff;'>你：</b>" + userInput);
    ui->lineEdit_ai_input->clear();

    // 发送给AI并获取回复
    QString aiResponse = aichat->sendMessage(userInput);

    // 显示AI回复
    ui->textEdit_ai_chat->append("<b style='color:#00ffff;'>AI：</b>" + aiResponse);
    ui->textEdit_ai_chat->append("");  // 空行分隔
}

void Widget::on_btn_ai_clear_clicked()
{
    ui->textEdit_ai_chat->clear();
    aichat->clearHistory();
    ui->textEdit_ai_chat->append("<p style='color:#00ff00;text-align:center;'>对话已清空</p>");
}

// ========== LED控制槽函数 ==========

void Widget::on_btn_led_on_clicked()
{
    QString cmd = "LED_ON";
    myser->writetoA9(cmd);
    ui->textEdit_serial_log->append("→ " + cmd);
    ui->label_status->setText("状态：LED全部开启");
}

void Widget::on_btn_led_off_clicked()
{
    QString cmd = "LED_OFF";
    myser->writetoA9(cmd);
    ui->textEdit_serial_log->append("→ " + cmd);
    ui->label_status->setText("状态：LED全部关闭");
}

void Widget::on_btn_led_flow_clicked()
{
    QString cmd = "LED_FLOW";
    myser->writetoA9(cmd);
    ui->textEdit_serial_log->append("→ " + cmd);
    ui->label_status->setText("状态：LED流水灯模式");
}

void Widget::on_btn_led_breath_clicked()
{
    QString cmd = "LED_BREATH";
    myser->writetoA9(cmd);
    ui->textEdit_serial_log->append("→ " + cmd);
    ui->label_status->setText("状态：LED呼吸灯模式");
}

// ========== 音乐控制槽函数 ==========

void Widget::on_btn_music_play_clicked()
{
    QString cmd = "MUSIC_PLAY";
    myser->writetoA9(cmd);
    ui->textEdit_serial_log->append("→ " + cmd);
    ui->label_status->setText("状态：播放音乐");
}

void Widget::on_btn_music_stop_clicked()
{
    QString cmd = "MUSIC_STOP";
    myser->writetoA9(cmd);
    ui->textEdit_serial_log->append("→ " + cmd);
    ui->label_status->setText("状态：停止音乐");
}

// ========== 传感器读取槽函数 ==========

void Widget::on_btn_sensor_read_clicked()
{
    QString cmd = "SENSOR_READ";
    myser->writetoA9(cmd);
    ui->textEdit_serial_log->append("→ " + cmd);
    ui->label_status->setText("状态：读取传感器数据...");
}

// ========== 串口数据接收 ==========

void Widget::onSerialDataReceived()
{
    QByteArray data = myser->pserial->readAll();
    QString received = QString::fromUtf8(data).trimmed();

    if (!received.isEmpty()) {
        // 显示在传感器数据区域
        ui->textEdit_sensor->append("[" + QTime::currentTime().toString("hh:mm:ss") + "] " + received);

        // 同时显示在串口日志区域
        ui->textEdit_serial_log->append("← " + received);

        // 更新状态
        ui->label_status->setText("状态：接收到数据 - " + received.left(20));
    }
}
