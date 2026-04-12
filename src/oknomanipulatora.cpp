#include "../inc/oknomanipulatora.hh"
#include "../inc/sensorreader.hh"
#include "../inc/graphicalobject.hh"
#include <QDebug>
#include <QFont>
#include <iostream>
#include <QLayout>
#include <QPushButton>

OknoManipulatora::OknoManipulatora(QWidget *parent)
    : QWidget(parent)
{
    QHBoxLayout *wWZarzadca = new QHBoxLayout(this);
    /*sensorLabel = new QLabel("Oczekiwanie na dane", this); // zmieni się na tworzenie myszki
    sensorLabel->setAlignment(Qt::AlignCenter);
    
    QFont font = sensorLabel->font();
    font.setPointSize(18);
    font.setBold(true);
    sensorLabel->setFont(font);*/
    
    myszka = new Myszka(this);
    //wWZarzadca->addWidget(sensorLabel);
    wWZarzadca->addWidget(myszka);
    SensorReader* pSReader = new SensorReader(this);
    while(!pSReader->BeginConnection()){
        std::cerr<<"Oczekiwanie..."<<std::endl;
        //sleep?
    }  
    connect(pSReader, &SensorReader::ReceivedSensorData ,this, &OknoManipulatora::DisplaySensorData);
    connect(pSReader,&SensorReader::ReceivedSensorData,myszka,&Myszka::ReadFromReader);
}

void OknoManipulatora::DisplaySensorData(QString &data)
{
    // Ustawiamy tekst w labelu
    //sensorLabel->setText(data); //zmieni się na myszka.rotate()
    std::cout<<myszka->GetMatrix();
}

OknoManipulatora::~OknoManipulatora()
{
}
