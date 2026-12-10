#include "reklamskylt/AdSelector.hpp"
#include "reklamskylt/AdvertiserCatalog.hpp"
#include "reklamskylt/ConsoleView.hpp"
#include "reklamskylt/Statistics.hpp"

#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>

namespace
{

    bool parseInteger(const std::string &text, int &value)
    {
        std::istringstream input(text);
        int parsed = 0;

        if (!(input >> parsed))
        {
            return false;
        }

        std::string extra;
        if (input >> extra)
        {
            return false;
        }

        value = parsed;
        return true;
    }

    void showOneAd(
        const AdvertiserCatalog &catalog,
        AdSelector &selector,
        Statistics &stats,
        const ConsoleView &view)
    {
        const std::size_t index = selector.selectAdvertiser(catalog);
        const Advertiser &advertiser = catalog.getAll().at(index);
        const std::string message = selector.selectMessage(advertiser);

        stats.recordSelection(index);
        view.showAd(advertiser, message, 20);
    }

}

int main()
{
    AdvertiserCatalog catalog;

    try
    {
        catalog.addAdvertiser(Advertiser(
            "Hederlige Harrys Bilar",
            5000,
            {"Köp bil hos Harry",
             "En god bilaffär (för Harry)",
             "Hederlige Harrys Bilar"}));

        catalog.addAdvertiser(Advertiser(
            "Farmor Ankas Pajer",
            3000,
            {"Köp paj hos Farmor Anka",
             "Skynda innan Mårten ätit alla pajer"}));

        catalog.addAdvertiser(Advertiser(
            "Svarte Petters Svartbyggen",
            1500,
            {"Låt Petter bygga åt dig",
             "Bygga svart? Ring Petter"}));

        catalog.addAdvertiser(Advertiser(
            "Långbens detektivbyrå",
            4000,
            {"Mysterier? Ring Långben",
             "Långben fixar biffen"}));

        catalog.addAdvertiser(Advertiser(
            "IOTs Reklambyrå",
            1000,
            {"Synas här? IOTs Reklambyrå"}));
    }
    catch (const std::invalid_argument &error)
    {
        std::cerr << "Fel i startdata: " << error.what() << "\n";
        return 1;
    }

    AdSelector selector;
    Statistics stats(catalog);
    ConsoleView view;

    bool running = true;

    while (running)
    {
        view.showMenu();

        std::string input;
        if (!std::getline(std::cin, input))
        {
            std::cout << "\nProgrammet avslutas.\n";
            break;
        }

        int choice = 0;
        if (!parseInteger(input, choice))
        {
            view.showError("Skriv ett menyval mellan 1 och 5.");
            continue;
        }

        switch (choice)
        {
        case 1:
            view.showAdvertiserCatalog(catalog);
            break;

        case 2:
            showOneAd(catalog, selector, stats, view);
            break;

        case 3:
        {
            std::cout << "Hur många visningar vill du simulera? ";
            std::string countInput;

            if (!std::getline(std::cin, countInput))
            {
                std::cout << "\nProgrammet avslutas.\n";
                running = false;
                break;
            }

            int count = 0;
            if (!parseInteger(countInput, count) || count <= 0)
            {
                view.showError("Ange ett heltal större än noll.");
                break;
            }

            for (int i = 0; i < count; ++i)
            {
                showOneAd(catalog, selector, stats, view);
            }
            break;
        }

        case 4:
            view.showStatistics(catalog, stats);
            break;

        case 5:
            std::cout << "Programmet avslutas.\n";
            running = false;
            break;

        default:
            view.showError("Ogiltigt menyval. Välj mellan 1 och 5.");
            break;
        }
    }

    return 0;
}