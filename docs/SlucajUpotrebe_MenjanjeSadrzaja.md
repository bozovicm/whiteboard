## 1.3.2. Menjanje sadržaja

**Kratak opis**:
   - Korisnik primenjuje aktivan alat na sadržaj stranice

**Akteri**:
   - Korisnik

**Preduslovi**:
  -  Aplikacija je pokrenuta, izabran je alat i parametri za njega

**Postuslovi**:
  -  Efekat alata je vidljiv na stranici i promene su sačuvane

**Osnovni tok**:

    1. Korisnik klikne mišem:
        1.1 Tool pokreće pravljenje efekta
        1.2 Ako Scena treba da se promeni:
            1.2.1 Scena renderuje efekat

    2. Korisnik pomera pritisnut miš:
        2.1 Tool izvršava efekat
        2.2 Ako Scena treba da se promeni:
            2.2.1 Scena renderuje efekat

    3. Korisnik pušta klik miša:
        3.1 Tool preko Kontrolera šalje podatke
        3.2 Kontroler prenosi podatke Backend-u
        3.3 Backend pravi promene u Dokumentu
        3.4 Dokument šalje signal sa rezultatom

    4. Scena prihvata signal od Dokumenta
        4.1 Ako je izmena prihvaćena, efekat ostaje
        4.2 Ako je izmena odbijena, efekat se poništava

**Alternativni tokovi**:
   - A1: Neočekivani izlaz iz aplikacije.
        U bilo kom koraku ako se aplikacija završi iz bilo kog razloga
        pre nego što se slika eksportuje sve zapamćene promene neće
        ostati zabeležene i aplikacija završava rad.
        
   - A2: Čuvanje promena u dokumentu nije uspelo,
        pa se efekat alata poništava

**Podtokovi**:
   -  /

**Specijalni zahtevi**:
   - /

**Dodatne informacije**:
   - /
