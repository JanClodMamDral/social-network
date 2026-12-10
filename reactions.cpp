#include "reactions.hpp"

namespace social_network
{

void Reactions::AddLike()
{
    ++m_likesCount;
}

} // namespace social_network
