## Eksportovanje slike

**Kratak opis**:
   - Korisnik eksportuje sliku kao .pdf file

**Akteri**:
   - Korisnik

**Preduslovi**:
  -  Aplikacija je pokrenuta 

**Postuslovi**:
  -  Fajl pdf je sačuvan na hard disku.

**Osnovni tok**:

      1. Korisnik bira opciju „Export PDF“.
      2. Aplikacija zahteva od operativnog sistema prikaz dijaloga za čuvanje fajla.
      3. Operativni sistem prikazuje dijalog.
      4. Korisnik unosi ime fajla i bira lokaciju.
      5. Operativni sistem vraća izabranu putanju aplikaciji.
      6. Aplikacija konstruiše PDF dokument odgovarajuće veličine.
      7. Aplikacija popunjava PDF dokument elementima iz scene.
      8. Aplikacija čuva PDF dokument na disku.
      9. Aplikacija obaveštava korisnika da je eksport uspešan.



**Alternativni tokovi**:
   - A1: Neočekivani izlaz iz aplikacije.
        U bilo kom koraku ako se aplikacija završi iz bilo kog razloga
        pre nego što se slika eksportuje sve zapamćene promene neće
        ostati zabeležene i aplikacija završava rad.

**Podtokovi**:
   -  /

**Specijalni zahtevi**:
   - /

**Dodatne informacije**:
   - /
