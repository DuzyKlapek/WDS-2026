/**
 * \file main.cpp
 * \brief Główny plik wejściowy aplikacji.
 * * Plik ten definiuje klasę OknoAplikacji oraz zawiera funkcję main, 
 * która inicjalizuje pętlę zdarzeń Qt i wyświetla interfejs użytkownika.
 */

#include <QApplication>
#include <QMainWindow>
#include "../inc/oknomanipulatora.hh"
#include "../inc/graphicalobject.hh"

/**
 * \brief Główne okno systemowe typu QMainWindow.
 * * Klasa ta stanowi ramę dla całej aplikacji. Jej głównym zadaniem jest 
 * osadzenie widgetu \ref OknoManipulatora jako centralnego elementu widoku
 * oraz zdefiniowanie początkowego rozmiaru okna.
 */
class OknoAplikacji : public QMainWindow {
public:
    /**
     * \brief Konstruktor okna aplikacji.
     * \param[in] parent - wskaźnik na rodzica (domyślnie nullptr).
     * \details Tworzy nowy obiekt \ref OknoManipulatora i ustawia go jako 
     * centralny widget za pomocą metody setCentralWidget().
     */
    OknoAplikacji(QWidget* parent = nullptr) : QMainWindow(parent) {
        setCentralWidget(new OknoManipulatora);
        resize(330, 120);
    }
};

/**
 * \brief Główna funkcja programu.
 * * \param[in] argc - liczba argumentów linii poleceń.
 * \param[in] argv - tablica argumentów linii poleceń.
 * \return Kod wyjścia aplikacji (0 w przypadku sukcesu).
 * * \details Inicjalizuje obiekt QApplication, tworzy główne \ref OknoAplikacji, 
 * wyświetla je na ekranie i uruchamia pętlę zdarzeń Qt (app.exec()).
 */
int main(int argc, char *argv[])
{
    QApplication app(argc, argv);
    OknoAplikacji okno;
    okno.show();
    return app.exec();
}