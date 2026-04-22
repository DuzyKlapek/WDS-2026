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

bool SensorReader::Check_CRC(QString& data, QString& data_to_send){
        data_to_send = data.left(data.length() - 8).trimmed();
        QString crc = data.right(8);
        QByteArray dataBytes = data_to_send.toUtf8();
        unsigned long calculatedCrc = crc32(0L, Z_NULL, 0);
        calculatedCrc = crc32(calculatedCrc, (const Bytef*)dataBytes.data(), dataBytes.length());
        bool ok;
        unsigned int receivedCrc = crc.toUInt(&ok, 16);
        if(!ok) return false;
        return receivedCrc == calculatedCrc; 
}   

void SensorReader::ReadSensorData(){
    QByteArray data = serial->readAll(); 
    if(data.isEmpty()) return;
    
    QString sensorValue = QString::fromUtf8(data).trimmed();
    QString data_to_send;
    if(Check_CRC(sensorValue,data_to_send)) emit ReceivedSensorData(data_to_send);
    else qDebug () << "Błąd przesyłania danych";
    qDebug() << "RAW DATA:" << data;
}

bool SensorReader::BeginConnection(){
    if (serial->open(QIODevice::ReadOnly)) {
        serial->setDataTerminalReady(true); 
        return true;
    }
    return false;
}
