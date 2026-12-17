#pragma once

#include "basecontent.hpp"
#include "reactions.hpp"

#include <concepts>
#include <stdexcept>

namespace social_network
{

template <typename T>
concept Numeric = (std::integral<T> && !std::same_as<T, bool>) || std::floating_point<T>;

// Доля просмотров, которые закончились лайком
template <Numeric T>
[[nodiscard]] double LikeRate(T likes, T views)
{
    if (views <= 0 || likes < 0)
    {
        throw std::invalid_argument{ "некорректное число лайков или просмотров" };
    }
    return 100.0 * static_cast<double>(likes) / static_cast<double>(views);
}

template <typename T>
    requires std::derived_from<T, BaseContent>
class ContentStats
{
private:
    Reactions m_total{};

public:
    void Add(const T& content)
    {
        m_total += content.GetReactions();
    }

    [[nodiscard]] Reactions GetTotal() const
    {
        return m_total;
    }

    template <typename U>
        requires std::derived_from<U, BaseContent>
    [[nodiscard]] Reactions TotalWith(const ContentStats<U>& other) const
    {
        return m_total + other.GetTotal();
    }
};

} // namespace social_network
