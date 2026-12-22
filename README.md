# MBqMusicMaster ISRC Editor

**Version 1.1.1 | Kostenlos für Windows x64 | Marcel und Moritz Blum**

![Illustration der kompakten Programmoberfläche mit einem Beispiel-ISRC](docs/assets/Editor_Illustration.png)

Der MBqMusicMaster ISRC Editor ist ein kompakter, deutschsprachiger Einzeldatei-Editor zur Bearbeitung vorhandener oder zugewiesener ISRC-Metadaten in WAV- und Broadcast-WAV-Dateien. Die Audiodaten werden nicht neu kodiert.

## Funktionen

- ISRC auslesen, hinzufügen und ändern; Prüfung der Code-Schreibweise.
- Speicherung im aXML-Chunk auf Grundlage von [EBU Tech 3352](https://tech.ebu.ch/docs/tech/tech3352.pdf).
- WAV per Dateiauswahl oder Drag-and-drop öffnen.
- Neue WAV-Datei speichern oder die Originaldatei nach Bestätigung aktualisieren.
- Schutz unbekannter oder widersprüchlicher XML-Strukturen und Möglichkeit zum Export des Original-aXML-Chunks.
- **Reset**: Datei und ISRC aus dem Editorfenster entfernen, ohne die Audiodatei zu ändern. Vor dem Verwerfen ungespeicherter Änderungen wird nachgefragt.
- Portable Windows-Anwendung und separater Installationsassistent.

## Download und Bedienung

Die Windows-Builds werden über GitHub Actions aus diesem Quellcode erzeugt. Sobald ein Release veröffentlicht wurde, findest du seine Programmdateien unter **Releases**. Ein grüner CI-Build besitzt zudem ein unsigniertes Download-Artefakt unter **Actions**.

- `MBqMusicMaster_ISRC_Editor_1.1.1.exe` – portable Version ohne Installation.
- `MBqMusicMaster_ISRC_Editor_Setup_1.1.1.exe` – Installer für das aktuelle Windows-Konto mit Startmenü- und optionaler Desktop-Verknüpfung.

**[PDF-Kurzanleitung](docs/Kurzanleitung.pdf)**

1. WAV öffnen oder ins Fenster ziehen.
2. Zugewiesenen ISRC eingeben, z. B. `DE-ABC-26-12345` (nur Formatbeispiel).
3. „Speichern unter …“ für eine separate Kopie wählen, oder „Original speichern“ nach Bestätigung.
4. Über „Details“ die Dateiinformationen abrufen; „Reset“ setzt den Editor zurück.

Das Programm vergibt keine ISRCs. Die Formatprüfung ist keine Prüfung einer tatsächlichen ISRC-Zuteilung.

## Systemvoraussetzungen und Grenzen

- Vorgesehen für Windows 10/11, 64-Bit (x64).
- Klassische RIFF-WAV und Broadcast-WAV bis zur RIFF-Größengrenze (ca. 4 GiB).
- RF64, Wave64, MP3, FLAC und AIFF werden nicht unterstützt.
- Unbekannte oder widersprüchliche aXML-Strukturen bleiben schreibgeschützt.
- Wichtige Masterdateien zunächst als Kopie bearbeiten.
- Die Windows-Version 1.1.0 wurde bereits von einem Anwender als funktionsfähig bestätigt. Für 1.1.1 wurden WAV-Verarbeitung, Reset-Logik und der Aufbau der EXE-Dateien lokal getestet; ein echter Windows-Start- und Installationstest ist vor Veröffentlichung noch erforderlich.

## Aus dem Quellcode bauen

Siehe **[BUILD.md](BUILD.md)** für den Linux-x64-Build, die GitHub-Actions-Pipeline, die Tests und die Vorbereitung eines Releases mit passendem Quellcode-Archiv.

```bash
bash src/build.sh
bash scripts/test.sh
```

Der Build erzeugt `build/MBqMusicMaster_ISRC_Editor.exe` und `build/MBqMusicMaster_ISRC_Editor_Setup.exe`. Die zweite EXE enthält exakt die portable Programmdatei als Payload.

## Code signing policy

**Status: Die Builds sind derzeit nicht digital signiert; es besteht noch keine SignPath-Freigabe.**

Siehe [Code signing policy](CODE_SIGNING.md) für die geplanten Rollen, Freigaben und den zweistufigen Signaturprozess. SHA-256-Prüfsummen ermöglichen einen Vergleich mit separat veröffentlichten Hashwerten, sind jedoch keine verifizierte Herausgebersignatur.

## Datenschutz

Die Anwendung bearbeitet lokale Dateien. Die aktuelle Version enthält keine Netzwerk-, Telemetrie- oder Konto-Funktionen. Details stehen in [PRIVACY.md](PRIVACY.md).

## Lizenz und Urheber

Copyright (C) 2026 Marcel und Moritz Blum.

Der eigene Projektquellcode und die Projektbestandteile werden unter der **GNU General Public License, Version 3 (GPL-3.0-only)** lizenziert. Der vollständige Lizenztext befindet sich in [LICENSE](LICENSE). Das gilt für den eigenen Quellcode, Build-Skripte, Dokumentation und Originalgrafiken dieses Repositorys. Windows-Systemkomponenten und separat installierte Build-Werkzeuge werden nicht als eigene Projektbestandteile ausgegeben.

Vor der Verteilung kompilierter Releases muss der zugehörige maschinenlesbare Quellcode nach den Bedingungen der GPLv3 zugänglich sein. Die Release-Pipeline erstellt dafür ein Archiv aus demselben Git-Commit. Das Programm wird ohne besondere Gewährleistungszusage bereitgestellt; siehe GPLv3.

## Mitarbeit

Hinweise: [CONTRIBUTING.md](CONTRIBUTING.md) · Sicherheitsmeldungen: [SECURITY.md](SECURITY.md) · [Änderungsübersicht](CHANGELOG.md)
