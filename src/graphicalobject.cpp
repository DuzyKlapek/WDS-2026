#include "../inc/graphicalobject.hh"


Myszka::Myszka(Calculator* calc ,QWidget* parent){
        this->setParent(parent);
        float values[] = {1.0, 0.0, 0.0, 0.0, 1.0, 0.0, 0.0, 0.0, 1.0};
        matrix = TransformMatrix2D(values);
        connect(calc, &Calculator::CalculatedOrientation, this, &Myszka::ReadOrientation);
    }

void Myszka::paintEvent(QPaintEvent *event) {
    QPainter painter(this);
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
    painter.drawRect(-side / 2.0, -side / 2.0, side, side); 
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