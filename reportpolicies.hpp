#pragma once

#include "ireportpolicy.hpp"

#include <string_view>

namespace social_network
{

class StrictPolicy final : public IReportPolicy
{
private:
    static constexpr int THRESHOLD = 1;

public:
    [[nodiscard]] bool ShouldHide(int reportsCount) const override
    {
        return reportsCount >= THRESHOLD;
    }

    [[nodiscard]] std::string_view GetName() const override
    {
        return "строгое: скрыть после 1 жалобы";
    }
};

class StandardPolicy final : public IReportPolicy
{
private:
    static constexpr int THRESHOLD = 3;

public:
    [[nodiscard]] bool ShouldHide(int reportsCount) const override
    {
        return reportsCount >= THRESHOLD;
    }

    [[nodiscard]] std::string_view GetName() const override
    {
        return "обычное: скрыть после 3 жалоб";
    }
};

} // namespace social_network
