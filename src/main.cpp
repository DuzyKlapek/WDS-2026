#include <QApplication>
#include <QMainWindow>
#include "../inc/oknomanipulatora.hh"
#include "../inc/graphicalobject.hh"



class OknoAplikacji : public QMainWindow{
    public:
    OknoAplikacji(QWidget* parent=nullptr): QMainWindow(parent){
        setCentralWidget(new OknoManipulatora);
        resize(330,120);
    }
};

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);
    OknoAplikacji okno;
    okno.show();
    return app.exec();
}