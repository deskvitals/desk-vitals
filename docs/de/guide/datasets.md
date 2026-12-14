# Datenquellen-Verwaltung

DeskVitals entkoppelt die **Datenerfassung** vom **Widget-Rendering**. Unabhängig davon, wie viele Widgets gleichzeitig den lokalen Rechner oder denselben Remote-Server beobachten, verwaltet der Host nur einen einzigen gemeinsamen Erfassungskanal und fragt lediglich die Vereinigungsmenge der von allen sichtbaren Widgets abonnierten Felder ab.

---

## 1. Lokale Datenquelle (`windows_local_1` / `macos_local_1`)

Beim ersten Programmstart ist die lokale Datenquelle bereits integriert (unter Windows `datasets/windows_local_1.json`, unter macOS `datasets/macos_local_1.json`):

- **Unterstützte Metriken**: CPU (Auslastung/Takt/Temperatur/Leistung), RAM, Datenträgerkapazität, Datenträger-Lese-/Schreibrate (`DiskIo`), Netzwerk-Up-/Download und kumuliertes Volumen (`Net`), Netzwerkauslastung pro Prozess (`ProcessNet`), Datenträger-I/O pro Prozess (`ProcessDisk`), GPU (Auslastung/Temperatur/Takt/Leistung/VRAM) sowie Vollbildspiel-FPS.
- **Abtastfrequenz**: Unterstützt `0.5 s` (`500ms`), `1 s` (`1000ms`) und `2 s` (`2000ms`).
- **Ruhezustand ohne Overhead**: Sobald alle Widgets ausgeblendet oder von der lokalen Datenquelle getrennt sind, pausieren die Hintergrund-Erfassungsthreads automatisch und geben schwere Treibermodule sowie ungenutzte Speicherseiten frei.

### Lokale Windows-Hardware-Telemetriestrategie

Um **extrem niedrigen dauerhaften Speicherbedarf, hohe Genauigkeit und Store-Konformität** zu vereinen, arbeiten alle lokalen Windows-Kollektoren nach dem Prinzip „Strategiekette + strikt bedarfsgesteuertes Laden“ und protokollieren im täglichen Log eindeutig die tatsächlich geladenen Treiber-DLLs sowie eventuelle Rückfallgründe:

| Sensorkategorie | Erfassungsstrategie & Fallback-Kette | Hinweise |
| :--- | :--- | :--- |
| **CPU-Leistung** | Natives Windows-EMI (`GUID_DEVICE_ENERGY_METER` RAPL) | Keine `pdh.dll`-/`wbemprox.dll`-Residenz; liest Hardware-Energiezähler direkt aus |
| **CPU-Temperatur** | **Direktdownload-Version**: Optionaler [PawnIO](https://pawnio.eu/)-Treiber (Intel MSR / AMD Zen SMN) → natives treiberloses ACPI-Thermalzone<br>**Store-Version (Microsoft Store / Steam)**: Nur natives treiberloses ACPI-Thermalzone | Bündelt keinen `.sys`-Kerneltreiber und erzwingt keine UAC-Abfragen; in Store-Builds werden PawnIO-Code und Bytecode bereits zur Kompilierzeit vollständig entfernt. Steht auf dem Mainboard kein Sensor zur Verfügung, wird der Menüpunkt automatisch ausgegraut und mit Begründung versehen — Messwerte werden niemals geschätzt oder vorgetäuscht |
| **GPU-Überwachung** | NVIDIA (leichtgewichtiges `NvAPI` und `NVML` strikt gegenseitig ausschließend) → AMD (`ADL2`) → Intel / Generisch (`D3DKMT`) | Bei NVIDIA-GPUs wird standardmäßig nur die schlanke `nvapi64.dll` (ca. 2,3 MB) geladen. Erst wenn der Nutzer explizit GPU-Leistung aktiviert und NvAPI keinen Leistungswert liefert, wird zunächst `nvapi64.dll` entladen und anschließend gegenseitig ausschließend `nvml.dll` geladen — niemals beide gleichzeitig |
| **Spiel-FPS** | Leichtgewichtiges In-Process-ETW (DXGI / D3D / Vulkan) → NVIDIA FrameView SDK | Startet nur bei Bedarf, wenn ein Spiel im Vordergrund erkannt wird und FPS abonniert ist; zeigt `-`, wenn keine echte Bildrate vorliegt — niemals fest codierte 60 FPS |
| **Prozess-Netzwerk** | ETW-Kernel-Netzwerkereignisse → benutzerseitige proportionale Zuordnung zur Gesamtgeschwindigkeit physischer Netzwerkkarten | Setzt Werte bei inaktiver physischer NIC auf null, um Geisterverkehr zu verhindern; schließt virtuelle Tunnel-Adapter wie `Wintun` / `WireGuard` / `Tailscale` automatisch aus, um Doppelzählungen zu vermeiden |

> [!TIP]
> **Wie schaltet man in der Windows-Direktdownload-Version echte Intel-/AMD-CPU-Kerntemperaturen frei?**
> Aufgrund der Kernel-Sicherheitsisolation von Windows können normale Benutzermodus-Prozesse keine Intel-MSR- oder AMD-Ryzen-SMN-Register direkt auslesen, und die meisten Desktop-/Laptop-Mainboards stellen CPU-Kerntemperaturen nicht über treiberlose ACPI-Thermalzonen bereit.
> Falls Sie die **offizielle Direktdownload-Version (Installer / Portable)** verwenden und im Menü des Status-Widgets `Temperatur (°C) (PawnIO-Treiber erforderlich)` sehen:
> 1. Klicken Sie direkt unter dem Menüpunkt auf **„PawnIO-Treiber installieren...“** oder besuchen Sie [pawnio.eu](https://pawnio.eu/), um den quelloffenen, von Microsoft signierten eingeschränkten offiziellen Kerneltreiber zu installieren;
> 2. Starten Sie DeskVitals nach der Installation neu (erscheint der Hinweis `Administratorrechte erforderlich`, starten Sie DeskVitals als Administrator). Die Anwendung lädt dann automatisch die mitgelieferten offiziell signierten LGPL-2.1-Bytecode-Module (`pawnio/IntelMSR.bin` bzw. `pawnio/AMDFamily17.bin`) und schaltet echte CPU-Kerntemperaturen frei.

---

## 2. Remote-SSH-Datenquellen (`linux.ssh` / `macos.ssh`)

Über das Tray-Menü **Datenquellen -> Neu -> Linux (SSH) / macOS (SSH)** können beliebig viele Remote-Host-Quellen angelegt werden. Der Client baut über **integriertes In-Process-`libssh2`** eine einzige persistente, verschlüsselte Streaming-Pipeline auf — ohne externe `ssh.exe`-Unterprozesse — und reduziert so Handshake-Overhead, Speicherbedarf und Remote-CPU-Last erheblich.

### Konfigurationsfelder

Öffnen Sie die Konfigurationsdatei der Datenquelle (`datasets/linux_ssh_<id>.json` oder `datasets/macos_ssh_<id>.json`), um folgende Felder zu bearbeiten:

```json
{
  "$schema": "file:///.../schemas/de-DE/linux-ssh.schema.json",
  "Type": "linux.ssh",
  "Name": "prod-hk-1",
  "Host": "192.168.1.100",
  "Port": 22,
  "Username": "root",
  "KeyPath": "C:\\Users\\yourname\\.ssh\\id_ed25519",
  "IntervalMs": 1000
}
```

- **`Host`**: Ziel-IP, Domain oder ein in der lokalen `~/.ssh/config` definierter Host-Alias (bei Verwendung eines Alias können `Username` und `KeyPath` leer bleiben und werden automatisch aufgelöst).
- **`Port`**: SSH-Port, Standard `22`.
- **`Username`**: SSH-Anmeldebenutzer, Standard `root`.
- **`KeyPath`**: Pfad zum privaten Schlüssel; bleibt das Feld leer, werden automatisch Standardschlüssel unter `~/.ssh/` oder der lokale `ssh-agent` verwendet.
- **`IntervalMs`**: Remote-Abtastintervall, unterstützt `1000` (1 s), `2000` (2 s), `5000` (5 s) und `10000` (10 s).

> [!NOTE]
> Für lautlose Hintergrundverbindungen ohne Eingabefenster unterstützt der SSH-Transport ausschließlich **passwortlose Anmeldung per öffentlichem SSH-Schlüssel** oder über den lokalen `ssh-agent` verwaltete Schlüssel; interaktive Passworteingabe wird nicht unterstützt. Hinterlegen Sie Ihren öffentlichen Schlüssel vorab in `~/.ssh/authorized_keys` auf dem Zielhost.

### Bedarfsgesteuerte Befehlsreduktion & Wiederverbindungs-Backoff

- Ist aktuell nur das Status-Widget an die SSH-Datenquelle gebunden und zeigt lediglich CPU/RAM an, überspringt das Remote-Skript Prozess-Netzwerkabfragen wie `ss` und liest ausschließlich die benötigten Dateien (z. B. `/proc/stat`, `/proc/meminfo`).
- Abonniert kein sichtbares Widget die SSH-Datenquelle, trennt der Host die persistente SSH-Sitzung automatisch und markiert sie im Tray-Menü als „Ruhezustand · Nicht verknüpft“.
- Ist der Remote-Host offline, erfolgt die Wiederverbindung automatisch mit exponentiellem Backoff (maximal 60 Sekunden Intervall), um unnötige Verbindungsstürme zu vermeiden.

---

## 3. Häufige Statushinweise & Fehlerbehebung

| Statustext | Bedeutung & Lösung |
| :--- | :--- |
| **Host nicht konfiguriert** | Bei einer neu erstellten Quelle wurde das Feld `Host` noch nicht ausgefüllt; auf „Konfiguration“ klicken, ausfüllen, speichern und „Aktualisieren“ wählen |
| **Authentifizierung fehlgeschlagen** | Öffentlicher Schlüssel nicht autorisiert, passwortgeschützter Privatschlüssel nicht im `ssh-agent` geladen oder passwortlose Anmeldung nicht eingerichtet |
| **Host-Schlüssel-Prüfung fehlgeschlagen** | Neuinstallation des Zielservers oder IP-Änderung führt zu einem `known_hosts`-Fingerabdruckkonflikt; entsprechenden Eintrag bereinigen |
| **Zeitüberschreitung / Verbindung abgelehnt** | Server-Firewall, SSH-Port und Netzwerkverbindung vom lokalen Rechner zum Ziel prüfen |
| **Erfassungsfehler** | Fehlendes Standard-`/proc` oder abweichende Ausgaben abgespeckter BusyBox-Tools; Details im tagesaktuellen `app-YYYY-MM-DD.log` unter **Einstellungen -> Protokolle** prüfen |
