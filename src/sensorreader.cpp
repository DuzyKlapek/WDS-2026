#include "../inc/sensorreader.hh"
#include <iostream>
/*
Prawdopodobnie chcemy wszystkie parametry brać jako argumenty wywołania konstruktora
*/

SensorReader::SensorReader(QWidget* parent){
    this->setParent(parent);
    reconnectTimer = new QTimer(this);
    watchdogTimer = new QTimer(this);
    watchdogTimer->start(1000);
    serial = new QSerialPort(this);
    serial->setBaudRate(QSerialPort::Baud115200);
    serial->setDataBits(QSerialPort::Data8);
    serial->setParity(QSerialPort::NoParity);
    serial->setStopBits(QSerialPort::OneStop);
    serial->setFlowControl(QSerialPort::NoFlowControl);
    connect(serial,&QSerialPort::readyRead,this,&SensorReader::ReadSensorData);
    connect(serial, &QSerialPort::errorOccurred, this, &SensorReader::HandleError);
    connect(reconnectTimer, &QTimer::timeout, this, &SensorReader::TryReconnect);
    connect(watchdogTimer,&QTimer::timeout,this,&SensorReader::CheckConnection);
}


SensorReader::~SensorReader(){
     if (serial->isOpen()) {
        std::cout<<"Closed connection"<<std::endl;
        serial->close();
    }
}
uint8_t SensorReader::compute_crc8(const QByteArray &data) {
    uint8_t crc = 0x00;
    for (int i = 0; i < data.size(); ++i) {
        crc ^= static_cast<uint8_t>(data.at(i));
        for (int j = 0; j < 8; ++j) {
            if (crc & 0x80) {
                crc = (crc << 1) ^ 0x07;
            } else {
                crc <<= 1;
            }
        }
    }
    return crc;
}

bool SensorReader::Check_CRC(QString& data,QString& crc){ 
        QByteArray dataBytes = data.toUtf8();
        uint8_t calculatedCrc = compute_crc8(dataBytes);
        bool ok;
        uint8_t receivedCrc = crc.toUInt(&ok, 16);
        if(!ok) return false;
        return receivedCrc == calculatedCrc; 
}   

bool SensorReader::ParseData(QString& QSdata){
    if (!QSdata.startsWith('X')) return false;
    QSdata.remove(0,2);
    QString crc = QSdata.right(2);
    QSdata.chop(3);
    if(!Check_CRC(QSdata,crc)) return false;
    return true;
}

void SensorReader::ReadSensorData(){
    QByteArray data = serial->readAll();
    QString QSdata = QString::fromUtf8(data).trimmed();
    if(ParseData(QSdata)) {/*qDebug()<<QSdata*/; emit ReceivedSensorData(QSdata);}
}

bool SensorReader::BeginConnection() {
    const uint16_t myVendorID = 0x2e8a;  
    const uint16_t myProductID = 0x0005; 

    QString foundPortName = "";

    for (const QSerialPortInfo &info : QSerialPortInfo::availablePorts()) {
        if (info.hasVendorIdentifier() && info.hasProductIdentifier()) {
            if (info.vendorIdentifier() == myVendorID && 
                info.productIdentifier() == myProductID) {
                foundPortName = info.portName();
                break;
            }
        }
    }

    if (foundPortName.isEmpty()) {
        return false; 
    }

    serial->setPortName(foundPortName); 

    if (serial->open(QIODevice::ReadOnly)) {
        serial->setDataTerminalReady(true);
        qDebug() << "Connected with port: " << foundPortName;
        return true;
    }
    return false;
}

void SensorReader::HandleError(QSerialPort::SerialPortError error){
   if (error == QSerialPort::ResourceError || error == QSerialPort::PermissionError) {
        if (serial->isOpen()) {
            serial->close();
        }
        if (!reconnectTimer->isActive()) { 
            qDebug() << "Device disconnected";
            reconnectTimer->start(1000);
        }
    }
}
void SensorReader::TryReconnect() {
    serial->clearError();
    qDebug() << "Reconnect attempt...";
    if (BeginConnection()) { 
        qDebug() << "Reconnect succesful";
        reconnectTimer->stop();
    }
}

void SensorReader::CheckConnection(){
    if (serial->isOpen()) {
        QSerialPortInfo info(serial->portName());
        
        if (info.isNull() ) {
            qDebug() << "Watchdog: ghost port";
            HandleError(QSerialPort::ResourceError);
        }
    }
    else{
        qDebug() << "Watchdog: serial connection closed";
        HandleError(QSerialPort::ResourceError);
    }
}