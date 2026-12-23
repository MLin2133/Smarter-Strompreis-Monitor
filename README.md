# ⚡ Smarter Strompreis-Monitor Pro (ESP8266)

Ein autarker, smarter Börsenstrompreis-Monitor für den **ESP8266**, der aktuelle und zukünftige Day-Ahead-Strompreise über die **aWATTar-API** abruft, mit **MwSt.-Faktor** und **Netzentgelten** in echte Endkundenpreise (`ct/kWh`) umrechnet, auf einem **OLED-Display (1,3" SH1106)** darstellt, per **Drehencoder (KY-040)** bedient wird und ein umfangreiches **Web-Dashboard** inkl. Verbrauchsplaner, 30-Tage-Vergleich und Push-Benachrichtigungen (**ntfy**) sowie OTA-Updates bereitstellt.

---

## ✨ Features

* **Live-Endpreis & 24h-Statistik:** Anzeige des aktuellen Brutto-Endpreises (`ct/kWh`) samt 24h-Tiefstwert (inkl. Uhrzeit), 24h-Durchschnitt, 24h-Spitze und optionaler `WS2812B`-Status-LED (*Grün* = unter Preis-Alarm, *Gelb* = unter 24h-Schnitt, *Rot* = über 24h-Schnitt, inkl. Regenbogen-Test).
* **7 OLED-Ansichten & Drehgeber-Steuerung:** Direktes Blättern und Ändern von Preis-Alarm und Tönen am Gerät über den KY-040 Drehencoder (inkl. automatischem Display-Standby nach 5 Minuten und sicherem Aufwecken ohne Fehlklick).
* **Umschaltbares Bestzeit-Fenster (`1h`, `2h`, `3h`, `4h`):** Berechnet automatisch das günstigste zusammenhängende Zeitfenster der nächsten 24 Stunden samt Durchschnittspreis – ideal für Waschmaschine, Trockner, Spülmaschine oder E-Auto.
* **30-Tage-Durchschnittsspeicher (EEPROM):** Speichert täglich den 24h-Durchschnitt im EEPROM und zeigt im Dashboard an, ob der heutige Stromtag günstiger, teurer oder genau im 30-Tage-Schnitt liegt.
* **Preis-Alarm & Preisspitzen-Warnung via ntfy:** Benachrichtigt automatisch auf das Smartphone (inkl. Signalton und LED-Blitz), sobald ein Wunschpreis unterboten wird oder eine hohe Preisspitze (`> 45,00 ct/kWh`) erreicht ist (inkl. konfigurierbarer Nachtruhe).
* **Zero-Hardcode Setup & JSON-Backup:** Alle Tarifdaten, Schwellenwerte, Passwörter und Push-Einstellungen werden bequem über einen Einrichtungs-Assistenten im Browser konfiguriert, im EEPROM gespeichert und lassen sich als JSON-Backup sichern/wiederherstellen.
* **Komfortable Verwaltung im Web-Dashboard:** Passwortgeschützte Einstellungen inkl. direkter **Admin-/OTA-Passwortänderung**, **WLAN-Reset**, **Werks-Reset**, **ESP-Neustart** und direktem **Browser-Firmware-Update (`.bin`-Upload)** per Mausklick.
* **OTA-Updates & mDNS:** Erreichbar unter `http://strom.local` sowie kabellose Firmware-Updates per ArduinoOTA und direkt im Web-Dashboard.

---

## 🛠️ Benötigte Hardware & Bibliotheken

### Hardware
* **ESP8266 Board** (z. B. Wemos D1 Mini oder NodeMCU v2/v3, 4 MB Flash)
* **1,3" OLED-Display (SH1106, I2C, 128×64 Pixel)**
* **KY-040 Drehencoder** (mit Taster)
* **Piezo-Buzzer** (passiv)
* **WS2812B RGB-LED (1 Pixel, optional)**

### Pin-Belegung (ESP8266 / Wemos D1 Mini / NodeMCU)

| Bauteil | Pin am Bauteil | ESP8266 Pin | GPIO |
| :--- | :--- | :--- | :--- |
| **1,3" OLED (SH1106)** | SCL | `D1` | GPIO 5 |
| **1,3" OLED (SH1106)** | SDA | `D2` | GPIO 4 |
| **KY-040 Encoder** | CLK | `D6` | GPIO 12 |
| **KY-040 Encoder** | DT | `D7` | GPIO 13 |
| **KY-040 Encoder** | SW (Button) | `D3` | GPIO 0 |
| **Piezo-Buzzer** | + (Signal) | `D8` | GPIO 15 |
| **WS2812B LED (optional)** | DIN | `D4` | GPIO 2 |

![Gesamtverkabelung](Anschlussplan.svg)

### Arduino-Bibliotheken
Bitte installiere folgende Bibliotheken über den Arduino Bibliotheksverwalter:
* `U8g2` (by oliver)
* `WiFiManager` (by tzapu)
* `ArduinoJson` (Version 7.x)
* `Adafruit NeoPixel` (by Adafruit)

*(Die Bibliotheken `ESP8266WiFi`, `ESP8266WebServer`, `ESP8266mDNS`, `ESP8266HTTPClient`, `WiFiClientSecure`, `Wire`, `EEPROM`, `time` und `ArduinoOTA` sind bereits im ESP8266-Core enthalten.)*

---

## 🚀 Installation & Ersteinrichtung

Du musst den Quellcode **nicht** bearbeiten oder neu kompilieren. Alle Einstellungen (WLAN, API-Keys, Passwörter, Grenzwerte und `ntfy`-Push-Kanäle) werden nach dem Flashen bequem im Browser eingerichtet.

### Option 1: 1-Klick-Installation im Browser (Empfohlen)
1. Öffne den **[Circuit Boards & Grain Web-Flasher](https://mlin2133.github.io/Smart-Pro-Flasher/)** mit **Google Chrome**, **Microsoft Edge** oder **Brave**.
2. Verbinde deinen **Wemos D1 Mini (ESP8266)** per Daten-USB-Kabel mit dem Computer *(bei der **Smarten Spardose Pro** vorher `RX`/`TX` kurz abziehen)*.
3. Wähle dieses Projekt aus dem Dropdown-Menü, klicke auf **„Firmware jetzt per USB flashen“** und wähle den USB-COM-Port (`CH340` / `CP2102`) aus.

### Option 2: Fertige `.bin`-Datei herunterladen (für manuelles Flashen oder Browser-Update)
Falls du die Firmware lieber manuell einspielen möchtest, kannst du die aktuellste `.bin`-Datei direkt aus dem zentralen Firmware-Ordner herunterladen:
* 📥 **Direkt-Download:** (https://github.com/MLin2133/Smart-Pro-Flasher/raw/main/firmware/strompreis.bin)

### Ersteinrichtung nach dem Flashen
1. Verbinde dich nach dem Neustart mit dem offenen WLAN-Hotspot **`Strompreis-Setup`** und hinterlege im Portal (`http://192.168.4.1`) dein 2,4-GHz-Heimnetz.
2. Öffne anschließend **`http://strom.local`** im Browser und durchlaufe den **Ersteinrichtungs-Assistenten**.



### 2. Basis-Setup im Browser durchführen
1. Öffne anschließend im Browser **`http://strom.local`** (oder die auf dem OLED-Display unter *WLAN-INFO* angezeigte IP-Adresse).
2. Es erscheint automatisch der **Ersteinrichtungs-Assistent**:
   * **Admin- & OTA-Passwort** festlegen (mindestens 4 Zeichen; schützt Einstellungen und Over-the-Air-Updates)
   * **MwSt.-Faktor** prüfen/anpassen (Standard: `1.19` für 19 % MwSt. bzw. `1.00` für reine Netto-Preise)
   * **Festen Tarif-Aufschlag** in `ct/kWh` für Netzentgelte, Steuern und Abgaben eintragen (Standard: `18,50`)
   * **Preis-Alarm-Schwelle** in `ct/kWh` festlegen (Standard: `24,00`)
   * *(Optional)* **ntfy-Kanalname (Topic)** und **ntfy-Server** (Standard: `http://ntfy.sh`) für Push-Benachrichtigungen hinterlegen
3. Klicke auf **„Einrichtung abschließen & starten“** – alle Daten werden dauerhaft im EEPROM gespeichert und die aktuellen aWATTar-Börsenpreise werden sofort geladen.

---

## 🎛️ Bedienung am Gerät & im Browser

### Am Gerät (OLED & Drehencoder)
* **Standby & Aufwecken:** Nach 5 Minuten Inaktivität schaltet sich das Display automatisch ab. Der erste Dreh oder Klick weckt es mit einer kurzen Startanimation auf, ohne versehentlich Einstellungen zu verändern oder die Seite zu wechseln.
* **Navigation:** Durch **Drehen** wechselst du durch die 7 Menü-Ansichten:

| Seite | Titel | Funktion & Taster-Aktion (`Klick`) |
| :--- | :--- | :--- |
| **1** | **AKTUELL / GUENSTIG! / OFFLINE** | Zeigt den aktuellen Brutto-Endpreis (`ct`), einen Bereichsbalken zwischen 24h-Min und 24h-Max sowie Min/Max unten. **Klick:** Börsenpreise sofort aktualisieren. |
| **2** | **VERLAUF** | Kompaktes 24-Stunden-Balkendiagramm (die aktuelle Stunde wird als umrahmter Balken dargestellt). |
| **3** | **VORSCHAU** | Scrollbare Stundenliste (bis zu 48 Stunden im Voraus). **Drehen:** Scrollen. **Klick:** Zurück zur Hauptansicht. |
| **4** | **BESTE ZEIT** | Zeigt automatisch das günstigste 2-Stunden-Zeitfenster der nächsten 24 Stunden inklusive Durchschnittspreis. |
| **5** | **ALARM** | **Klick & Drehen:** Passt die Preisalarm-Schwelle in `0,5 ct`-Schritten dauerhaft im EEPROM an. |
| **6** | **TOENE** | **Klick:** Schaltet die akustischen Signale des Piezo-Buzzers dauerhaft `AN` oder `AUS`. |
| **7** | **WLAN-INFO** | Zeigt `http://strom.local`, die IP-Adresse, den Zeitpunkt des letzten API-Abrufs, die WLAN-Signalstärke (`dBm`) und ein Smartphone-Symbol bei aktiver Browser-Verbindung. |

### Im Web-Dashboard (`http://strom.local`)
* **Aktueller Strompreis, Bestzeit-Wahl & 30-Tage-Check:** Farbcodierte Preisanzeige (*Grün* = unter Alarm, *Gelb* = unter 24h-Schnitt, *Rot* = über Schnitt), 24h-Min/Schnitt/Max, umschaltbare **Bestzeit-Berechnung (`1h`, `2h`, `3h`, `4h`)** sowie automatischer **30-Tage-Durchschnittsvergleich**.
* **24-Stunden-Verlauf & Stundenpreise im Detail:** Interaktives farbcodiertes Balkendiagramm (aktuelle Stunde in Blau) sowie chronologische Stundenliste aller verfügbaren Day-Ahead-Preise inklusive **CSV-Export** (`strompreise_24h.csv`).
* **Einstellungen (passwortgeschützt):** Nach Eingabe deines Passworts lassen sich MwSt.-Faktor, Tarif-Aufschlag, Preis-Alarm, Preisspitzen-Warnung (`> 45,00 ct/kWh`), ntfy-Kanal & -Server, Nachtruhe-Zeiten, NTP-Zeitserver sowie Ton, Nachtruhe, Push und Status-LED (inkl. Test-Ton, LED-Test, Display aufwecken und Sofort-Abruf) steuern.

---

## 🔄 Kabellose Firmware-Updates (OTA & Browser)

Künftige Updates lassen sich auf drei Wegen ohne USB-Kabel einspielen:
1. **Direkt im Web-Dashboard (`http://strom.local`):** In der Arduino IDE über **Sketch → Kompilierte Binärdatei exportieren** eine `.bin`-Datei erzeugen, im entsperrten Einstellungsbereich unten auf den blauen Button **„Firmware-Update“** klicken und die `.ino.bin`-Datei auswählen – Upload und Neustart laufen vollautomatisch im Hintergrund.
2. **Über die Arduino IDE (ArduinoOTA):** Unter **Werkzeuge → Port → Netzwerk-Ports** (`strom @ lokale IP`) auswählen und direkt flashen (Passwort = dein Admin-/OTA-Passwort).
3. **Über das WiFiManager-Portal (`http://192.168.4.1`):** Falls der Hotspot `Strompreis-Setup` aktiv ist, lässt sich dort unter **„Update“** ebenfalls eine `.bin`-Datei hochladen.

---

## 🔒 Datenschutz, Sicherheit & Systemverwaltung

* Alle Einstellungen (WLAN, Passwort, Tarifdaten, Schwellenwerte, ntfy-Kanal sowie der 30-Tage-Durchschnittsspeicher) werden ausschließlich lokal im **EEPROM** deines ESP8266 abgelegt.
* Über den Button **„Einstellungen sichern“** im entsperrten Einstellungsbereich kannst du deine gesamte Konfiguration jederzeit als `strompreis_pro_backup.json` sichern und bei Bedarf wiederherstellen.
* Im entsperrten Einstellungsbereich stehen dir zudem folgende Verwaltungsfunktionen zur Verfügung:
  * **Admin / OTA Passwort ändern:** Aktualisiert das Passwort sofort im EEPROM und für kabellose OTA-Updates.
  * **WLAN zurücksetzen:** Löscht die gespeicherten WLAN-Zugangsdaten und startet den Hotspot `Strompreis-Setup` erneut (ideal für den Routerwechsel).
  * **Werkseinstellungen zurücksetzen:** Setzt die Konfiguration auf Werkseinstellungen zurück und startet den Einrichtungs-Assistenten neu.
  * **ESP neu starten:** Führt einen sauberen Neustart des ESP8266 aus.

---

## ☕ Unterstützung

Wenn dir dieses Projekt gefällt, du es erfolgreich nachgebaut hast und meine Arbeit freiwillig mit einem Kaffee unterstützen möchtest, freue ich mich sehr darüber:

[![GitHub Sponsors – Kaffee spendieren](https://img.shields.io/badge/GitHub%20Sponsors-Kaffee%20spendieren-EA4AAA?style=for-the-badge&logo=githubsponsors&logoColor=white)](https://github.com/sponsors/MLin2133)

---

## ⚠️ Haftungsausschluss & Sicherheitshinweis

Alle in diesem Repository bereitgestellten Schaltpläne, Quellcodes, 3D-Druckdateien und Anleitungen wurden nach bestem Wissen und Gewissen erstellt, dienen jedoch ausschließlich zu Informations- und Bastelzwecken.

* **Nachbau auf eigene Gefahr:** Der Nachbau, die Installation und der Betrieb der Hardware und Software erfolgen vollständig auf eigenes Risiko.
* **Elektrische Sicherheit:** Bei Projekten, die mit Kleinspannung (`bis 24V DC`), Wechselspannung (`8V–12V AC` Klingeltrafo) oder in der Nähe von Netzspannung (`230V AC`, z. B. im Sicherungskasten auf einer Hutschiene) betrieben werden, sind die geltenden VDE-Vorschriften und Sicherheitsregeln einzuhalten. Arbeiten an 230V-Anlagen dürfen ausschließlich von einer ausgebildeten Elektrofachkraft durchgeführt werden.
* **Keine Gewährleistung:** Es wird keinerlei Haftung oder Gewährleistung für die Richtigkeit, Vollständigkeit, Funktion sowie für eventuelle direkte oder indirekte Schäden an Personen, Geräten (z. B. ESP8266, FRITZ!Box, Uhrenmechanik) oder Gebäuden übernommen.
