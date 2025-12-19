#include "serialport.h"
#include <QtSerialPort/QSerialPortInfo>
#include <QDebug>

Serialport::Serialport(QObject *parent) : QObject(parent)
{
    pserial = new QSerialPort;
    //手动设置串口名
    pserial->setPortName("COM5");   //根据自己的串口名写打开的串口
    pserial->setBaudRate(QSerialPort::Baud115200);
    pserial->setDataBits(QSerialPort::Data8);
    pserial->setParity(QSerialPort::NoParity);
    pserial->setFlowControl(QSerialPort::NoFlowControl);
    pserial->setStopBits(QSerialPort::OneStop);

    // 输出当前系统可用的串口列表
    qDebug() << "系统可用串口列表：";
    foreach (const QSerialPortInfo &info, QSerialPortInfo::availablePorts()) {
        qDebug() << "  端口名:" << info.portName()
                 << "  描述:" << info.description()
                 << "  制造商:" << info.manufacturer()
                 << "  系统位置:" << info.systemLocation();
    }
}

void Serialport::openser()
{
    if(!pserial->isOpen())
    {
        pserial->open(QSerialPort::ReadWrite);
    }
}

void Serialport::closeser()
{
    if(pserial->isOpen())
    {
        pserial->close();
    }
}

void Serialport::writetoA9(QString data)
{
    pserial->write(data.toUtf8());
}
