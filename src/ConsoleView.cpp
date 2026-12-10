#include "reklamskylt/ConsoleView.hpp"

#include <iostream>

void ConsoleView::showMenu() const
{
    std::cout << "\n=== Reklamskylten ===\n"
              << "1. Visa alla kunder\n"
              << "2. Visa en annons\n"
              << "3. Simulera flera visningar\n"
              << "4. Visa statistik\n"
              << "5. Avsluta\n"
              << "Val: ";
}

void ConsoleView::showAdvertiserCatalog(
    const AdvertiserCatalog &catalog) const
{
    std::cout << "\n=== Kunder och meddelanden ===\n";

    for (const Advertiser &advertiser : catalog.getAll())
    {
        std::cout << "\n"
                  << advertiser.getName()
                  << " (vikt: " << advertiser.getWeight() << ")\n";

        for (const std::string &message : advertiser.getMessages())
        {
            std::cout << " - " << message << "\n";
        }
    }
}

void ConsoleView::showAd(
    const Advertiser &advertiser,
    const std::string &message,
    int displaySeconds) const
{
    std::cout << "\n=== Annonsvisning ===\n"
              << "Kund: " << advertiser.getName() << "\n"
              << "Meddelande: " << message << "\n"
              << "Avsedd visningstid: " << displaySeconds
              << " sekunder\n";
}

void ConsoleView::showStatistics(
    const AdvertiserCatalog &catalog,
    const Statistics &stats) const
{
    std::cout << "\n=== Statistik ===\n";

    const std::vector<Advertiser> &advertisers = catalog.getAll();

    for (std::size_t i = 0; i < advertisers.size(); ++i)
    {
        std::cout << advertisers[i].getName()
                  << ": " << stats.getCount(i) << " visningar\n";
    }
}

void ConsoleView::showError(const std::string &message) const
{
    std::cout << "Fel: " << message << "\n";
}