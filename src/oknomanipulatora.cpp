#include "../inc/oknomanipulatora.hh"
#include "../inc/sensorreader.hh"
#include "../inc/graphicalobject.hh"
#include "../inc/calculator.hh"
#include <QDebug>
#include <QFont>
#include <iostream>
#include <QLayout>
#include <QPushButton>

OknoManipulatora::OknoManipulatora(QWidget *parent)
    : QWidget(parent)
{
    QHBoxLayout *wWZarzadca = new QHBoxLayout(this);
    //sensorLabel = new QLabel("Oczekiwanie na dane", this); // zmieni się na tworzenie myszki
    //sensorLabel->setAlignment(Qt::AlignCenter);
    
    /*QFont font = sensorLabel->font();
    font.setPointSize(18);
    font.setBold(true);
    sensorLabel->setFont(font);*/
    
    
    
    //wWZarzadca->addWidget(sensorLabel);
    
    SensorReader* pSReader = new SensorReader(this);
    Calculator* pCalculator = new Calculator(pSReader,this);
    myszka = new Myszka(pCalculator,this);
    
    wWZarzadca->addWidget(myszka);
    while(!pSReader->BeginConnection()){
        std::cerr<<"Oczekiwanie..."<<std::endl;
        //sleep?
    } 

}

void OknoManipulatora::DisplaySensorData(QString &data)
{
    // Ustawiamy tekst w labelu
    //sensorLabel->setText(data);//zmieni się na myszka.rotate()
    this->update();
    //std::cout<<myszka->GetMatrix();
}

OknoManipulatora::~OknoManipulatora()
{
}
