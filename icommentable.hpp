#pragma once

#include <string_view>

namespace social_network
{

class ICommentable
{
public:
    virtual ~ICommentable() = default;

    virtual void AddComment(std::string_view author, std::string_view text) = 0;
};

} // namespace social_network
