
#include <Arduino.h>   // Basisbibliothek für Arduino-Funktionen (auch auf ESP32 notwendig)
#include <U8g2lib.h>   // Bibliothek für die Ansteuerung von Grafikdisplays (z.B. OLED, LCD, default:I2C)
#include <BME280.h>  // Include the BME280 Sensor library
#include <MPU9250_asukiaaa.h> // Include the MPU9250 library
#include <math.h> //  Basisbib für Math funktionen


// --------- Hardware-Kommunikation vorbereiten ---------

#ifdef U8X8_HAVE_HW_SPI
#include <SPI.h>        // Falls Hardware-SPI verwendet wird, wird die SPI-Bibliothek eingebunden
#endif
#ifdef U8X8_HAVE_HW_I2C 
#include <Wire.h>       // Falls Hardware-I2C verwendet wird, wird die Wire-Bibliothek eingebunden 
#endif

// ---------- Sensor-Objekt erstellen --------------
BME280_Class   BME280; ///< Create an instance of the BME280 class

// --------- Display-Objekt erstellen ---------
// Definition eines Objekts für ein SH1106-basiertes 128x64 Pixel OLED-Display mit Hardware-I2C-Ansteuerung
U8G2_SH1106_128X64_NONAME_F_HW_I2C u8g2(U8G2_R0, /* reset=*/ U8X8_PIN_NONE);

// --------- ESP32-spezifische I2C-Pinbelegung festlegen ---------

#ifdef _ESP32_HAL_I2C_H_
#define SDA_PIN 21     // SDA-Leitung an GPIO 21
#define SCL_PIN 22     // SCL-Leitung an GPIO 22
#endif

// ----------Gloabale Präprozessor. ----------
#define GRAVITY 9.81
#define MASS 0.01
#define FRICTION 0.8
#define RADIUS 5
#define BOUNCE 0.985

// --------- Globale Variablen ---------

//-- Aufgabe7 --
float aX, aY, aZ, aSqrt, gX, gY, gZ, mDirection, mX, mY, mZ, oldTime;
bool mode;
bool tiltReset = 1;
float ballAccX = 0;
float ballAccY = 0;
float ballVelX = 0;
float ballVelY = 0;
float ballPosX = (u8g2.getDisplayWidth()/2);
float ballPosY = (u8g2.getDisplayHeight()/2);
//-- Aufgabe6 -- 
//float temperature = 21.6;  // Starttemperatur (kann später dynamisch geändert werden)
static int32_t temperature, humidity, pressure;

// --------- Hilfsfunktion zur Display-Konfiguration ---------
void u8g2_prepare(void) {
  u8g2.setFont(u8g2_font_6x10_tf);            // Schriftart setzen (6x10 Pixel)
  u8g2.setFontRefHeightExtendedText();        // Erweiterte Texthöhe verwenden (für bessere Formatierung)
  u8g2.setDrawColor(1);                       // Zeichenfarbe auf "an" (weiß) setzen
  u8g2.setFontPosTop();                       // Textposition relativ zur Oberkante setzen
  u8g2.setFontDirection(0);                   // Textausrichtung horizontal (0°) festlegen
}

// ---------------- MEMS Sensor init
void MPU9250_init() {
  #ifdef _ESP32_HAL_I2C_H_ // For ESP32
  Wire.begin(SDA_PIN, SCL_PIN);
  MPU9250.setWire(&Wire);
  #endif
  MPU9250.beginAccel();
  MPU9250.beginGyro();
  //MPU9250.beginMag();s
}

// ------------------- MEMS Sensor Acceleration
void readAccel(){
  int result;

  result = MPU9250.accelUpdate();
  if (result == 0) {
    aX = MPU9250.accelX();
    aY = MPU9250.accelY();
    aZ = MPU9250.accelZ();
    aSqrt = MPU9250.accelSqrt();
    /*
    Serial.println("accelX: " + String(aX));
    Serial.println("accelY: " + String(aY));
    Serial.println("accelZ: " + String(aZ));
    Serial.println("accelSqrt: " + String(aSqrt));
    */
  } else {
    Serial.println("Cannod read accel values " + String(result));
  }
}

//----------------------MEMS Sensor Gyro
void readGyro(){
  int result;
  result = MPU9250.gyroUpdate();
  if (result == 0) {
    gX = MPU9250.gyroX();
    gY = MPU9250.gyroY();
    gZ = MPU9250.gyroZ();
    /*
    Serial.println("gyroX: " + String(gX));
    Serial.println("gyroY: " + String(gY));
    Serial.println("gyroZ: " + String(gZ));
    */
  } else {
    Serial.println("Cannot read gyro values " + String(result));
  }
}

//------------------------- MEMS Sensor magnitude
void readMag(){
  int result;
  
  result = MPU9250.magUpdate();
  if (result != 0) {
    Serial.println("cannot read mag so call begin again");
    MPU9250.beginMag();
    result = MPU9250.magUpdate();
  }
  if (result == 0) {
    mX = MPU9250.magX();
    mY = MPU9250.magY();
    mZ = MPU9250.magZ();
    mDirection = MPU9250.magHorizDirection();
    /*
    Serial.println("magX: " + String(mX));
    Serial.println("maxY: " + String(mY));
    Serial.println("magZ: " + String(mZ));
    */
    Serial.println("horizontal direction: " + String(mDirection));
  } else {
    Serial.println("Cannot read mag values " + String(result));
  }
}

//------------ MEMS Sensor check tilt
void checkTilt(){

  readAccel();

  float tetaX = atan2(aX, sqrt(pow(aY, 2)+ pow(aZ, 2)));
  float tetaY = atan2(aY, sqrt(pow(aX, 2)+ pow(aZ, 2)));
  if(tetaY <= -1.4 && tiltReset) 
  {
    mode = !mode;
    Serial.println("wechsel: ");
    tiltReset=0;
  }
  if(tetaY >= -1){
    tiltReset = 1;
  }
}
// Aufgabe 6
//-----------------Draw Temp, humid, press
void drawBME() {
  String msg;                // String-Variable zur Anzeige von Nachrichten

  BME280.getSensorData(temperature,humidity,pressure); //
  u8g2.clearBuffer();         // Displaypuffer löschen (Vorbereitung auf neue Anzeige)
  u8g2_prepare();             // Display vorbereiten (Schriftart, Zeichenfarbe etc.)

  u8g2.drawStr(18, 0, "Mikrocontroller");    // Text "Mikrocontroller" an Position (18, 0) zeichnen

  float temp = temperature/100.0;
  float humid = humidity/100.0;
  float press = pressure/100.0;
  msg = "Temp.: " + String(temp) + " C ";  // Beispieldaten: Temperaturanzeige
  u8g2.drawStr(15, 20, msg.c_str());              // Temperatur-String an Position (15, 20) zeichnen
  msg = "Humid.: " + String(humid) + " % ";  // Beispieldaten: Temperaturanzeige
  u8g2.drawStr(15, 30, msg.c_str());  
  msg = "Press.: " + String(press) + " hPa ";  // Beispieldaten: Temperaturanzeige
  u8g2.drawStr(15, 40, msg.c_str());  
  u8g2.sendBuffer();          // Den Inhalt des Puffers auf das Display übertragen

  checkTilt();
}

//Aufgabe 7
//----------------Draw Ball --------------------------------
void drawBall() {
  String msg;

  readAccel();
  readGyro();
  readMag();

  u8g2.clearBuffer();         // Displaypuffer löschen (Vorbereitung auf neue Anzeige)
  u8g2_prepare();             // Display vorbereiten (Schriftart, Zeichenfarbe etc.)

  float tetaX = atan2(aX, sqrt(pow(aY, 2)+ pow(aZ, 2)));
  float tetaY = atan2(aY, sqrt(pow(aX, 2)+ pow(aZ, 2)));

  checkTilt();

  ballAccX = sin(tetaX) * GRAVITY;
  ballAccY = sin(tetaY) * GRAVITY;

  float time = millis();
  float dt = (time - oldTime)/1000;
  oldTime = time;

  ballVelX = ballVelX + dt * ballAccX / MASS;
  ballVelY = ballVelY + dt * ballAccY / MASS;

  ballVelX = ballVelX * FRICTION;
  ballVelY = ballVelY * FRICTION;

  ballPosX = ballPosX + dt * ballVelX;
  ballPosY = ballPosY - dt * ballVelY;

  if(ballPosX <= RADIUS) {
    ballPosX = RADIUS;
    ballVelX = -1 * ballVelX * BOUNCE;
  }
  if(ballPosX >= u8g2.getDisplayWidth()-RADIUS-1) {
    ballPosX = u8g2.getDisplayWidth()-RADIUS-1;
    ballVelX = -1 * ballVelX * BOUNCE;
  }

  if(ballPosY <= RADIUS) {
    ballPosY = RADIUS;
    ballVelY = -1 * ballVelY * BOUNCE;
  }
  if(ballPosY >= u8g2.getDisplayHeight()-RADIUS-1) {
    ballPosY = u8g2.getDisplayHeight()-RADIUS-1;
    ballVelY = -1 * ballVelY * BOUNCE;
  }
  
  u8g2.drawDisc(ballPosX, ballPosY,RADIUS);
  u8g2.sendBuffer();          

}


// --------- Setup-Funktion (wird einmalig beim Start aufgerufen) ---------

void setup() {
  Serial.begin(115200);      // Serielle Schnittstelle mit 115200 Baud starten
  while(!Serial);            // Warten, bis die serielle Schnittstelle bereit ist (nur bei USB-Verbindung nötig)
  Serial.println("=> Mikrocontroller <=");  // Begrüßungsnachricht auf der seriellen Konsole
  u8g2.begin();              // Initialisierung des Displays
  Serial.print(F("- Initializing BME280 sensor\n"));

  while (!BME280.begin(I2C_FAST_MODE_PLUS_MODE)) // Start BME280 using I2C protocol
  {
    Serial.println(F("-  Unable to find BME280. Waiting 3 seconds."));
    delay(3000);
  } // of loop until device is located
  BME280.mode(SleepMode);
  Serial.print(F("- Sensor detected in operating mode \""));
  Serial.print(BME280.mode());
  Serial.println(F("\"."));
  if(BME280.mode()==0) 
  {
    Serial.print(F("- Turning sensor to normal mode, mode is now \""));
    Serial.print(BME280.mode(NormalMode)); // Use enumerated type values
    Serial.println("\"");
  } // of if-then we have sleep mode
  Serial.println(F("- Setting 16x oversampling for all sensors"));
  BME280.setOversampling(TemperatureSensor,Oversample2);
  BME280.setOversampling(HumiditySensor,   Oversample2);
  BME280.setOversampling(PressureSensor,   Oversample16); 
  Serial.println(F("- Setting IIR filter to maximum value of 16 samples"));
  BME280.iirFilter(IIR16);
  Serial.println(F("- Setting time between measurements to 1 second"));
  BME280.inactiveTime(inactiveHalf);
  Serial.print(F("- Each measurement cycle will take "));
  Serial.print(BME280.measurementTime(MaximumMeasure)/1000);
  Serial.println(F("ms.\n\n"));

  Serial.println("Init MEMS ");
  MPU9250_init();

  mode = 1;
}

// --------- Loop-Funktion (wird endlos wiederholt) ---------

void loop() {
  
  if(mode) {
    drawBall(); // Aufagbe 7 
  } else {
    drawBME(); // Aufgabe 6
    delay(100);
  }

                   // Kurze Pause von 100 Millisekunden (Display-Update-Intervall)
}

