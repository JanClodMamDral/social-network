#pragma once

#include <string_view>

namespace social_network
{

class IReportable
{
public:
    virtual ~IReportable() = default;

    virtual void Report(std::string_view reporter, std::string_view reason) = 0;
    [[nodiscard]] virtual int GetReportsCount() const = 0;
};

} // namespace social_network
