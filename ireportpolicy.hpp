#pragma once

#include <string_view>

namespace social_network
{

class IReportPolicy
{
public:
    virtual ~IReportPolicy() = default;

    [[nodiscard]] virtual bool ShouldHide(int reportsCount) const = 0;
    [[nodiscard]] virtual std::string_view GetName() const = 0;
};

} // namespace social_network
