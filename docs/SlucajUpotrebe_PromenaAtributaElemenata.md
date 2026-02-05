## Kratak opis
Korisnik koristi Select tool da promeni atribute elementa.

## Akteri
- Korisnik

## Preduslovi
- Aplikacija je pokrenuta.
- Na sceni postoji bar jedan element.

## Postuslovi
- Nakon bilo kakve izmene aplikacija čuva podatke o izmenama.

## Osnovni tok
1. Korisnik bira Select tool.  
2. Korisnik klikće na neki element i selektuje ga.  
3. Scena označava element kao selektovan.  
4. Korisnik menja atribut elementa:

   - 4.1. Korisnik menja boju  
     - 4.1.1. Korisnik klikće na boju u toolbaru i bira novu boju.  
     - 4.1.2. Boja se šalje modelu i ažurira se element.  
     - 4.1.3. Šalje se signal sceni i prikazuje se nova boja.  

   - 4.2. Korisnik menja debljinu  
     - 4.2.1. Korisnik pomera slider za debljinu u toolbaru.  
     - 4.2.2. Tokom promene renderuje se preliminarni rezultat.  
     - 4.2.3. Nakon puštanja slidera nova debljina se šalje modelu i ažurira se element.  
     - 4.2.4. Šalje se signal sceni i prikazuje se nova debljina.  

   - 4.3. Korisnik menja veličinu  
     - 4.3.1. Korisnik klikće na ćošak selekcionog pravougaonika i prevlači miš.  
     - 4.3.2. Renderuje se preliminarna veličina i transformišu se tačke elementa.  
     - 4.3.3. Nakon puštanja miša transformisane tačke se šalju modelu i ažurira se element.  
     - 4.3.4. Šalje se signal sceni i prikazuje se nova veličina.  

   - 4.4. Korisnik pomera element  
     - 4.4.1. Korisnik klikće na element i prevlači ga mišem.  
     - 4.4.2. Tokom pomeranja renderuje se preliminarni položaj.  
     - 4.4.3. Nakon puštanja miša nova pozicija se šalje modelu i ažurira se element.  
     - 4.4.4. Šalje se signal sceni i prikazuje se nova pozicija.

## Alternativni tokovi
- **A1:** Neočekivani izlaz iz aplikacije.  
  U bilo kom koraku, ako se aplikacija završi iz bilo kog razloga, sve nezabeležene promene se gube i aplikacija završava rad.

- **A2:** Zahtev je odbijen.  
  Ako je zahtev za promenu elementa odbijen od strane modela, izvršava se rollback, vraćaju se stari podaci i renderuje se prethodno stanje elementa.

## Podtokovi
/
## Specijalni zahtevi
/
## Dodatne informacije
/