# Build-Anleitung

## Voraussetzungen

Der Windows-Editor ist ein nativ ausführbares x64-Programm. Der Build selbst läuft unter **Linux x86_64** mit GCC, GNU binutils (ld, nm, objdump), Python 3 und Pillow. Es werden keine externen Windows-Installer-Binaries oder Drittanbieter-Programmdateien eingebettet: Der Installer enthält den aus diesem Repository gebauten Editor.

Unter Ubuntu 24.04 oder Debian:

```bash
sudo apt-get update
sudo apt-get install -y --no-install-recommends gcc binutils python3 python3-pil
```

Falls Python das Paket Pillow aus der Systeminstallation nicht findet, verwende `PYTHON=/usr/bin/python3`. Alternativ kann Pillow in einer lokalen virtuellen Umgebung installiert werden. In GitHub Actions sind der Runner und die verwendeten Action-Commits festgelegt; die installierten Paketversionen werden in BUILD_INFO.txt aufgezeichnet. Dies ist ein nachvollziehbarer CI-Build, keine Garantie bitidentischer Builds auf unterschiedlichen Toolchain-Versionen.

## Build und Test lokal

Im Repository-Hauptverzeichnis:

```bash
bash src/build.sh
bash scripts/test.sh
```

Ergebnis:

| Datei | Inhalt |
|---|---|
| `build/MBqMusicMaster_ISRC_Editor.exe` | Portable Windows-x64-Anwendung |
| `build/MBqMusicMaster_ISRC_Editor_Setup.exe` | Windows-x64-Installer mit exakt derselben portablen EXE |

Die Tests prüfen das Einfügen/Ändern/Wiedereinlesen des ISRC, bytegenau erhaltene Audiodaten und andere RIFF-Chunks, Legacy-XML, geschützte unbekannte Metadaten, Reset/Abbrechen mit simulierten Steuerelementen, Windows-ABI-Strukturgrößen, PE-Format und die identische eingebettete EXE. Sie ersetzen keinen realen Windows-Test.

## GitHub Actions (CI)

Nach dem Hochladen des vollständigen Repositorys wird `.github/workflows/build.yml` beim Push auf main, bei Pull Requests, bei Versionstags (`v*`) und manuell gestartet.

1. In GitHub **Actions** öffnen und „Build and test Windows x64“ auswählen.
2. Wenn nötig unter „Run workflow“ den manuellen Build auf main starten.
3. Das erfolgreiche Build-Protokoll sowie das Artefakt `MBqMusicMaster-ISRC-Editor-unsigned-windows-x64` prüfen.
4. Das Artefakt herunterladen, entpacken und beide EXEs auf einem echten Windows-x64-System testen.

Der Workflow benötigt keine Signatur-Zugangsdaten. Er veröffentlicht nicht automatisch und hat nur lesenden Repository-Zugriff.

## Release-Paket und zugehöriger Quellcode

`scripts/package_release.sh` benötigt ein sauberes, eingechecktes Repository, da es ein Quellcode-ZIP aus exakt dem aktuellen Commit erzeugt.

```bash
bash src/build.sh
bash scripts/test.sh
bash scripts/package_release.sh
```

`dist/` enthält die versionierten EXEs, Lizenz, Anleitung, SHA-256-Prüfsummen, BUILD_INFO.txt und den entsprechenden Source-ZIP. Für ein öffentliches GPL-Release den Quellcode zusammen mit dem Binary auf derselben Release-Seite verfügbar machen. Die Versionsdatei VERSION und die Versionsinformationen in C/PE-Ressourcen müssen bei neuen Releases zusammen aktualisiert werden.

## Vorbereitung für eine spätere Signatur

Die beiden EXEs sind derzeit unsigniert. Der Installer enthält die vollständige portable EXE, deshalb muss eine spätere Signatur in der richtigen Reihenfolge erfolgen:

1. `bash src/build.sh editor` baut die portable EXE.
2. Nach Aufnahme bei einem vertrauenswürdigen Anbieter die portable EXE aus dem exakt dokumentierten CI-Build signieren und verifizieren.
3. Den Installer aus demselben Quellcommit bauen, wobei `APP_INPUT` auf die bereits signierte portable EXE zeigt. Beispielsyntax (der Pfad ist nur ein Platzhalter):

   ```bash
   APP_INPUT=/absoluter/pfad/zur/signierten/MBqMusicMaster_ISRC_Editor.exe bash src/build.sh setup
   ```

4. Den Installer ebenfalls digital signieren und mit Zeitstempel versehen. Nur die beiden endgültigen, verifizierten EXEs ausliefern; Prüfsummen neu erzeugen.

SignPath muss die konkrete Artefaktkonfiguration und die automatisierte Build-/Signaturkette akzeptieren. Das vorbereitete Repository allein stellt noch kein Zertifikat aus und enthält keine ausgedachten Organisations-IDs, API-Token oder privaten Schlüssel.

## Technische Hinweise

Die PE-Erzeugung nutzt einen eigenen, kompakten Build- und Ressourcen-Generator in `src/makepe.py`. Es handelt sich nicht um eine normale MSVC- oder MinGW-Buildkette. Vor einer öffentlichen Distribution sind reale Windows-Tests und eine Prüfung der späteren Signaturkonfiguration erforderlich. Eine umfassende Sicherheitsprüfung oder Zertifizierung wurde nicht durchgeführt.
