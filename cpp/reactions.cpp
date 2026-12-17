#include "reactions.hpp"

#include <limits>
#include <ostream>
#include <stdexcept>

namespace social_network
{

void Reactions::AddLike()
{
    if (m_likesCount == std::numeric_limits<int>::max())
    {
        throw std::overflow_error{ "слишком много лайков" };
    }
    ++m_likesCount;
}

Reactions& Reactions::operator+=(const Reactions& other)
{
    if (other.m_likesCount > std::numeric_limits<int>::max() - m_likesCount)
    {
        throw std::overflow_error{ "слишком много лайков" };
    }
    m_likesCount += other.m_likesCount;
    return *this;
}

Reactions Reactions::operator+(const Reactions& other) const
{
    Reactions result{ *this };
    result += other;
    return result;
}

std::ostream& operator<<(std::ostream& out, const Reactions& reactions)
{
    return out << "лайков: " << reactions.m_likesCount;
}

} // namespace social_network
