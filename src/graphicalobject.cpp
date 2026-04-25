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

void Myszka::SetMatrix(QMatrix3x3& orientation){
   for (int i = 0; i < 2; ++i)
   for (int j = 0; j < 2; ++j)
      matrix(i, j) = orientation(i, j); 
}

void Myszka::ReadOrientation(QMatrix3x3& orientation){
    SetMatrix(orientation);
    this->update();
}