#ifndef SENSORREADER_HH
#define SENSORREADER_HH

#include <QMainWindow>
#include <QSerialPort> 
#include <QLabel>   

class SensorReader : public QWidget{
    Q_OBJECT
    QSerialPort *serial;
    public:
    SensorReader(QWidget* parent = nullptr);
    ~SensorReader();
    bool BeginConnection();
    private slots:
    void ReadSensorData(); 
    signals:
    void ReceivedSensorData(const QString &data); 
};


#endif