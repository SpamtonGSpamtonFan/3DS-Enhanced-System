
# 3DS Enhanced System (3DS-ES)
# Changelog

Dieses Dokument führt die sieben bisher übermittelten Entwicklungsarchive in chronologischer Reihenfolge auf. Die Versionsnummern 0.1.0 bis 0.7.0 wurden nach den Erstellungszeitpunkten aus dem bereitgestellten Screenshot vergeben.

## Hinweise zur Auswertung

- Die Archive enthalten überwiegend kompilierte Programme (.3dsx, .elf, .cia, .smdh und .bnr), aber keinen vollständigen Projekt-Quellcode.
- Die Beschreibungen beruhen deshalb auf den tatsächlich erkennbaren Programmtexten, Symbolnamen und Dateiunterschieden der Archive.
- Wo sich eine Änderung aus den Dateien nicht sicher ableiten lässt, wird sie ausdrücklich als nicht verifiziert gekennzeichnet.
- Die in einzelnen Programmen eingebetteten Versionsanzeigen stimmen nicht mit der nach dem Zeitstempel neu vergebenen Nummerierung überein.
- Die Archive 3DS-ES-Development-Files 2.zip und 3DS-ES-Development-Files 4.zip enthalten bytegleiche Build-Dateien. Version 0.5.0 dokumentiert daher einen identischen erneuten Export und keine nachweisbare neue Programmfunktion.

---

## Version 0.1.0 — Erster Homebrew-Build

**Archiv:** `3DS-ES-Homebrew.zip`  
**Zeitpunkt:** 19. Dezember 2026, 20:05  
**Archivinhalt:** `3DS-ES.3dsx`

### Ausgangspunkt
- Erster übermittelter 3DS-ES-Homebrew-Build.
- Das Archiv enthält eine ausführbare 3DSX-Anwendung.
- Es liegen in diesem Archiv keine separaten Quellcode-Dateien oder Versionshinweise vor.

### Technische Angaben
- Enthaltene 3DSX-Datei: 124.692 Bytes.
- Die konkreten Funktionen und die sichtbare Oberfläche dieses Builds lassen sich aus dem Archiv allein nicht vollständig rekonstruieren.

### Einschränkungen
- Keine weitergehenden Funktionsänderungen sicher belegbar.

---

## Version 0.2.0 — Entwicklungsdateien und zusätzliche Build-Artefakte

**Archiv:** `3DS-ES-Development-Files.zip`  
**Zeitpunkt:** 20. Dezember 2026, 02:51

### Änderungen am Paket
- Neben der 3DSX-Anwendung enthält das Archiv nun auch:
  - eine CIA-Datei,
  - eine ELF-Datei,
  - eine SMDH-Datei,
  - eine BNR-Datei.
- Damit liegt ein umfangreicheres Paket aus ausführbarer Anwendung, Entwicklungsdatei und Metadaten-/Bannerdateien vor.

### Technische Angaben
- 3DSX: 124.692 Bytes.
- CIA: 211.392 Bytes.
- ELF: 839.852 Bytes.
- SMDH: 14.016 Bytes.
- BNR: 90.584 Bytes.

### Vergleich mit Version 0.1.0
- Die enthaltene 3DSX-Datei ist bytegleich mit der 3DSX-Datei aus `3DS-ES-Homebrew.zip`.
- Eine Änderung am ausführbaren 3DSX-Programm ist daher nicht nachweisbar.
- Die nachweisbare Erweiterung betrifft den Umfang des bereitgestellten Build-Pakets.

---

## Version 0.3.0 — Ausbau der Menü- und Feature-Grundlage

**Archiv:** `3DS-ES-Development-Files 3.zip`  
**Zeitpunkt:** 21. Dezember 2026, 17:17

### Neue bzw. erkennbare Programmstruktur
- Eine Hauptmenü- und Feature-Menü-Struktur ist im Programmtext erkennbar.
- Die Menüoberfläche enthält die Beschriftungen `MAIN MENU` und `FEATURE MENU`.
- Die Feature-Verwaltung enthält unter anderem die Bereiche:
  - HOME Menu,
  - Badge Manager,
  - System Settings,
  - Screen Streaming,
  - Discord,
  - System Updates.
- Für die Bereiche sind Untermenüpunkte und Beschreibungen enthalten.
- In den Programm-Symbolen sind eine Pet-Creator-Datenstruktur sowie Pet-Runtime-Funktionen erkennbar, darunter Initialisierung, Aktualisierung und Touch-Verarbeitung.

### Erkennbare Menüinhalte
- HOME Menu: Ordnerverwaltung, Icon-Limits und Kompatibilität.
- Badge Manager: Badges durchsuchen, Sammlungsverwaltung und Platzierung.
- System Settings: Speicherinformationen, Proxy-Profile und Netzwerkeinstellungen.
- Screen Streaming: Verbindungsaufbau, QR-Code und Empfängerinformationen.
- Discord: Kontoverknüpfung, Verbindungsstatus und Datenschutzinformationen.
- System Updates: Update-Prüfung, Versionsinformationen und Update-Sicherheit.

### Technische Angaben
- 3DSX: 108.928 Bytes.
- CIA: 207.808 Bytes.
- ELF: 1.307.644 Bytes.
- Das Programm enthält die eingebettete Versionsanzeige `VERSION 0.1.0`. Diese historische Anzeige wird hier vermerkt; die Archiv-Chronologie dieses Changelogs weist dem Archiv die Nummer `0.3.0` zu.

### Einschränkungen
- Die Pet-Creator-Symbole belegen vorhandene Programmteile, aber nicht, dass bereits ein vollständiger Sprite-Editor mit allen geplanten Bearbeitungswerkzeugen fertiggestellt war.
- Die aufgelisteten Hauptbereiche sind nicht automatisch vollständig implementierte Funktionen; zahlreiche Einträge tragen den Status `Planned`.

---

## Version 0.4.0 — Erweiterte Menübedienung

**Archiv:** `3DS-ES-Development-Files 2.zip`  
**Zeitpunkt:** 21. Dezember 2026, 19:18

### Verbesserungen der Navigation
- Im Programm sind zusätzliche Funktionen zum Öffnen ausgewählter Untermenüpunkte erkennbar.
- Die Menülogik enthält eine eigene Funktion `open_selected_submenu`.
- Die vorhandene Hauptmenü- und Feature-Menü-Struktur wird weitergeführt.
- Die Auswahl von Untermenüpunkten wird in der Programmstruktur verwaltet.

### Technische Angaben
- 3DSX: 158.388 Bytes.
- CIA: 234.944 Bytes.
- ELF: 1.367.688 Bytes.

### Vergleich mit Version 0.3.0
- Die ausführbare 3DSX-Datei ist deutlich größer.
- Zusätzliche Navigationssymbole und Untermenü-Funktionen sind im ELF erkennbar.
- Eine vollständige Beschreibung aller internen Änderungen ist ohne Quellcode nicht möglich.

---

## Version 0.5.0 — Erneuter Export des Builds

**Archiv:** `3DS-ES-Development-Files 4.zip`  
**Zeitpunkt:** 21. Dezember 2026, 19:18

### Paketvergleich
- Dieses Archiv enthält dieselben Build-Dateien und Dateigrößen wie `3DS-ES-Development-Files 2.zip`.
- Die enthaltenen Dateien sind bytegleich mit dem Archiv von Version `0.4.0`.

### Ergebnis
- Keine neue Programmfunktion oder Codeänderung gegenüber Version `0.4.0` nachweisbar.
- Der Eintrag bleibt erhalten, damit alle sieben vom Nutzer übermittelten Archivstände in der zeitlichen Übersicht erfasst sind.
- Dieser Stand ist als identischer erneuter Export zu verstehen, nicht als eigenständige funktionale Weiterentwicklung.

---

## Version 0.6.0 — Aktivierbare Feature-Einträge

**Archiv:** `3DS-ES-Development-Files 5.zip`  
**Zeitpunkt:** 21. Dezember 2026, 20:00

### Neue bzw. erkennbare Funktionen
- Die Programmstruktur enthält Funktionen zum Aktivieren bzw. Umschalten ausgewählter Features.
- Erkennbare Funktionsnamen sind unter anderem:
  - `toggle_selected_feature`,
  - `ui_feature_set_enabled`,
  - `ui_feature_is_enabled`.
- Ein Status zur Aktivierung eines Features wird in der UI-Logik verwaltet.
- Eine Funktion zum Zeichnen einer Feature-Karte ist erkennbar: `ui_draw_feature_card`.
- Eine Fortschrittsabfrage für Features ist in der Programmstruktur vorhanden: `es_feature_get_progress`.

### Benutzeroberfläche
- Die Oberfläche enthält die Versionsanzeige `v0.2.0`.
- Ein zusätzlicher Beschreibungstext lautet `Features and development progress`.
- Die vorhandenen Feature-Bereiche und Untermenüeinträge bleiben enthalten.

### Technische Angaben
- 3DSX: 160.916 Bytes.
- CIA: 236.480 Bytes.
- ELF: 1.396.604 Bytes.

### Einschränkungen
- Die Symbole belegen die vorhandene Aktivierungs- und Statuslogik. Sie belegen nicht, dass die eigentlichen HOME-Menu-, Streaming- oder Systemänderungsfunktionen bereits implementiert sind.

---

## Version 0.7.0 — Aktivierbare Untermenüpunkte und Fortschrittsanzeige

**Archiv:** `3DS-ES-Development-Files 6.zip`  
**Zeitpunkt:** 21. Dezember 2026, 20:14

### Neue bzw. erkennbare Funktionen
- Die Programmstruktur enthält nun Funktionen zum Aktivieren bzw. Umschalten einzelner Untermenüpunkte.
- Erkennbare Funktionsnamen sind unter anderem:
  - `toggle_selected_submenu`,
  - `ui_submenu_set_enabled`,
  - `ui_submenu_is_enabled`.
- Für Untermenüpunkte ist eine eigene Fortschrittsabfrage vorhanden: `es_submenu_get_progress`.
- Eine Fortschrittsbalken-Zeichenfunktion ist im Programm erkennbar: `ui_draw_progress_bar`.
- Eine eigene Zeichenfunktion für Untermenü-Karten ist vorhanden: `ui_draw_submenu_card`.

### Benutzeroberfläche
- Die Oberfläche enthält die Versionsanzeige `v0.3.0`.
- Die Feature- und Untermenüstruktur wird weitergeführt.
- Die Status- und Fortschrittsdarstellung ist in der Programmstruktur stärker ausgebaut.

### Technische Angaben
- 3DSX: 161.372 Bytes.
- CIA: 236.992 Bytes.
- ELF: 1.399.072 Bytes.

### Vergleich mit Version 0.6.0
- Die Programmdateien sind etwas größer.
- Zusätzlich zu den Feature-Statusfunktionen sind nun eigene Untermenü-Statusfunktionen und eine Untermenü-Fortschrittsabfrage erkennbar.

---

## Zusammenfassung der sieben Archivstände

| Changelog-Version | Archiv | Zeitstempel | Einordnung |
|---|---|---|---|
| 0.1.0 | 3DS-ES-Homebrew.zip | 19.12.2026, 20:05 | Erster übermittelter Homebrew-Build |
| 0.2.0 | 3DS-ES-Development-Files.zip | 20.12.2026, 02:51 | Zusätzliche Build-Artefakte |
| 0.3.0 | 3DS-ES-Development-Files 3.zip | 21.12.2026, 17:17 | Menü- und Feature-Grundlage, Pet-Runtime-Symbole |
| 0.4.0 | 3DS-ES-Development-Files 2.zip | 21.12.2026, 19:18 | Erweiterte Untermenü-Navigation |
| 0.5.0 | 3DS-ES-Development-Files 4.zip | 21.12.2026, 19:18 | Bytegleicher erneuter Export von 0.4.0 |
| 0.6.0 | 3DS-ES-Development-Files 5.zip | 21.12.2026, 20:00 | Feature-Aktivierung und Feature-Fortschritt |
| 0.7.0 | 3DS-ES-Development-Files 6.zip | 21.12.2026, 20:14 | Untermenü-Aktivierung und Fortschrittsanzeige |

---

## Dokumentationsregeln für zukünftige Versionen

Jede zukünftige Version erhält einen eigenen Eintrag mit:

1. Versionsnummer und Datum.
2. Neuen Funktionen mit ausführlicher Beschreibung.
3. Verbesserungen und Änderungen am bestehenden Verhalten.
4. Fehlerbehebungen mit Beschreibung des Problems und der Korrektur.
5. Technischen Änderungen an Architektur, Dateien und Build-Prozess.
6. Kompatibilitätsangaben und tatsächlich durchgeführten Tests.
7. Bekannten Problemen und noch nicht implementierten Bestandteilen.

Eine Funktion wird nur dann als fertig bezeichnet, wenn ihre Umsetzung nachweisbar ist. Geplante Funktionen bleiben ausdrücklich als geplant gekennzeichnet.

**Ende des Changelogs**
