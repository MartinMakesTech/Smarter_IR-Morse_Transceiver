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
* **Smartes Web-Dashboard & integrierte Anleitung:** Geführter Setup-Assistent beim ersten Start, Sende- und Live-Empfangs-Textfelder, Schnellwahl-Buttons (`SOS`, `Martin makes Tech`, `73`), Buzzer-/LED-Schalter, WPM-Geschwindigkeitsregler (`1–40 WPM`), Nachtruhe, JSON-Backup/Restore, dynamische WLAN- & Batterie-Symbole mit direktem mDNS-Link im Footer, eingebettete Bedienungsanleitung mit Schaltplan und Morse-Code-Übersicht (`/anleitung`) sowie kabellose Updates per ArduinoOTA und Browser-Upload (`.bin`).

---

## 🛠️ Benötigte Hardware & Bibliotheken

### Stückliste (pro Modul – für Zwei-Wege-Betrieb 2× benötigt)
* **1× Wemos D1 Mini (ESP8266)**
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

*(Hinweis: Beim `1738`-Empfänger sind Pin 1 `GND` und Pin 2 `VCC` im Vergleich zum `1838` vertauscht.)*

### Arduino-Bibliotheken
* `WiFiManager` (by tzapu)
* `ArduinoJson` (Version 7.x)
* `Adafruit SSD1306` & `Adafruit GFX Library`

---

## 🚀 Installation & Inbetriebnahme

1. **Sicherheitshinweis:** Stelle den Akku-Hauptschalter (`ON/OFF`) vor dem Anschließen eines USB-Kabels an den Wemos D1 Mini unbedingt auf **`OFF`**.
2. Lege den Haupt-Sketch (`Smarter_Morsecode_V3.ino`), **`anleitung.h`** und **`bootscreen.h`** in denselben Sketch-Ordner und flashe den Code auf beide Wemos D1 Mini Boards.
3. Verbinde dich nach dem Start mit dem WLAN-Hotspot **`Morse-Setup`** (ohne Passwort) und richte unter `http://192.168.4.1` dein 2,4-GHz-Heimnetz ein.
4. Öffne im Browser **`http://morse1.local`** (bzw. die vom Router vergebene IP-Adresse).
5. Vergib im Setup-Assistenten dein **Admin-/OTA-Passwort**, den **Gerätenamen** (`morse1` für Modul 1, `morse2` für Modul 2) sowie das **Start-Tempo in WPM** (auf beiden Modulen denselben Wert wählen).
6. Richte beide Module grob zueinander aus und sende deine erste Nachricht über das Web-Dashboard oder direkt über die Hand-Morsetaste – die empfangenen Zeichen erscheinen sofort im Browser und auf dem OLED-Display!

---

## 🖨️ 3D-Druck-Gehäuse (OpenSCAD)

Im Projekt ist ein parametrisches, zweigeteiltes Schnappgehäuse (`gehaeuse_ir_morse.scad`) enthalten, das alle Komponenten ohne Kleben aufnimmt:

* **Abgetrenntes 18650-Batteriefach:** Mit integrierten Klemmnasen für einen Standard-18650-Batteriehalter (~77 × 21 mm).
* **Optische Trennblende:** Ein 4 mm tiefer Schacht vor dem `1838`-Empfänger schirmt diesen vor seitlichem Raumlicht und Selbst-Blendung durch die benachbarte IR-Sende-LED ab.
* **Rückseitige Anschlüsse:** Passgenaue Aussparungen für die Ladebuchse des `TP4056`-Moduls (Micro-USB / USB-C) und den `ON/OFF`-Schiebeschalter (`SS12D00G3`).
* **Funktions-Deckel mit OLED & Gravur:** Enthält einen bündigen Sichtausschnitt (`25,5 × 8,4 mm`) samt Halterahmen für das `0,91"`-OLED-Display, einen Klemmring für den Ø 12-mm-Piezo-Summer samt Schallgitter, eine 12,2-mm-Bohrung für die Hand-Morsetaste (`KEY`), zwei Sichtlöcher für die Lade-LEDs (`CHG` / `FULL`) sowie eingravierte Beschriftungen auf der Oberseite.

### Druckempfehlungen
* **Ausrichtung:** Beide Teile flach auf dem Druckbett liegend drucken (den Deckel mit der gravierten Außenseite nach unten – die Spiegelung ist im OpenSCAD-Skript bereits berücksichtigt).
* **Material & Einstellungen:** **PLA** oder **PETG**, **0,2 mm Schichthöhe**, 20 % Infill, **keine Stützstrukturen (Supports)** erforderlich.
* **Export in OpenSCAD:** Über die Variable `part` am Anfang der Datei lassen sich Bodenwanne (`"base"`), Deckel (`"lid"`) oder beide Teile zusammen (`"both"`) als `.stl` exportieren.
