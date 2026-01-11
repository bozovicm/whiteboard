### Kratak opis
Korisnik pokreće GraphingTool kako bi iscrtao grafike funkcija na način sličan Desmos kalkulatoru i GeoGebri.

### Akteri
- Korisnik

### Preduslovi
- Aplikacija je pokrenuta.
- Korisnik je kliknuo dugme koje otvara GraphingTool.

### Postuslovi
- Graf funkcije je iscrtan na ekranu.
- Graf je sačuvan u dokumentu ili eksportovan (ako je korisnik to uradio).

### Osnovni tok
1. GraphingTool otvara novi prozor sa poljem za unos funkcije.
2. Korisnik unese matematičku funkciju.
3. Korisnik klikne dugme "Iscrtaj".  
   3.1. Tool parsira izraz.  
   3.2. Scena iscrtava graf funkcije.  
4. Korisnik može interagovati sa grafom (zoom in/out, pomeranje prikaza) – graf se automatski ažurira.
5. Korisnik klikne "Sačuvaj graf" (nije neophodno).
6. Graf se sačuva u dokumentu ili kao slika.  
7. Korisnik zatvori prozor (klik na "X").
8. Prozor se gasi.

### Alternativni tokovi
1. **Greška pri parsiranju (u koraku 3)**  
   1.1. Ako izraz nije validan, prikazuje se poruka o greški.  
   1.2. Korisnik može da ispravi izraz i ponovo klikne "Iscrtaj".

2. **Zatvaranje bez čuvanja**  
   Korisnik zatvori prozor pre čuvanja – sve promene se gube.

3. **Neočekivani prekid aplikacije**  
   Ako aplikacija padne, nesacuvane promene se gube.

### Specijalni zahtevi
- Brzo i interaktivno iscrtavanje (zoom i pan).
- Jasne poruke o greškama u izrazu.

### Dodatne informacije
Tool treba da bude intuitivan i sličan Desmosu i GeoGebri.