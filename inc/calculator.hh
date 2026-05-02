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
#include <QMatrix4x4>
#include <QTextStream>
#include <RTIMULib.h>
#include <RTMath.h>
#include"sensorreader.hh"
#include "RTFusionRTQF.h"
#include <iostream>

#define ACC_SCALE 1.0f/4096.0f
#define GYR_SCALE (M_PI/180.0f)/(131.072f)
#define MAG_SCALE 0.015f
#define TransScale 1000 
#define LPFconst 0.3
/*!
* \brief Na podstawie danych z czujnika wyznacza orientację oraz przemieszczenie obiektu
* 
* Klasa ta otrzymuje dane z czujnika od \ref SensorReader 
* i wykorzystuje w metodzie \ref CalculateOrientation() do wyznaczania orientacji
*/


class Calculator: public QObject{
    Q_OBJECT
    /*! Surowe dane z akcelerometru w osiach lokalnych czujnika X, Y i Z*/
    QVector3D raw_acc;
    /*! Przefiltrowane dane z akcelerometru w osiach lokalnych czujnika X, Y i Z*/
    QVector3D filtered_acc;
    /*! Surowe dane z żyroskopu w osiach lokalnych czujnika X, Y i Z*/
    QVector3D raw_gyro;
    /*! Surowe dane z magnetometru w osiach lokalnych czujnika X, Y i Z*/
    QVector3D raw_mag;
    /*! Stan przycisku 1/0 - wciśnięty/nie wciśnięty*/
    int is_moving;
    /*! Macierz RT wynikająca z obliczeń RTIMULib*/
    RTMatrix4x4 RTIMU_matrix;
    /*! Macierz transformacji  */
    QMatrix4x4 transform_matrix;
    QVector3D lin_acc;
    QVector3D  velocity;
    QVector4D translation;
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
    /*! \brief Wyznacza przesunięcie i emituje sygnał \ref CalulatedOrientation

        Metoda przetwarza dane z akcelerometru, magnetometru i żyroskopu przy użyciu 
        algorytmu fuzji, a następnie emituje wynik poprzez sygnał \ref CalculatedOrientation.
    */
    void CalculateTranslation();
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
        \param[out] orientation - wyliczona macierz obrotu 4x4.
    */
    void CalculatedOrientation(QMatrix4x4& orientation);

};

inline QDebug operator<<(QDebug dbg, const RTMatrix4x4& mat) {
    QDebugStateSaver saver(dbg); 
    dbg.nospace() << "RTMatrix4x4(\n";
    for (int r = 0; r < 4; r++) {
        dbg.nospace() << "  ";
        for (int c = 0; c < 4; c++) {
            dbg.nospace() << mat.val(r, c) << (c < 3 ? ", " : "");
        }
        dbg.nospace() << (r < 3 ? "\n" : "");
    }
    dbg.nospace() << ")";
    return dbg;
}
inline QTextStream& operator >>(QTextStream& istrm, QVector3D& vec){
    return istrm>>vec[0]>>vec[1]>>vec[2];
}


#endif