# Reklamskylten

Ett enkelt terminalprogram i C++ som väljer annonser åt en digital reklamskylt.

## Bygga programmet

Kör kommandot från projektets rotmapp med en C++17-kompilator:

```powershell
g++ -std=c++17 -Wall -Wextra -Wpedantic -Iinclude src\Advertiser.cpp src\AdvertiserCatalog.cpp src\AdSelector.cpp src\Statistics.cpp src\ConsoleView.cpp src\main.cpp -o reklamskylt.exe