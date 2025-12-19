#ifndef WIDGET_H
#define WIDGET_H

#include <QWidget>
#include "serialport.h"
#include "audiocapture.h"
#include "httppost.h"
#include "aichat.h"

QT_BEGIN_NAMESPACE
namespace Ui { class Widget; }
QT_END_NAMESPACE

class Widget : public QWidget
{
    Q_OBJECT

public:
    Widget(QWidget *parent = nullptr);
    ~Widget();

private slots:
    // 原有的按钮槽函数
    void on_pushButton_clicked();
    void on_pushButton_2_clicked();
    void on_pushButton_3_clicked();
    void on_PB_audio_Sel_pressed();
    void on_PB_audio_Sel_released();

    // AI聊天槽函数
    void on_btn_ai_send_clicked();
    void on_btn_ai_clear_clicked();

    // LED控制槽函数
    void on_btn_led_on_clicked();
    void on_btn_led_off_clicked();
    void on_btn_led_flow_clicked();
    void on_btn_led_breath_clicked();

    // 音乐控制槽函数
    void on_btn_music_play_clicked();
    void on_btn_music_stop_clicked();

    // 传感器读取槽函数
    void on_btn_sensor_read_clicked();

    // 串口数据接收槽函数
    void onSerialDataReceived();

private:
    Ui::Widget *ui;

    // 功能对象指针
    Serialport *myser;
    audiocapture *paudio;
    httppost *myhttp;
    AIChat *aichat;

    // 辅助函数
    void loadStyleSheet();
    void setupConnections();
};

#endif // WIDGET_H
