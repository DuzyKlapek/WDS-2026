#include "../inc/graphicalobject.hh"



void Myszka::paintEvent(QPaintEvent *event) {
    QPainter painter(this);
    //painter.fillRect(rect(), Qt::white);
    painter.setRenderHint(QPainter::Antialiasing);
    painter.translate(width() / 2.0, height() / 2.0);
    QTransform transform(
        matrix(0,0), matrix(0,1), matrix(0,2),
        matrix(1,0), matrix(1,1), matrix(1,2),
        matrix(2,0), matrix(2,1), matrix(2,2)
    );

    painter.setTransform(transform, true);
    painter.setBrush(Qt::red);
    double side = qMin(width(), height()) * 0.6;
    painter.drawRect(-side / 2.0, -side / 2.0, side, side); // lol??????
}

void Myszka::SetMatrix(QString& data){
    QTextStream data_stream(&data);
    double values[12];
    for (double &value: values){ //dziwne? czemu nie bezpośrednio do values?
        data_stream >> value;
    }
    
    matrix(0,0) = values[0];
    matrix(0,1) = values[3]; 
    matrix(1,0) = values[1];
    matrix(1,1) = values[4];

    
    matrix(2,0) = TransScale * values[9]; 
    matrix(2,1) = - TransScale * values[10];
    matrix(2,2) = 1.0; 
    matrix(0,2) = 0.0;
    matrix(1,2) = 0.0;
}

void Myszka::ReadFromReader(QString& data){
    SetMatrix(data);
    this->update();
}