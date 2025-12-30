**Kratak opis:**

- Korisnik dodeljuje vrednost parametrima

**Akteri:**

- Korisnik

**Preduslovi:**

- Aplikacija je pokrenuta i urađen je setup početnih promenljivih

**Postuslovi:**

- Parametri su onakvi kakve korisnik očekuje

**Osnovni tok:**

    1. Ako korisnik menja aktivan alat klikom na ikonicu
        1.1. Aplikacija šalje zahtev za izmenom alata u ToolManager-u
        1.2. ToolManager postavlja izabran alat kao aktivan
    2. Ako korisnik menja parametar za velicinu alata
        2.1. Aplikacija šalje zahtev za izmenom veličine alata ToolManager-u
        2.2. ToolManager menja vrednost veličine alata
    3. Ako korisnik klikne dugme za promenu boje alata
        3.1. Aplikacija otvora prozor gde korisnik bira boju
        3.2. Korisnik klikom miša bira boju
        3.3. Aplikacija šalje zahtev za promenom boje ToolManager-u
            3.3.1. Aplikacija zatvara prozor sa izborom boja
        3.4. ToolManager menja vrednost boje
		 
**Alternativni tokovi:**

- A1: Neočekivani izlaz iz aplikacije.U bilo kom koraku ako se aplikacija završi iz bilo kog razloga pre nego što se slika eksportuje sve zapamćene promene neće ostati zabeležene i aplikacija završava rad.
	
**Podtokovi:** /

**Specijalni zahtevi:** /

**Dodatne informacije:** /
