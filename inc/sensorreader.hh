#ifndef SENSORREADER_HH
#define SENSORREADER_HH

/*!
    \file
    \brief Definicja klasy SensorReader
    Plik zawiera definicję klasy SensorReader, która odpowiada za fizyczną komunikację 
    z czujnikiem IMU przez port szeregowy, weryfikację poprawności danych (CRC-8) 
    oraz ich dystrybucję wewnątrz aplikacji.
*/

#include <QMainWindow>
#include <QSerialPort> 
#include <QLabel>  
#include <zlib.h>
#include <QTimer>
#include <QSerialPortInfo>
/*!
    \brief Klasa odpowiedzialna za odczyt i weryfikację danych z portu szeregowego.

    SensorReader zarządza obiektem QSerialPort, przeprowadza ekstrakcję ramek danych
    zaczynających się od znaku 'X' i weryfikuje ich integralność za pomocą sumy kontrolnej CRC-8.
    Poprawne dane są przesyłane do klasy \ref Calculator.
*/
class SensorReader : public QWidget {
    Q_OBJECT

    /*! Wskaźnik na obiekt obsługujący komunikację szeregową */
    QSerialPort* serial;
    /*! Wskaźnik na licznik QTimer używany do próby ponownego łączenia*/
    QTimer* reconnectTimer;
    /*! Wskaźnik na licznik QTimer używany do sprawdzania stanu połączenia*/
    QTimer* watchdogTimer;
    /*! 
    \brief Sprawdza zgodność odebranej sumy kontrolnej.
    \param[in] data - odczytany ciąg danych (bez sumy kontrolnej).
    \param[in] crc - suma kontrolna odebrana z czujnika (w formacie HEX).
    \return true, jeśli obliczone CRC zgadza się z odebranym.
    */
    bool Check_CRC(QString& data, QString& crc);

    /*! 
    \brief Dokonuje wstępnej analizy odebranego ciągu znaków.
    \param[in,out] data - surowa linia tekstu (zostaje zmodyfikowana - usunięcie 'X' i CRC).
    \return true, jeśli ramka jest poprawna i przeszła test CRC.
    */
    bool ParseData(QString& data);

    /*! 
    \brief Implementacja algorytmu CRC-8.
    \param[in] data - dane w postaci bajtowej, dla których liczone jest CRC.
    \return Wyliczona 8-bitowa suma kontrolna.
    */
    uint8_t compute_crc8(const QByteArray &data);

public:
    /*! 
    \brief Konstruktor klasy SensorReader.
    Inicjalizuje ustawienia portu szeregowego (baudrate, bity danych itp.)
    oraz łączy sygnał readyRead() z metodą \ref ReadSensorData().
    \param[in] parent - wskaźnik na obiekt rodzica.
    */
    SensorReader(QWidget* parent = nullptr);

    /*! \brief Destruktor zamykający bezpiecznie port szeregowy. */
    ~SensorReader();

    /*! 
    \brief Uruchamia połączenie z portem szeregowym.
    \return true, jeśli udało się otworzyć port w trybie odczytu.
    */
    bool BeginConnection();

private slots:
    /*! 
    \brief Slot wywoływany automatycznie przy nadejściu nowych danych na port.
    \details Odczytuje dane, przekazuje je do \ref ParseData() 
    i w przypadku sukcesu emituje sygnał \ref ReceivedSensorData().
    */
    void ReadSensorData();
    void HandleError(QSerialPort::SerialPortError error);
    void TryReconnect();
    void CheckConnection();

signals:
    /*! 
    \brief Sygnał emitujący zweryfikowane dane sensorów.
    \param[out] data - przetworzony ciąg znaków, gotowy do odczytu przez \ref Calculator.
    */
    void ReceivedSensorData(QString &data); 
};

#endif