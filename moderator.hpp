#pragma once

#include "ireportable.hpp"
#include "ireportpolicy.hpp"

#include <memory>
#include <string>
#include <string_view>

namespace social_network
{

class Moderator
{
private:
    std::string m_name{};
    std::unique_ptr<IReportPolicy> m_policy{};

public:
    Moderator(std::string_view name, std::unique_ptr<IReportPolicy> policy);
    Moderator(const Moderator&)            = delete;
    Moderator& operator=(const Moderator&) = delete;
    ~Moderator() noexcept;

    void SetPolicy(std::unique_ptr<IReportPolicy> policy);
    void HandleComplaint(IReportable& target, std::string_view reporter, std::string_view reason) const;
    bool Review(const IReportable& target) const;
};

} // namespace social_network
