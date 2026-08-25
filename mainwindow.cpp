#include "mainwindow.h"
#include "ui_mainwindow.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
    , serialPort(new QSerialPort(this))
{
    ui->setupUi(this);

    //port ve baud rate listeleri
    populateSerialPorts();
    ui->comboBaud->addItems({"9600", "19200", "38400", "57600", "115200"});
    ui->comboBaud->setCurrentText("9600");

    //sinyal ve slot baglantıları
    connect(serialPort, &QSerialPort::readyRead, this, &MainWindow::readSerialData);

    connect(ui->sliderKirmizi, &QSlider::valueChanged, this, &MainWindow::sendRGBCommand);
    connect(ui->sliderYesil, &QSlider::valueChanged, this, &MainWindow::sendRGBCommand);
    connect(ui->sliderMavi, &QSlider::valueChanged, this, &MainWindow::sendRGBCommand);

    ui->btnKes->setEnabled(false); //başlangıcta baglantıyıKes butonu pasif
}

MainWindow::~MainWindow()
{
    if (serialPort->isOpen()) {
        serialPort->close();
    }
    delete ui;
}

void MainWindow::populateSerialPorts()
{
    //seri portları listele
    ui->comboPortlar->clear();
    const auto ports = QSerialPortInfo::availablePorts();
    for (const QSerialPortInfo &info : ports) {
        ui->comboPortlar->addItem(info.portName());
    }

    // sanal portlar sistemde görünmüyorsa manuel olarak COM21 seçeneğini ekle
    if (ui->comboPortlar->findText("COM21") == -1) {
        ui->comboPortlar->addItem("COM21");
    }
}

void MainWindow::on_btnBaglan_clicked()
{
    if (ui->comboPortlar->currentText().isEmpty()) {
        logMessage("Hata: Bağlanılacak COM portu seçilmedi!");
        return;
    }

    QString selectedPort = ui->comboPortlar->currentText();
    if (selectedPort.startsWith("COM")) {
        serialPort->setPortName("\\\\.\\" + selectedPort); // \\.\COM21 formatına getirir (porta sorunsuz erişebilmek için)
    } else {
        serialPort->setPortName(selectedPort);
    }
    // seri haberleşme protokol standartları
    serialPort->setBaudRate(ui->comboBaud->currentText().toInt());
    serialPort->setDataBits(QSerialPort::Data8);
    serialPort->setParity(QSerialPort::NoParity);
    serialPort->setStopBits(QSerialPort::OneStop);
    serialPort->setFlowControl(QSerialPort::NoFlowControl);

    if (serialPort->open(QIODevice::ReadWrite)) {
        logMessage("Bağlantı başarılı: " + serialPort->portName());
        ui->btnBaglan->setEnabled(false);
        ui->btnKes->setEnabled(true);
        ui->comboPortlar->setEnabled(false);
        ui->comboBaud->setEnabled(false);
    } else {
        logMessage("Bağlantı hatası: " + serialPort->errorString());
    }
}

void MainWindow::on_btnKes_clicked()
{
    if (serialPort->isOpen()) { //acık olan portu kapatır
        serialPort->close();
        logMessage("Bağlantı kesildi.");
    }
    ui->btnBaglan->setEnabled(true);
    ui->btnKes->setEnabled(false);
    ui->comboPortlar->setEnabled(true);
    ui->comboBaud->setEnabled(true);
}

void MainWindow::sendRGBCommand()
{
    int r = ui->sliderKirmizi->value();
    int g = ui->sliderYesil->value();
    int b = ui->sliderMavi->value();

    ui->lblValKirmizi->setText(QString::number(r));
    ui->lblValYesil->setText(QString::number(g));
    ui->lblValMavi->setText(QString::number(b));

    updateRGBPreview(r, g, b);

    // $RGB,R,G,B# paket formatına çevir
    QString packet = QString("$RGB,%1,%2,%3#").arg(r).arg(g).arg(b);

    if (serialPort->isOpen()) {
        serialPort->write(packet.toUtf8());
    }
}

void MainWindow::updateRGBPreview(int r, int g, int b)
{
    QString style = QString("background-color: rgb(%1, %2, %3); border: 1px solid gray;").arg(r).arg(g).arg(b);
    ui->frameRenk->setStyleSheet(style);
}

void MainWindow::readSerialData()
{
    buffer.append(serialPort->readAll());

    // paket sınırlarının kontrolü ($ ve #)
    while (buffer.contains('$') && buffer.contains('#')) {
        int start = buffer.indexOf('$');
        int end = buffer.indexOf('#', start);

        if (start != -1 && end != -1 && end > start) {
            QByteArray rawPacket = buffer.mid(start + 1, end - start - 1);
            buffer.remove(0, end + 1);

            parsePacket(QString::fromUtf8(rawPacket));
        } else {
            break;
        }
    }
}

void MainWindow::parsePacket(const QString &packet)
{
    // paket yapısı: DATA,Sıcaklık,Işık,Durum,Anahtar (DATA,34.2,80,OK,0 gibi olmalı)
    QStringList tokens = packet.split(',');

    if (tokens.size() >= 5 && tokens[0] == "DATA") {
        double temp = tokens[1].toDouble();
        int light = tokens[2].toInt();
        QString status = tokens[3];
        int switchState = tokens[4].toInt(); // 0: Basılı/Kapalı, 1: Açık

        ui->progressSicaklik->setValue(static_cast<int>(temp));
        ui->progressIsik->setValue(light);
        ui->lblDurum->setText("DURUM: " + status);

        QString swStatusText = (switchState == 0) ? "KAPALI (AKTIF)" : "AÇIK (PASIF)";

        logMessage(QString("Sıcaklık: %1°C | Işık: %%2 | Durum: %3 | Anahtar: %4")
                       .arg(temp).arg(light).arg(status).arg(swStatusText));
    }
}

void MainWindow::logMessage(const QString &msg)
{
    ui->txtLog->append("[" + QTime::currentTime().toString("hh:mm:ss") + "] " + msg);
}