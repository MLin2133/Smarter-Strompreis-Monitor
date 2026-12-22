#pragma once
#include <Arduino.h>

const char anleitung_text[] PROGMEM = R"rawliteral(
Smarter Strompreis-Monitor Pro – Projektbeschreibung & Bedienungsanleitung

1. Funktionsbeschreibung
Der Smarter Strompreis-Monitor Pro ist ein intelligentes, vollständig lokal im Heimnetz arbeitendes Energie-Display auf Basis eines Wemos D1 Mini (ESP8266) und eines 1,3-Zoll-OLED-Displays. Der Monitor ruft alle 15 Minuten (sowie exakt zu jedem vollen Stundenwechsel) die aktuellen und zukünftigen Day-Ahead-Börsenstrompreise für Deutschland über die aWATTar-API ab, rechnet sie automatisch mit deinem individuellen Mehrwertsteuer-Faktor und deinen festen Netzentgelten/Abgaben in echte Endkundenpreise (ct/kWh) um und speichert alle Einstellungen sowie einen 30-Tage-Durchschnittsspeicher dauerhaft im internen Speicher (EEPROM).

Highlights & Ausstattung
• Zero-Code-Inbetriebnahme (Web-Setup-Assistent): Nach dem Flashen sind keinerlei Änderungen am Quellcode nötig – nach der WLAN-Verbindung startet automatisch ein geführter Einrichtungs-Assistent im Browser (http://strom.local) zur Festlegung von Passwort, MwSt.-Faktor, Tarif-Aufschlag, Preis-Alarm und optionalem Push-Kanal.
• Lokale Bedienung (7 Menüseiten): Kontrastreiches 1,3-Zoll-OLED-Display (SH1106, um 180° gedreht) mit Drehgeber (Rotary Encoder), individueller Startgrafik (bootscreen.h) inklusive ML-Monogramm, Live-Preis-Anzeige mit 24h-Bereichsbalken, kompaktem 24h-Balkendiagramm, scrollbarer Stunden-Vorschau, automatischer Berechnung des günstigsten 2-Stunden-Zeitfensters („Beste Zeit“), direkt am Gerät einstellbarer Preisalarm-Schwelle, akustischem Feedback über einen Piezo-Buzzer sowie einer optionalen WS2812B-Status-LED (Grün = unter Alarmpreis, Gelb = unter 24h-Schnitt, Rot = Preisspitze).
• Smartes Web-Dashboard (http://strom.local): Live-Datum & Uhrzeit, farbcodierter aktueller Strompreis, 24h-Tiefstwert, Durchschnitt und Höchstwert, umschaltbares Bestzeit-Fenster (1h, 2h, 3h, 4h – ideal für Waschmaschine, Trockner, Spülmaschine oder E-Auto), 30-Tage-Durchschnittsvergleich, interaktives 24-Stunden-Balkendiagramm, detaillierte Stundenliste, CSV-/Excel-Export, JSON-Backup & Restore sowie passwortgeschützte Einstellungen für MwSt.-Faktor, Tarif-Aufschlag, Preis-Alarm, Preisspitzen-Warnung, ntfy-Kanal/Server, Nachtruhe-Zeiten, NTP-Zeitserver, Status-LED, Display-Aufwecken, Passwort-Änderung, WLAN-/Werks-Reset, ESP-Neustart und direktes Browser-Firmware-Update (.bin).
• Flexible Push-Mitteilungen (ntfy.sh oder eigener ntfy-Server): Sofortige Benachrichtigung inklusive akustischem Signal und LED-Blitz, sobald der aktuelle Stundenpreis unter deine definierte Alarm-Schwelle fällt oder deine Preisspitzen-Warnung (Negativ-Alarm, Standard: > 45,00 ct/kWh) überschreitet (jeweils maximal einmal pro Stunde, unter Berücksichtigung der Nachtruhe), sowie Bestätigungen bei Einstellungs- und Passwort-Änderungen.
• WLAN & kabellose Updates (OTA & Web-Updater): Integrierter WiFiManager (WLAN: Strompreis-Setup / IP: http://192.168.4.1), automatische Uhrzeit-Synchronisation (NTP) inklusive Nachtruhe (Standard: 22:00–07:00 Uhr) sowie kabellose Firmware-Updates sowohl direkt aus der Arduino IDE (ArduinoOTA) als auch per .bin-Upload direkt im Web-Dashboard.

2. Inbetriebnahme & Erste Einrichtung

Schritt 1: Firmware flashen & WLAN verbinden (WiFiManager)
1. Flashe den Sketch ohne vorherige Code-Anpassung auf deinen Wemos D1 Mini (ESP8266).
2. Nach dem Start öffnet das Gerät automatisch für 3 Minuten (180 Sekunden) den WLAN-Hotspot „Strompreis-Setup“.
3. Verbinde dich mit deinem Smartphone oder PC mit „Strompreis-Setup“ (ohne Passwort), öffne im Browser http://192.168.4.1, tippe auf „Configure WiFi“, wähle dein 2,4-GHz-Heimnetz aus, gib das WLAN-Passwort ein und bestätige mit „Save“.

Schritt 2: Ersteinrichtung im Browser (Setup-Assistent)
1. Sobald der Monitor mit deinem WLAN verbunden ist, zeigt das OLED-Display den Hinweis „Ersteinrichtung: http://strom.local“.
2. Öffne http://strom.local im Browser – es erscheint automatisch der Einrichtungs-Assistent:
   • Lege dein persönliches Admin- & OTA-Passwort fest (mindestens 4 Zeichen).
   • Prüfe oder passe deinen MwSt.-Faktor (Standard: 1.19), deinen festen Tarif-Aufschlag in ct/kWh (Standard: 18,50) und deine Preis-Alarm-Schwelle (Standard: 24,00 ct/kWh) an.
   • Optional: Hinterlege deinen persönlichen ntfy-Kanalnamen (Topic) sowie die ntfy-Server-Adresse (Standard: http://ntfy.sh oder dein lokaler Heimserver).
3. Klicke auf „Einrichtung abschließen & starten“ – alle Daten werden dauerhaft im EEPROM gespeichert, die aktuellen Börsenpreise werden sofort geladen und das normale Web-Dashboard öffnet sich.

Schritt 3: Smartphone-Benachrichtigungen (ntfy)
1. Öffne die App ntfy (Android / iOS) auf deinem Smartphone.
2. Tippe auf + (Thema abonnieren) und wähle deinen Server (Standard: http://ntfy.sh oder deinen lokalen ntfy-Server).
3. Trage deinen im Setup gewählten Kanalnamen (Topic) ein und bestätige mit Abonnieren.

3. Bedienungsanleitung am Gerät (OLED & Drehgeber)
Beim Einschalten zeigt das Display für 3,5 Sekunden den Startbildschirm („SMARTER STROMPREIS – SPOT PRO“) mit Blitz-Symbol und deinem ML-Logo unten rechts. Nach 5 Minuten Inaktivität schaltet sich das Display automatisch in den Energiesparmodus ab – ein erster Dreh oder Klick weckt es zunächst mit einem 1,5-sekündigen Startbildschirm wieder auf, ohne dabei versehentlich die Seite zu wechseln oder eine Aktion auszulösen.
Durch Drehen wechselst du zwischen den 7 Menü-Ansichten (oben links wird die aktuelle Uhrzeit im Minutentakt aktualisiert und oben rechts das Datum eingeblendet):
1. AKTUELL / GÜNSTIG! / OFFLINE (Hauptansicht): Zeigt den aktuellen Brutto-Endpreis in ct/kWh, den Fortschrittsbalken zwischen 24h-Tiefst- und Höchstwert sowie Min/Max unten. Unterhalb der Alarm-Schwelle wechselt der Titel auf „GUENSTIG!“, bei unterbrochener API-Verbindung auf „OFFLINE“. Klick lädt aktuelle Daten nach.
2. 24H VERLAUF: Kompaktes 24-Stunden-Balkendiagramm (aktuelle Stunde als umrahmter Balken).
3. VORSCHAU: Scrollbare Stundenliste (bis zu 48 Stunden im Voraus). Klick kehrt zur Hauptansicht zurück.
4. BESTE ZEIT: Berechnet automatisch das günstigste 2-Stunden-Zeitfenster der nächsten 24 Stunden inklusive Durchschnittspreis.
5. PREISALARM: Klick aktiviert den Bearbeitungsmodus, Drehen verändert die Schwelle in 0,5-ct-Schritten, erneuter Klick speichert im EEPROM.
6. TÖNE: Klick schaltet die akustischen Signale dauerhaft AN oder AUS.
7. WLAN-INFO: Zeigt http://strom.local, IP-Adresse, den Zeitpunkt des letzten API-Abrufs („Stand HH:MM Uhr“ bzw. „Offline“), die WLAN-Signalstärke in dBm inklusive 4-Ring-Fächersymbol (bei getrennter Verbindung durchgestrichen) und rechts ein Smartphone-Symbol mit Häkchen bei aktiver Browser-Verbindung.

4. Bedienung über das Web-Dashboard & OTA-Updates
Öffne im Browser http://strom.local (oder die auf Seite 7 angezeigte IP-Adresse):
• Live-Preis, Statistik, 1h–4h-Empfehlung & 30-Tage-Check: Zeigt oben Live-Datum und Uhrzeit, den aktuellen Strompreis (Grün, Gelb oder Rot), das gültige Stundenfenster, 24h-Tiefstwert, 24h-Durchschnitt, 24h-Spitzenwert, eine 4er-Auswahl (1h, 2h, 3h, 4h) für das günstigste zusammenhängende Zeitfenster (ideal für Waschmaschine, Trockner, Spülmaschine oder E-Auto) sowie den 30-Tage-Durchschnittsvergleich (zeigt an, ob der heutige Tag günstiger oder teurer als der im EEPROM gespeicherte 30-Tage-Schnitt ist).
• 24-Stunden-Verlauf & Stundenliste: Visualisiert die kommenden 24 Stunden als farbcodiertes Balkendiagramm (aktuelle Stunde in Blau) und listet darunter alle verfügbaren Stundenpreise chronologisch auf.
• CSV-/Excel-Export: Über den roten Button „Als CSV Datei speichern“ lädst du alle aktuell geladenen Stundenpreise als Excel-kompatible Tabelle (strompreise_24h.csv) herunter.
• Einheitliche Button-Farben & Rückmeldung: Alle Bedienungs- und Aktions-Buttons sind Blau, alle Speicher- und Sicherungs-Buttons Grün, alle CSV-Export- und Reset-Buttons Rot, der Passwort-Ändern-Button Pink und der Neustart-Button Lila gestaltet; beim Anklicken bestätigen die Buttons ihre Ausführung direkt auf der Schaltfläche (z. B. „Gespeichert ✓“).
• Passwortgeschützte Einstellungen:
  • Einstellungen entsperren: Alle Konfigurationsfelder sind durch dein im Setup festgelegtes Admin- / OTA-Passwort geschützt und werden erst nach Eingabe und Klick auf „Entsperren“ freigeschaltet.
  • MwSt.-Faktor, Tarif-Aufschlag, Preis-Alarm & Preisspitzen-Warnung: Passe den Mehrwertsteuer-Faktor (z. B. 1.19 für 19 % MwSt. oder 1.00 für reine Netto-Börsenpreise), deine festen Netzentgelte/Steuern in ct/kWh, die Alarm-Schwelle für günstigen Strom sowie die Preisspitzen-Warnung (Negativ-Alarm oberhalb einer hohen Schwelle, z. B. 45,00 ct/kWh) an.
  • ntfy-Kanal, ntfy-Server, Nachtruhe-Zeiten & NTP-Zeitserver anpassen: Ändere jederzeit den ntfy-Kanalnamen, die Adresse des ntfy-Servers, den Nachtruhe-Zeitraum (von–bis Uhr, Standard: 22–7 Uhr) sowie die Adresse des NTP-Zeitservers über ihre eigenen Speicher-Buttons direkt im Browser.
  • Bedienung (Ton, Nachtruhe, Push, Status-LED, Display aufwecken & Abruf): Schalte Piezo-Töne, Nachtruhe, ntfy-Push und die optionale WS2812B-Status-LED dauerhaft AN oder AUS, teste die Alarm-Melodie über „Test-Ton“, lasse die Status-LED über „LED-Test“ einmal das komplette Regenbogen-Farbspektrum durchlaufen, wecke das OLED-Display aus dem Standby über „Display aufwecken“ auf oder lade über „Jetzt abrufen“ sofort die neuesten Börsendaten von aWATTar nach.
  • Backup & Wiederherstellung (JSON): Mit „Einstellungen sichern“ lädst du alle gespeicherten Tarif- und Systemeinstellungen als Datei (strompreis_pro_backup.json) herunter. Über „Wiederherstellen“ wählst du eine gesicherte .json-Datei aus und übernimmst alle Werte zurück ins EEPROM.
  • Admin / OTA Passwort ändern: Ändere direkt im Browser über den pinken Button „Passwort ändern“ dein gemeinsames Admin- und OTA-Passwort (4–31 Zeichen).
  • Einstellungen Zurücksetzen und ESP8266 neu starten: Über die beiden roten Buttons kannst du entweder ausschließlich die WLAN-Zugangsdaten löschen („WLAN zurücksetzen“ – öffnet beim Neustart wieder den Hotspot „Strompreis-Setup“) oder über „Werkseinstellungen (Setup)“ alle Konfigurationen zurücksetzen und den Einrichtungs-Assistenten neu starten. Der lila Button „ESP neu starten“ startet den Wemos D1 Mini sauber neu.
  • Firmware-Update (.bin Datei) direkt im Browser: Über den blauen Button „Firmware-Update“ ganz unten wählst du eine in der Arduino IDE exportierte .bin-Firmwaredatei direkt aus – Upload und Neustart laufen vollautomatisch im Hintergrund.
• Kabellose Firmware-Updates (ArduinoOTA): Künftige Code-Anpassungen können außerdem direkt aus der Arduino IDE über Werkzeuge -> Port -> Netzwerk-Ports (strompreis @ lokale IP) per WLAN hochgeladen werden.
• Fußzeile (WLAN-Status, Easter-Egg & System-Diagnose): In der oberen Zeile der Fußzeile werden links die WLAN-Empfangsstärke in Prozent und dBm inklusive 4-Balken-Symbol und rechts „Strompreis Pro“ samt ML-Logo angezeigt; darunter stehen zentriert das π-Easter-Egg sowie die laufende System-Diagnose (Uptime, freier RAM und letzter Reset-Grund).

5. Technischer Anschlussplan (Wemos D1 Mini / ESP8266)

A. Pin-Belegung am Wemos D1 Mini
Bauteil	Pin am Bauteil	Ziel-Pin	Hinweis / Besonderheit
1,3" OLED Display (SH1106)	VCC / GND	Wemos 3V3 / G	Stromversorgung (3,3V)
1,3" OLED Display (SH1106)	SCL / SDA	Wemos D1 / D2	I2C Takt- und Datenleitung (im Code um 180° gedreht: U8G2_R2)
Drehgeber (KY-040)	+ / GND	Wemos 3V3 / G	Stromversorgung (3,3V)
Drehgeber (KY-040)	CLK / DT / SW	D6 / D7 / D3	Drehrichtung A/B und Tastendruck
Piezo-Buzzer (passiv)	+ / -	Wemos D8 / G	PWM-Signal für Klick-Töne & Preis-Alarm-Melodie
WS2812B LED (1 Pixel, optional)	DIN / 5V / GND	Wemos D4 / 5V / G	Farbliche Preisanzeige & Alarm-Blitz

B. Stromversorgung & Hinweise zum Aufbau
• Spannungsversorgung: Der Wemos D1 Mini wird über ein handelsübliches 5V-USB-Netzteil versorgt. Alle GND-Leitungen der Bauteile müssen miteinander verbunden sein.
• Display-Ausrichtung: Falls das Display auf dem Kopf steht, in der Hauptdatei bei der Initialisierung von u8g2 zwischen U8G2_R0 (0°) und U8G2_R2 (180°) wechseln.
• Preisberechnung: Endpreis (ct/kWh) = (aWATTar Börsenpreis in EUR/MWh / 10) * MwSt.-Faktor + Tarif-Aufschlag (ct/kWh).
)rawliteral";
