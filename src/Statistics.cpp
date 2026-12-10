#include "reklamskylt/Statistics.hpp"

#include <stdexcept>

Statistics::Statistics(const AdvertiserCatalog& catalog)
    : counts(catalog.size(), 0) {
}

void Statistics::recordSelection(std::size_t index) {
    if (index >= counts.size()) {
        throw std::out_of_range("Ogiltigt kundindex i statistiken.");
    }

    ++counts[index];
}

int Statistics::getCount(std::size_t index) const {
    if (index >= counts.size()) {
        throw std::out_of_range("Ogiltigt kundindex i statistiken.");
    }

    return counts[index];
}

const std::vector<int>& Statistics::getCounts() const noexcept {
    return counts;
}