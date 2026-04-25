#ifndef SENSORREADER_HH
#define SENSORREADER_HH

#include <QMainWindow>
#include <QSerialPort> 
#include <QLabel>  
#include <zlib.h>

class SensorReader : public QWidget{
    Q_OBJECT
    QSerialPort *serial;
    bool Check_CRC(QString& data,QString& crc);
    bool ParseData(QString& data);
    public:
    SensorReader(QWidget* parent = nullptr);
    ~SensorReader();
    bool BeginConnection();
    public slots:
    void ReadSensorData(); 
    signals:
    void ReceivedSensorData(QString &data); 
};


#endif