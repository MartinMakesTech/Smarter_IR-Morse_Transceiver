#pragma once
#include <Arduino.h>

const char anleitung_text[] PROGMEM = R"rawliteral(
IR-Morse Transceiver PRO (ESP8266 / Wemos D1 Mini) – Projektbeschreibung & Bedienungsanleitung

1. Funktionsbeschreibung & Ausstattung
Der IR-Morse Transceiver PRO ist ein autark arbeitendes Zwei-Wege-Kommunikationsmodul auf Basis eines Wemos D1 Mini (ESP8266). Über eine 940-nm-Infrarot-Sende-LED (38-kHz-Trägerfrequenz) und einen 38-kHz-IR-Empfänger (1838 / TSOP4838) senden und empfangen zwei baugleiche Module Nachrichten per internationalem Morsecode – unempfindlich gegenüber Raumlicht, mobil per 18650-Akku und steuerbar über Browser, Hand-Morsetaste sowie ein integriertes 0,91"-OLED-Display.

Highlights:
- Zero-Code-Inbetriebnahme (Web-Setup-Assistent): Nach dem ersten WLAN-Connect startet automatisch ein Einrichtungs-Assistent im Browser für Admin-/OTA-Passwort, Gerätename (mDNS) und Standard-Tempo (WPM).
- 0,91"-OLED-Display (128x32) & Hand-Morsetaste: Empfangene Texte, Live-Puffer, Status (TX/RX/OK) und Akkuspannung werden direkt auf dem OLED-Display angezeigt – für echten mobilen Betrieb auch ohne Smartphone.
- Echtzeit-Verarbeitung & Halbduplex: Senden, Empfangen, Hand-Taster, OLED, Webserver und OTA laufen parallel ohne delay()-Blockaden; eine 60-ms-Schutzzeit verhindert Selbst-Blendung durch eigene IR-Reflexionen.
- Voller Zeichensatz & deutsche Umlaute: Unterstützt Groß- und Kleinschreibung (A–Z, a–z), deutsche Umlaute (ä, ö, ü, ß als AE, OE, UE, SS), Zahlen (0–9) sowie alle gängigen ITU-Sonderzeichen.
- Smartes Web-Dashboard: Live-Statusanzeige, Sende-Textfeld mit Schnellwahl-Buttons (SOS, Martin makes Tech, 73), Live-Empfangsfeld, Buzzer-/LED-Schalter, Test-Ton-Button, WPM-Geschwindigkeitsregler (1–40 WPM), Live-Akkuanzeige sowie passwortgeschützte Einstellungen (Gerätename, Buzzer-Frequenz in Hz, Nachtruhe-Zeitraum, NTP-Server, JSON-Backup & Restore, Passwort-Änderung, WLAN-/Werks-Reset, Neustart und Browser-Firmware-Update).

--------------------------------------------------------------------------------

2. Hardware, Aufbau & Anschlussplan (Wemos D1 Mini)
(Siehe auch den grafischen Verdrahtungsplan ganz unten auf dieser Seite.)

- 18650 Akku & TP4056 (mit Schutzschaltung):
  - 18650 Li-Ion Zelle (3,7 V): Plus (+) an TP4056 B+, Minus (-) an TP4056 B-.
  - Last-Ausgang: TP4056 OUT+ über den ON/OFF-Schiebeschalter an Wemos 5V (NICHT an 3V3!) und an den 33-Ohm-Vorwiderstand der IR-LED. TP4056 OUT- an Wemos G (GND).
- Akku-Spannungsmessung (Pin A0):
  - 100-kOhm-Widerstand zwischen dem geschalteten Pluspol (+V nach dem ON/OFF-Schalter) und Wemos A0.
- 0,91"-OLED-Display (128x32 Pixel, SSD1306, I2C):
  - VCC an 3V3, GND an G (GND), SCL an Wemos D1 (GPIO 5), SDA an Wemos D2 (GPIO 4).
- IR-Sender (Pin D5 / GPIO 14 – bis 10 m Reichweite):
  - Wemos D5 über 1-kOhm-Widerstand an Basis (B) eines NPN-Transistors (BC337 oder 2N2222).
  - Emitter (E) an G (GND).
  - Geschaltetes +V (5V) über 33-Ohm-Widerstand an Anode (+) der 5-mm-IR-LED (940 nm), Kathode (-) an Kollektor (C) des Transistors.
- IR-Empfänger 1838 (Pin D6 / GPIO 12):
  - Blick von vorne auf die Linse (Beinchen nach unten): Pin 1 (links) = OUT an Wemos D6, Pin 2 (Mitte) = GND an G, Pin 3 (rechts) = VCC an 3V3. (Achtung: Bei einem 1738-Empfänger sind Pin 1 = GND und Pin 2 = VCC vertauscht!)
- Hand-Morsetaste (Pin D7 / GPIO 13):
  - Drucktaster (Schließer) zwischen Wemos D7 und G (GND).
- Piezo-Buzzer (passiv, Pin D8 / GPIO 15):
  - Plus (+) an Wemos D8, Minus (-) an G (GND).
- Interne Status-LED:
  - Onboard-LED an D4 (GPIO 2, invertiert) blinkt beim Senden und Empfangen synchron mit.

--------------------------------------------------------------------------------

3. Inbetriebnahme & Erste Einrichtung

Schritt 1: Firmware flashen & WLAN verbinden (WiFiManager)
1. WICHTIG: Stelle den Akku-Hauptschalter auf OFF, bevor du das USB-Kabel am Wemos D1 Mini anschließt!
2. Lege den Haupt-Sketch, anleitung.h und bootscreen.h in denselben Sketch-Ordner und flashe den Code auf beide Wemos D1 Mini Boards.
3. Nach dem Start erscheint der Bootscreen auf dem OLED und das Gerät öffnet für 3 Minuten den WLAN-Hotspot „Morse-Setup“.
4. Verbinde dich per Smartphone oder PC mit „Morse-Setup“ (ohne Passwort), öffne http://192.168.4.1, wähle unter „Configure WiFi“ dein 2,4-GHz-WLAN aus und speichere die Zugangsdaten.

Schritt 2: Ersteinrichtung im Browser (Setup-Assistent)
1. Öffne im Browser http://morse1.local (bzw. die vom Router vergebene IP-Adresse).
2. Lege dein Admin- & OTA-Passwort fest (mindestens 4 Zeichen).
3. Vergib für das erste Modul den Gerätenamen „morse1“ und für das zweite Modul „morse2“, damit beide eindeutig über http://morse1.local und http://morse2.local erreichbar sind.
4. Stelle auf beiden Modulen dasselbe Standard-Tempo (z. B. 10 WPM) ein und klicke auf „Einrichtung abschließen & starten“.

--------------------------------------------------------------------------------

4. Bedienung (Web-Dashboard, OLED & Hand-Morsetaste)
- Nachricht senden (Web-UI): Text in das obere Textfeld eingeben und auf „Per IR morsen“ klicken (oder einen der Schnellwahl-Buttons nutzen). Mit „Stopp“ wird eine laufende Sendung sofort abgebrochen.
- Manuelle Hand-Morsetaste (D7): Über den eingebauten Drucktaster (zwischen D7 und GND) kannst du jederzeit direkt von Hand morsen – auch ohne Smartphone oder aktive WLAN-Verbindung. Befindet sich das OLED-Display im Ruhemodus, weckt ein kurzer erster Tastendruck das Display stumm auf, ohne ein Signal zu senden; ab dem nächsten Drücken wird regulär gemorst.
- Empfangene Nachricht (IR & OLED): Eingehende Morse-Signale des Partnermoduls werden in Echtzeit dekodiert und erscheinen sowohl live im Browser als auch in großer Schrift auf dem 0,91"-OLED-Display.
- Audio & Tempo: Über „Buzzer: AN/AUS“ lässt sich der Piezo-Buzzer jederzeit ohne Passwort ein- oder ausschalten; über den Schieberegler passt du das Morse-Tempo stufenlos von 1 bis 40 WPM an (auf beiden Modulen gleich einstellen!).
- Einstellungen (passwortgeschützt): Nach Klick auf „Entsperren“ lassen sich mDNS-Gerätename, WPM, Buzzer-Tonhöhe (Hz), Nachtruhe-Zeiten, NTP-Server, JSON-Backups, Passwort, Resets und .bin-Firmware-Updates verwalten.

--------------------------------------------------------------------------------

5. Akku-Betrieb, Laden & Stromsparmodus
- Laden über TP4056:
  - Schließe ein 5-V-USB-Netzteil an die Ladebuchse des TP4056 an.
  - Rote LED (CHG) leuchtet: Akku wird geladen (Ladestrom ca. 1 A).
  - Blaue / Grüne LED (FULL) leuchtet: Ladevorgang abgeschlossen (4,2 V).
  - Zum reinen Laden kann der ON/OFF-Schalter auf OFF bleiben.
- Schutzschaltung & Sicherheit:
  - Sinkt die Akkuspannung unter ca. 2,5 V, trennt die Schutzschaltung die Last automatisch (Tiefentladeschutz). Sollte das Modul nicht mehr starten, kurz per USB anladen, um die Schutzschaltung wieder freizugeben.
  - Niemals den Akku-Schalter auf ON lassen, während gleichzeitig ein USB-Kabel am Wemos D1 Mini selbst angeschlossen ist. Nutze für Firmware-Updates im eingebauten Zustand bequem das OTA-Update direkt über das Web-Dashboard.
- Live-Akkuanzeige & Stromsparmodus (WiFi Light-Sleep & OLED-Standby):
  - Sowohl auf dem OLED-Display als auch im Footer des Web-Dashboards wird die aktuelle Akkuspannung angezeigt. Im Dashboard färbt sich das Batterie-Symbol je nach Ladezustand grün (> 45 %), gelb (20–45 %) oder rot (< 20 % – bitte zeitnah über den TP4056 laden).
  - Ein Tipp auf die IP-Adresse / den Gerätenamen im Footer wechselt direkt zur mDNS-Adresse (http://<name>.local).
  - Im Leerlauf wechselt der ESP8266 automatisch in den Light-Sleep-Modus. Das OLED-Display schaltet sich nach 60 Sekunden ohne Aktivität sowie während der Nachtruhe komplett ab und wacht bei eingehendem IR-Empfang oder einem Tastendruck sofort wieder auf.

--------------------------------------------------------------------------------

6. Wichtige Hilfe- & Betriebssignale (Morse-Übersicht)

Notruf- & Hilfesignale:
- SOS (···---···): Internationaler Notruf (akute Lebensgefahr). Wird durchgehend ohne Buchstabenpause gesendet.
- CQD (-·-· --· -··): Historischer Notruf (früheres Seenot-Signal; CQ = allgemeiner Anruf, D = Distress). Heute durch SOS ersetzt.

Betriebssignale / Prosigns (werden zusammenhängend ohne 3er-Pause gesendet):
- AR (·-·-·): Spruchende – „Meine Nachricht ist zu Ende, ich warte auf Antwort.“
- AS (·-···): Warten – „Bitte kurz warten, ich bin gleich wieder bereit.“
- HH (········): Irrtum / Korrektur – „Vertippt – bitte das letzte angefangene Wort ignorieren.“
- K (-·-): Kommen – „Bitte antworten“ (Aufforderung an alle Stationen).
- KN (-·--·): Bestimmter Empfänger – „Bitte nur die angesprochene Station antworten, Rest zuhören.“
- SK (···-·-): Verkehrsende – „Übertragung komplett beendet, ich schalte ab.“
- VE (···-·): Verstanden – „Nachricht erhalten und verstanden.“

Wichtige Q-Codes (mit ··--·· dahinter als Frage, ohne als Aussage):
- QRM (--·- ·-· --): Störung (Sender) – „Wirst du durch andere Stationen gestört?“ / „Ich werde gestört.“
- QRN (--·- ·-· -·): Störung (Wetter) – „Hast du atmosphärische Störungen (Gewitter/Rauschen)?“
- QRT (--·- ·-· -): Betrieb einstellen – „Soll ich den Sendebetrieb einstellen?“ / „Ich schalte ab.“
- QSL (--·- ··· ·-··): Empfangsbestätigung – „Kannst du den Empfang bestätigen?“ / „Empfang bestätigt.“
- QTH (--·- - ····): Standort – „Wo befindest du dich?“ / „Mein Standort ist ...“

Timing-Regeln (für Licht, Ton & Funk):
- Kurz (Dit / ·): 1 Zeiteinheit
- Lang (Dah / -): 3 Zeiteinheiten
- Pause innerhalb eines Zeichens: 1 Zeiteinheit
- Pause zwischen Buchstaben: 3 Zeiteinheiten (entfällt bei zusammengezogenen Prosigns wie SOS, AR, SK)
- Pause zwischen Wörtern: 7 Zeiteinheiten

Wichtiger Hinweis: In echten Notfällen in Deutschland immer direkt 112 (Rettungsdienst/Feuerwehr) oder 110 (Polizei) wählen.

)rawliteral";

const char schaltplan_svg[] PROGMEM = R"rawliteral(

<svg xmlns="http://www.w3.org/2000/svg" viewBox="0 0 1160 940" width="1160" height="940" style="font-family: -apple-system, BlinkMacSystemFont, 'Segoe UI', Roboto, sans-serif; background: #f8fafc;">
  <defs>
    <linearGradient id="headerGrad" x1="0%" y1="0%" x2="100%" y2="0%">
      <stop offset="0%" stop-color="#0b3b8c"/>
      <stop offset="50%" stop-color="#1752b8"/>
      <stop offset="100%" stop-color="#0b3b8c"/>
    </linearGradient>
    <filter id="cardShadow" x="-4%" y="-4%" width="108%" height="108%">
      <feDropShadow dx="0" dy="2" stdDeviation="3" flood-color="#0f172a" flood-opacity="0.08"/>
    </filter>
  </defs>

  <!-- OBERES TITEL-BANNER -->
  <rect x="16" y="14" width="1128" height="44" rx="10" fill="url(#headerGrad)"/>
  <text x="580" y="42" font-size="16.5" font-weight="bold" fill="#ffffff" text-anchor="middle" letter-spacing="0.4">VERDRAHTUNGSPLAN: IR-MORSE TRANSCEIVER PRO</text>

  <!-- ================= KARTE 1: IR-SENDER (OBEN LINKS) ================= -->
  <rect x="24" y="76" width="320" height="205" rx="14" fill="#ffffff" stroke="#cbd5e1" stroke-width="1.5" filter="url(#cardShadow)"/>
  <rect x="38" y="88" width="292" height="26" rx="6" fill="#dbeafe"/>
  <text x="184" y="105" font-size="12.5" font-weight="bold" fill="#1e3a8a" text-anchor="middle">IR-SENDER (BIS 10 M • TREIBERSTUFE)</text>

  <rect x="44" y="122" width="280" height="142" rx="10" fill="#1d4ed8"/>

  <text x="72" y="136" font-size="11" font-weight="bold" fill="#fecaca" text-anchor="start">+5V (Akku)</text>
  <line x1="64" y1="148" x2="104" y2="148" stroke="#ef4444" stroke-width="2.5"/>

  <rect x="104" y="140" width="44" height="16" rx="4" fill="#fef08a" stroke="#ca8a04" stroke-width="1.5"/>
  <text x="126" y="152" font-size="10.5" font-weight="bold" fill="#713f12" text-anchor="middle">33 &#937;</text>
  <line x1="148" y1="148" x2="174" y2="148" stroke="#ef4444" stroke-width="2.5"/>

  <circle cx="192" cy="148" r="17" fill="#0f172a" stroke="#93c5fd" stroke-width="2"/>
  <polygon points="185,140 185,156 200,148" fill="#4ade80"/>
  <line x1="200" y1="139" x2="200" y2="157" stroke="#4ade80" stroke-width="2.2"/>
  <line x1="205" y1="130" x2="215" y2="121" stroke="#fde047" stroke-width="1.8" stroke-linecap="round"/>
  <line x1="213" y1="135" x2="223" y2="126" stroke="#fde047" stroke-width="1.8" stroke-linecap="round"/>
  <text x="272" y="145" font-size="11" font-weight="bold" fill="#ffffff" text-anchor="middle">IR-LED</text>
  <text x="272" y="159" font-size="10" fill="#bfdbfe" text-anchor="middle">940 nm (5mm)</text>

  <polyline points="209,148 226,148 226,192" fill="none" stroke="#4ade80" stroke-width="2.2"/>

  <circle cx="226" cy="214" r="20" fill="#0f172a" stroke="#e2e8f0" stroke-width="1.8"/>
  <line x1="217" y1="203" x2="217" y2="225" stroke="#ffffff" stroke-width="2.8"/>
  <line x1="217" y1="208" x2="231" y2="199" stroke="#ffffff" stroke-width="2.2"/>
  <line x1="217" y1="220" x2="231" y2="229" stroke="#ffffff" stroke-width="2.2"/>
  <polygon points="227,228 232,230 230,223" fill="#ffffff"/>
  <text x="211" y="199" font-size="10" font-weight="bold" fill="#fde047" text-anchor="end">C</text>
  <text x="201" y="211" font-size="10" font-weight="bold" fill="#fde047" text-anchor="end">B</text>
  <text x="211" y="237" font-size="10" font-weight="bold" fill="#fde047" text-anchor="end">E</text>
  <text x="282" y="211" font-size="11" font-weight="bold" fill="#ffffff" text-anchor="middle">BC337</text>
  <text x="282" y="225" font-size="10" fill="#bfdbfe" text-anchor="middle">/ 2N2222</text>

  <line x1="186" y1="214" x2="217" y2="214" stroke="#22c55e" stroke-width="2.5"/>
  <rect x="140" y="206" width="46" height="16" rx="4" fill="#fef08a" stroke="#ca8a04" stroke-width="1.5"/>
  <text x="163" y="218" font-size="10.5" font-weight="bold" fill="#713f12" text-anchor="middle">1 k&#937;</text>
  <line x1="94" y1="214" x2="140" y2="214" stroke="#22c55e" stroke-width="2.5"/>

  <line x1="64" y1="76" x2="64" y2="148" stroke="#ef4444" stroke-width="2.5"/>
  <line x1="94" y1="214" x2="94" y2="281" stroke="#22c55e" stroke-width="2.5"/>
  <polyline points="231,229 231,281" fill="none" stroke="#1e293b" stroke-width="2.5"/>
  <circle cx="64" cy="76" r="4.5" fill="#ef4444"/>
  <circle cx="94" cy="281" r="4.5" fill="#22c55e"/><text x="101" y="256" font-size="9.5" font-weight="bold" fill="#bbf7d0" text-anchor="start">D5</text>
  <circle cx="231" cy="281" r="4.5" fill="#1e293b"/><text x="238" y="256" font-size="9.5" font-weight="bold" fill="#e2e8f0" text-anchor="start">GND</text>

  <!-- ================= KARTE 2: IR-EMPFÄNGER 1838 (MITTE LINKS) ================= -->
  <rect x="24" y="308" width="320" height="185" rx="14" fill="#ffffff" stroke="#cbd5e1" stroke-width="1.5" filter="url(#cardShadow)"/>
  <rect x="38" y="318" width="292" height="24" rx="6" fill="#dbeafe"/>
  <text x="184" y="334" font-size="12" font-weight="bold" fill="#1e3a8a" text-anchor="middle">IR-EMPFÄNGER 1838 (38 KHZ • D6)</text>

  <rect x="44" y="350" width="280" height="128" rx="10" fill="#1e40af"/>
  <rect x="108" y="360" width="96" height="68" rx="10" fill="#94a3b8" stroke="#e2e8f0" stroke-width="2"/>
  <circle cx="156" cy="394" r="22" fill="#0f172a" stroke="#cbd5e1" stroke-width="2"/>
  <text x="156" y="399" font-size="12" font-weight="bold" fill="#ffffff" text-anchor="middle">1838</text>
  <text x="264" y="388" font-size="11" font-weight="bold" fill="#ffffff" text-anchor="middle">Blick auf Linse</text>
  <text x="264" y="404" font-size="10" fill="#bfdbfe" text-anchor="middle" letter-spacing="0.4">(Frontansicht)</text>

  <line x1="128" y1="428" x2="128" y2="493" stroke="#38bdf8" stroke-width="2.8"/>
  <line x1="156" y1="428" x2="156" y2="493" stroke="#1e293b" stroke-width="2.8"/>
  <line x1="184" y1="428" x2="184" y2="493" stroke="#ef4444" stroke-width="2.8"/>

  <text x="116" y="454" font-size="10.5" font-weight="bold" fill="#bae6fd" text-anchor="end">1: OUT</text>
  <rect x="134" y="458" width="44" height="15" rx="3" fill="#1e40af"/>
  <text x="156" y="469" font-size="10" font-weight="bold" fill="#ffffff" text-anchor="middle">2: GND</text>
  <text x="196" y="454" font-size="10.5" font-weight="bold" fill="#fecaca" text-anchor="start">3: VCC</text>

  <circle cx="128" cy="493" r="4.5" fill="#0284c7"/>
  <circle cx="156" cy="493" r="4.5" fill="#1e293b"/>
  <circle cx="184" cy="493" r="4.5" fill="#ef4444"/>

  <!-- ================= KARTE 5: HAND-MORSETASTE (UNTEN LINKS -> D7) ================= -->
  <rect x="24" y="520" width="320" height="126" rx="14" fill="#ffffff" stroke="#cbd5e1" stroke-width="1.5" filter="url(#cardShadow)"/>
  <rect x="38" y="530" width="292" height="24" rx="6" fill="#f3e8ff"/>
  <text x="184" y="546" font-size="12" font-weight="bold" fill="#6b21a8" text-anchor="middle">HAND-MORSETASTE (KEY • D7)</text>

  <rect x="44" y="562" width="280" height="72" rx="10" fill="#581c87"/>
  <circle cx="126" cy="604" r="16" fill="#0f172a" stroke="#d8b4fe" stroke-width="2"/>
  <circle cx="126" cy="604" r="8" fill="#a855f7"/>
  <line x1="142" y1="604" x2="178" y2="604" stroke="#e9d5ff" stroke-width="2.5"/>
  <line x1="178" y1="604" x2="214" y2="590" stroke="#fde047" stroke-width="2.8" stroke-linecap="round"/>
  <circle cx="216" cy="604" r="4" fill="#e9d5ff"/>
  <line x1="216" y1="604" x2="246" y2="604" stroke="#e9d5ff" stroke-width="2.5"/>
  <text x="184" y="580" font-size="10.5" font-weight="bold" fill="#f3e8ff" text-anchor="middle">Drucktaster (Schließer gegen GND)</text>

  <line x1="126" y1="620" x2="126" y2="646" stroke="#a855f7" stroke-width="2.5"/>
  <line x1="246" y1="604" x2="246" y2="646" stroke="#1e293b" stroke-width="2.5"/>
  <circle cx="126" cy="646" r="4.5" fill="#a855f7"/><text x="134" y="628" font-size="9.5" font-weight="bold" fill="#e9d5ff">D7</text>
  <circle cx="246" cy="646" r="4.5" fill="#1e293b"/><text x="254" y="628" font-size="9.5" font-weight="bold" fill="#e2e8f0">GND</text>

  <!-- ================= KARTE 7: 0.91" OLED DISPLAY (MITTE OBEN) ================= -->
  <rect x="406" y="76" width="290" height="145" rx="14" fill="#ffffff" stroke="#0284c7" stroke-width="1.8" filter="url(#cardShadow)"/>
  <rect x="418" y="86" width="266" height="24" rx="6" fill="#e0f2fe"/>
  <text x="551" y="102" font-size="12" font-weight="bold" fill="#0369a1" text-anchor="middle">0,91" OLED DISPLAY (128x32 • I2C)</text>

  <rect x="426" y="118" width="250" height="68" rx="8" fill="#0f172a" stroke="#38bdf8" stroke-width="1.8"/>
  <text x="440" y="135" font-size="9.5" font-family="monospace" fill="#94a3b8">morse1 [RX]         4.1V</text>
  <text x="440" y="168" font-size="22" font-weight="bold" font-family="monospace" fill="#38bdf8" letter-spacing="2">MartinMakesTech</text>

  <line x1="468" y1="186" x2="468" y2="221" stroke="#1e293b" stroke-width="2.2"/>
  <line x1="522" y1="186" x2="522" y2="221" stroke="#ef4444" stroke-width="2.2"/>
  <line x1="578" y1="186" x2="578" y2="221" stroke="#eab308" stroke-width="2.2"/>
  <line x1="634" y1="186" x2="634" y2="221" stroke="#ec4899" stroke-width="2.2"/>

  <g font-size="9.5" font-weight="bold" text-anchor="middle">
    <rect x="451" y="196" width="34" height="14" rx="3" fill="#ffffff"/>
    <circle cx="468" cy="221" r="4.5" fill="#1e293b"/><text x="468" y="207" fill="#334155">GND</text>

    <rect x="505" y="196" width="34" height="14" rx="3" fill="#ffffff"/>
    <circle cx="522" cy="221" r="4.5" fill="#ef4444"/><text x="522" y="207" fill="#dc2626">VCC</text>

    <rect x="553" y="196" width="50" height="14" rx="3" fill="#ffffff"/>
    <circle cx="578" cy="221" r="4.5" fill="#eab308"/><text x="578" y="207" fill="#a16207">SCL (D1)</text>

    <rect x="609" y="196" width="50" height="14" rx="3" fill="#ffffff"/>
    <circle cx="634" cy="221" r="4.5" fill="#ec4899"/><text x="634" y="207" fill="#be185d">SDA (D2)</text>
  </g>

  <!-- ================= MITTE: WEMOS D1 MINI BOARD ================= -->
  <rect x="446" y="276" width="210" height="304" rx="18" fill="#0f3d7a" stroke="#092752" stroke-width="2.5" filter="url(#cardShadow)"/>
  <rect x="520" y="564" width="62" height="22" rx="4" fill="#94a3b8" stroke="#475569" stroke-width="1.5"/>
  <rect x="466" y="290" width="170" height="34" rx="5" fill="#0f172a"/>
  <polyline points="478,314 478,298 494,298 494,314 510,314 510,298 526,298 526,314 542,314 542,298 558,298" fill="none" stroke="#eab308" stroke-width="2.5"/>
  <rect x="494" y="344" width="114" height="122" rx="8" fill="#cbd5e1" stroke="#64748b" stroke-width="2"/>
  <text x="551" y="400" font-size="14" font-weight="bold" fill="#0f172a" text-anchor="middle">ESP8266</text>
  <text x="551" y="420" font-size="11.5" font-weight="bold" fill="#334155" text-anchor="middle">Wemos D1 Mini</text>

  <!-- Linke Pinreihe (8 Pins) -->
  <g font-size="11" font-weight="bold">
    <circle cx="462" cy="336" r="5" fill="#eab308"/><text x="475" y="340" fill="#e2e8f0">RST</text>
    <circle cx="462" cy="368" r="5.5" fill="#0d9488"/><text x="475" y="372" fill="#5eead4">A0</text>
    <circle cx="462" cy="400" r="5" fill="#eab308"/><text x="475" y="404" fill="#e2e8f0">D0</text>
    <circle cx="462" cy="432" r="5.5" fill="#22c55e"/><text x="475" y="436" fill="#86efac">D5</text>
    <circle cx="462" cy="464" r="5.5" fill="#0284c7"/><text x="475" y="468" fill="#7dd3fc">D6</text>
    <circle cx="462" cy="496" r="5.5" fill="#a855f7"/><text x="475" y="500" fill="#e9d5ff">D7 (Key)</text>
    <circle cx="462" cy="528" r="5.5" fill="#f97316"/><text x="475" y="532" fill="#fdba74">D8</text>
    <circle cx="462" cy="560" r="5.5" fill="#ef4444"/><text x="475" y="564" fill="#fca5a5">3V3</text>
  </g>

  <!-- Rechte Pinreihe (8 Pins) -->
  <g font-size="11" font-weight="bold" text-anchor="end">
    <circle cx="640" cy="336" r="5" fill="#eab308"/><text x="627" y="340" fill="#e2e8f0">TX</text>
    <circle cx="640" cy="368" r="5" fill="#eab308"/><text x="627" y="372" fill="#e2e8f0">RX</text>
    <circle cx="640" cy="400" r="5.5" fill="#eab308"/><text x="627" y="404" fill="#fef08a">D1 (SCL)</text>
    <circle cx="640" cy="432" r="5.5" fill="#ec4899"/><text x="627" y="436" fill="#fbcfe8">D2 (SDA)</text>
    <circle cx="640" cy="464" r="5" fill="#eab308"/><text x="627" y="468" fill="#e2e8f0">D3</text>
    <circle cx="640" cy="496" r="5.5" fill="#38bdf8"/><text x="627" y="500" fill="#7dd3fc">D4 (LED)</text>
    <circle cx="640" cy="528" r="5.5" fill="#94a3b8"/><text x="627" y="532" fill="#f1f5f9">G (GND)</text>
    <circle cx="640" cy="560" r="5.5" fill="#ef4444"/><text x="627" y="564" fill="#fca5a5">5V</text>
  </g>

  <!-- ================= KARTE 3: PIEZO-BUZZER (OBEN RECHTS) ================= -->
  <rect x="760" y="76" width="376" height="175" rx="14" fill="#ffffff" stroke="#cbd5e1" stroke-width="1.5" filter="url(#cardShadow)"/>
  <rect x="774" y="88" width="348" height="26" rx="6" fill="#dbeafe"/>
  <text x="948" y="105" font-size="12.5" font-weight="bold" fill="#1e3a8a" text-anchor="middle">PIEZO-BUZZER (PASSIV • D8)</text>

  <circle cx="948" cy="176" r="38" fill="#1e293b" stroke="#475569" stroke-width="3"/>
  <circle cx="948" cy="176" r="11" fill="#0f172a" stroke="#94a3b8" stroke-width="2"/>
  <text x="892" y="180" font-size="13" font-weight="bold" fill="#f97316" text-anchor="end">+ (D8)</text>
  <text x="1004" y="180" font-size="13" font-weight="bold" fill="#1e293b" text-anchor="start">&#8722; (GND)</text>

  <circle cx="920" cy="251" r="4.5" fill="#f97316"/>
  <circle cx="976" cy="251" r="4.5" fill="#1e293b"/>
  <line x1="920" y1="214" x2="920" y2="251" stroke="#f97316" stroke-width="2.5"/>
  <line x1="976" y1="214" x2="976" y2="251" stroke="#1e293b" stroke-width="2.5"/>

  <!-- ================= KARTE 4: TP4056 + SCHALTER + 18650 (MITTE RECHTS) ================= -->
  <rect x="760" y="296" width="376" height="310" rx="14" fill="#ffffff" stroke="#cbd5e1" stroke-width="1.5" filter="url(#cardShadow)"/>
  <rect x="774" y="308" width="348" height="26" rx="6" fill="#dbeafe"/>
  <text x="948" y="325" font-size="12.5" font-weight="bold" fill="#1e3a8a" text-anchor="middle">AKKU-VERSORGUNG (TP4056 + 18650 + SCHALTER)</text>

  <rect x="782" y="352" width="164" height="148" rx="8" fill="#1d4ed8" stroke="#1e3a8a" stroke-width="1.8"/>
  <rect x="838" y="344" width="52" height="18" rx="3" fill="#94a3b8" stroke="#475569" stroke-width="1.5"/>
  <text x="864" y="356" font-size="9" font-weight="bold" fill="#0f172a" text-anchor="middle">USB-IN</text>
  <circle cx="932" cy="374" r="4.5" fill="#ef4444" stroke="#ffffff" stroke-width="1"/><text x="922" y="377" font-size="8.5" font-weight="bold" fill="#fecaca" text-anchor="end">CHG</text>
  <circle cx="932" cy="390" r="4.5" fill="#38bdf8" stroke="#ffffff" stroke-width="1"/><text x="922" y="393" font-size="8.5" font-weight="bold" fill="#bae6fd" text-anchor="end">FULL</text>

  <text x="864" y="424" font-size="12" font-weight="bold" fill="#ffffff" text-anchor="middle">TP4056</text>
  <text x="864" y="439" font-size="9.5" fill="#bfdbfe" text-anchor="middle">mit Schutzschaltung</text>

  <g font-size="9.5" font-weight="bold" text-anchor="middle">
    <circle cx="804" cy="492" r="4.5" fill="#ef4444"/><text x="804" y="481" fill="#fecaca">OUT+</text>
    <circle cx="844" cy="492" r="4.5" fill="#1e293b"/><text x="844" y="481" fill="#e2e8f0">OUT&#8722;</text>
    <circle cx="884" cy="492" r="4.5" fill="#ef4444"/><text x="884" y="481" fill="#fecaca">B+</text>
    <circle cx="924" cy="492" r="4.5" fill="#1e293b"/><text x="924" y="481" fill="#e2e8f0">B&#8722;</text>
  </g>

  <rect x="986" y="356" width="128" height="144" rx="10" fill="#16a34a" stroke="#15803d" stroke-width="2"/>
  <rect x="1032" y="348" width="36" height="8" rx="2" fill="#cbd5e1"/>
  <text x="1050" y="416" font-size="15" font-weight="bold" fill="#ffffff" text-anchor="middle">18650</text>
  <text x="1050" y="434" font-size="11" font-weight="bold" fill="#dcfce7" text-anchor="middle">Li-Ion 3,7 V</text>
  <text x="1050" y="450" font-size="9.5" fill="#bbf7d0" text-anchor="middle">(2500–3500 mAh)</text>
  <text x="1016" y="488" font-size="11" font-weight="bold" fill="#fef08a" text-anchor="middle">+ (Plus)</text>
  <text x="1084" y="488" font-size="11" font-weight="bold" fill="#e2e8f0" text-anchor="middle">&#8722; (Minus)</text>

  <polyline points="884,496 884,524 1016,524 1016,500" fill="none" stroke="#ef4444" stroke-width="2.5" stroke-linejoin="round"/>
  <polyline points="924,496 924,538 1084,538 1084,500" fill="none" stroke="#1e293b" stroke-width="2.5" stroke-linejoin="round"/>

  <rect x="782" y="552" width="140" height="40" rx="7" fill="#fef08a" stroke="#ca8a04" stroke-width="1.8"/>
  <text x="852" y="569" font-size="10.5" font-weight="bold" fill="#713f12" text-anchor="middle">ON / OFF SCHALTER</text>
  <text x="852" y="583" font-size="9.5" fill="#854d0e" text-anchor="middle">(trennt OUT+ vom Wemos)</text>

  <polyline points="804,496 804,552" fill="none" stroke="#ef4444" stroke-width="2.5"/>
  <line x1="804" y1="592" x2="804" y2="606" stroke="#ef4444" stroke-width="2.5"/>
  <polyline points="844,496 844,544 944,544 944,606" fill="none" stroke="#1e293b" stroke-width="2.5" stroke-linejoin="round"/>
  <circle cx="804" cy="606" r="4.5" fill="#ef4444"/>
  <circle cx="944" cy="606" r="4.5" fill="#1e293b"/>

  <!-- ================= KARTE 6: AKKU-SPANNUNGSMESSUNG (100 kOhm -> A0) ================= -->
  <rect x="760" y="618" width="376" height="72" rx="12" fill="#ffffff" stroke="#0d9488" stroke-width="1.8" filter="url(#cardShadow)"/>
  <text x="948" y="638" font-size="11.5" font-weight="bold" fill="#0f766e" text-anchor="middle">AKKU-SPANNUNGSMESSUNG (100 k&#937; &#8594; A0)</text>
  <line x1="804" y1="606" x2="804" y2="664" stroke="#ef4444" stroke-width="2.5"/>
  <circle cx="804" cy="634" r="4.5" fill="#ef4444"/>
  <line x1="804" y1="664" x2="846" y2="664" stroke="#ef4444" stroke-width="2.5"/>
  <rect x="846" y="656" width="56" height="16" rx="4" fill="#ccfbf1" stroke="#0d9488" stroke-width="1.5"/>
  <text x="874" y="668" font-size="10.5" font-weight="bold" fill="#115e59" text-anchor="middle">100 k&#937;</text>
  <line x1="902" y1="664" x2="1110" y2="664" stroke="#0d9488" stroke-width="2.5"/>
  <text x="1008" y="656" font-size="10" font-weight="bold" fill="#0f766e" text-anchor="middle">+V (nach Schalter) &#8594; Pin A0</text>
  <circle cx="1110" cy="664" r="4.5" fill="#0d9488"/>

  <!-- ================= VERBINDUNGSLEITUNGEN ================= -->
  <!-- Geschaltetes +V (Rot) von Schalter (804,634) zu Wemos 5V (640,560) & IR-Sender (64,76) -->
  <polyline points="804,634 696,634 696,560 646,560" fill="none" stroke="#ef4444" stroke-width="2.5" stroke-linejoin="round"/>
  <polyline points="696,560 696,66 64,66 64,76" fill="none" stroke="#ef4444" stroke-width="2.5" stroke-linejoin="round"/>
  <circle cx="696" cy="560" r="4.5" fill="#ef4444"/>
  <circle cx="696" cy="634" r="4.5" fill="#ef4444"/>

  <!-- OLED I2C: SCL (Gelb) zu D1 (640,400) & SDA (Pink) zu D2 (640,432) -->
  <polyline points="578,221 578,248 674,248 674,400 646,400" fill="none" stroke="#eab308" stroke-width="2.3" stroke-linejoin="round"/>
  <polyline points="634,221 634,236 686,236 686,432 646,432" fill="none" stroke="#ec4899" stroke-width="2.3" stroke-linejoin="round"/>

  <!-- 3V3 (Rot) von Wemos (462,560) zu 1838 VCC (184,493) & OLED VCC (522,221) -->
  <polyline points="456,560 392,560 392,502 184,502 184,493" fill="none" stroke="#ef4444" stroke-width="2.3" stroke-linejoin="round"/>
  <polyline points="392,502 392,248 522,248 522,221" fill="none" stroke="#ef4444" stroke-width="2.3" stroke-linejoin="round"/>
  <circle cx="392" cy="502" r="4" fill="#ef4444"/>

  <!-- 100 kOhm Messleitung (Türkis) von (1110,664) zu Wemos A0 (462,368) -->
  <polyline points="1110,664 1110,706 356,706 356,368 456,368" fill="none" stroke="#0d9488" stroke-width="2.5" stroke-linejoin="round"/>

  <!-- Hand-Taster D7 (Violett) von Karte 5 (126,646) zu Wemos D7 (462,496) -->
  <polyline points="126,646 126,672 418,672 418,496 456,496" fill="none" stroke="#a855f7" stroke-width="2.5" stroke-linejoin="round"/>

  <!-- D5 (Grün) von Wemos (462,432) zu IR-Sender D5 (94,281) -->
  <!-- D5 (Grün) von Wemos (462,432) zu IR-Sender D5 (94,281) -->
  <polyline points="456,432 406,432 406,296 94,296 94,281" fill="none" stroke="#22c55e" stroke-width="2.5" stroke-linejoin="round"/>

  <!-- D6 (Blau) von Wemos (462,464) zu 1838 OUT (128,493) -->
  <polyline points="456,464 426,464 426,512 128,512 128,493" fill="none" stroke="#0284c7" stroke-width="2.5" stroke-linejoin="round"/>

  <!-- D8 (Orange) von Wemos (462,528) zu Buzzer + (920,251) -->
  <polyline points="456,528 372,528 372,688 724,688 724,274 920,274 920,251" fill="none" stroke="#f97316" stroke-width="2.5" stroke-linejoin="round"/>

  <!-- GND (Dunkelgrau) Zentrale Masse-Schiene -->
  <polyline points="944,606 944,614 708,614 708,528 646,528" fill="none" stroke="#1e293b" stroke-width="2.5" stroke-linejoin="round"/>
  <polyline points="708,614 708,660 246,660 246,646" fill="none" stroke="#1e293b" stroke-width="2.5" stroke-linejoin="round"/>
  <circle cx="708" cy="614" r="4.5" fill="#1e293b"/>
  <circle cx="708" cy="528" r="4.5" fill="#1e293b"/>
  <!-- GND zu 1838 (156,493), Sender (231,281) & OLED GND (468,221) -->
  <polyline points="348,660 348,236 468,236 468,221" fill="none" stroke="#1e293b" stroke-width="2.5" stroke-linejoin="round"/>
  <circle cx="348" cy="660" r="4.5" fill="#1e293b"/>
  <polyline points="348,288 231,288 231,281" fill="none" stroke="#1e293b" stroke-width="2.5" stroke-linejoin="round"/>
  <circle cx="348" cy="288" r="4.5" fill="#1e293b"/>
  <polyline points="348,518 156,518 156,493" fill="none" stroke="#1e293b" stroke-width="2.5" stroke-linejoin="round"/>
  <circle cx="348" cy="518" r="4.5" fill="#1e293b"/>
  <!-- GND zu Buzzer Minus (976,251) -->
  <polyline points="708,528 740,528 740,286 976,286 976,251" fill="none" stroke="#1e293b" stroke-width="2.5" stroke-linejoin="round"/>

  <!-- ================= UNTERE INFOBOX 1: PINBELEGUNG (TABELLE) ================= -->
  <rect x="24" y="724" width="430" height="202" rx="12" fill="#ffffff" stroke="#1d4ed8" stroke-width="1.8"/>
  <path d="M24 736 a12 12 0 0 1 12 -12 h406 a12 12 0 0 1 12 12 v20 h-430 z" fill="#1d4ed8"/>
  <text x="239" y="745" font-size="12" font-weight="bold" fill="#ffffff" text-anchor="middle">KOMPLETTE PINBELEGUNG (WEMOS D1 MINI)</text>

  <g font-size="10.2" fill="#1e293b">
    <rect x="25" y="756" width="428" height="20" fill="#e2e8f0"/>
    <text x="36" y="770" font-weight="bold">Komponente</text>
    <text x="200" y="770" font-weight="bold">Bauteil-Pin</text>
    <text x="320" y="770" font-weight="bold">Anschluss</text>

    <line x1="25" y1="776" x2="453" y2="776" stroke="#cbd5e1"/>
    <text x="36" y="790">18650 Akku &amp; TP4056</text><text x="200" y="790">OUT+ (Schalter)</text><text x="320" y="790" font-weight="bold" fill="#dc2626">Wemos 5V &amp; LED+</text>

    <line x1="25" y1="796" x2="453" y2="796" stroke="#cbd5e1"/>
    <text x="36" y="810">Akku-Messung</text><text x="200" y="810">100 k&#937; an +V</text><text x="320" y="810" font-weight="bold" fill="#0f766e">A0 (Analog-In)</text>

    <line x1="25" y1="816" x2="453" y2="816" stroke="#cbd5e1"/>
    <text x="36" y="830">0,91" OLED (I2C)</text><text x="200" y="830">SCL / SDA / VCC</text><text x="320" y="830" font-weight="bold" fill="#0369a1">D1 / D2 / 3V3</text>

    <line x1="25" y1="836" x2="453" y2="836" stroke="#cbd5e1"/>
    <text x="36" y="850">IR-Sender (Treiber)</text><text x="200" y="850">Basis (1 k&#937;)</text><text x="320" y="850" font-weight="bold" fill="#15803d">D5 (GPIO 14)</text>

    <line x1="25" y1="856" x2="453" y2="856" stroke="#cbd5e1"/>
    <text x="36" y="870">IR-Empfänger 1838</text><text x="200" y="870">Pin 1 (OUT)</text><text x="320" y="870" font-weight="bold" fill="#0369a1">D6 (GPIO 12)</text>

    <line x1="25" y1="876" x2="453" y2="876" stroke="#cbd5e1"/>
    <text x="36" y="890">Hand-Morsetaste</text><text x="200" y="890">Taster gegen G</text><text x="320" y="890" font-weight="bold" fill="#7e22ce">D7 (GPIO 13)</text>

    <line x1="25" y1="896" x2="453" y2="896" stroke="#cbd5e1"/>
    <text x="36" y="914">Piezo-Buzzer (passiv)</text><text x="200" y="914">Plus (+) / (&#8722;)</text><text x="320" y="914" font-weight="bold" fill="#c2410c">D8 (GPIO 15) / G</text>
  </g>

  <!-- ================= UNTERE INFOBOX 2: PRAXISHINWEISE ================= -->
  <rect x="468" y="724" width="380" height="202" rx="12" fill="#ffffff" stroke="#15803d" stroke-width="1.8"/>
  <path d="M468 736 a12 12 0 0 1 12 -12 h356 a12 12 0 0 1 12 12 v20 h-380 z" fill="#15803d"/>
  <text x="658" y="745" font-size="12" font-weight="bold" fill="#ffffff" text-anchor="middle">WICHTIGE AUFBAU- &amp; BETRIEBSHINWEISE</text>

  <g font-size="10.8" fill="#1e293b">
    <circle cx="486" cy="775" r="4.5" fill="#22c55e"/><text x="500" y="779">OUT+ an Wemos 5V (NICHT an 3V3 – Zerstörungsgefahr!)</text>
    <circle cx="486" cy="801" r="4.5" fill="#22c55e"/><text x="500" y="805">100 k&#937; vor A0 erweitert Messbereich exakt auf 4,20 V</text>
    <circle cx="486" cy="827" r="4.5" fill="#22c55e"/><text x="500" y="831">Beim Flashen per Wemos-USB Schalter auf OFF stellen</text>
    <circle cx="486" cy="853" r="4.5" fill="#22c55e"/><text x="500" y="857">OLED an D1 (SCL) &amp; D2 (SDA), Hand-Taste an D7</text>
    <circle cx="486" cy="879" r="4.5" fill="#22c55e"/><text x="500" y="883">1838: 1=OUT, 2=GND, 3=VCC (bei 1738 sind 1 &amp; 2 vertauscht)</text>
    <circle cx="486" cy="905" r="4.5" fill="#22c55e"/><text x="500" y="909">WiFi Light-Sleep &amp; OLED-Nachtabschaltung sparen Akku</text>
  </g>

  <!-- ================= UNTERE INFOBOX 3: LEITUNGS-LEGENDE ================= -->
  <rect x="862" y="724" width="274" height="202" rx="12" fill="#ffffff" stroke="#1d4ed8" stroke-width="1.8"/>
  <path d="M862 736 a12 12 0 0 1 12 -12 h250 a12 12 0 0 1 12 12 v20 h-274 z" fill="#1d4ed8"/>
  <text x="999" y="745" font-size="12" font-weight="bold" fill="#ffffff" text-anchor="middle">LEITUNGS-FARBCODE</text>

  <g font-size="10.8" font-weight="bold" fill="#1e293b">
    <line x1="880" y1="776" x2="922" y2="776" stroke="#ef4444" stroke-width="3"/><text x="934" y="780">Akku / 5V / 3,3V Plus</text>
    <line x1="880" y1="802" x2="922" y2="802" stroke="#1e293b" stroke-width="3"/><text x="934" y="806">GND / Akku Minus</text>
    <line x1="880" y1="828" x2="922" y2="828" stroke="#0d9488" stroke-width="3"/><text x="934" y="832">Akku-Messung (A0 • 100k&#937;)</text>
    <line x1="880" y1="854" x2="922" y2="854" stroke="#eab308" stroke-width="3"/><text x="934" y="858">OLED I2C: D1 (SCL) / D2 (SDA)</text>
    <line x1="880" y1="880" x2="922" y2="880" stroke="#22c55e" stroke-width="3"/><text x="934" y="884">IR-TX (D5) &amp; Hand-Taste (D7)</text>
    <line x1="880" y1="906" x2="922" y2="906" stroke="#0284c7" stroke-width="3"/><text x="934" y="910">IR-RX Daten (D6) &amp; Buzzer (D8)</text>
  </g>
</svg>

)rawliteral";