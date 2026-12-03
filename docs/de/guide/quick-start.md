# Schnellstart

## Systemanforderungen

- **Betriebssystem**: Windows 10 (Version 1703 oder höher, x64) oder Windows 11 (x64).
- **Remote-SSH-Abhängigkeit**: Integrierter OpenSSH-Client ab Windows 10 1809+ (`C:\Windows\System32\OpenSSH\ssh.exe`) oder ein beliebiges `ssh.exe` im `PATH`.
- **Spiel-FPS-Überwachung (optional)**: Lädt das NVIDIA FrameView SDK (`FvSDK_x64.dll`) nur bei Bedarf dynamisch, wenn ein Vollbildspiel erkannt wird und die FPS-Anzeige aktiviert ist.

## Erster Start & Tray-Menü

Nach dem Start von `DeskMonitor.exe` öffnet sich kein überladenes Hauptfenster. Die Anwendung läuft unauffällig im Infobereich (System Tray) und lädt die aktivierten Desktop-Widgets.

Ein Rechtsklick auf das Tray-Symbol öffnet von oben nach unten drei Menübereiche:

1. **Widget-Gruppen (nach Plugin-Typ)**
   - Listet verfügbare Widget-Typen direkt auf der obersten Ebene auf (z. B. **Status**, **Traffic**, **Disk**, **Table**, **Booster**).
   - Sichtbare Widget-Instanzen zeigen links einen grünen Statuspunkt. Im jeweiligen Untermenü für Mehrfachinstanzen können Sie Instanzen verwalten, die Sichtbarkeit umschalten, Datenquellen verknüpfen oder über **New** eine weitere Instanz erstellen.
   - Ein **Doppelklick auf das Tray-Symbol** stellt die Sichtbarkeit aller geladenen Widgets auf einmal wieder her.
2. **Datenquellen-Verwaltung (Datasets)**
   - Zeigt Live-Statusindikatoren für lokale und Remote-Linux-SSH-Datenquellen (grüner Punkt = aktiv und verbunden, grauer Punkt = Leerlauf/offline, hohles Deaktiviert-Symbol = deaktiviert, kein Punkt = Host noch nicht konfiguriert).
   - Ermöglicht das Umschalten von **Enable**, das Öffnen von JSON-Konfigurationen, das Wechseln von Abfrageintervallen, das manuelle Aktualisieren oder das Hinzufügen über **New -> Linux (SSH)**.
3. **Globale Einstellungen (Settings / Licensing / Exit)**
   - **Auto-start**: Startet automatisch bei der Windows-Anmeldung über `HKCU\...\Run`.
   - **Restart**: Startet den Host und alle geladenen Plugins sauber neu.
   - **Language**: Schaltet die Sprache der Benutzeroberfläche und der generierten Konfigurations-`$schema`-Dateien in Echtzeit zwischen 9 Gebietsschemata um.
   - **Units**: Schaltet die globale Formatierung für Geschwindigkeit/Datenverkehr um (Compact / Standard / Bits speed).
   - **Logs**: Öffnet das Protokollverzeichnis (`app.log` / `crash.log`).

## Häufige Interaktionen

- **Ziehen zum Verschieben**: Wenn **Click-Through** deaktiviert ist, ziehen Sie ein beliebiges Widget an seinem Körper, um es frei auf dem Desktop, an Bildschirmrändern oder auf der Taskleiste (bei Einstellung **Topmost**) zu platzieren.
- **Automatische Vollbild-Ausblendung**: Wenn sich ein Widget in der Ebene **Topmost** (`Layer = 0`) befindet und auf demselben Monitor eine Vollbild-App oder ein Vollbildspiel ausgeführt wird, blendet es sich automatisch aus, pausiert das Rendering und erscheint wieder, sobald Sie den Vollbildmodus verlassen.
- **Widget-spezifisches Aktualisieren**: Jedes Widget-Kontextmenü enthält **Refresh** direkt über **More**, damit externe Änderungen an der JSON-Konfiguration sofort wirksam werden.
