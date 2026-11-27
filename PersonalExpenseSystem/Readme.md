# Sistema di Gestione delle Spese Personali e del Budget

Programma console in **C++** che usa un database relazionale **MySQL** per
registrare spese, organizzarle per categoria, definire budget mensili e
visualizzare report.

## Requisiti

- **Compilatore C++**: g++ (MinGW-w64 di WinLibs su Windows, clang degli Xcode Command Line Tools su macOS, che risponde anche al comando `g++`).
- **MySQL Server 8.0.16 o successivo** (provato con 26.10 e 8.4), installato e avviato.
- **Libreria client C di MySQL** (header `mysql.h` e libreria `mysqlclient`
  / `libmysql`), per collegare il programma al server:
  - Windows: inclusa in MySQL Server (cartelle `include` e `lib`);
  - macOS: inclusa nel pacchetto `mysql` di Homebrew.
- Librerie standard C++ usate: `iostream`, `iomanip`, `string`, `cstdlib`, `cctype`.

### Installazione su Windows

1. **MySQL Server**: da https://dev.mysql.com/downloads/mysql/ lasciare la
   versione proposta (**26.10**), scegliere il sistema "Microsoft Windows" e
   scaricare l'**MSI Installer**. Nell'installazione scegliere il tipo **Complete**
   (così vengono installati anche `include` e `lib`, necessari per compilare).
   Alla fine parte **MySQL Configurator**, dove si sceglie la password
   dell'utente `root`. MySQL viene installato in
   `C:\Program Files\MySQL\MySQL Server 26.10` e configurato come servizio che
   parte da solo. Se richiesto, installare anche il Microsoft Visual C++
   Redistributable.
2. **Compilatore**: da https://winlibs.com scaricare l'ultima release con
   **UCRT runtime**, **Win64**, "without LLVM/Clang/LLD/LLDB", formato
   **Zip archive**. Estrarlo: nella cartella creata (`winlibs-...`) c'è la
   cartella `mingw64`, da spostare in `C:\mingw64` (deve esistere
   `C:\mingw64\bin\g++.exe`).
3. Aggiungere `C:\mingw64\bin` alla variabile `Path` di Windows
   (Start → "Modifica le variabili di ambiente relative al sistema" →
   Variabili d'ambiente → `Path` → Modifica → Nuovo), poi chiudere e riaprire
   il terminale. Verifica: `g++ --version`.

Su Windows tutti i comandi seguenti si eseguono dal **Prompt dei comandi**
(`cmd`), nella cartella principale del progetto. Se la versione installata non
è la 26.10, sostituire `MySQL Server 26.10` con la cartella giusta.

**Attenzione: non usare PowerShell.** Il "Terminale" di Windows si apre spesso
in PowerShell (il prompt inizia con `PS`), dove questi comandi danno errori
come `Unexpected token '-u'`. Aprire "Prompt dei comandi" dal menu Start,
oppure scrivere `cmd` nella finestra PowerShell e premere Invio. In Visual
Studio Code: Terminale → freccetta accanto al `+` → Select Default Profile →
Command Prompt.

### Installazione su macOS

Istruzioni per i Mac con processore Apple (M1, M2, M3...).

1. **Homebrew** (il gestore di pacchetti più usato su Mac): nel Terminale
   eseguire il comando indicato su https://brew.sh :
   ```
   /bin/bash -c "$(curl -fsSL https://raw.githubusercontent.com/Homebrew/install/HEAD/install.sh)"
   ```
   L'installazione installa anche gli **Xcode Command Line Tools**, che
   contengono il compilatore. Alla fine Homebrew stampa una sezione
   **"Next steps"** con due o tre comandi da copiare ed eseguire (servono ad
   aggiungere `brew` al `PATH`): vanno eseguiti, poi chiudere e riaprire il
   Terminale. Verifica: `brew --version` e `g++ --version`.
2. **MySQL**:
   ```
   brew install mysql
   brew services start mysql
   ```
   Il secondo comando avvia MySQL e lo fa ripartire a ogni accesso.
   Con Homebrew l'utente `root` di MySQL **non ha password**.

Sui Mac con processore Intel Homebrew deve compilare MySQL da zero (può
richiedere molto tempo) e i percorsi iniziano con `/usr/local` invece di
`/opt/homebrew`.

## 1. Creazione del database

Lo script crea il database `spese_db`, l'utente `spese_user` (password
`spese_pwd`) usato dal programma, le tabelle e i dati di esempio.

Windows:


"C:\Program Files\MySQL\MySQL Server 26.10\bin\mysql.exe" -u root -p < sql\database.sql


macOS (`root` senza password):

mysql -u root < sql/database.sql


Rieseguendo lo script il database viene cancellato e ricreato da zero.

## 2. Compilazione

Windows:

g++ src\main.cpp -o spese.exe -I"C:\Program Files\MySQL\MySQL Server 26.10\include" -L"C:\Program Files\MySQL\MySQL Server 26.10\lib" -lmysql

macOS:

g++ src/main.cpp -o spese -I/opt/homebrew/include/mysql -L/opt/homebrew/lib -lmysqlclient

zu macOS, se compare l'errore `mysql.h: No such file or directory`, i
percorsi sul proprio sistema sono diversi: in quel caso usare
`g++ src/main.cpp -o spese $(mysql_config --cflags --libs)`.

## 3. Avvio

MacOS:

./spese

Windows: la prima volta copiare accanto all'eseguibile la libreria MySQL e le
due librerie OpenSSL che essa usa, poi avviarlo:


copy "C:\Program Files\MySQL\MySQL Server 26.10\lib\libmysql.dll" .
copy "C:\Program Files\MySQL\MySQL Server 26.10\bin\libssl-3-x64.dll" .
copy "C:\Program Files\MySQL\MySQL Server 26.10\bin\libcrypto-3-x64.dll" .
spese.exe


Se all'avvio compare "... .dll non è stato trovato", manca una di queste
librerie nella cartella del progetto.

Il programma si collega a MySQL su `localhost` con l'utente `spese_user`.
I parametri di connessione si trovano all'inizio di `src/main.cpp`.