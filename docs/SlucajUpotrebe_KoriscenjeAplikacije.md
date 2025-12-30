## Kratak opis
Korisnik koristi svoj kursor da menja sadržaj table koristeći desni klik, efekat je drugačiji u zavisnosti od tool-a koji je odabrao.

## Akteri
- Korisnik

## Preduslovi
- Aplikacija je pokrenuta

## Postuslovi
- Nakon bilo kakve izmene aplikacija čuva podatke o izmenama

## Osnovni tok
1. Aplikacija postavlja default alat i parametre alata i stranice  
2. Aplikacija pravi prvu stranu i prikazuje je  
3. Sve dok korisnik ne zatvori aplikaciju:
   - 3.1. Korisnik može da bira alat i njegove parametre  
     - 3.1.1. Ako je korisnik izabrao da promeni alat ili parametre, prelazi se na slučaj upotrebe **„Promena parametara“**. Po završetku se prelazi na korak 3.
   - 3.2. Korisnik može da primenjuje aktivan alat  
     - 3.2.1. Ako korisnik primeni alat, prelazi se na slučaj upotrebe **„Menjanje sadržaja“. Po završetku se prelazi na korak 3.
   - 3.3. Korisnik može da eksportuje dokument  
     - 3.3.1. Ako korisnik eksportuje dokument, prelazi se na slučaj upotrebe „Eksportovanje dokumenta“**. Po završetku se prelazi na korak 3.

## Alternativni tokovi
- **A1:** Neočekivani izlaz iz aplikacije.  
  U bilo kom koraku, ako se aplikacija završi iz bilo kog razloga pre nego što se slika eksportuje, sve zapamćene promene neće ostati zabeležene i aplikacija završava rad.

## Podtokovi
/

## Specijalni zahtevi
/

## Dodatne informacije
/