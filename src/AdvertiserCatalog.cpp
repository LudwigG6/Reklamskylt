#include "reklamskylt/AdvertiserCatalog.hpp"

void AdvertiserCatalog::addAdvertiser(const Advertiser& advertiser) {
    advertisers.push_back(advertiser);
}

const std::vector<Advertiser>& AdvertiserCatalog::getAll() const noexcept {
    return advertisers;
}

std::size_t AdvertiserCatalog::size() const noexcept {
    return advertisers.size();
}