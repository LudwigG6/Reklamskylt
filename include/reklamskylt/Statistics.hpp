#pragma once

#include "AdvertiserCatalog.hpp"

#include <cstddef>
#include <vector>

class Statistics {
public:
    explicit Statistics(const AdvertiserCatalog& catalog);

    void recordSelection(std::size_t index);
    int getCount(std::size_t index) const;
    const std::vector<int>& getCounts() const noexcept;

private:
    std::vector<int> counts;
};