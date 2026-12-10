#pragma once

#include <string>
#include <vector>

class Advertiser
{
public:
    Advertiser(std::string name, int weight, std::vector<std::string> messages);

    const std::string &getName() const noexcept;
    int getWeight() const noexcept;
    const std::vector<std::string> &getMessages() const noexcept;

private:
    std::string name;
    int weight;
    std::vector<std::string> messages;
};