#include "../inc/calculator.hh"

/*void Calculator::ReadFromReader(QString& data){
    QTextStream strm(&data);
    strm>>ax>>ay>>az>>gx>>gy>>gz>>mx>>my>>mz;
    Calculator::CalculateOrientation();
}

void Calculator::CalculateOrientation(){
    
    
    
    
    
    QString s = QString("%1 %2 %3 %4 %5 %6 %7 %8 %9")
          .arg(ax).arg(ay).arg(az).arg(gx).arg(gy).arg(gz).arg(mx).arg(my).arg(mz);
    emit CalculatedOrientation(s);
}*/








//=============================================================================================================

#include "../inc/calculator.hh"
#include <QDebug>

Calculator::Calculator(SensorReader* pSReader, QObject* parent) : QObject(parent) {
    m_settings = new RTIMUSettings("RTIMULib");

    m_imu = RTIMU::createIMU(m_settings);

    if(m_imu){
        m_imu->IMUInit();
    }
    else{
        qDebug()<<"RTIMULib: błąd inicjalizacji";
    }
    m_fusion = new RTFusionRTQF();
    m_fusion->setSlerpPower(0.02f);
    connect(pSReader, &SensorReader::ReceivedSensorData, this, &Calculator::ReadFromReader);
}

Calculator::~Calculator() {
    delete m_imu;
    delete m_settings;
    delete m_fusion;
}

void Calculator::ReadFromReader(QString& data) {
    QTextStream strm(&data);
    strm >> ax >> ay >> az >> gx >> gy >> gz >> mx >> my >> mz;
    
    CalculateOrientation();
}

void Calculator::CalculateOrientation() {
    RTIMU_DATA imuData;

    imuData.timestamp = QDateTime::currentMSecsSinceEpoch() * 1000;

    ax *= ACC_SCALE;ay *= ACC_SCALE;az *= ACC_SCALE;
    gx *= GYR_SCALE;gy *= GYR_SCALE;gz *= GYR_SCALE;
    mx *= MAG_SCALE;my *= MAG_SCALE;mz *= MAG_SCALE;
    imuData.accel = RTVector3(ax, ay, az);
    imuData.gyro = RTVector3(gx, gy, gz);
    imuData.compass = RTVector3(mx, my, mz);
    
    imuData.accelValid = true;
    imuData.gyroValid = true;
    imuData.compassValid = true;

    m_fusion->newIMUData(imuData, m_settings);
    


    RTQuaternion q = m_fusion->getFusionQPose();

    RTMatrix4x4 R;
    R.setToIdentity();

    RTFLOAT q0 = q.scalar();
    RTFLOAT q1 = q.x();
    RTFLOAT q2 = q.y();
    RTFLOAT q3 = q.z();
    R.setVal(0, 0, 2.0 * (q0 * q0 + q1 * q1) - 1.0);
    R.setVal(0, 1, 2.0 * (q1 * q2 - q0 * q3));
    R.setVal(0, 2, 2.0 * (q1 * q3 + q0 * q2));

    R.setVal(1, 0, 2.0 * (q1 * q2 + q0 * q3));
    R.setVal(1, 1, 2.0 * (q0 * q0 + q2 * q2) - 1.0);
    R.setVal(1, 2, 2.0 * (q2 * q3 - q0 * q1));

    R.setVal(2, 0, 2.0 * (q1 * q3 - q0 * q2));
    R.setVal(2, 1, 2.0 * (q2 * q3 + q0 * q1));
    R.setVal(2, 2, 2.0 * (q0 * q0 + q3 * q3) - 1.0);

    QMatrix3x3 qR;
    for (int i = 0; i < 3; ++i)
    for (int j = 0; j < 3; ++j)
        qR(i, j) = R.val(i, j);  
    
    emit CalculatedOrientation(qR);
}   