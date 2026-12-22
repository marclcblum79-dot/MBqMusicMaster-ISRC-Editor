# Dein GitHub-Repository in wenigen Schritten

Diese Datei ist eine Anleitung. Das Paket wurde noch nicht bei GitHub hochgeladen.

## 1. Repository erstellen

Öffne https://github.com/new und melde dich mit deinem GitHub-Konto an.

| Feld | Empfohlener Wert |
|---|---|
| Owner | Dein tatsächliches GitHub-Konto |
| Repository name | MBqMusicMaster-ISRC-Editor |
| Description | Kostenloser Open-Source-ISRC-Editor für WAV und BWF (Windows x64) |
| Visibility | Public (für eine SignPath-Open-Source-Bewerbung) |
| Add README | Nein – die README ist bereits vorhanden |
| Add .gitignore | Nein – die Datei ist bereits vorhanden |
| License | Keine zusätzlich erzeugen – die vollständige GPLv3 liegt im Paket als LICENSE |

Vor „Public“ kläre bitte, dass Marcel und Moritz mit der Veröffentlichung unter GPLv3 einverstanden sind. Der gesamte Projektquellcode wird öffentlich, nicht nur die EXEs.

## 2. Dateien hochladen

Entpacke das GitHub-Paket. Öffne den Ordner MBqMusicMaster-ISRC-Editor.

Im leeren GitHub-Repository kannst du „upload an existing file“ oder nach dem ersten Commit „Add file > Upload files“ auswählen. Lade den **Inhalt des Projektordners** mit seiner Verzeichnisstruktur hoch – nicht einfach die ZIP-Datei.

Wichtig sind auch der Ordner `.github` einschließlich des Workflows und die Dateien `.gitignore` und `.gitattributes`. Wenn dein Browser versteckte Dateien oder Workflow-Dateien nicht korrekt hochlädt, ist GitHub Desktop oder Git über die Kommandozeile zuverlässiger.

**Alternative: Git auf Windows**

Wenn Git installiert ist, öffne PowerShell im entpackten Projektordner. Ersetze in der letzten URL DEIN_GITHUB_NAME durch deinen tatsächlichen Benutzernamen. Git kann bei der Anmeldung eine Browser-Freigabe verlangen.

```powershell
git init -b main
git add .
git commit -m "Initial release of MBqMusicMaster ISRC Editor 1.1.1"
git remote add origin https://github.com/DEIN_GITHUB_NAME/MBqMusicMaster-ISRC-Editor.git
git push -u origin main
```

Lasse deine echten GitHub-Anmeldedaten niemals in Dateien oder öffentlichen Commits zurück.

## 3. Repository URL kopieren

Nach dem Upload öffne die Hauptseite deines Repositorys. Die Adresse im Browser ist die gesuchte Repository URL, zum Beispiel:

`https://github.com/DEIN_GITHUB_NAME/MBqMusicMaster-ISRC-Editor`

Das ist ein Muster. Verwende im SignPath-Antragsformular ausschließlich deine tatsächliche öffentlich erreichbare URL.

## 4. Build und erstes Release

- „Actions“ öffnen. Den erfolgreichen Workflow-Lauf prüfen.
- Artefakt herunterladen, beide EXEs auf Windows testen und Prüfsummen kontrollieren.
- Nach dem erfolgreichen Test ein Release mit dem Tag `v1.1.1` erstellen. Die aus CI gebauten Dateien, den Lizenztext und den dazugehörigen Source-ZIP bereitstellen.
- Im Webshop den Quellcode zum veröffentlichten GPL-Release kostenlos zugänglich machen. Der ältere Download ohne Lizenz-/Quellcode-Hinweis sollte für die öffentliche GPL-Veröffentlichung an das neue Release angepasst werden.

## 5. SignPath

Für das kostenlose Codesigning siehe [SIGNPATH_BEWERBUNG.md](SIGNPATH_BEWERBUNG.md). Du kannst mir anschließend deine echte Repository URL senden, damit wir die nächsten Schritte vorbereiten.

Offizielle GitHub-Anleitung: https://docs.github.com/en/repositories/creating-and-managing-repositories/creating-a-new-repository
