# Reklamskylten

Ett terminalprogram skrivet i C++ som väljer reklammeddelanden åt en digital reklamskylt. Kunder med högre vikt får större sannolikhet att visas.

## Krav

- En C++17-kompatibel kompilator, till exempel `g++`
- Inga externa bibliotek behövs

## Bygga programmet

Kör kommandot från projektets rotmapp:

```powershell
g++ -std=c++17 -Wall -Wextra -Wpedantic -Iinclude src\Advertiser.cpp src\AdvertiserCatalog.cpp src\AdSelector.cpp src\Statistics.cpp src\ConsoleView.cpp src\main.cpp -o reklamskylt.exe
```

Kompilatorflaggorna aktiverar C++17 och vanliga varningar.

## Köra programmet

I PowerShell, från projektets rotmapp:

```powershell
.\reklamskylt.exe
```

Menyval:

1. Visa alla kunder, deras vikter och meddelanden.
2. Visa en annons.
3. Simulera ett angivet antal annonsvisningar.
4. Visa statistik för den aktuella körningen.
5. Avsluta programmet.

En annonsvisning visar kund, meddelande och avsedd visningstid på 20 sekunder. Programmet väntar inte i realtid. Ogiltiga menyval och ett ogiltigt antal simuleringar ger ett felmeddelande.

## Design

Klassdiagrammet finns i [class-diagram.png](class-diagram.png).

- `Advertiser` lagrar en kunds namn, vikt och meddelanden. Konstruktorn avvisar tomma namn, vikter som inte är positiva och tomma meddelandelistor.
- `AdvertiserCatalog` lagrar programmets kunder.
- `AdSelector` väljer kund och ett av kundens meddelanden.
- `Statistics` räknar hur många gånger varje kund har valts under körningen.
- `ConsoleView` sköter visningen av meny, kunder, annonser, statistik och felmeddelanden.
- `main.cpp` skapar startdata och hanterar programmets menyflöde.

Klasserna är uppdelade mellan headerfiler i `include/reklamskylt/` och implementationer i `src/`.

## Viktat urval

Kunderna väljs med `std::discrete_distribution`, där kundernas vikter används som relativa sannolikheter. En kund med vikten 5000 har därmed fem gånger så stor sannolikhet att väljas som en kund med vikten 1000. Den föregående kunden utesluts från nästa urval när det finns fler än en kund. När kunden har valts väljs ett av kundens meddelanden slumpmässigt.

## Manuell testning

1. Välj `1` och kontrollera att alla fem kunder, vikter och meddelanden visas.
2. Välj `2` upprepade gånger och kontrollera att samma kund inte visas två gånger i följd.
3. Välj `3` och simulera exempelvis 1000 visningar.
4. Välj `4` och kontrollera att statistiken visas för samtliga kunder och att summan motsvarar antalet visningar.
5. Prova ogiltigt menyval, text i stället för ett antal och ett antal som är noll eller negativt.
6. Jämför statistiken efter en längre simulering med kundernas vikter. Resultatet varierar eftersom urvalet är slumpmässigt.
