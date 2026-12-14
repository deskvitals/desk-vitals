# Schnellstart

## Systemanforderungen

- **Windows**: Windows 10 (Version 1703 oder höher, x64) oder Windows 11 (x64); kompiliert mit SSE2-Basislinie, daher auch kompatibel mit älteren CPUs ohne AVX-Befehlssatz sowie NAS-/Docker-Virtualisierungsumgebungen.
- **macOS**: macOS 13 Ventura oder neuer (natives Universal-Binary für Apple Silicon + Intel).
- **Remote-SSH-Überwachung**: Der Client nutzt einen integrierten, verschlüsselten In-Process-**`libssh2`**-Kanal — **ohne Abhängigkeit von `ssh.exe` oder externen Unterprozessen** — und liest automatisch `~/.ssh/config` (in nicht-sandboxed Umgebungen) bzw. die in der Konfiguration angegebenen privaten Schlüsseldateien und `ssh-agent`.
- **Bildratenerfassung (Windows-Spiel-FPS, optional)**: Bevorzugt leichtgewichtiges In-Process-**ETW (DXGI / D3D / Vulkan)** und fällt automatisch auf das NVIDIA FrameView SDK zurück, sofern dieses auf dem System vorhanden ist. Wird ausschließlich bei Bedarf geweckt, wenn ein Spiel im Vordergrund erkannt wird und das Widget `FPS` abonniert hat — keinerlei zusätzliche Prozesse oder Speicherlast im normalen Büroalltag.
- **Windows-CPU-Kerntemperatur (optional)**: Alle Vertriebskanäle nutzen standardmäßig treiberlose native Windows-ACPI-Thermalzonen. Falls das Mainboard keine ACPI-Thermalzonen bereitstellt, können Nutzer der offiziellen Direktdownload-Version den von Microsoft signierten Treiber [PawnIO](https://pawnio.eu/) installieren, um echte Intel-/AMD-CPU-Kerntemperaturen automatisch freizuschalten (Details siehe [Datenquellen-Verwaltung](./datasets.md)).

## Erster Start & Tray-Menü

Nach dem Start von `DeskVitals.exe` (unter macOS `DeskVitals.app`) öffnet sich kein überladenes Hauptfenster. Die Anwendung läuft unauffällig im Infobereich (System Tray) bzw. in der Menüleiste und lädt die aktivierten Desktop-Widgets.

Ein Rechtsklick auf das Tray-Symbol öffnet von oben nach unten drei Menübereiche:

1. **Widget-Liste (nach Plugin-Typ gruppiert)**
   - Listet alle verfügbaren Widget-Typen direkt auf der obersten Ebene auf (z. B. **Status**, **Traffic**, **Disk**, **Table**, **Booster**, **Clock**).
   - Im Untermenü für Mehrfachinstanzen können Sie bestehende Instanzen verwalten, die Sichtbarkeit direkt umschalten, Datenquellen verknüpfen oder über **Neu** eine neue Instanz hinzufügen.
   - Ein **Doppelklick auf das Tray-Symbol** (Windows) stellt die Sichtbarkeit aller geladenen Widgets auf einmal wieder her.
2. **Datenquellen-Verwaltung (Datenquellen)**
   - Zeigt Live-Statuspunkte für alle lokalen sowie Linux-/macOS-SSH-Datenquellen (grün = verbunden und aktiv abonniert/erfassend, grau = Ruhezustand/offline, kein Punkt = Host noch nicht konfiguriert).
   - Ermöglicht das direkte Öffnen der Konfigurationsdatei, das Wechseln des Abtastintervalls, manuelles Aktualisieren oder das Erstellen neuer Quellen über **Neu -> Linux (SSH) / macOS (SSH)**.
3. **Globale Systemeinstellungen (Einstellungen / Beenden)**
   - **Autostart**: Startet automatisch bei der Anmeldung des aktuellen Benutzers (Direktdownload-Version schreibt in die Registry bzw. LaunchAgent; Microsoft-Store-Version nutzt nativ MSIX `StartupTask`).
   - **Neustart**: Startet den Host und alle Plugins sauber neu.
   - **Sprache**: Schaltet die Sprache der Benutzeroberfläche für Host, alle Plugins und JSON-Schemas in Echtzeit um.
   - **Einheiten**: Schaltet die globale Formatierung für Geschwindigkeiten und Datenvolumen um (Kompakt / Standard / Bit-Netzwerkgeschwindigkeit).
   - **Protokolle**: Öffnet schnell das Protokollverzeichnis mit den täglich rotierten Laufzeitprotokollen (`app-YYYY-MM-DD.log`, automatische Aufbewahrung der letzten 30 Tage).

## Häufige Interaktionen

- **Widget verschieben**: Wenn **Klick-Durchlässigkeit** deaktiviert ist, halten Sie die linke Maustaste auf einem leeren Bereich oder dem Körper eines Widgets gedrückt, um es frei an eine beliebige Position auf dem Desktop zu ziehen (einschließlich Bildschirmrändern oder über der Taskleiste).
- **Vollbild-Ausblendung & Spiel-FPS-Overlay**: Befindet sich ein Widget in der Ebene **Immer im Vordergrund** (`Layer = 0`) und läuft auf demselben Monitor eine Nicht-Spiel-Vollbildanwendung (z. B. Vollbildvideo oder PowerPoint), blendet sich das Widget automatisch still aus. Sobald ein **Vollbildspiel** im Vordergrund aktiv ist, bleibt das Widget sichtbar, um FPS und Hardware-Overlay in Echtzeit anzuzeigen.
- **Konfiguration & Ein-Klick-Screenshot-Export**: Im Untermenü **Mehr** jedes Widget-Kontextmenüs finden Sie **Konfiguration** (öffnet direkt die JSON-Konfiguration der Instanz) sowie **Exportieren -> Als PNG exportieren / In Zwischenablage kopieren** (WYSIWYG-Transparenzkarte bzw. Komposition mit dem Desktop-Hintergrund) und ganz unten **Aktualisieren** zum sofortigen Neuladen der Konfiguration.
