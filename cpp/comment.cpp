#include "comment.hpp"

#include <iostream>

namespace social_network
{

Comment::Comment(std::string_view author, std::string_view text)
    : BaseContent{ author, text }
{
    std::cout << "[Comment] создаётся: " << Header() << std::endl;
}

Comment::Comment(const Comment& other)
    : Comment{ other, CopyMode::Deep }
{}

Comment::Comment(const Comment& other, CopyMode mode)
    : BaseContent{ other, mode }
{
    std::cout << "[Comment] копия: " << Header() << std::endl;
}

Comment::~Comment() noexcept
{
    std::cout << "[Comment] уничтожается: " << Header() << std::endl;
}

void Comment::Inspect() const
{
    std::cout << Describe() << std::endl;
}

std::unique_ptr<BaseContent> Comment::Clone() const
{
    return std::make_unique<Comment>(*this);
}

std::string Comment::Describe() const
{
    return "Комментарий " + Header() + " (лайков: " + std::to_string(GetLikesCount()) + ")";
}

void Comment::Report(std::string_view reporter, std::string_view reason)
{
    RegisterReport(reporter, reason);
}

int Comment::GetReportsCount() const
{
    return ReportsCount();
}

std::string Comment::GetKind() const
{
    return "комментарий";
}

void Comment::AttachTo(const BaseContent& parent) const
{
    std::cout << "[Comment] прикреплён к записи «" << parent.Preview(3) << "»" << std::endl;
}

} // namespace social_network
