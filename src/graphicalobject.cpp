#include "../inc/graphicalobject.hh"


Myszka::Myszka(Calculator* calc ,QWidget* parent){
        this->setParent(parent);
        float values[] = {1.0, 0.0, 0.0, 0.0, 1.0, 0.0, 0.0, 0.0, 1.0};
        matrix = TransformMatrix2D(values);
        connect(calc, &Calculator::CalculatedOrientation, this, &Myszka::ReadOrientation);
    }

void Myszka::paintEvent(QPaintEvent *event) {
    QPainter painter(this);
    double side = qMin(width(), height()) * 0.6;
    painter.setRenderHint(QPainter::Antialiasing);
    painter.translate(width() / 2.0, height() / 2.0);
    QTransform transform(
        matrix(0,0), matrix(0,1), matrix(0,2),
        matrix(1,0), matrix(1,1), matrix(1,2),
        matrix(2,0), matrix(2,1), matrix(2,2)
    );
    painter.drawLine(0,0,150,0);
    painter.drawLine(150,0,140,10);
    painter.drawText(120,15,"X");
    painter.drawLine(0,0,0,-150);
    painter.drawLine(0,-150,10,-140);
    painter.drawText(10,-130,"Y");
    painter.setTransform(transform, true);
    painter.drawLine(0,0,150,0);
    painter.drawLine(150,0,140,10);
    painter.drawText(120,15,"X");
    painter.drawLine(0,0,0,-150);
    painter.drawLine(0,-150,10,-140);
    painter.drawText(10,-130,"Y");
    painter.setBrush(Qt::red);
    painter.drawRect(-100 / 2.0, -100 / 2.0, 100, 100); 
}

void Myszka::SetMatrix(QMatrix4x4& orientation){
   for (int i = 0; i < 3; ++i)
   for (int j = 0; j < 3; ++j)
      matrix(i, j) = orientation(i, j); 
}

void Myszka::ReadOrientation(QMatrix4x4& orientation){
    SetMatrix(orientation);
    //qDebug()<<matrix;
    //qDebug()<<orientation;
    this->update();
}