#ifndef SERIALPORT_H
#define SERIALPORT_H

#include <QObject>
#include <QtSerialPort/QSerialPort>

class Serialport : public QObject
{
    Q_OBJECT
public:
    explicit Serialport(QObject *parent = nullptr);

    //自定义成员函数，打开关闭串口，向串口发送指令
    void openser();

    void closeser();

    void writetoA9(QString data);

    QSerialPort *pserial;

signals:

};

#endif // SERIALPORT_H
