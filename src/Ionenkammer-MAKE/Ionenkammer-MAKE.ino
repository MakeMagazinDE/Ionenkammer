 //////////////////////////////////////////////////////////////////////////////
// Ionenkammer
// mit dem Arduino Nano
// 
// veröffentlicht in der MAKE 1/2026
//
// Ulrich Schmerold
// 12/2025
//////////////////////////////////////////////////////////////////////////////

#include <Wire.h>               // Bibliothek u.a. für das I2C Protokoll
#include <LiquidCrystal_I2C.h>  //Bibliothek für das I2C KCD-Display

#define Kammer_pin A0   // analoger Pin für die Spannung am Kammerdraht
#define Jumper_pin 4    // Pin, an dem der Jumper angeschlossen ist
#define Schalt_pin 3    // Pin, der den Lüfter schaltet
float Schwelle = 3.0;   // Bei 3 Volt ist ein Durchlauf beendet

//LiquidCrystal_I2C lcd(0x27,16,2);  // LCD-Display mit 16 Zeichen und 2 Zeilen, I2C-Addresse: 0x27  
//LiquidCrystal_I2C lcd(0x27,20,4);  // LCD-Display mit 20 Zeichen und 4 Zeilen, I2C-Addresse: 0x27 
LiquidCrystal_I2C lcd(0x3F,16,2);  // LCD-Display mit 16 Zeichen und 2 Zeilen, I2C-Addresse: 0x3F  

  long  zaehlerWerte = 0; //Wie viele Werte wurden bisher ermittelt
  float Mittelwert = 0;   // Variable um den Mittelwert zu speichern
  bool  Jumper = false;   // Hardware-Jumper für Serielle Audsgabe aller Spannungswerte oder nur der Zyklen-Zeit
  int   adcValue = 0;     // Variable für den analogen Wert vom Kammerdraht
  unsigned long timeStart, timeStop, dt;  //Variablen für die Zeitmessung
  float volt = 0;         // Diese Variable erhällt den Spannungs-Wert vom Kammerdraht


void setup() //------------------------------------------ Startroutinen ---------------------------------------------
{
 Serial.begin(9600);
  pinMode(Jumper_pin, INPUT_PULLUP);  // pin, an den der Jumper angeschlossen ist
  pinMode(Schalt_pin, OUTPUT);        // pin, an den das Lüfterrelais angeschlossen wird
  LCD_Start();                        // Das LCD-Display initialisieren
}

void loop() //-------------------------------------------- Loop -----------------------------------------------------
{
 Jumper = digitalRead (Jumper_pin); // Jumper-pin abfragen und ergebnis in die Variable Jumper speichern
 
 // --------------- die Kammer initialisieren --------------------------------------------------------------------------
 volt = 0;                       // den Spannungswert auf 0V zurücksetzen (sonst wird die while-Schleife nach einem Durchlauf nie wieder aufgerufen
 pinMode(Kammer_pin, OUTPUT);    // der Kammer-pin wird als Ausgang deklariert
 digitalWrite(Kammer_pin, LOW);  // der Kammer-pin wird auf GND (Masse) geschaltet. Damit wird der Kammerdraht entladen
 delay(1000);                    // eine Sekunde warten, damit die Kammer auch sicher entladen ist
 digitalWrite(Kammer_pin, HIGH); // Kammer-pin auf VCC setzen
 pinMode(Kammer_pin, INPUT);     // Den Kammer-pin jetzt umstellen auf Eingang
 timeStart = millis();           // Die Zeitmessung starten

//------------------------------------------------------------------------------------------------------------------------
 while(volt < Schwelle)                     // diese Schleife wird wiederholt, bis 3V erreicht werden---------------------
 { 
  adcValue = analogRead(Kammer_pin);        // den Kammerwert auslesen
  volt = (float) adcValue *5 /1023.0;       // den analogen Wert (0-1023) in eine Spannung (0-5V) umrechnen
  timeStop = millis();                      // aktuelle Zeit auslesen
  dt = (timeStop - timeStart) / 1000.0;     // wie lange hat es bisher schon gedauert (in Sekunden)
  show_Volt();                              // die aktuelle Zeitdauer und die momentange Spannung am Display anzeigen
  if (Jumper == false) Serial.println(volt);// ist der Jumper gesetzt, wird die aktuelle Spannung über Serial gesendet
  delay(1000);                              // eine Sekunde warten
 }// -------------- kommt das Programm an diese Stelle, so wurde die Schwelle erreicht, anderenfalls zurück zu loop()------
  
  show_Mittelwert();                        // den Mittelwert berechnen und auf dem LCD ausgeben
  if (Jumper == true) Serial.println(dt);   // ist der Jumper nicht gesetzt, wird die letzte Durchlaufzeit Serial gesendet
 
}// -------------- ein Durchlauf wurde komplett beendet. Der Arduino startet den nächsten Durchlauf (zurück zu loop) -------


void show_Volt()
{
 lcd.setCursor(0,0);  lcd.print("T="); lcd.print(dt);
 lcd.setCursor(10,0); lcd.print("U="); lcd.print(volt);
}

void show_Mittelwert()
{
  mittelWert(dt); // aus allen bisherigen Werte den gleitenden Mittelwert berechnen       
 lcd.clear();                                                     // das Display löschen
   lcd.setCursor(0,1); lcd.print("MW="); lcd.print(Mittelwert);   // den Mittelwert und die Anzahl der...
   lcd.setCursor(10,1);lcd.print("z=");  lcd.print(zaehlerWerte); // bisherigen Durchläufe auf das Display schreiben
}

void LCD_Start()  // das LCD-Display initialisieren
{
  lcd.init();
  lcd.backlight();
  lcd.setCursor(0,0);
  lcd.print("- Ionenkammer -");
 delay(2000);
 lcd.clear();
  
}

float mittelWert(int neuerWert) 
{
  float ETA = 0.95;
  zaehlerWerte++;
  Mittelwert = ETA*(neuerWert) + (1-ETA)*Mittelwert;
  return Mittelwert;
}
