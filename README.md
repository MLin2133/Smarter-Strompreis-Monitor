# ⚡ Smarter Strompreis-Monitor Pro (ESP8266)

Ein autarker, smarter Börsenstrompreis-Monitor für den **ESP8266** (Wemos D1 Mini), der aktuelle und zukünftige Day-Ahead-Strompreise über die **aWATTar-API** abruft, mit **MwSt.-Faktor** und **Netzentgelten** in echte Endkundenpreise (`ct/kWh`) umrechnet, auf einem **1,3" SH1106 OLED-Display** darstellt, per **Drehencoder (KY-040)** bedient wird und ein umfangreiches **Web-Dashboard** inkl. Push-Benachrichtigungen (**ntfy**) bereitstellt.

---

## ✨ Features

* **Live-Endpreis & 24h-Statistik:** Zeigt den aktuellen Brutto-Endpreis (`ct/kWh`) samt 24h-Tiefstwert, Durchschnitt und Spitze sowie einer optionalen `WS2812B`-Status-LED (Grün = unter Alarm, Gelb = unter 24h-Schnitt, Rot = Preisspitze, inkl. Regenbogen-Test).
* **Umschaltbares Bestzeit-Fenster (`1h`, `2h`, `3h`, `4h`):** Berechnet automatisch das günstigste zusammenhängende Zeitfenster der nächsten 24 Stunden – ideal für Waschmaschine, Trockner, Spülmaschine oder E-Auto.
* **30-Tage-Durchschnittsspeicher (EEPROM):** Speichert täglich den 24h-Durchschnitt im EEPROM und zeigt im Dashboard an, ob der heutige Stromtag günstiger oder teurer als der 30-Tage-Schnitt ist.
* **Preis-Alarm & Preisspitzen-Warnung (ntfy):** Benachrichtigt automatisch per Push (und Signalton), wenn der Preis unter die Wunsch-Schwelle fällt oder eine hohe Preisspitze (`> 45 ct/kWh`) erreicht (inkl. konfigurierbarer Nachtruhe).
* **7 OLED-Ansichten & Drehgeber-Steuerung:** Direktes Blättern durch Aktuell (inkl. Offline-Anzeige), 24h-Balkendiagramm, scrollbare 48h-Vorschau, Beste 2h-Zeit, Preis-Alarm, Töne und WLAN-Info (inkl. API-Zeitstempel und sicherem Standby-Aufwecken).
* **Zero-Hardcode Setup, Backup & Browser-OTA:** Geführter Einrichtungs-Assistent im Browser (`http://strom.local`), JSON-Backup/Restore, Passwort-Änderung, WLAN-/Werks-Reset, ESP-Neustart sowie direktes Browser-Firmware-Update (`.bin`).

---

## 🛠️ Benötigte Hardware & Bibliotheken

### Hardware & Pin-Belegung (Wemos D1 Mini)

| Bauteil | Pin am Bauteil | ESP8266 Pin | GPIO |
| :--- | :--- | :--- | :--- |
| **1,3" OLED (SH1106)** | SCL / SDA | `D1` / `D2` | GPIO 5 / 4 |
| **KY-040 Encoder** | CLK / DT / SW | `D6` / `D7` / `D3` | GPIO 12 / 13 / 0 |
| **Piezo-Buzzer** | + (Signal) | `D8` | GPIO 15 |
| **WS2812B LED (optional)** | DIN | `D4` | GPIO 2 |

### Arduino-Bibliotheken
* `U8g2` (by oliver)
* `WiFiManager` (by tzapu)
* `Adafruit NeoPixel` (by Adafruit)
* `ArduinoJson` (Version 7.x)

---

## 🚀 Installation & Ersteinrichtung

1. Öffne die `.ino`-Datei in der Arduino IDE (stelle sicher, dass **`bootscreen.h`** und **`anleitung.h`** im selben Ordner liegen) und lade den Sketch per USB auf den ESP8266.
2. Verbinde dich nach dem Start mit dem offenen WLAN **`Strompreis-Setup`** und hinterlege im Portal (`http://192.168.4.1`) dein 2,4-GHz-Heimnetz.
3. Öffne anschließend **`http://strom.local`** im Browser und durchlaufe den **Ersteinrichtungs-Assistenten** (Admin-Passwort, MwSt.-Faktor, Tarif-Aufschlag, Preis-Alarm & optional ntfy-Kanal).

1. Flashe die Datei Tankpreis_Monitor_Final.ino.bin auf deinen ESP8266.
2. Verbinde dich nach dem Start mit dem WLAN-Hotspot Strompreis-Setup (ohne Passwort) und hinterlege unter http://192.168.4.1 deine Heimnetz-Zugangsdaten.
3. Öffne anschließend im Browser http://strom.local (oder die auf dem OLED-Display unter WLAN-INFO angezeigte IP-Adresse).
4. Öffne anschließend **`http://strom.local`** im Browser und durchlaufe den **Ersteinrichtungs-Assistenten** (Admin-Passwort, MwSt.-Faktor, Tarif-Aufschlag, Preis-Alarm & optional ntfy-Kanal).
