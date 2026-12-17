#include "post.hpp"

#include "errors.hpp"

#include <iostream>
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
    std::cout << "[Post] копия: " << Header() << " (комментариев скопировано: " << m_commentsCount << ")"
              << std::endl;
}

Post::Post(Post&& other) noexcept
    : BaseContent{ std::move(other) }
    , m_comments{ std::move(other.m_comments) }
    , m_commentsCount{ other.m_commentsCount }
    , m_commentsCapacity{ other.m_commentsCapacity }
{
    other.m_commentsCount = 0;
    other.m_commentsCapacity = 0;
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
    m_commentsCount = other.m_commentsCount;
    m_commentsCapacity = other.m_commentsCapacity;
    other.m_commentsCount = 0;
    other.m_commentsCapacity = 0;
    std::cout << "[Post] перемещающее присваивание: " << Header() << std::endl;
    return *this;
}

Post::~Post() noexcept
{
    std::cout << "[Post] уничтожается: " << Header()
              << " (комментариев: " << m_commentsCount << ")" << std::endl;
}

void Post::GrowComments()
{
    const std::size_t newCapacity = (m_commentsCapacity == 0) ? 4 : m_commentsCapacity * 2;

    auto newComments = std::make_unique<std::unique_ptr<Comment>[]>(newCapacity);
    for (std::size_t i = 0; i < m_commentsCount; ++i)
    {
        newComments[i] = std::move(m_comments[i]);
    }

    m_comments = std::move(newComments);
    m_commentsCapacity = newCapacity;
}

void Post::CopyCommentsFrom(const Post& other)
{
    auto copies = std::make_unique<std::unique_ptr<Comment>[]>(other.m_commentsCapacity);
    for (std::size_t i = 0; i < other.m_commentsCount; ++i)
    {
        copies[i] = std::make_unique<Comment>(*other.m_comments[i]);
    }

    m_comments = std::move(copies);
    m_commentsCount = other.m_commentsCount;
    m_commentsCapacity = other.m_commentsCapacity;
}

void Post::Inspect() const
{
    std::cout << Describe() << std::endl;
    for (std::size_t i = 0; i < m_commentsCount; ++i)
    {
        std::cout << "    ";
        m_comments[i]->Inspect();
    }
}

std::unique_ptr<BaseContent> Post::Clone() const
{
    return std::make_unique<Post>(*this);
}

std::string Post::Describe() const
{
    return BaseContent::Describe() + ", комментариев: " + std::to_string(m_commentsCount);
}

void Post::AddComment(std::string_view author, std::string_view text)
{
    AddComment(std::make_unique<Comment>(author, text));
}

void Post::AddComment(std::unique_ptr<Comment> comment)
{
    if (comment == nullptr)
    {
        throw std::invalid_argument{ "нельзя добавить пустой указатель вместо комментария" };
    }

    if (m_commentsCount == m_commentsCapacity)
    {
        GrowComments();
    }

    m_comments[m_commentsCount] = std::move(comment);
    m_comments[m_commentsCount]->AttachTo(*this);
    ++m_commentsCount;
}

void Post::EditComment(std::size_t index, std::string_view newText)
{
    if (index >= m_commentsCount)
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
