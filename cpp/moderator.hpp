#pragma once

#include "ireportable.hpp"

#include <functional>
#include <string>
#include <string_view>

namespace social_network
{

class Moderator
{
private:
    std::string m_name{};
    std::function<bool(int)> m_policy{};

public:
    Moderator(std::string_view name, std::function<bool(int)> policy);
    Moderator(const Moderator&)            = delete;
    Moderator& operator=(const Moderator&) = delete;
    ~Moderator() noexcept;

    void SetPolicy(std::function<bool(int)> policy);
    void HandleComplaint(IReportable& target, std::string_view reporter, std::string_view reason) const;
    bool Review(const IReportable& target) const;
};

} // namespace social_network
