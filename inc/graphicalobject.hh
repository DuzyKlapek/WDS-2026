#ifndef GRAPHICALOBJECT_HH
#define GRAPHICALOBJECT_HH

/*! 
    \file 
    \brief Definicja klasy Myszka (obiekt graficzny)

    Plik zawiera definicję klasy Myszka, która pełni rolę tymczasowej wizualizacji 
    manipulatora. Klasa ta jest odpowiedzialna za renderowanie obiektu graficznego 
    na podstawie przeliczonej macierzy orientacji z \ref Calculator.
*/

#include <QWidget>
#include <QPainter>
#include <QGenericMatrix>
#include <iostream>
#include <QTextStream>
#include "calculator.hh"

/*! Przeskalowanie wartości translacji dla celów wizualizacji */
#define TransScale 1000 

/*! Definicja typu macierzy transformacji 2D (3x3 float) */
typedef QGenericMatrix<3, 3, float> TransformMatrix2D;

/*!
    \brief Klasa odpowiadająca za graficzną reprezentację orientacji obiektu.

    Myszka jest widgetem, który subskrybuje sygnały z klasy \ref Calculator. 
    Otrzymaną macierz orientacji 3D rzutuje na transformacje 2D (rotacja i translacja), 
    które są następnie rysowane w metodzie \ref paintEvent.
*/
class Myszka: public QWidget {
    Q_OBJECT

    /*! Macierz transformacji widoku (rotacje, skale i przesunięcia 2D) */
    TransformMatrix2D matrix;

private:
    /*! 
    \brief Aktualizuje wewnętrzną macierz transformacji.
    \param[in] orientation - macierz orientacji 3D przekazana z kalkulatora.
    */
    void SetMatrix(QMatrix3x3& orientation);

public:
    /*! 
    \brief Konstruktor obiektu graficznego.
    \param[in] calc - wskaźnik na \ref Calculator, z którego pobierane są dane.
    \param[in] parent - wskaźnik na widget nadrzędny.
    \details Inicjalizuje macierz jako jednostkową i łączy sygnał 
    \ref Calculator::CalculatedOrientation ze slotem \ref ReadOrientation.
    */
    Myszka(Calculator* calc, QWidget* parent = nullptr);

    /*! 
    \brief Zwraca aktualną macierz transformacji obiektu.
    \return Kopia obiektu TransformMatrix2D.
    */
    const TransformMatrix2D& GetMatrix() const {
        return matrix;
    }

protected:
    /*! 
    \brief Przeciążona metoda odpowiedzialna za rysowanie widgetu.
    \param[in] event - zdarzenie rysowania.
    \details Wykorzystuje QPainter do narysowania kształtu obiektu z uwzględnieniem 
    wartości przechowywanych w \ref matrix.
    */
    virtual void paintEvent(QPaintEvent *event) override;

private slots:
    /*! 
    \brief Slot odbierający nową orientację.
    \param[in] orientation - referencja do nowej macierzy orientacji 3D.
    \details Wywołuje \ref SetMatrix oraz wymusza odświeżenie widgetu (update).
    */
    void ReadOrientation(QMatrix3x3& orientation);
};

/*! 
    \brief Przeciążenie operatora strumieniowego dla macierzy transformacji.
    \param[in,out] ostr - strumień wyjściowy.
    \param[in] matrix - macierz do wypisania.
    \return Referencja do strumienia wyjściowego.
*/
inline std::ostream& operator <<(std::ostream& ostr, const TransformMatrix2D& matrix) {
    return ostr << matrix(0,0) << ", " << matrix(0,1) << ", " << matrix(0,2) << std::endl
               << matrix(1,0) << ", " << matrix(1,1) << ", " << matrix(1,2) << std::endl
               << matrix(2,0) << ", " << matrix(2,1) << ", " << matrix(2,2) << std::endl;
}

#endif