#include <QApplication>
#include <QMessageBox>
int main(int argc, char **argv)
{
    QApplication app(argc, argv);

    QMessageBox message(QMessageBox::Critical,
                        "Wazne pytanie",
                        "Spac albo nie spac?",
                        QMessageBox::Yes | QMessageBox::No);

    return message.exec();
}