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

bool SensorReader::Check_CRC(QString& data,QString& crc){ 
        QByteArray dataBytes = data.toUtf8();
        unsigned long calculatedCrc = crc32(0L, Z_NULL, 0);
        calculatedCrc = crc32(calculatedCrc, (const Bytef*)dataBytes.data(), dataBytes.length());
        bool ok;
        unsigned int receivedCrc = crc.toUInt(&ok, 16);
        if(!ok) return false;
        return receivedCrc == calculatedCrc; 
}   

bool SensorReader::ParseData(QString& QSdata){
    if (!QSdata.startsWith('X')) return false;
    QSdata.remove(0,2);
    QString crc = QSdata.right(8);
    QSdata.chop(9);
    if(!Check_CRC(QSdata,crc)) return false;
    return true;
}

void SensorReader::ReadSensorData(){
    QByteArray data = serial->readAll();
    QString QSdata = QString::fromUtf8(data).trimmed();
    if(ParseData(QSdata)) {qDebug()<<QSdata; emit ReceivedSensorData(QSdata);}
}

bool SensorReader::BeginConnection(){
    if (serial->open(QIODevice::ReadOnly)) {
        serial->setDataTerminalReady(true); 
        return true;
    }
    return false;
}
