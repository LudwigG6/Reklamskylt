#include "reklamskylt/AdSelector.hpp"

#include <stdexcept>
#include <vector>

AdSelector::AdSelector()
    : rng(std::random_device{}()),
      previousIndex(-1) {
}

std::size_t AdSelector::selectAdvertiser(const AdvertiserCatalog& catalog) {
    const std::vector<Advertiser>& advertisers = catalog.getAll();

    if (advertisers.empty()) {
        throw std::logic_error("Det finns inga kunder att välja mellan.");
    }

    std::vector<std::size_t> eligibleIndexes;
    std::vector<int> weights;

    for (std::size_t i = 0; i < advertisers.size(); ++i) {
        if (advertisers.size() > 1 &&
            static_cast<int>(i) == previousIndex) {
            continue;
        }

        eligibleIndexes.push_back(i);
        weights.push_back(advertisers[i].getWeight());
    }

    std::discrete_distribution<std::size_t> distribution(
        weights.begin(),
        weights.end()
    );

    const std::size_t chosenPosition = distribution(rng);
    const std::size_t chosenIndex = eligibleIndexes[chosenPosition];

    previousIndex = static_cast<int>(chosenIndex);
    return chosenIndex;
}

std::string AdSelector::selectMessage(const Advertiser& advertiser) {
    const std::vector<std::string>& messages = advertiser.getMessages();

    std::uniform_int_distribution<std::size_t> distribution(
        0,
        messages.size() - 1
    );

    return messages[distribution(rng)];
}