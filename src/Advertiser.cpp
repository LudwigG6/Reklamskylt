#include "reklamskylt/Advertiser.hpp"
#include <stdexcept>
#include <utility>

Advertiser::Advertiser(
    std::string name,
    int weight,
    std::vector<std::string> messages
) : name(std::move(name)), weight(weight), messages(std::move(messages)) {
    if (this->name.empty()) {
        throw std::invalid_argument("Advertiser name cannot be empty");
    }
    if (this->weight <= 0) {
        throw std::invalid_argument("Advertiser weight must be positive");
    }
    if (this->messages.empty()) {
        throw std::invalid_argument("Advertiser messages cannot be empty");
    }

    for (const std::string& message : this->messages) {
        if (message.empty()) {
            throw std::invalid_argument("Advertiser messages cannot contain empty strings");
        }
    }
}
const std::string& Advertiser::getName() const noexcept{
    return name;
}
int Advertiser::getWeight() const noexcept{
    return weight;
}
const std::vector<std::string>& Advertiser::getMessages() const noexcept{
    return messages;
}
