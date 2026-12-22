# SignPath-Bewerbung vorbereiten

**Das Projekt ist noch nicht bei SignPath angenommen und hat noch keine öffentlich vertrauenswürdige Codesignatur.** Die kostenlose Aufnahme muss bei der [SignPath Foundation](https://signpath.org/) beantragt und von ihr bestätigt werden.

## Vor der Bewerbung

- [ ] GitHub-Repository öffentlich erstellen und vollständigen Quellcode samt GPLv3-Lizenz hochladen.
- [ ] Tatsächliche Repository URL kopieren.
- [ ] GitHub- und später SignPath-Mehrfaktor-Authentifizierung aktivieren.
- [ ] Die Rechte und tatsächlichen GitHub-Konten von Marcel und Moritz bestätigen; Committer, Reviewer und Approver bestimmen.
- [ ] Branch- und Release-Freigaben vereinbaren.
- [ ] CI-Build erfolgreich ausführen und die erzeugten EXEs auf Windows testen.
- [ ] Ein öffentliches Release inklusive lizenzkonform zugänglichem Quellcode bereitstellen.
- [ ] Projektseite und Datenschutz-/Code-Signing-Policy prüfen.
- [ ] SignPath-Aufnahmeantrag mit echter Repository URL stellen.

Die Foundation beurteilt die Voraussetzungen und die technische Integrität des Builds. Eine neue Repository-Adresse oder der GPLv3-Lizenztext allein garantiert keine Aufnahme.

## Kopierfähige Angaben für das Formular (Englisch)

| Field | Proposed answer |
|---|---|
| Project name | MBqMusicMaster ISRC Editor |
| Repository URL | Paste your actual public GitHub repository URL after upload |
| Project website | Actual public GitHub repository or official project website |
| Open source license | GNU General Public License v3.0 only (GPL-3.0-only) |
| Current version | 1.1.1 |
| Maintainers | Marcel Blum and Moritz Blum; actual GitHub accounts to be supplied by the maintainers |
| CI/build system | GitHub Actions – workflow .github/workflows/build.yml |
| Release artifacts | Two native Windows x64 PE executables: portable ISRC editor and installer |
| Project description | A free German-language WAV/BWF metadata editor that reads and edits assigned ISRC codes without transcoding audio. It validates the ISRC format and is intended for Windows x64. |
| Privacy | The desktop program operates on local files and contains no telemetry or network features. |
| Distribution | Free download, public corresponding source under GPLv3. |

## Nach erfolgreicher Annahme

Die konkreten Projekt-/Tenant-/Artifact-Konfigurationen kommen aus der SignPath-Einrichtung. Dafür keine echten Zugangsdaten öffentlich speichern.

1. SignPath-Integration für den überprüfbaren GitHub-Build einrichten.
2. Signaturrollen und manuelle Freigabe bestätigen.
3. Zuerst die portable EXE signieren; den Installer aus demselben Quellcode mit dieser tatsächlich signierten EXE neu bauen. Danach den Installer signieren. Siehe [BUILD.md](../BUILD.md).
4. Signaturen und Zeitstempel prüfen, erst dann die endgültigen Dateien publizieren.
5. Die geforderte Anbieterangabe erst nach Freigabe und tatsächlicher Nutzung zur öffentlichen Code signing policy und Downloadseite hinzufügen; der von SignPath genannte Text lautet: „Free code signing provided by SignPath.io, certificate by SignPath Foundation“.
6. Webshop-Paket, Download-Hashes und Hinweise aktualisieren.

Offizielle Voraussetzungen: https://signpath.org/terms
