# Datenquellen-Verwaltung

DeskMonitor entkoppelt die **Datenerfassung** vom **Widget-Rendering**. Unabhängig davon, wie viele Widgets Ihren lokalen Rechner oder einen Remote-Server beobachten, verwaltet der Host einen einzigen gemeinsamen Kollektorkanal und fragt nur die Vereinigungsmenge der von sichtbaren Widgets angeforderten `MetricField`-Flags ab.

---

## 1. Lokale Datenquelle (`windows_local_1`)

Wird beim ersten Start automatisch erstellt (`datasets/windows_local_1.json`):

- **Unterstützte Metriken**: CPU (Auslastung/Takt/Temperatur/Leistung), RAM, Datenträgerbelegung, Datenträger-I/O-Durchsatz (`DiskIo`), Netzwerkgeschwindigkeiten & -summen (`Net`), Netzwerk pro Prozess (`ProcessNet`), Datenträger pro Prozess (`ProcessDisk`), GPU (Auslastung/Temperatur/Takt/Leistung/VRAM) und Vollbildspiel-FPS.
- **Abfrageintervalle**: `0.5s` (`500ms`), `1s` (`1000ms`), `2s` (`2000ms`).
- **Leerlauf ohne Overhead**: Wenn alle damit verknüpften Widgets ausgeblendet oder getrennt sind, werden die Hintergrund-Erfassungsthreads automatisch angehalten.

---

## 2. Linux-SSH-Datenquellen (`linux.ssh`)

Erstellen Sie über das Tray-Menü **Datasets -> New -> Linux (SSH)** mehrere Remote-Linux-Monitore. Jede Datenquelle unterhält eine einzige persistente SSH-Streaming-Pipeline, um Handshake-Overhead und Remote-CPU-Last nahe null zu halten.

### Konfigurationsfelder

Öffnen Sie eine Datenquellen-Konfiguration (`datasets/linux_ssh_<id>.json`) zum Bearbeiten:

```json
{
  "$schema": "file:///.../schemas/en-US/linux-ssh.schema.json",
  "Type": "linux.ssh",
  "Name": "prod-hk-1",
  "Host": "192.168.1.100",
  "Port": 22,
  "Username": "root",
  "KeyPath": "C:\\Users\\yourname\\.ssh\\id_ed25519",
  "IntervalMs": 1000,
  "Enabled": true
}
```

- **`Host`**: IP-Adresse, Hostname oder ein Alias aus `~/.ssh/config` (bei Verwendung eines Alias können `Username` und `KeyPath` leer bleiben).
- **`Port`**: SSH-Port, Standard `22`.
- **`Username`**: Anmeldebenutzer, Standard `root`.
- **`KeyPath`**: Pfad zum privaten Schlüssel; leer lassen, um `~/.ssh/`-Standards oder `ssh-agent` zu verwenden.
- **`IntervalMs`**: Abtastintervall in Millisekunden: `1000` (1s), `2000` (2s), `5000` (5s) oder `10000` (10s).
- **`Enabled`**: Schalter zum Aktivieren/Deaktivieren (kann auch direkt im Tray-Untermenü der Datenquelle umgeschaltet werden).

> [!NOTE]
> Um interaktive Passwortabfragen im Hintergrundbetrieb zu vermeiden, erzwingt der SSH-Transport `BatchMode=yes`. Richten Sie vorab **SSH-schlüsselbasierte Authentifizierung** oder `ssh-agent` ein und akzeptieren Sie den Host-Schlüssel (`StrictHostKeyChecking=accept-new`).

### Bedarfsgesteuerte Befehlsreduktion & Ruhezustand

- Wenn Widgets, die an eine SSH-Datenquelle gebunden sind, nur CPU/RAM anzeigen, überspringt das Remote-Skript schwerere Befehle wie `ss` oder das Scannen von `/proc/[pid]/io` und liest nur leichtgewichtige procfs-Dateien (`/proc/stat`, `/proc/meminfo`).
- Wenn null sichtbare Widgets eine SSH-Datenquelle abonnieren, beendet der Host deren SSH-Prozess und markiert sie im Tray-Menü als im Leerlauf.

---

## 3. Statusbeschriftungen zur Fehlerbehebung

| Statusbeschriftung | Bedeutung & Lösung |
| :--- | :--- |
| **Disabled** | `Enabled` der Datenquelle ist auf `false` gesetzt; aktivieren Sie sie im zugehörigen Tray-Untermenü wieder |
| **Host Not Configured** | Das Feld `Host` ist bei einer neu hinzugefügten Quelle leer; klicken Sie auf **Config**, tragen Sie `Host` ein, speichern Sie und klicken Sie auf **Refresh** |
| **Auth Failed** | Schlüssel abgelehnt, Problem mit Dateiberechtigungen oder reine Passwort-Anmeldung (`BatchMode` lehnt Passwortabfragen ab) |
| **Host Key Error** | Server neu installiert oder IP geändert, was zu einer `known_hosts`-Abweichung führt; entfernen Sie den alten Eintrag |
| **Timeout / Refused** | Prüfen Sie Firewall-Regeln, SSH-Port und die Netzwerk-Erreichbarkeit zwischen lokal und remote |
| **Collection Error** | Fehlende `/proc`-Endpunkte oder Unterschiede durch abgespecktes BusyBox-`awk`/`ss`; prüfen Sie `app.log` unter **Settings -> Logs** |
