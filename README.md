# 🚀 Qt & Arduino Telemetri İzleme Sistemi

Bu proje, **Qt 6 (C++)** masaüstü arayüzü ile **SimulIDE** üzerindeki Arduino Uno simülasyonunun sanal seri port üzerinden çift yönlü haberleşmesini sağlar. Potansiyometrelerden alınan sıcaklık ve ışık verileri Qt tarafında canlı olarak takip edilirken, Qt slider'ları ile SimulIDE üzerindeki RGB LED'ler PWM ile kontrol edilir.

---

## 🛠️ Ön Gereksinimler

Projenin çalıştırılması için bilgisayarınızda şu yazılımların kurulu olması gerekir:

* **Qt Creator / Qt 6** (Widgets & SerialPort modülleri ile)
* **Arduino IDE** (Hex çıktısı almak için)
* **SimulIDE** (Devre simülasyonu için)
* **VSPE (Virtual Serial Port Emulator)** (Sanal COM port çifti için)

---

## ⚙️ Projeyi Çalıştırma Adımları

Sistemi sorunsuz başlatmak için sırasıyla aşağıdaki 4 adımı uygulayın:

### 1. Adım: Sanal Port Çifti Oluşturma (VSPE)
1. **VSPE** uygulamasını yönetici olarak çalıştırın.
2. `Device` ➔ `New` seçeneğine tıklayın.
3. Device Type olarak **Pair** seçin ve `Next` butonuna basın.
4. **Virtual Port 1:** `COM20` ve **Virtual Port 2:** `COM21` olarak ayarlayıp işlemi tamamlayın.
5. Emülatör üzerindeki **Play (Start)** butonuna basarak sanal köprüyü aktif hale getirin.

### 2. Adım: Arduino `.hex` Dosyasını Derleme ve SimulIDE'ye Yükleme
1. **Arduino IDE** ile projede yer alan `24agus_telemetriProje.ino` dosyasını açın.
2. Üst menüden **Taslak (Sketch)** ➔ **Derlenmiş İkiliyi Dışa Aktar (Export Compiled Binary)** seçeneğine tıklayın.
3. Proje klasöründe oluşan `.hex` uzantılı dosyayı bulun.
4. **SimulIDE** uygulamasını açıp devre dosyasını (`.simu`) yükleyin.
5. SimulIDE üzerindeki **Arduino Uno** mikrodenetleyicisine sağ tıklayıp **Load Firmware** seçeneğiyle çıkardığınız `.hex` dosyasını yükleyin.

### 3. Adım: SimulIDE Simülasyonunu Başlatma
1. SimulIDE sol üst köşesindeki kırmızı **Power / Run** butonuna basarak simülasyonu çalıştırın.
2. Devredeki Seri Port modülünün (`COM20`) üzerine sağ tıklayıp portu **Aç (Open)** konumuna getirin (Baud Rate: `9600`).

### 4. Adım: Qt Arayüzünü Çalıştırma ve Bağlanma
1. Projeyi Qt Creator ile açıp derleyin ve çalıştırın.
2. **Seri Port Baglantisi** panelindeki açılır menüden **`COM21`** portunu seçin (Varsayılan Baud Rate: `9600`).
3. **Baglan** butonuna tıklayın.
4. Bağlantı kurulduğunda log ekranına saat damgalı veri akışı başlayacak, potansiyometreleri çevirdikçe telemetri barları güncellenecek ve RGB slider'ları SimulIDE'deki LED'leri kontrol edecektir.

---

## 📋 Haberleşme Parametreleri

| Bileşen | Bağlantı Portu | Baud Rate | Paket Formatı |
| :--- | :--- | :--- | :--- |
| **SimulIDE (Arduino)** | `COM20` | `9600` | `$DATA,<SICAKLIK>,<ISIK>,<DURUM>,<ANAHTAR>#`|
| **Qt Uygulaması** | `COM21` | `9600` | `$RGB,<KIRMIZI>,<YESIL>,<MAVI>#`|
