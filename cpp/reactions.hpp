#pragma once

#include <compare>
#include <iosfwd>

namespace social_network
{

class Reactions
{
private:
    int m_likesCount{ 0 };

public:
    void AddLike();

    [[nodiscard]] int GetLikesCount() const
    {
        return m_likesCount;
    }

    [[nodiscard]] bool operator==(const Reactions& other) const = default;
    [[nodiscard]] auto operator<=>(const Reactions& other) const = default;

    Reactions& operator+=(const Reactions& other);
    [[nodiscard]] Reactions operator+(const Reactions& other) const;

    friend std::ostream& operator<<(std::ostream& out, const Reactions& reactions);
};

} // namespace social_network
