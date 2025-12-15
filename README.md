# ⚠️ DISCLAIMER

> **Nota importante sulla configurazione**
>
> Per questo progetto abbiamo deciso, per massimizzare la compatibilità, di introdurre dei file **CMakeLists** per creare il progetto direttamente sulla macchina dell'utilizzatore.
>
> Abbiamo testato la procedura su **5 macchine**: 4 hanno funzionato senza problemi, mentre 1 ha dato problemi che non siamo riusciti a risolvere. Ad oggi, non abbiamo ancora capito le motivazioni specifiche di questa anomalia.
>
> **Se dovesse esserci qualche problema, Le chiedo gentilmente di farcelo sapere: noi vedremo di mandare il prima possibile una soluzione già pronta solo per essere compilata e lanciata.**

---

# Progetto Grafica 3D (Engine + Client)

## Istruzioni di installazione

Questo progetto contiene un motore grafico C++ e un'applicazione client.  
È configurato per essere **multipiattaforma (Windows e Linux)** tramite **CMake**.

---

## 1. Prerequisiti

### Windows
- **CMake**. Link del file .msi usato: https://github.com/Kitware/CMake/releases/download/v4.2.1/cmake-4.2.1-windows-x86_64.msi
- **Visual Studio 2019/2022** con workload *Sviluppo desktop C++*.


> **Nota**  
> Le librerie (*FreeGLUT, FreeImage, GLM*) sono già incluse nella cartella `dependencies`.  
> Non è necessario installare altro.

### Linux (Ubuntu/Debian)

Aprire il terminale ed eseguire:

```bash
sudo apt update
sudo apt install build-essential cmake libgl1-mesa-dev freeglut3-dev libfreeimage-dev libglm-dev libglu1-mesa-dev
```

---

## 2. Compilazione e avvio

Scegliere la procedura in base al sistema operativo e all'IDE utilizzato.

### A. Windows – Visual Studio (consigliato)

1. Aprire il terminale nella cartella del progetto.
2. Eseguire:
   ```bash
   mkdir build_vs
   cd build_vs
   cmake ..
   ```
3. Aprire il file `.sln` generato con **Visual Studio**.
4. Click destro sul progetto **client** → *Imposta come progetto di avvio*.
5. Premere **F5 (Play)**.

> Modelli e impostazioni vengono caricati automaticamente.

### B. Linux – Terminale (standard)

1. Aprire il terminale nella cartella del progetto.
2. Eseguire:
   ```bash
   mkdir build_linux
   cd build_linux
   cmake ..
   ```
3. Compilare ed eseguire:
   ```bash
   make -j4
   ./client
   ```

### C. Linux – Code::Blocks

1. Aprire il terminale nella cartella del progetto.
2. Eseguire:
   ```bash
   mkdir build_cb_linux
   cd build_cb_linux
   cmake -G "CodeBlocks - Unix Makefiles" ..
   ```
3. Aprire il file `.cbp` generato con **Code::Blocks**.

---

## 3. Note e risoluzione dei problemi

### Asset mancanti
Il sistema è configurato per copiare automaticamente la cartella `model` accanto all'eseguibile.  
Se il programma non trova i file `.ovo`, verificare che la cartella `model` esista nella cartella di build.

### Errore `gluBuild2DMipmaps` (Linux)
Assicurarsi di aver installato il pacchetto `libglu1-mesa-dev` come indicato nei prerequisiti.
