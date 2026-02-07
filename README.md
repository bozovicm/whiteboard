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
Zahteva Qt 6 instaliran u `$HOME/Qt` (default instalacija putem Qt online installera), `cmake` i `git`. Ukoliko ste manuelno birali putanju za instalaciju Qt-a, predjite odmah na ručnu instalaciju.

Dovoljno je pokrenuti `install.sh` skriptu i pratiti instrukcije:
```bash 
git clone https://gitlab.com/matf-bg-ac-rs/course-rs/projects-2025-2026/whiteboard.git
cd whiteboard
./install.sh
# ako ova skripta ne radi, pokusajte sa install2.sh pre nego sto
# predjete na rucno
```

Ukoliko nijedna skripta ne radi, možete pokušati ručno da izgradite projekat. Ukoliko Qt niste instalirali na default lokaciju za Qt online installer, koristite tu putanju do odgovarajucih direktorijuma u `cmake` flegovima (deo sa kloniranjem prekočite ako ste ga već uradili):
```bash
git clone https://gitlab.com/matf-bg-ac-rs/course-rs/projects-2025-2026/whiteboard.git
cd whiteboard
mkdir -p build/release
cmake -S . -B build/release \
    -DCMAKE_PREFIX_PATH="$HOME/Qt/<vasa qt verzija>/gcc_64" \
    -DQt6_DIR="$HOME/Qt/<vasa qt verzija>/gcc_64/lib/Qt6" \
    -DBUILD_TESTING=OFF \
    -DENABLE_TESTS=OFF
cmake --build build/release --target whiteboard
# za pokretanje, dovoljno je
cd build/release
# ukoliko nema execute dozvolu
sudo chmod +x whiteboard
./whiteboard
```

### Windows
Zahteva Qt 6 instaliran u `$HOME\Qt` (default instalacija putem Qt online installera), `mingw64`  i `git`. Ukoliko ste manuelno birali putanju za instalaciju Qt-a, predjite odmah na ručnu instalaciju.

Dovoljno je pokrenuti `install.ps1` skriptu i pratiti instrukcije:
```powershell
git clone https://gitlab.com/matf-bg-ac-rs/course-rs/projects-2025-2026/whiteboard.git
cd whiteboard
powershell -ExecutionPolicy Bypass -File .\install.ps1
```
Ukoliko nijedna skripta ne radi, možete pokušati ručno da izgradite projekat. Ukoliko Qt niste instalirali na default lokaciju za Qt online installer, koristite tu putanju do odgovarajucih direktorijuma u `cmake` flegovima (deo sa kloniranjem prekočite ako ste ga već uradili):
```powershell
git clone https://gitlab.com/matf-bg-ac-rs/course-rs/projects-2025-2026/whiteboard.git
cd whiteboard
mkdir -p build/release
cmake -S . -B build/release \
    -DCMAKE_PREFIX_PATH="$HOME/Qt/<vasa qt verzija>/gcc_64" \
    -DQt6_DIR="$HOME/Qt/<vasa qt verzija>/gcc_64/lib/Qt6" \
    -DBUILD_TESTING=OFF \
    -DENABLE_TESTS=OFF
cmake --build build/release --target whiteboard
# za pokretanje, dovoljno je
cd build/release
# ukoliko nema execute dozvolu
sudo chmod +x whiteboard
./whiteboard
```

## Demo video
[YouTube video](https://youtu.be/-MkY-Nwz3eU)

## Demo slika
![Slika](whiteboard-demo-image.png)