#pragma once

#include "AdvertiserCatalog.hpp"

#include <random>
#include <string>

class AdSelector {
public:
    AdSelector();

    std::size_t selectAdvertiser(const AdvertiserCatalog& catalog);
    std::string selectMessage(const Advertiser& advertiser);

private:
    std::mt19937 rng;
    int previousIndex;
};