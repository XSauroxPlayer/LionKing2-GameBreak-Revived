# Il Re Leone II: Il regno di Simba - GameBreak! Revived

*[English](README.md)*

[![Support me on Ko-fi](https://ko-fi.com/img/githubbutton_sm.svg)](https://ko-fi.com/xsauroxplayer)

**Il Re Leone II: Il regno di Simba - GameBreak!** (Disney, 1999), in italiano, su Windows 10 e 11: quattro giochi d'azione con
Timon, Pumbaa e i cuccioli. Da una cartella, senza installazione e senza disco nel lettore.

![Cascata e giochi](docs/screenshot.png)

## Giocare

1. Scarica `LionKing2-GameBreak-Revived.zip` dalle [release](../../releases) ed estrailo dove vuoi, ma non in `Programmi`
   (livelli, primati e impostazioni si salvano nella cartella).
2. Avvia `SPAGIT.exe`. **Spazio** salta i filmati e le istruzioni.
3. Alla cascata fai clic sul cartello di un gioco, scegli giocatori, difficoltà e livello, poi **GIOCO**.

| Gioco | Comandi |
| --- | --- |
| Becca Bacca | mouse |
| Caccia, Conga Longa | frecce |
| Spacca | frecce, **Maiusc** lancia il disco |

In due, il giocatore di sinistra usa **W A S D**. **Esc** apre le opzioni, **Alt+Invio** passa da schermo intero a finestra. Per
uscire fai clic sulla freccia di sassi sul prato della cascata, poi **SÌ**. Mentre i cuccioli ti salutano, il primo clic li
interrompe soltanto.

## Cosa sistema

Il gioco è il programma originale, senza modifiche. Carica dalla sua cartella la nostra `ddraw.dll`, che:

- disegna l'immagine a 640x480 e 256 colori con Direct3D 11, ingrandita a tutto schermo con le proporzioni giuste oppure in
  finestra, senza cambiare la risoluzione o i colori del desktop;
- tiene 60 fotogrammi al secondo costanti su qualunque schermo;
- risponde da un file ini alle richieste al registro: il gioco trova i suoi dati ovunque sia la cartella, e i livelli sbloccati
  e i comandi restano nella cartella del gioco, accanto ai primati.

L'installatore originale non serve.

## Impostazioni

`ReLeone2Revived.ini`, accanto al gioco:

| Chiave | Valori |
| --- | --- |
| `[display] mode` | `fullscreen` (predefinito, senza bordi) o `window` |
| `[display] filter` | `sharp` (predefinito, nitido), `smooth` (sfumato) o `nearest` |
| `[display] integer_scale` | `0` (predefinito), `1` = solo multipli interi di 640x480 |
| `[display] renderer` | `gpu` (predefinito) o `gdi` |
| `[mouse] capture` | `1` (predefinito) = a schermo intero il cursore resta dentro l'immagine |
| `[debug] log` | `1` (predefinito) = scrive `ddraw_log.txt`, `0` = niente, `2` = tutto |

Il gioco ci aggiunge le sue sezioni: livelli sbloccati e comandi.

## Compilare

Visual Studio 2022 con gli strumenti C++, Python 3 e l'immagine del disco originale in `iso\`:

```
build.bat                    :: wrapper\build\ddraw\Release\ddraw.dll
python tools\build.py        :: game\, dall'immagine del disco
tools\make_dist.ps1          :: dist\LionKing2-GameBreak-Revived.zip (7-Zip)
```

## Test

`tools/run_test.sh` fa girare il gioco su un desktop nascosto, muto (`tools/deskrun.c`), gli manda clic e tasti e prende
schermate. In `NOTES.md` ci sono le scoperte sul programma e l'elenco delle prove.

## Licenza

Il codice di questo repository è sotto licenza MIT (vedi `LICENSE`).
Il Re Leone II: Il regno di Simba - GameBreak! e i suoi dati appartengono ai rispettivi titolari dei diritti.

## Supporto

Questo progetto è gratuito. Se ti è utile, puoi [offrirmi un caffè su Ko-fi](https://ko-fi.com/xsauroxplayer).
