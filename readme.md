# 📡 IR-Morse Transceiver PRO (ESP8266 / Wemos D1 Mini)

Ein autarkes, akkubetriebenes **Zwei-Wege-Morse-Kommunikationsmodul** auf Basis des **Wemos D1 Mini (ESP8266)** mit integriertem **0,91"-OLED-Display** und **Hand-Morsetaste**. Zwei baugleiche Einheiten senden und empfangen Nachrichten per **38-kHz-Infrarotlicht** (Reichweite bis ca. 10 m, unempfindlich gegenüber normalem Raumlicht) und lassen sich wahlweise über ein **Dark-Mode-Web-Dashboard** im Browser oder komplett autark direkt am Gerät bedienen.

---

## ✨ Features

* **Optische Zwei-Wege-Kommunikation (38 kHz IR):** Sendet Nachrichten über eine 5-mm-Infrarot-LED (940 nm) mit Transistor-Treiberstufe (`D5`) und dekodiert eingehende Signale über einen `1838` / `TSOP4838`-Empfänger (`D6`) in Echtzeit.
* **0,91"-OLED-Display (`128×32`, I2C), Bootscreen & Auto-Standby:** Zeigt beim Start ein eigenes IR-Morse-Logo (`bootscreen.h`) und im Betrieb Gerätename, Status (`TX` / `RX` / `OK`), Akkuspannung sowie die empfangenen Morse-Nachrichten in großer Schrift an. Nach 60 Sekunden ohne Aktivität (sowie in der Nachtruhe) schaltet sich das Display stromsparend ab und wacht bei IR-Empfang oder einem stummen ersten Tastendruck auf `D7` sofort wieder auf.
* **Mobiler 18650-Akkubetrieb & Live-Messung (`A0`):** Versorgung über eine 18650-Li-Ion-Zelle mit `TP4056`-Lademodul (inkl. Schutzschaltung), `ON/OFF`-Hauptschalter, Stromsparmodus (`WiFi Light-Sleep`) sowie Live-Anzeige von Akkuspannung (`V`), Ladezustand (`%`) und farbigem Batterie-Symbol im Web-Dashboard.
* **Manuelle Hand-Morsetaste (`D7`):** Über einen eingebauten Drucktaster kann jederzeit direkt von Hand gemorst werden – inklusive 38-kHz-IR-Übertragung und Buzzer-Mithörton, auch ohne Smartphone oder aktive WLAN-Verbindung.
* **Nicht-blockierendes Multitasking (`millis()`):** Senden, Empfangen, Hand-Taste, OLED, Weboberfläche und OTA-Updates laufen parallel ohne Blockaden (inkl. 60-ms-Halbduplex-Schutz gegen eigenes IR-Echo).
* **Voller Zeichensatz & deutsche Umlaute:** Unterstützt Groß- und Kleinschreibung (`A–Z`, `a–z`), deutsche Umlaute (`ä, ö, ü, ß` als `AE, OE, UE, SS`), Zahlen (`0–9`) sowie alle gängigen ITU-Sonderzeichen.
* **Smartes Web-Dashboard & integrierte Anleitung:** Geführter Setup-Assistent beim ersten Start, Sende- und Live-Empfangs-Textfelder mit Live-Sendedauer-Anzeige, Schnellwahl-Buttons (`SOS`, `Martin makes Tech`, `73`), Buzzer-/LED-Schalter, WPM-Geschwindigkeitsregler (`1–40 WPM`), Nachtruhe, JSON-Backup/Restore, dynamische WLAN- & Batterie-Symbole mit direktem mDNS-Link im Footer, eingebettete Bedienungsanleitung mit Schaltplan und Morse-Code-Übersicht (`/anleitung`) sowie kabellose Updates per ArduinoOTA und Browser-Upload (`.bin`).

---

## 🛠️ Benötigte Hardware & Bibliotheken

### Stückliste (pro Modul – für Zwei-Wege-Betrieb 2× benötigt)
* **1× Wemos D1 Mini (ESP8266, 4 MB Flash)**
* **1× 0,91" OLED-Display (`128×32` Pixel, SSD1306, I2C)**
* **1× 5 mm Infrarot-Sende-LED (940 nm)**
* **1× NPN-Transistor (`BC337` oder `2N2222`)** + **1× `1 kΩ` Widerstand** (Basis) + **1× `33 Ω` Widerstand** (LED)
* **1× 38-kHz-Infrarot-Empfänger (`1838` / `VS1838B` oder `TSOP4838`)**
* **1× Piezo-Buzzer (passiv, Ø 12 mm)**
* **1× Drucktaster (Schließer, 12 mm Einbautaster)** als Hand-Morsetaste
* **1× 18650 Li-Ion Akku (3,7 V)** + **1× 18650 Batteriehalter**
* **1× `TP4056` Lademodul mit Schutzschaltung** (`B+`/`B-` & `OUT+`/`OUT-`)
* **1× Mini-Schiebeschalter (`SS12D00G3`)** für `ON/OFF`
* **1× `100 kΩ` Widerstand** für die Akku-Spannungsmessung an `A0`

### Pin-Belegung (Wemos D1 Mini)

| Bauteil | Pin am Bauteil | Wemos D1 Mini Pin | GPIO / Hinweis |
| :--- | :--- | :--- | :--- |
| **18650 Akku (3,7 V)** | Plus (`+`) / Minus (`-`) | – | An `TP4056` `B+` / `B-` |
| **TP4056 Last-Ausgang** | `OUT+` über `ON/OFF`-Schalter | `5V` & LED-Vorwid. | **Nicht an `3V3` anschließen!** |
| **TP4056 Last-Ausgang** | `OUT-` | `G` (GND) | Gemeinsame Masse |
| **Akku-Spannungsmessung** | `100 kΩ` an geschaltetes `+V` | `A0` | Misst bis `4,20 V` |
| **0,91" OLED Display** | `SCL` / `SDA` / `VCC` / `GND` | `D1` / `D2` / `3V3` / `G` | I2C-Adresse `0x3C` (`128×32`) |
| **IR-Sender (Treiber)** | Basis über `1 kΩ` (Emitter an `G`) | `D5` | GPIO 14 (`38 kHz` Träger) |
| **IR-Sende-LED (940 nm)** | Anode über `33 Ω` an `+V`, Kathode an `C` | – | Kollektor von `BC337`/`2N2222` |
| **IR-Empfänger (`1838`)** | Pin 1: `OUT` / Pin 2: `GND` / Pin 3: `VCC` | `D6` / `G` / `3V3` | GPIO 12 (`LOW` aktiv) |
| **Hand-Morsetaste** | Taster (Schließer gegen `GND`) | `D7` | GPIO 13 (`INPUT_PULLUP`) |
| **Piezo-Buzzer (passiv)** | Plus (`+`) / Minus (`-`) | `D8` / `G` | GPIO 15 (`PWM`-Ton) |
| **Interne Status-LED** | Onboard-LED (invertiert) | `D4` (`LED_BUILTIN`) | GPIO 2 |

*(Hinweis: Beim `1738`-Empfänger sind Pin 1 `GND` und Pin 2 `VCC` im Vergleich zum `1838` vertauscht. Da `D8` / GPIO 15 beim Booten auf LOW liegen muss, nur einen passiven Piezo-Buzzer verwenden.)*

### Schaltplan & Gesamtverkabelung

![Gesamtverkabelung](Anschlussplan.svg)

### Arduino-Bibliotheken
Bitte installiere folgende Bibliotheken über den Arduino Bibliotheksverwalter:
* `WiFiManager` (by tzapu)
* `ArduinoJson` (Version 7.x)
* `Adafruit SSD1306` & `Adafruit GFX Library`

*(Alle übrigen Bibliotheken inklusive `ESP8266WebServer`, `ESP8266mDNS`, `EEPROM`, `Wire` und `ArduinoOTA` sind bereits im ESP8266-Boardpaket enthalten.)*

---

## 🚀 Installation & Ersteinrichtung
Du musst den Quellcode nicht bearbeiten oder neu kompilieren. Alle Einstellungen (WLAN, API-Keys, Passwörter, Grenzwerte und ntfy-Push-Kanäle) werden nach dem Flashen bequem im Browser eingerichtet.

Option 1: 1-Klick-Installation im Browser (Empfohlen)
Öffne den **[Circuit Boards & Grain Web-Flasher](https://martinmakestech.github.io/Smart-Pro-Flasher/)** mit Google Chrome, Microsoft Edge oder Brave.
Verbinde deinen Wemos D1 Mini (ESP8266) per Daten-USB-Kabel mit dem Computer (bei der Smarten Spardose Pro vorher RX/TX kurz abziehen).
Wähle dieses Projekt aus dem Dropdown-Menü, klicke auf „Firmware jetzt per USB flashen“ und wähle den USB-COM-Port (CH340 / CP2102) aus.
Option 2: Fertige .bin-Datei herunterladen (für manuelles Flashen oder Browser-Update)
Falls du die Firmware lieber manuell einspielen möchtest, kannst du die aktuellste .bin-Datei direkt aus dem zentralen Firmware-Ordner herunterladen:

📥 Direkt-Download: (https://github.com/MartinMakesTech/Smart-Pro-Flasher/raw/main/firmware/morse.bin)

### 2. WLAN & Basis-Setup durchführen
1. Nach dem ersten Start erscheint der Bootscreen auf dem OLED-Display und der ESP8266 spannt für 3 Minuten einen offenen WLAN-Hotspot auf: **`Morse-Setup`** (ohne Passwort).
2. Verbinde dich per Smartphone oder PC mit **`Morse-Setup`**, öffne **`http://192.168.4.1`** und richte unter *Configure WiFi* dein 2,4-GHz-Heimnetz ein.
3. Öffne anschließend im Browser **`http://morse1.local`** (bzw. die vom Router vergebene IP-Adresse).
4. Es erscheint automatisch die **Ersteinrichtungs-Maske**:
   * **Admin- & OTA-Passwort** festlegen (mindestens 4 Zeichen; schützt Einstellungen und Over-the-Air-Updates)
   * **Gerätenamen** vergeben (`morse1` für Modul 1, `morse2` für Modul 2)
   * **Standard-Tempo in WPM** wählen (z. B. `10 WPM` – auf beiden Modulen denselben Wert einstellen)
5. Klicke auf **„Einrichtung abschließen & starten“** – beide Module sind nun einsatzbereit!

---

## 🎛️ Bedienung am Gerät & im Browser

### Am Gerät (OLED & Hand-Morsetaste)
* **Bootscreen & Auto-Standby:** Beim Start zeigt das 0,91"-OLED-Display das IR-Morse-Logo samt Ladebalken. Nach **60 Sekunden Inaktivität** (sowie während der Nachtruhe) schaltet sich das Display automatisch ab. Ein eingehendes IR-Signal weckt es sofort auf; ein kurzer erster Druck auf die Hand-Morsetaste (`D7`) weckt das Display stumm auf, ohne ein ungewolltes Zeichen zu senden.
* **Manuelles Morsen (`D7`):** Ab dem nächsten Drücken sendet der Taster direkt den 38-kHz-IR-Träger und gibt den Mithörton über den Buzzer aus – komplett autark auch ohne Smartphone oder WLAN-Verbindung.

### Im Web-Dashboard (`http://morse1.local` bzw. IP-Adresse)
* **Status-Karte:** Live-Datum & Uhrzeit, Gerätename, pulsierender Betriebsstatus (`BEREIT` / `SENDE IR-SIGNAL...` / `EMPFANGE IR-SIGNAL...`), aktuelles Tempo (`WPM` / `ms`), Tonhöhe (`Hz`) sowie Live-Morsezeichen-Puffer (`RX-Puffer`).
* **Nachricht senden (IR):** Eingabefeld mit Live-Zeichenzähler und berechneter Sendedauer, Schnellwahl-Buttons (`SOS`, `Martin makes Tech`, `73`) sowie **Stopp**-Taste zum sofortigen Abbrechen.
* **Empfangene Nachricht (IR):** Live-Dekodierung eingehender Nachrichten inklusive Zeichen- und Sendezähler sowie **Löschen**-Button.
* **Audio & Tempo:** Direkte Umschalter ohne Passwort für **Buzzer (`AN`/`AUS`)**, **LED (`AN`/`AUS`)**, **Test-Ton** und stufenloser **WPM-Schieberegler (`1–40 WPM`)**.
* **Einstellungen (Passwortgeschützt):** mDNS-Gerätename, WPM, Buzzer-Tonhöhe (`200–4000 Hz`), Nachtruhe-Zeitraum (Buzzer, LED & OLED aus), NTP-Server, JSON-Backup (`morse_transceiver_backup.json`) & Restore, Passwortwechsel, WLAN-/Werks-Reset, Neustart sowie direktes `.bin`-Firmware-Update.
* **Footer & integrierte Anleitung:** Zeigt WLAN-Signalstärke (`dBm`), Batteriespannung (`V`) und Prozent mit farbigem Batterie-Symbol, klickbaren mDNS-Link, Systemdiagnose (`Uptime`, freies `RAM`, `Reset-Grund`) sowie den direkten Link zur eingebetteten Bedienungsanleitung samt Schaltplan und Morse-Code-Übersicht (`/anleitung`).

---

## 🔄 Kabellose Firmware-Updates (OTA & Browser)

Künftige Updates lassen sich auf drei Wegen ohne USB-Kabel einspielen (besonders praktisch im eingebauten Akku-Betrieb):
1. **Direkt im Web-Dashboard:** In der Arduino IDE über **Sketch → Kompilierte Binärdatei exportieren** eine `.bin`-Datei erzeugen, im entsperrten Einstellungsbereich unten auf den blauen Button **„Firmware-Update“** klicken und die `.ino.bin`-Datei auswählen.
2. **Über die Arduino IDE (ArduinoOTA):** Unter **Werkzeuge → Port → Netzwerk-Ports** (`morse1 @ lokale IP`) auswählen und direkt flashen (Passwort = dein Admin-/OTA-Passwort).
3. **Über das WiFiManager-Portal (`http://192.168.4.1`):** Falls der Hotspot `Morse-Setup` aktiv ist, lässt sich dort unter **„Update“** ebenfalls eine `.bin`-Datei hochladen.

---

## 🔒 Datenschutz, Sicherheit & Systemverwaltung

* Alle Zugangsdaten (WLAN, Admin-Passwort) sowie die Morse- und Geräteparameter werden ausschließlich lokal im **EEPROM** bzw. Flash-Speicher deines ESP8266 abgelegt.
* Über den Button **„Sichern“** im entsperrten Einstellungsbereich kannst du deine gesamte Konfiguration jederzeit als `.json`-Datei sichern (`morse_transceiver_backup.json`) und bei Bedarf wiederherstellen.

---

## ⚡ Akku-Betrieb, Laden & Sicherheitshinweise

* **Laden über TP4056:** Schließe ein 5-V-USB-Netzteil an die Ladebuchse des TP4056 an (`CHG` Rot = lädt mit ca. 1 A, `FULL` Blau/Grün = voll bei 4,2 V). Zum reinen Laden kann der `ON/OFF`-Schalter auf `OFF` bleiben.
* **Tiefentladeschutz:** Der 18650-Akku wird an `B+` / `B-` und die Last an `OUT+` / `OUT-` angeschlossen. Sinkt die Akkuspannung unter ca. 2,5 V, trennt die Schutzschaltung die Last automatisch (zum Freigeben kurz per USB anladen).
* **Wichtige Sicherheitshinweise:**
  * `OUT+` (über den Schalter) ausschließlich an den **`5V`-Pin** des Wemos D1 Mini anschließen – **niemals direkt an `3V3`** (Zerstörungsgefahr!).
  * Niemals den Akku-Schalter auf `ON` lassen, während gleichzeitig ein USB-Kabel am Wemos D1 Mini selbst angeschlossen ist.

---

## 🖨️ 3D-Druck-Gehäuse (OpenSCAD)

Im Projekt ist ein parametrisches, zweigeteiltes Schnappgehäuse (`gehaeuse_ir_morse.scad`) enthalten, das alle Komponenten ohne Kleben aufnimmt:

* **Abgetrenntes 18650-Batteriefach:** Mit integrierten Klemmnasen für einen Standard-18650-Batteriehalter (~77 × 21 mm).
* **Optische Trennblende:** Ein 4 mm tiefer Schacht vor dem `1838`-Empfänger schirmt diesen vor seitlichem Raumlicht und Selbst-Blendung durch die benachbarte IR-Sende-LED ab.
* **Rückseitige Anschlüsse:** Passgenaue Aussparungen für die Ladebuchse des `TP4056`-Moduls (Micro-USB / USB-C) und den `ON/OFF`-Schiebeschalter (`SS12D00G3`).
* **Funktions-Deckel mit OLED & Gravur:** Enthält einen bündigen Sichtausschnitt (`25,5 × 8,4 mm`) samt Halterahmen für das `0,91"`-OLED-Display, einen Klemmring für den Ø 12-mm-Piezo-Summer samt Schallgitter, eine 12,2-mm-Bohrung für die Hand-Morsetaste (`KEY`), zwei Sichtlöcher für die Lade-LEDs (`CHG` / `FULL`) sowie eingravierte Beschriftungen auf der Oberseite.
* **Druckempfehlungen:**
  * **Ausrichtung:** Beide Teile flach auf dem Druckbett liegend drucken (den Deckel mit der gravierten Außenseite nach unten – die Spiegelung ist im OpenSCAD-Skript bereits berücksichtigt).
  * **Material & Einstellungen:** **PLA** oder **PETG**, `0,20 mm` Schichthöhe, `20 %` Infill, **keine Stützstrukturen (Supports)** erforderlich.
  * **Export in OpenSCAD:** Über die Variable `part` am Anfang der Datei lassen sich Bodenwanne (`"base"`), Deckel (`"lid"`) oder beide Teile zusammen (`"both"`) als `.stl` exportieren.

---

## ☕ Unterstützung

Wenn dir dieses Projekt gefällt, du es erfolgreich nachgebaut hast und meine Arbeit freiwillig mit einem Kaffee unterstützen möchtest, freue ich mich sehr darüber:

[![GitHub Sponsors – Kaffee spendieren](https://img.shields.io/badge/GitHub%20Sponsors-Kaffee%20spendieren-EA4AAA?style=for-the-badge&logo=githubsponsors&logoColor=white)](https://github.com/sponsors/MartinMakesTech)

---

## ⚠️ Haftungsausschluss & Sicherheitshinweis

Alle in diesem Repository bereitgestellten Schaltpläne, Quellcodes, 3D-Druckdateien und Anleitungen wurden nach bestem Wissen und Gewissen erstellt, dienen jedoch ausschließlich zu Informations- und Bastelzwecken.

* **Nachbau auf eigene Gefahr:** Der Nachbau, die Installation und der Betrieb der Hardware und Software erfolgen vollständig auf eigenes Risiko.
* **Elektrische Sicherheit:** Bei Projekten, die mit Lithium-Ionen-Akkus (`18650`), Kleinspannung oder in der Nähe von Netzspannung betrieben werden, sind die geltenden Sicherheits- und VDE-Vorschriften einzuhalten. Lithium-Ionen-Zellen dürfen niemals kurzgeschlossen, verpolt oder ohne funktionierende Schutzschaltung betrieben werden.
* **Keine Gewährleistung:** Es wird keinerlei Haftung oder Gewährleistung für die Richtigkeit, Vollständigkeit, Funktion sowie für eventuelle direkte oder indirekte Schäden an Personen, Geräten oder Gebäuden übernommen.
