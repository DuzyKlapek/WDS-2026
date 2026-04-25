#ifndef GRAPHICALOBJECT_HH
#define GRAPHICALOBJECT_HH

#include <QWidget>
#include <QPainter>
#include <QGenericMatrix>
#include <iostream>
#include <QTextStream>
#include "calculator.hh"


#define TransScale 1000 
typedef QGenericMatrix<3, 3, float> TransformMatrix2D;

class Myszka: public QWidget{
    Q_OBJECT
    TransformMatrix2D matrix;
    private:
    void SetMatrix(QMatrix3x3& orientation);
    public:
    Myszka(Calculator* calc,QWidget* parent=nullptr) {this->setParent(parent);
                                    float values[] = {1.0,0.0,0.0,0.0,1.0,0.0,0.0,0.0,1.0};
                                    matrix = TransformMatrix2D(values);
                                    connect(calc, &Calculator::CalculatedOrientation, this, &Myszka::ReadOrientation);
                                    /*setAttribute(Qt::WA_OpaquePaintEvent); 
                                    setAttribute(Qt::WA_NoSystemBackground);*/ };
    TransformMatrix2D GetMatrix() const{
        return matrix;
    };
    protected:
    virtual void paintEvent(QPaintEvent *event) override;
    private slots: //czemu ten jest publiczny?
    void ReadOrientation(QMatrix3x3& orientation);
};


inline std::ostream& operator <<(std::ostream& ostr,const TransformMatrix2D& matrix){
    return ostr<<matrix(0,0)<<", "<<matrix(0,1)<<", "<<matrix(0,2)<<std::endl<<matrix(1,0)<<", "<<matrix(1,1)<<", "<<matrix(1,2)<<std::endl<<matrix(2,0)<<", "<<matrix(2,1)<<", "<<matrix(2,2)<<std::endl;
}

#endif