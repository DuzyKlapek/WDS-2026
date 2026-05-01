#ifndef OknoManipulatora_HH
#define OknoManipulatora_HH

/*! 
\file 
\brief Definicja klasy OknoManipulatora (widgetu centralnego)

Plik zawiera definicję klasy OknoManipulatora, która stanowi serce interfejsu
użytkownika. Jest ona osadzana wewnątrz \ref OknoAplikacji i odpowiada za 
koordynację przepływu danych między sensorem a wizualizacją.
*/

#include <QSerialPort> 
#include <QLabel>      
#include "graphicalobject.hh"

/*!
\brief Klasa zarządzająca układem elementów i logiką wyświetlania danych.

OknoManipulatora pełni rolę kontenera dla wszystkich elementów interfejsu.
Jako widget centralny, odpowiada za:
- Przekazywanie danych do obiektu \ref Myszka w celu wizualizacji.
- Zarządzanie układem (Layout) tych elementów na ekranie.
*/
class OknoManipulatora : public QWidget
{
    Q_OBJECT

public:
    /*! 
    \brief Konstruktor widgetu manipulatora.
    \param[in] parent - wskaźnik na widget nadrzędny (zazwyczaj \ref OknoAplikacji).
    \details Tworzy układ elementów, inicjalizuje etykietę tekstową oraz
    obiekt graficzny. 
    */
    OknoManipulatora(QWidget *parent = nullptr);

    /*! \brief Destruktor zwalniający zasoby widgetu. */
    ~OknoManipulatora();
private:
    /*! Wskaźnik na obiekt obsługujący komunikację (często przekazywany lub tworzony w konstruktorze) */
    QSerialPort *serial;

    /*! Obiekt graficzny wizualizujący orientację manipulatora */
    Myszka *myszka;
    
};

#endif