#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QSerialPort>
#include <QSerialPortInfo>
#include <QTime>

QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void on_btnBaglan_clicked();
    void on_btnKes_clicked();
    void readSerialData();
    void sendRGBCommand();
    void populateSerialPorts();

private:
    Ui::MainWindow *ui;
    QSerialPort *serialPort;
    QByteArray buffer;

    void parsePacket(const QString &packet);
    void logMessage(const QString &msg);
    void updateRGBPreview(int r, int g, int b);
};

#endif // MAINWINDOW_H