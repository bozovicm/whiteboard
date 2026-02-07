# whiteboard

Aplikacija namenjena predavačima kako bi im olakšala rad tokom nastave i prezentacija. Predavač na raspolaganju ima tablu sa 3 teme (svetla, tamna i easy-read) i naredne funkcionalnosti:
- crtanje linija, oblika i drugih elemenata,
- pisanje slobodnom rukom,
- brisanje i uređivanje postojećih crteža,
- isticanje važnih delova uz pomoć markera,
- pregledno pomeranje i organizovanje sadržaja na tabli,
- korišćenje ugrađenog alata za precizno iscrtavanje grafika matematičkih funkcija.
Ovaj spoj alata predavačima olakšava držanje časova, vizuelno objašnjavanje gradiva i brže pripremanje nastavnih materijala.

### Članovi:
 - <a href="https://gitlab.com/jelenadjuric">Jelena Đurić 227/2021</a>
 - <a href="https://gitlab.com/Coboviz">Matija Božović 17/2020</a>
 - <a href="https://gitlab.com/kostalomac">Kosta Nenadić 153/2018</a>
 - <a href="https://gitlab.com/jovantrickovic">Jovan Tričković 150/2021</a>
 - <a href="https://gitlab.com/ficok">Filip Antanasković 362/2022</a>
 
## Instrukcije za instalaciju bez Qt Creator-a
### Linux
Zahteva Qt 6, `cmake` i `git`.
Dovoljno je pokrenuti `install.sh` skriptu i pratiti instrukcije:
```bash 
git clone https://gitlab.com/matf-bg-ac-rs/course-rs/projects-2025-2026/whiteboard.git
cd whiteboard
./install.sh
```

### Windows
Zahteva Qt 6, `mingw64`  i `git`.
Dovoljno je pokrenuti `install.ps1` skriptu i pratiti instrukcije:
```powershell
git clone https://gitlab.com/matf-bg-ac-rs/course-rs/projects-2025-2026/whiteboard.git
cd whiteboard
powershell -ExecutionPolicy Bypass -File .\install.ps1
```

## Demo video
[YouTube video](https://youtu.be/-MkY-Nwz3eU)

## Demo slika
![Slika](whiteboard-demo-image.png)