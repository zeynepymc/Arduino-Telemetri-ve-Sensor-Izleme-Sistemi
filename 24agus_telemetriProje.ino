// pin tanımları
const int PIN_RED    = 3;   
const int PIN_GREEN  = 5;   
const int PIN_BLUE   = 6;  

const int PIN_TEMP   = A0;  // sıcaklık potansiyometresi
const int PIN_LIGHT  = A1;  // ışık potansiyometresi

// zaman değişkenleri
unsigned long lastTelemetryTime = 0;
const unsigned long TELEMETRY_INTERVAL = 500; // 500 ms'de bir paket gönderilecek

// seri haberleşme buffer'ı
String inputBuffer = "";
bool isReceiving = false;

int switchState = 0;

void setup() {
  Serial.begin(9600); // Qt ile aynı baud rate (9600)
  
  pinMode(PIN_RED, OUTPUT);
  pinMode(PIN_GREEN, OUTPUT);
  pinMode(PIN_BLUE, OUTPUT);
  
  // başlangıçta tüm ledler kapalı durumda
  analogWrite(PIN_RED, 0);
  analogWrite(PIN_GREEN, 0);
  analogWrite(PIN_BLUE, 0);
}

void loop() {
  // Qt'den gelen paketleri dinle ($RGB,R,G,B# formatında) 
  while (Serial.available() > 0) {
    char inChar = (char)Serial.read();

    if (inChar == '$') {
      inputBuffer = "";     //yeni bir paket başladı, buffer'ı temizliyoruz
      isReceiving = true;
    } 
    else if (inChar == '#') {
      isReceiving = false;  //paket tamamlandı, komutu işleyebiliriz
      parseAndExecuteCommand(inputBuffer);
    } 
    else if (isReceiving) {
      inputBuffer += inChar; //paket karakterlerini topla
    }
  }

  // zaman geldiğinde Qt'ye veri gönder ($DATA,... formatında olacak)
  if (millis() - lastTelemetryTime >= TELEMETRY_INTERVAL) {
    lastTelemetryTime = millis();
    sendTelemetryData();
  }
}

void parseAndExecuteCommand(String command) {
  if (command.startsWith("RGB,") && switchState == 0) {
    command.remove(0, 4); // "RGB," ekini sil 
    
    int firstComma = command.indexOf(',');
    int secondComma = command.indexOf(',', firstComma + 1);

    if (firstComma != -1 && secondComma != -1) {
      // metinleri tamsayıya çeviriyoruz
      int r = command.substring(0, firstComma).toInt();
      int g = command.substring(firstComma + 1, secondComma).toInt();
      int b = command.substring(secondComma + 1).toInt();

      // led parlaklıklarını ayarlıyoruz (0 - 255)
      analogWrite(PIN_RED, r);
      analogWrite(PIN_GREEN, g);
      analogWrite(PIN_BLUE, b);
    }
  }
}

void sendTelemetryData() {
  //sensörleri oku
  int rawTemp = analogRead(PIN_TEMP);
  int rawLight = analogRead(PIN_LIGHT);

  //birim dönüşümlerini yap
  float tempCelsius = map(rawTemp, 0, 1023, 0, 1000) / 10.0;  // 0.0 - 100.0 °C
  int lightPercent = map(rawLight, 0, 1023, 0, 100);          // %0 - %100

  //durum değerlendirmesi
  String status = "OK";
  if (tempCelsius > 60.0) {
    status = "KRITIK_SICAKLIK";
    switchState = 1;
  } else if (lightPercent < 20) {
    status = "DUSUK_ISIK";
    switchState = 1;
  } else {
    status = "OK";
    switchState = 0;
  }

  //paketi oluştur ve gönder
  //çıktı bu formatta olmalı: "$DATA,35.2,85,OK,0#"
  String packet = "$DATA," + String(tempCelsius, 1) + "," + 
                  String(lightPercent) + "," + 
                  status + "," + 
                  String(switchState) + "#";
                  
  Serial.print(packet);
}

