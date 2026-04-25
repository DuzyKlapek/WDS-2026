#ifndef CALCULATOR_HH
#define CALCULATOR_HH

#include <QDateTime>
#include <QWidget>
#include <QPainter>
#include <QGenericMatrix>
#include <iostream>
#include <QTextStream>
#include <RTIMULib.h>
#include <RTMath.h>
#include"sensorreader.hh"
#include "RTFusionRTQF.h"

#define ACC_SCALE 9.81f/16384.0f
#define GYR_SCALE (M_PI/180.0f)/131.072f
#define MAG_SCALE 0.065f

class Calculator: public QObject{
    Q_OBJECT
    float ax,ay,az;
    float gx,gy,gz;
    float mx,my,mz;
    RTIMUSettings *m_settings;
    RTIMU *m_imu;
    RTFusionRTQF *m_fusion;
    public:
    Calculator(SensorReader* pSReader,QObject* parent =nullptr);
    ~Calculator();
    void CalculateOrientation();
    public slots:
        void ReadFromReader(QString& data);
    signals:
        void CalculatedOrientation(QMatrix3x3& orientation);
};




#endif