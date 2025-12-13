========================================================================
                  PROGETTO GRAFICA 3D (ENGINE + CLIENT)
                       ISTRUZIONI DI INSTALLAZIONE
========================================================================

Questo progetto contiene un motore grafico C++ e un'applicazione client. 
È configurato per essere multipiattaforma (Windows e Linux) tramite CMake.

------------------------------------------------------------------------
1. PREREQUISITI
------------------------------------------------------------------------

[ WINDOWS ]
- CMake (assicurarsi di aggiungerlo al PATH durante l'installazione).
- Visual Studio 2019/2022 (con workload "Sviluppo desktop C++").
- OPPURE: Code::Blocks (con compilatore MinGW).
* NOTA: Le librerie (FreeGLUT, FreeImage, GLM) sono già incluse nella 
  cartella 'dependencies', non serve installare altro.

[ LINUX (Ubuntu/Debian) ]
Apri il terminale e lancia questo comando per installare tutto il necessario:

sudo apt update
sudo apt install build-essential cmake libgl1-mesa-dev freeglut3-dev libfreeimage-dev libglm-dev libglu1-mesa-dev

------------------------------------------------------------------------
2. COMPILAZIONE E AVVIO
------------------------------------------------------------------------

Scegli la procedura in base al tuo sistema operativo e IDE.

[ A ] WINDOWS - VISUAL STUDIO (Consigliato)
1. Apri il terminale nella cartella del progetto.
2. Esegui:
   mkdir build_vs
   cd build_vs
   cmake ..
3. Apri il file .sln generato con Visual Studio.
4. Tasto destro sul progetto "client" -> "Imposta come progetto di avvio".
5. Premi F5 (Play).
   (Modelli e impostazioni vengono caricati automaticamente).

[ B ] LINUX - TERMINALE (Standard)
1. Apri il terminale nella cartella del progetto.
2. Esegui:
   mkdir build_linux
   cd build_linux
   cmake ..
3. Compila ed esegui:
   make -j4
   ./client

[ C ] LINUX - CODE::BLOCKS
1. Apri il terminale nella cartella del progetto.
2. Esegui:
   mkdir build_cb_linux
   cd build_cb_linux
   cmake -G "CodeBlocks - Unix Makefiles" ..
3. Apri il file .cbp generato con Code::Blocks.

------------------------------------------------------------------------
3. NOTE E RISOLUZIONE PROBLEMI
------------------------------------------------------------------------

- ASSET MANCANTI:
  Il sistema è configurato per copiare automaticamente la cartella 'model' 
  accanto all'eseguibile. Se il programma non trova i file .ovo, 
  verifica che la cartella 'model' esista nella cartella di build.

- ERRORE "gluBuild2DMipmaps" (Linux):
  Assicurati di aver installato il pacchetto 'libglu1-mesa-dev' come 
  indicato nei prerequisiti.