#ifndef MAINWINDOW_HH
#define MAINWINDOW_HH

#include <QMainWindow>
#include <QSerialPort> 
#include <QLabel>      

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();
private slots:
    void DisplaySensorData(const QString& data); 

private:
    QSerialPort *serial;
    QLabel *sensorLabel;  
};

#endif