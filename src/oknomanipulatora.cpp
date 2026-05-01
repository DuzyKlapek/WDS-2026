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
    SensorReader* pSReader = new SensorReader(this);
    Calculator* pCalculator = new Calculator(pSReader,this);
    myszka = new Myszka(pCalculator,this);
    
    wWZarzadca->addWidget(myszka);
    pSReader->BeginConnection();
}

OknoManipulatora::~OknoManipulatora()
{
}
