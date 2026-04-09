#include "../inc/mainwindow.hh"
#include "../inc/sensorreader.hh"
#include <QDebug>
#include <QFont>
#include <iostream>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
{
    setWindowTitle("Monitor Macierzy Rotacji");
    resize(600, 400);

    sensorLabel = new QLabel("Oczekiwanie na dane", this);
    sensorLabel->setAlignment(Qt::AlignCenter);
    
    QFont font = sensorLabel->font();
    font.setPointSize(18);
    font.setBold(true);
    sensorLabel->setFont(font);

    setCentralWidget(sensorLabel);
    SensorReader* pSReader = new SensorReader(this);
    if(!pSReader->BeginConnection()){
        std::cerr<<"Błąd otwierania połączenia szeregowego"<<std::endl;
    }
    else{
        
        connect(pSReader, &SensorReader::ReceivedSensorData ,this, &MainWindow::DisplaySensorData);
    }
    
}

void MainWindow::DisplaySensorData(const QString &data)
{
    // Ustawiamy tekst w labelu
    sensorLabel->setText(data);
    qDebug() << "Slot odebrał:" << data;
}

MainWindow::~MainWindow()
{
}
