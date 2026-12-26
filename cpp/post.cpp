#include "post.hpp"

#include "errors.hpp"

#include <algorithm>
#include <iostream>
#include <iterator>
#include <stdexcept>
#include <utility>

namespace social_network
{

Post::Post()
{
    std::cout << "[Post] создаётся по умолчанию: " << Header() << std::endl;
}

Post::Post(std::string_view author, std::string_view text)
    : BaseContent{ author, text }
{
    std::cout << "[Post] создаётся: " << Header() << std::endl;
}

Post::Post(const Post& other)
    : Post{ other, CopyMode::Deep }
{}

Post::Post(const Post& other, CopyMode mode)
    : BaseContent{ other, mode }
{
    CopyCommentsFrom(other);
    std::cout << "[Post] копия: " << Header() << " (комментариев скопировано: " << m_comments.size() << ")"
              << std::endl;
}

Post::Post(Post&& other) noexcept
    : BaseContent{ std::move(other) }
    , m_comments{ std::move(other.m_comments) }
{
    std::cout << "[Post] перемещение: " << Header() << std::endl;
}

Post& Post::operator=(const Post& other)
{
    if (this == &other)
    {
        std::cout << "[Post] самоприсваивание, ничего не делаем" << std::endl;
        return *this;
    }

    BaseContent::operator=(other);
    CopyCommentsFrom(other);
    std::cout << "[Post] присваивание: " << Header() << std::endl;
    return *this;
}

Post& Post::operator=(Post&& other) noexcept
{
    if (this == &other)
    {
        return *this;
    }

    BaseContent::operator=(std::move(other));
    m_comments = std::move(other.m_comments);
    std::cout << "[Post] перемещающее присваивание: " << Header() << std::endl;
    return *this;
}

Post::~Post() noexcept
{
    std::cout << "[Post] уничтожается: " << Header()
              << " (комментариев: " << m_comments.size() << ")" << std::endl;
}

void Post::CopyCommentsFrom(const Post& other)
{
    std::vector<std::shared_ptr<Comment>> copies;
    copies.reserve(other.m_comments.size());
    std::ranges::transform(other.m_comments, std::back_inserter(copies), [](const auto& comment) {
        return std::make_shared<Comment>(*comment);
    });
    m_comments = std::move(copies);
}

void Post::Inspect() const
{
    std::cout << Describe() << std::endl;
    std::ranges::for_each(m_comments, [](const auto& comment) {
        std::cout << "    ";
        comment->Inspect();
    });
}

std::size_t Post::CountAuthorReplies() const
{
    return std::ranges::count_if(m_comments, [this](const auto& comment) {
        return SameAuthor(*comment);
    });
}

std::unique_ptr<BaseContent> Post::Clone() const
{
    return std::make_unique<Post>(*this);
}

std::string Post::Describe() const
{
    return BaseContent::Describe() + ", комментариев: " + std::to_string(m_comments.size());
}

void Post::AddComment(std::string_view author, std::string_view text)
{
    AddComment(std::make_shared<Comment>(author, text));
}

void Post::AddComment(std::shared_ptr<Comment> comment)
{
    if (comment == nullptr)
    {
        throw std::invalid_argument{ "нельзя добавить пустой указатель вместо комментария" };
    }

    m_comments.push_back(std::move(comment));
    m_comments.back()->AttachTo(*this);
}

void Post::EditComment(std::size_t index, std::string_view newText)
{
    if (index >= m_comments.size())
    {
        throw NoSuchCommentError{ index };
    }

    m_comments[index]->EditText(newText);
}

void Post::Report(std::string_view reporter, std::string_view reason)
{
    RegisterReport(reporter, reason);
}

int Post::GetReportsCount() const
{
    return ReportsCount();
}

std::string Post::GetKind() const
{
    return "запись";
}

} // namespace social_network
