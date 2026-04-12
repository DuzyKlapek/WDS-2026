#include "../inc/sensorreader.hh"
#include <iostream>
/*
Prawdopodobnie chcemy wszystkie parametry brać jako argumenty wywołania konstruktora
*/

SensorReader::SensorReader(QWidget* parent){
    this->setParent(parent);
    serial = new QSerialPort(this);
    serial->setPortName("/dev/ttyACM0");
    serial->setBaudRate(QSerialPort::Baud115200);
    serial->setDataBits(QSerialPort::Data8);
    serial->setParity(QSerialPort::NoParity);
    serial->setStopBits(QSerialPort::OneStop);
    serial->setFlowControl(QSerialPort::NoFlowControl);
    connect(serial,&QSerialPort::readyRead,this,&SensorReader::ReadSensorData);
}


SensorReader::~SensorReader(){
     if (serial->isOpen()) {
        std::cout<<"Zamknięto połączenie"<<std::endl;
        serial->close();
    }
}



void SensorReader::ReadSensorData(){
    QByteArray data = serial->readAll(); 
    
    if (!data.isEmpty()) {
        QString sensorValue = QString::fromUtf8(data);
        emit ReceivedSensorData(sensorValue);
        qDebug() << "RAW DATA:" << data;
    }
}

bool SensorReader::BeginConnection(){
    if (serial->open(QIODevice::ReadOnly)) {
        serial->setDataTerminalReady(true); 
        return true;
    }
    return false;
}
