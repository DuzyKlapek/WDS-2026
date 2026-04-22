#ifndef GRAPHICALOBJECT_HH
#define GRAPHICALOBJECT_HH

#include <QWidget>
#include <QPainter>
#include <QGenericMatrix>
#include <iostream>
#include <QTextStream>


#define TransScale 1000 
typedef QGenericMatrix<3, 3, double> TransformMatrix2D;

class Myszka: public QWidget{
    Q_OBJECT
    TransformMatrix2D matrix;
    private:
    void SetMatrix(QString& data);
    public:
    Myszka(QWidget* parent=nullptr) {this->setParent(parent);
                                    double values[] = {1.0,0.0,0.0,0.0,1.0,0.0,0.0,0.0,1.0};
                                    matrix = TransformMatrix2D(values);
                                    /*setAttribute(Qt::WA_OpaquePaintEvent); 
                                    setAttribute(Qt::WA_NoSystemBackground);*/ };
    TransformMatrix2D GetMatrix() const{
        return matrix;
    };
    protected:
    virtual void paintEvent(QPaintEvent *event) override;
    public slots:
    void ReadFromReader(QString& data);
};


inline std::ostream& operator <<(std::ostream& ostr,const TransformMatrix2D& matrix){
    return ostr<<matrix(0,0)<<", "<<matrix(0,1)<<", "<<matrix(0,2)<<std::endl<<matrix(1,0)<<", "<<matrix(1,1)<<", "<<matrix(1,2)<<std::endl<<matrix(2,0)<<", "<<matrix(2,1)<<", "<<matrix(2,2)<<std::endl;
}

#endif