#pragma once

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
};

} // namespace social_network
