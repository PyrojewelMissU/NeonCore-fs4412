/********************************************************************************
** Form generated from reading UI file 'widget.ui'
**
** Created by: Qt User Interface Compiler version 5.14.2
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_WIDGET_H
#define UI_WIDGET_H

#include <QtCore/QVariant>
#include <QtGui/QIcon>
#include <QtWidgets/QApplication>
#include <QtWidgets/QGroupBox>
#include <QtWidgets/QLabel>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QTabWidget>
#include <QtWidgets/QTextEdit>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_Widget
{
public:
    QLabel *label_title;
    QLabel *label_status;
    QTabWidget *tabWidget;
    QWidget *tab_ai_chat;
    QTextEdit *textEdit_ai_chat;
    QLineEdit *lineEdit_ai_input;
    QPushButton *btn_ai_send;
    QPushButton *btn_ai_clear;
    QWidget *tab_voice;
    QTextEdit *textEdit;
    QPushButton *PB_audio_Sel;
    QWidget *tab_hardware;
    QGroupBox *groupBox_led;
    QPushButton *btn_led_on;
    QPushButton *btn_led_off;
    QPushButton *btn_led_flow;
    QPushButton *btn_led_breath;
    QPushButton *pushButton;
    QPushButton *pushButton_2;
    QPushButton *pushButton_3;
    QGroupBox *groupBox_music;
    QPushButton *btn_music_play;
    QPushButton *btn_music_stop;
    QGroupBox *groupBox_sensor;
    QPushButton *btn_sensor_read;
    QTextEdit *textEdit_sensor;
    QGroupBox *groupBox_serial;
    QTextEdit *textEdit_serial_log;

    void setupUi(QWidget *Widget)
    {
        if (Widget->objectName().isEmpty())
            Widget->setObjectName(QString::fromUtf8("Widget"));
        Widget->resize(1200, 800);
        QIcon icon;
        icon.addFile(QString::fromUtf8(":/icons/ai_robot.svg"), QSize(), QIcon::Normal, QIcon::Off);
        Widget->setWindowIcon(icon);
        label_title = new QLabel(Widget);
        label_title->setObjectName(QString::fromUtf8("label_title"));
        label_title->setGeometry(QRect(20, 10, 400, 50));
        QFont font;
        font.setPointSize(20);
        font.setBold(true);
        font.setWeight(75);
        label_title->setFont(font);
        label_status = new QLabel(Widget);
        label_status->setObjectName(QString::fromUtf8("label_status"));
        label_status->setGeometry(QRect(20, 760, 1160, 30));
        tabWidget = new QTabWidget(Widget);
        tabWidget->setObjectName(QString::fromUtf8("tabWidget"));
        tabWidget->setGeometry(QRect(20, 70, 1160, 680));
        tab_ai_chat = new QWidget();
        tab_ai_chat->setObjectName(QString::fromUtf8("tab_ai_chat"));
        textEdit_ai_chat = new QTextEdit(tab_ai_chat);
        textEdit_ai_chat->setObjectName(QString::fromUtf8("textEdit_ai_chat"));
        textEdit_ai_chat->setGeometry(QRect(10, 10, 1120, 510));
        textEdit_ai_chat->setReadOnly(true);
        lineEdit_ai_input = new QLineEdit(tab_ai_chat);
        lineEdit_ai_input->setObjectName(QString::fromUtf8("lineEdit_ai_input"));
        lineEdit_ai_input->setGeometry(QRect(10, 540, 950, 50));
        btn_ai_send = new QPushButton(tab_ai_chat);
        btn_ai_send->setObjectName(QString::fromUtf8("btn_ai_send"));
        btn_ai_send->setGeometry(QRect(970, 540, 80, 50));
        QIcon icon1;
        icon1.addFile(QString::fromUtf8(":/icons/send.svg"), QSize(), QIcon::Normal, QIcon::Off);
        btn_ai_send->setIcon(icon1);
        btn_ai_send->setIconSize(QSize(24, 24));
        btn_ai_clear = new QPushButton(tab_ai_chat);
        btn_ai_clear->setObjectName(QString::fromUtf8("btn_ai_clear"));
        btn_ai_clear->setGeometry(QRect(1060, 540, 80, 50));
        QIcon icon2;
        icon2.addFile(QString::fromUtf8(":/icons/clear.svg"), QSize(), QIcon::Normal, QIcon::Off);
        btn_ai_clear->setIcon(icon2);
        btn_ai_clear->setIconSize(QSize(24, 24));
        tabWidget->addTab(tab_ai_chat, QString());
        tab_voice = new QWidget();
        tab_voice->setObjectName(QString::fromUtf8("tab_voice"));
        textEdit = new QTextEdit(tab_voice);
        textEdit->setObjectName(QString::fromUtf8("textEdit"));
        textEdit->setGeometry(QRect(10, 80, 1120, 440));
        PB_audio_Sel = new QPushButton(tab_voice);
        PB_audio_Sel->setObjectName(QString::fromUtf8("PB_audio_Sel"));
        PB_audio_Sel->setGeometry(QRect(430, 10, 280, 60));
        QIcon icon3;
        icon3.addFile(QString::fromUtf8(":/icons/voice.svg"), QSize(), QIcon::Normal, QIcon::Off);
        PB_audio_Sel->setIcon(icon3);
        PB_audio_Sel->setIconSize(QSize(32, 32));
        QFont font1;
        font1.setPointSize(14);
        font1.setBold(true);
        font1.setWeight(75);
        PB_audio_Sel->setFont(font1);
        tabWidget->addTab(tab_voice, QString());
        tab_hardware = new QWidget();
        tab_hardware->setObjectName(QString::fromUtf8("tab_hardware"));
        groupBox_led = new QGroupBox(tab_hardware);
        groupBox_led->setObjectName(QString::fromUtf8("groupBox_led"));
        groupBox_led->setGeometry(QRect(10, 10, 550, 300));
        QFont font2;
        font2.setPointSize(12);
        font2.setBold(true);
        font2.setWeight(75);
        groupBox_led->setFont(font2);
        btn_led_on = new QPushButton(groupBox_led);
        btn_led_on->setObjectName(QString::fromUtf8("btn_led_on"));
        btn_led_on->setGeometry(QRect(20, 40, 240, 60));
        QIcon icon4;
        icon4.addFile(QString::fromUtf8(":/icons/led.svg"), QSize(), QIcon::Normal, QIcon::Off);
        btn_led_on->setIcon(icon4);
        btn_led_on->setIconSize(QSize(32, 32));
        btn_led_off = new QPushButton(groupBox_led);
        btn_led_off->setObjectName(QString::fromUtf8("btn_led_off"));
        btn_led_off->setGeometry(QRect(280, 40, 240, 60));
        btn_led_off->setIcon(icon4);
        btn_led_off->setIconSize(QSize(32, 32));
        btn_led_flow = new QPushButton(groupBox_led);
        btn_led_flow->setObjectName(QString::fromUtf8("btn_led_flow"));
        btn_led_flow->setGeometry(QRect(20, 120, 240, 60));
        btn_led_flow->setIcon(icon4);
        btn_led_flow->setIconSize(QSize(32, 32));
        btn_led_breath = new QPushButton(groupBox_led);
        btn_led_breath->setObjectName(QString::fromUtf8("btn_led_breath"));
        btn_led_breath->setGeometry(QRect(280, 120, 240, 60));
        btn_led_breath->setIcon(icon4);
        btn_led_breath->setIconSize(QSize(32, 32));
        pushButton = new QPushButton(groupBox_led);
        pushButton->setObjectName(QString::fromUtf8("pushButton"));
        pushButton->setGeometry(QRect(20, 200, 150, 60));
        QIcon icon5;
        icon5.addFile(QString::fromUtf8(":/new/prefix1/images/a (1).png"), QSize(), QIcon::Normal, QIcon::Off);
        pushButton->setIcon(icon5);
        pushButton->setIconSize(QSize(32, 32));
        pushButton_2 = new QPushButton(groupBox_led);
        pushButton_2->setObjectName(QString::fromUtf8("pushButton_2"));
        pushButton_2->setGeometry(QRect(190, 200, 150, 60));
        pushButton_3 = new QPushButton(groupBox_led);
        pushButton_3->setObjectName(QString::fromUtf8("pushButton_3"));
        pushButton_3->setGeometry(QRect(360, 200, 150, 60));
        groupBox_music = new QGroupBox(tab_hardware);
        groupBox_music->setObjectName(QString::fromUtf8("groupBox_music"));
        groupBox_music->setGeometry(QRect(580, 10, 550, 300));
        groupBox_music->setFont(font2);
        btn_music_play = new QPushButton(groupBox_music);
        btn_music_play->setObjectName(QString::fromUtf8("btn_music_play"));
        btn_music_play->setGeometry(QRect(20, 80, 240, 80));
        QIcon icon6;
        icon6.addFile(QString::fromUtf8(":/icons/music.svg"), QSize(), QIcon::Normal, QIcon::Off);
        btn_music_play->setIcon(icon6);
        btn_music_play->setIconSize(QSize(40, 40));
        btn_music_play->setFont(font1);
        btn_music_stop = new QPushButton(groupBox_music);
        btn_music_stop->setObjectName(QString::fromUtf8("btn_music_stop"));
        btn_music_stop->setGeometry(QRect(280, 80, 240, 80));
        btn_music_stop->setIcon(icon6);
        btn_music_stop->setIconSize(QSize(40, 40));
        btn_music_stop->setFont(font1);
        groupBox_sensor = new QGroupBox(tab_hardware);
        groupBox_sensor->setObjectName(QString::fromUtf8("groupBox_sensor"));
        groupBox_sensor->setGeometry(QRect(10, 320, 550, 300));
        groupBox_sensor->setFont(font2);
        btn_sensor_read = new QPushButton(groupBox_sensor);
        btn_sensor_read->setObjectName(QString::fromUtf8("btn_sensor_read"));
        btn_sensor_read->setGeometry(QRect(20, 40, 240, 60));
        QIcon icon7;
        icon7.addFile(QString::fromUtf8(":/icons/sensor.svg"), QSize(), QIcon::Normal, QIcon::Off);
        btn_sensor_read->setIcon(icon7);
        btn_sensor_read->setIconSize(QSize(32, 32));
        textEdit_sensor = new QTextEdit(groupBox_sensor);
        textEdit_sensor->setObjectName(QString::fromUtf8("textEdit_sensor"));
        textEdit_sensor->setGeometry(QRect(20, 120, 500, 160));
        textEdit_sensor->setReadOnly(true);
        groupBox_serial = new QGroupBox(tab_hardware);
        groupBox_serial->setObjectName(QString::fromUtf8("groupBox_serial"));
        groupBox_serial->setGeometry(QRect(580, 320, 550, 300));
        groupBox_serial->setFont(font2);
        textEdit_serial_log = new QTextEdit(groupBox_serial);
        textEdit_serial_log->setObjectName(QString::fromUtf8("textEdit_serial_log"));
        textEdit_serial_log->setGeometry(QRect(20, 40, 500, 240));
        textEdit_serial_log->setReadOnly(true);
        tabWidget->addTab(tab_hardware, QString());

        retranslateUi(Widget);
        QObject::connect(lineEdit_ai_input, SIGNAL(returnPressed()), btn_ai_send, SLOT(click()));

        tabWidget->setCurrentIndex(0);


        QMetaObject::connectSlotsByName(Widget);
    } // setupUi

    void retranslateUi(QWidget *Widget)
    {
        Widget->setWindowTitle(QCoreApplication::translate("Widget", "\350\265\233\345\215\232\346\234\213\345\205\213\346\216\247\345\210\266\345\217\260 - Cyber Control Panel", nullptr));
        label_title->setText(QCoreApplication::translate("Widget", "CYBER CONTROL PANEL", nullptr));
        label_title->setStyleSheet(QCoreApplication::translate("Widget", "color: #ff00ff;", nullptr));
        label_status->setText(QCoreApplication::translate("Widget", "\347\212\266\346\200\201\357\274\232\345\260\261\347\273\252", nullptr));
        label_status->setStyleSheet(QCoreApplication::translate("Widget", "color: #00ff00; background-color: rgba(10, 20, 40, 0.8); padding: 5px; border: 1px solid #00ffff;", nullptr));
        textEdit_ai_chat->setPlaceholderText(QCoreApplication::translate("Widget", "AI\345\257\271\350\257\235\345\260\206\345\234\250\350\277\231\351\207\214\346\230\276\347\244\272...", nullptr));
        lineEdit_ai_input->setPlaceholderText(QCoreApplication::translate("Widget", "\350\276\223\345\205\245\346\202\250\347\232\204\346\266\210\346\201\257... (\346\214\211Enter\345\217\221\351\200\201)", nullptr));
        btn_ai_send->setText(QCoreApplication::translate("Widget", "\345\217\221\351\200\201", nullptr));
        btn_ai_clear->setText(QCoreApplication::translate("Widget", "\346\270\205\347\251\272", nullptr));
        tabWidget->setTabText(tabWidget->indexOf(tab_ai_chat), QCoreApplication::translate("Widget", "\360\237\244\226 AI\350\201\212\345\244\251", nullptr));
        textEdit->setPlaceholderText(QCoreApplication::translate("Widget", "\350\257\255\351\237\263\350\257\206\345\210\253\347\273\223\346\236\234\345\260\206\345\234\250\350\277\231\351\207\214\346\230\276\347\244\272...", nullptr));
        PB_audio_Sel->setText(QCoreApplication::translate("Widget", "\346\214\211\344\270\213\345\275\225\351\237\263", nullptr));
        tabWidget->setTabText(tabWidget->indexOf(tab_voice), QCoreApplication::translate("Widget", "\360\237\216\244 \350\257\255\351\237\263\350\257\206\345\210\253", nullptr));
        groupBox_led->setTitle(QCoreApplication::translate("Widget", "LED \347\201\257\346\216\247\345\210\266", nullptr));
        btn_led_on->setText(QCoreApplication::translate("Widget", "LED \345\205\250\345\274\200", nullptr));
        btn_led_off->setText(QCoreApplication::translate("Widget", "LED \345\205\250\345\205\263", nullptr));
        btn_led_flow->setText(QCoreApplication::translate("Widget", "\346\265\201\346\260\264\347\201\257", nullptr));
        btn_led_breath->setText(QCoreApplication::translate("Widget", "\345\221\274\345\220\270\347\201\257", nullptr));
        pushButton->setText(QCoreApplication::translate("Widget", "LED 0", nullptr));
        pushButton_2->setText(QCoreApplication::translate("Widget", "LED 1", nullptr));
        pushButton_3->setText(QCoreApplication::translate("Widget", "LED 2", nullptr));
        groupBox_music->setTitle(QCoreApplication::translate("Widget", "\351\237\263\344\271\220/\350\234\202\351\270\243\345\231\250\346\216\247\345\210\266", nullptr));
        btn_music_play->setText(QCoreApplication::translate("Widget", "\346\222\255\346\224\276\351\237\263\344\271\220", nullptr));
        btn_music_stop->setText(QCoreApplication::translate("Widget", "\345\201\234\346\255\242\351\237\263\344\271\220", nullptr));
        groupBox_sensor->setTitle(QCoreApplication::translate("Widget", "\344\274\240\346\204\237\345\231\250\346\225\260\346\215\256", nullptr));
        btn_sensor_read->setText(QCoreApplication::translate("Widget", "\350\257\273\345\217\226\344\274\240\346\204\237\345\231\250", nullptr));
        textEdit_sensor->setPlaceholderText(QCoreApplication::translate("Widget", "\344\274\240\346\204\237\345\231\250\346\225\260\346\215\256\345\260\206\345\234\250\350\277\231\351\207\214\346\230\276\347\244\272...", nullptr));
        groupBox_serial->setTitle(QCoreApplication::translate("Widget", "\344\270\262\345\217\243\351\200\232\344\277\241\346\227\245\345\277\227", nullptr));
        textEdit_serial_log->setPlaceholderText(QCoreApplication::translate("Widget", "\344\270\262\345\217\243\351\200\232\344\277\241\350\256\260\345\275\225...", nullptr));
        tabWidget->setTabText(tabWidget->indexOf(tab_hardware), QCoreApplication::translate("Widget", "\342\232\231\357\270\217 \347\241\254\344\273\266\346\216\247\345\210\266", nullptr));
    } // retranslateUi

};

namespace Ui {
    class Widget: public Ui_Widget {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_WIDGET_H
