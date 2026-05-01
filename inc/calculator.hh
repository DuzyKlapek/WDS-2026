#ifndef CALCULATOR_HH
#define CALCULATOR_HH

/*!
* \file
* \brief Definicja klasy Calculator
*
* Plik zawiera definicję klasy Calculator, która
* wykorzystuje otrzymane z czujnika dane  
* do wyznaczania orientacji oraz przemieszczenia obiektu wirtualnego.
*/




#include <QDateTime>
#include <QWidget>
#include <QPainter>
#include <QGenericMatrix>
#include <iostream>
#include <QTextStream>
#include <RTIMULib.h>
#include <RTMath.h>
#include"sensorreader.hh"
#include "RTFusionRTQF.h"

#define ACC_SCALE 9.81f/4096.0f
#define GYR_SCALE (M_PI/180.0f)/(131.072f)
#define MAG_SCALE 0.015f

/*!
* \brief Na podstawie danych z czujnika wyznacza orientację oraz przemieszczenie obiektu
* 
* Klasa ta otrzymuje dane z czujnika od \ref SensorReader 
* i wykorzystuje w metodzie \ref CalculateOrientation() do wyznaczania orientacji
*/


class Calculator: public QObject{
    Q_OBJECT
    /*! Surowe dane z akcelerometru w osiach lokalnych czujnika X, Y i Z*/
    float ax,ay,az;
    /*! Surowe dane z żyroskopu w osiach lokalnych czujnika X, Y i Z*/
    float gx,gy,gz;
    /*! Surowe dane z magnetometru w osiach lokalnych czujnika X, Y i Z*/
    float mx,my,mz;
    /*! Stan przycisku 1/0 - wciśnięty/nie wciśnięty*/
    int is_moving;
    /*! Wskaźnik na zmienną potrzebną do poprawnego działania biblioteki RTIMULib*/
    RTIMUSettings *m_settings;
    /*! Wskaźnik na zmienną potrzebną do poprawnego działania biblioteki RTIMULib*/
    RTFusionRTQF *m_fusion;
    public:
    /*! \brief Inicjalizuje połączenie między \ref SensorReader a Calculator oraz ustawia zmienne biblioteki RTIMULib

        Połączenie między \ref SensorReader a Calculator realizowane jest za pomocą mechanizmu sygnałów i slotów z użyciem metody
        \code
        connect(pSReader, &SensorReader::ReceivedSensorData, this, &Calculator::ReadFromReader);
        \endcode
        \param[in] pSReader - wskaźnik na \ref SensorReader 
        \param[in] parent - wskaźnik na rodzica QObject
    */
    Calculator(SensorReader* pSReader,QObject* parent =nullptr);
    /*! Zwalnia miejsce zajmowane przez wskaźniki na zmienne potrzebne do działania RTIMULib*/
    ~Calculator();
    /*! \brief Wyznacza orientację i emituje sygnał \ref CalulatedOrientation

        Metoda przetwarza dane z akcelerometru, magnetometru i żyroskopu przy użyciu 
        algorytmu fuzji, a następnie emituje wynik poprzez sygnał \ref CalculatedOrientation.
    */
    void CalculateOrientation();
    private slots:
    /*! 
        \brief Slot obsługujący surowe dane tekstowe.
        Odczytuje wartości liczbowe ze strumienia i wywołuje \ref CalculateOrientation.
        \param[in] data - ciąg znaków z portu szeregowego. 
    */
        void ReadFromReader(QString& data);
    signals:
    /*! 
        \brief Sygnał emitowany po wyznaczeniu nowej macierzy orientacji.
        \param[out] orientation - wyliczona macierz obrotu 3x3.
    */
        void CalculatedOrientation(QMatrix3x3& orientation);
};




#endif