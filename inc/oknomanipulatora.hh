#ifndef OknoManipulatora_HH
#define OknoManipulatora_HH
#include <QSerialPort> 
#include <QLabel>      
#include "graphicalobject.hh"
class OknoManipulatora : public QWidget
{
    Q_OBJECT

public:
    OknoManipulatora(QWidget *parent = nullptr);
    ~OknoManipulatora();
private slots:
    void DisplaySensorData(QString& data); 

private:
    QSerialPort *serial;
    QLabel *sensorLabel;  
    Myszka *myszka;
    
};

#endif