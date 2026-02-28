# HTTP-Server in C

Dieses Projekt enthält einen einfachen, in C geschriebenen HTTP-Server. Die folgende Anleitung beschreibt, wie der
Server auf einem Linux-System geklont, kompiliert, getestet und in Betrieb genommen wird.

## Voraussetzungen

Stellen Sie sicher, dass die folgenden Werkzeuge auf Ihrem System installiert sind. Unter Debian-basierten Systemen (wie
Ubuntu) können Sie diese mit dem Paketmanager `apt` installieren:

* **git**: Zur Versionsverwaltung und zum Klonen des Projekts.
* **build-essential**: Enthält grundlegende Entwicklungswerkzeuge wie `make` und den `gcc`-Compiler.
* **cmake**: Zur Konfiguration des Build-Prozesses.
* **libssl-dev**: Stellt die `libcrypto`-Bibliothek bereit, die für die SHA-Hashes benötigt wird.

```bash
sudo apt-get update
sudo apt-get install git build-essential cmake libssl-dev
```

## 1. Installation (Klonen des Repositories)

Der erste Schritt besteht darin, eine lokale Kopie des gesamten Projekt-Codes vom GitLab-Server auf die Maschine zu
holen, auf der Sie den Server kompilieren und ausführen möchten. Dieser Vorgang wird "Klonen" genannt und verwendet das
Versionskontrollsystem `git`.

Durch das Klonen wird nicht nur der aktuelle Stand des Codes heruntergeladen, sondern das gesamte Repository,
einschließlich der gesamten Versionshistorie.

**Anleitung:**

1. **Öffnen Sie ein Terminal** auf Ihrem Server.

2. Navigieren sie in den Ordner, in dem das projekt liegen soll. 

3. Verwenden Sie den Befehl `git clone`, gefolgt von der URL Ihres GitLab-Repositories. Die URL finden Sie auf der
   Hauptseite Ihres GitLab-Projekts unter dem "Clone"-Button (meist als HTTPS- oder SSH-URL). Dieser Button ist in Git
   zu finden wenn Sie vorher auf Code drücken.

   *Ersetzen Sie im folgenden Befehl den Platzhalter `<IHRE-GITLAB-URL>` durch die tatsächliche URL.*

   ```bash
   # Klont das Repository in einen neuen Ordner, der denselben Namen wie das Projekt hat
   git clone <IHRE-GITLAB-URL>
   ```

3. Nachdem der Befehl erfolgreich ausgeführt wurde, haben Sie ein neues Verzeichnis im aktuellen Pfad. Navigieren Sie
   mit dem `cd`-Befehl (change directory) in dieses neu erstellte Verzeichnis, um die nächsten Schritte (Kompilierung,
   etc.) darin auszuführen.

   *Ersetzen Sie `<PROJEKTORDNER>` durch den Namen des Verzeichnisses, das durch den `git clone`-Befehl erstellt wurde.*

   ```bash
   # Wechselt in das Hauptverzeichnis des Projekts
   cd <PROJEKTORDNER>
   ```

Sie befinden sich nun im Hauptverzeichnis Ihres Projekts und können mit der Kompilierung fortfahren.

## 2. Kompilierung (Erstellen des Programms)

Nachdem Sie den Quellcode auf Ihren Server geklont haben, müssen Sie ihn in ein lauffähiges Programm übersetzen. Dieser
Vorgang wird "Kompilierung" genannt. Wir verwenden dazu eine Kombination aus `cmake` und `make`.

- **`cmake`**: Ein Werkzeug, das die Build-Umgebung für Ihr spezifisches System konfiguriert. Es liest die
  Datei `CMakeLists.txt`, um herauszufinden, welche Dateien wie kompiliert werden müssen, und erzeugt daraus die
  eigentlichen Bauanleitungen (`Makefiles`).
- **`make`**: Dieses Werkzeug liest die von `cmake` erzeugten `Makefiles` und führt die notwendigen Kompilierungs- und
  Linker-Befehle aus, um die finale ausführbare Datei zu erstellen.

Es ist eine bewährte Praxis, die kompilierten Dateien in einem separaten Verzeichnis zu erstellen, um den
Quellcode-Ordner sauber zu halten.

**Anleitung:**

1. **Stellen Sie sicher, dass Sie sich im Hauptverzeichnis des Projekts befinden.**

2. **Erstellen Sie ein Build-Verzeichnis** und wechseln Sie hinein.

   ```bash
   # Erstellt ein neues Verzeichnis mit dem Namen "build"
   mkdir build

   # Wechselt in das neu erstellte "build"-Verzeichnis
   cd build
   ```

3. **Führen Sie `cmake` aus,** um die Konfiguration zu starten. Der `..` am Ende des Befehls teilt `cmake` mit, dass es
   die `CMakeLists.txt`-Datei im übergeordneten Verzeichnis suchen soll.

   ```bash
   # Generiert die Makefiles basierend auf der CMakeLists.txt
   cmake ..
   ```

4. **Starten Sie den Kompilierungsvorgang** mit `make`.

   ```bash
   # Startet den Build-Prozess. `make` findet automatisch die nötigen Dateien.
   make
   ```

Wenn alles erfolgreich war, befindet sich nun im `build`-Verzeichnis eine ausführbare Datei mit dem Namen `pse25`. Dies
ist Ihr fertiger HTTP-Server, bereit zum Testen und Ausführen.

## 3. Testen

Um die korrekte Funktionsweise und die Stabilität des Servers sicherzustellen, stehen mehrere Testmethoden zur
Verfügung.

### 3.1 Fachliche Tests mit Python

Diese Testsuite prüft spezifische fachliche Anforderungen an den Server, wie z.B. das korrekte Ausliefern von Dateien,
die Handhabung von Fehlercodes (404, 403 etc.) und die Authentifizierung. Die Tests verwenden ein eigenes Python-Skript,
das als Client agiert und Anfragen an einen laufenden Server sendet.

**Voraussetzungen:**

* Python 3 muss installiert sein (`sudo apt install python3`).
* Der HTTP-Server muss kompiliert sein (`pse25` muss im `build`-Verzeichnis existieren).

**Anleitung:**

1. **Server starten:** Öffnen Sie ein **erstes Terminal**, wechseln Sie in das `build`-Verzeichnis und starten Sie den
   Server.

   ```bash
   # Im ersten Terminal:
   ./pse25
   ```
   Der Server läuft nun und wartet auf Verbindungen. Lassen Sie dieses Terminalfenster geöffnet.

2. **Tests ausführen:** Öffnen Sie ein **zweites Terminal**. Wechseln Sie hier in das Verzeichnis `pewpewlaz0rt4nk`, das
   die Test-Skripte enthält.

   ```bash
   # Im zweiten Terminal:
   # Wechseln Sie vom Projekt-Root in den Test-Ordner
   cd ../pewpewlaz0rt4nk
   ```

3. **Python-Testskript starten:** Führen Sie das Testskript mit Python 3 aus. Das Skript ist so konfiguriert, dass es
   sich standardmäßig mit dem Server auf `localhost:31337` verbindet.

   ```bash
   # Führt die Test-Suite aus
   python3 tests.py
   ```

   Es können aber auch Host und Pot per Kommandozeile mitgegeben werden

   ```bash
   # Führt die Test-Suite aus
    python3 tests.py <HOST> <PORT>
   ```

Wenn alle Tests erfolgreich sind, sehen Sie eine Ausgabe, die anzeigt, dass alle Testfälle (`test_...`) mit `OK`
abgeschlossen wurden.

### 3.2 AFL Fuzz-Tests (Robustheitstests)

Fuzzing ist eine automatisierte Testmethode, bei der das Programm mit einer großen Menge an zufälligen und unerwarteten
Eingaben konfrontiert wird. Das Ziel ist es, Abstürze, Sicherheitslücken (z.B. Pufferüberläufe) und anderes
unerwünschtes Verhalten zu finden. Wir verwenden dafür das Werkzeug "American Fuzzy Lop" (AFL).

**Voraussetzungen:**

* AFL muss installiert sein. Auf Debian/Ubuntu: `sudo apt install afl++`.
* Wechseln sie in den Root Modus mit `sudo -i` und führen sie folgenden Befehl
  aus: `echo core >/proc/sys/kernel/core_pattern`

**Anleitung:**

1. **Navigieren Sie in das `root`-Verzeichnis** des Projekts, falls sie da noch nicht sind.


2. **Bauen Sie das Projekt neu:** Im Root Verzeichnis liegt eine angepasste Makefile, die das Projekt mit den nötigen
   Konfigurationen für AFL kompiliert und baut.


3. **Starten Sie das AFL-Skript:** Das mitgelieferte Shell-Skript `afl_run.sh` kümmert sich um den korrekten Aufruf von
   AFL.

    ```bash
    # Führt das Fuzzing-Skript aus
    sh afl_run.sh
    ```

   Anschließend startet AFL und zeigt eine Status-UI im Terminal an. AFL erzeugt nun kontinuierlich neue, mutierte
   Eingaben aus den Beispieldateien im `in`-Verzeichnis und füttert diese an den Server. Lassen Sie den Fuzzer für
   einige Zeit (Minuten bis Stunden) laufen. Wenn im Statusfenster unter `total crashes` eine Zahl größer als Null
   erscheint, hat AFL einen Absturz gefunden, der untersucht werden sollte.


4. **Crashes debuggen**

   Falls AFL Crashes gefunden hat, werden die Requests, die dazu führten, im erstellten Ordner `out/crashes` abgelegt.

   Diese können sie am besten Debuggen, in dem sie in ihrer IDE bei der Run Configuration dem Server das Programm Argument `stdin` mitgeben, und den Reiter `Redirect input from` anklicken, und dort die AFL Crash-Datei auswählen.

## 5. Scharf stellen

Jetzt können sie den Server scharf stellen. dazu wechseln sie in ihr `build` Verzeichnis und führen die kompilierte Projekt-Datei `pse25`.

 ```bash
 # In diesem Terminal ausführen
 ./pse25
 
 # Im Hintergrund ausführen
 ./pse25 &
 ```

Der Server lauscht auf Port 31337 von localhost. Um den Port zu wechseln, müssen sie das Makro `#define Port` in `echo_server.c` anpassen und das Projekt neu bauen 

## 6. Ressourcen

Mithilfe von Virtual Hosting können sie auf 3 Ressourcen-Ordner zugreifen, die mit im Projekt liegen.
Dafür müssen sie ihre hosts-Datei unter `etc/hosts`, so anpassen, dass alle folgenden Hosts zu 127.0.0.1 aufgelöst werden.

1. **default:** Der default-Ordner ist der Stadard Document-Root, wenn sie den Server über `localhost:31337` aufrufen.
2. **extern:** Eine weiterer Document-Root, womexterne Ressourcen abgelegt werden können. Dieser ist über `extern:31337` erreicht werden.
3. **intern:** In diesem Document-Root liegen interne Ressourcen. Dafür muss `intern:31337` aufgerufen werden. Danach muss man sich mithilfe des `WWW-Authenticate` Header mit korrekten Nutzerdaten anmelden, um auf Ressourcen in intern zuzugreifen. 
