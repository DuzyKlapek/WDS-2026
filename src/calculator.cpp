#include "../inc/calculator.hh"
#include <QDebug>

Calculator::Calculator(SensorReader* pSReader, QObject* parent): QObject(parent) {
    m_settings = new RTIMUSettings("RTIMULib");
    m_fusion = new RTFusionRTQF();
    m_fusion->setSlerpPower(0.02f);
    connect(pSReader, &SensorReader::ReceivedSensorData, this, &Calculator::ReadFromReader);
}

Calculator::~Calculator() {
    delete m_settings;
    delete m_fusion;
}

void Calculator::ReadFromReader(QString& data) {
    QTextStream strm(&data);
    QVector3D raw_acc;
    QVector3D raw_gyro;
    QVector3D raw_mag;
    strm >> is_moving >> raw_acc >> raw_gyro >> raw_mag;
    
    CalculateOrientation(raw_acc, raw_gyro, raw_mag);
}

void Calculator::CalculateOrientation(QVector3D raw_acc,QVector3D raw_gyro,QVector3D raw_mag) {

    RTIMU_DATA imuData;

    imuData.timestamp = QDateTime::currentMSecsSinceEpoch() * 1000;

    raw_acc *= ACC_SCALE;
    raw_gyro *= GYR_SCALE;
    raw_mag *= MAG_SCALE;
    imuData.accel = RTVector3(raw_acc[0], raw_acc[1], raw_acc[2]);
    imuData.gyro = RTVector3(raw_gyro[0], raw_gyro[1], raw_gyro[2]);
    imuData.compass = RTVector3(raw_mag[0], raw_mag[1], raw_mag[2]);
    
    imuData.accelValid = true;
    imuData.gyroValid = true;
    imuData.compassValid = true;

    m_fusion->newIMUData(imuData, m_settings);
    

    RTQuaternion q = m_fusion->getFusionQPose();

    RTMatrix4x4 RTIMU_matrix;
    RTIMU_matrix.setToIdentity();

    RTFLOAT q0 = q.scalar();
    RTFLOAT q1 = q.x();
    RTFLOAT q2 = q.y();
    RTFLOAT q3 = q.z();
    RTIMU_matrix.setVal(0, 0, 2.0 * (q0 * q0 + q1 * q1) - 1.0);
    RTIMU_matrix.setVal(0, 1, 2.0 * (q1 * q2 - q0 * q3));
    RTIMU_matrix.setVal(0, 2, 2.0 * (q1 * q3 + q0 * q2));

    RTIMU_matrix.setVal(1, 0, 2.0 * (q1 * q2 + q0 * q3));
    RTIMU_matrix.setVal(1, 1, 2.0 * (q0 * q0 + q2 * q2) - 1.0);
    RTIMU_matrix.setVal(1, 2, 2.0 * (q2 * q3 - q0 * q1));

    RTIMU_matrix.setVal(2, 0, 2.0 * (q1 * q3 - q0 * q2));
    RTIMU_matrix.setVal(2, 1, 2.0 * (q2 * q3 + q0 * q1));
    RTIMU_matrix.setVal(2, 2, 2.0 * (q0 * q0 + q3 * q3) - 1.0);

    for (int i = 0; i < 2; ++i){
    for (int j = 0; j < 2; ++j){
        transform_matrix(i, j) = RTIMU_matrix.val(i, j);
    }
    }
        

    CalculateTranslation(raw_acc, raw_gyro, raw_mag,RTIMU_matrix);
    emit CalculatedOrientation(transform_matrix);
}

void Calculator::CalculateTranslation(QVector3D raw_acc,QVector3D raw_gyro,QVector3D raw_mag, RTMatrix4x4 RTIMU_matrix) {
    static qint64 lastTimestamp = 0;
    qint64 currentTimestamp = QDateTime::currentMSecsSinceEpoch();
    float dt = (currentTimestamp - lastTimestamp) / 1000.0f; 
    lastTimestamp = currentTimestamp;
    filtered_acc = LPFconst * (raw_acc) + (1-LPFconst) * filtered_acc;
    if (dt <= 0 || dt > 0.5) return;

    if (!is_moving) {
        velocity.setX(0.0f);
        velocity.setY(0.0f);
        velocity.setZ(0.0f);
    } 
    else {
        float gravX = RTIMU_matrix.val(2, 0);
        float gravY = RTIMU_matrix.val(2, 1);
        float gravZ = RTIMU_matrix.val(2, 2);
        QVector3D ext_acc;
        
        ext_acc[0] = filtered_acc[0] - gravX; 
        ext_acc[1] = filtered_acc[1] - gravY;
        ext_acc[2] = filtered_acc[2] - gravZ;
        qDebug()<<"ext_acc" << ext_acc;
        ext_acc = transform_matrix.map(ext_acc);
        qDebug()<<"ext_acc" << ext_acc;
        velocity.setX(velocity.x() + (ext_acc[0]) * 9.81f * dt);
        velocity.setY(velocity.y() + (ext_acc[1])  * 9.81f * dt);
        velocity.setZ(velocity.z() + (ext_acc[2])  * 9.81f * dt);

        translation.setX(translation.x() + velocity.x() * dt);
        translation.setY(translation.y() + velocity.y() * dt);
        qDebug()<<"velocity"<<velocity;
        //qDebug()<<"raw acc: "<<raw_acc;
    }

    //qDebug() << RTIMU_matrix;
    //qDebug() << "Pos X:" << translation.x() << "Vel X:" << velocity.x();
    transform_matrix(2, 0) = translation.x()*TransScale;
    transform_matrix(2, 1) = -translation.y()*TransScale;
    //qDebug()<<transform_matrix;
}