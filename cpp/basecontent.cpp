#include "basecontent.hpp"

#include "errors.hpp"

#include <iostream>
#include <utility>

namespace social_network
{

int BaseContent::NextId()
{
    return ++m_lastId;
}

BaseContent::BaseContent()
    : m_id{ NextId() }
    , m_author{ "unknown" }
    , m_text{ "[пусто]" }
    , m_reactions{ std::make_shared<Reactions>() }
{
    std::cout << "[BaseContent] создаётся по умолчанию: #" << m_id << std::endl;
}

BaseContent::BaseContent(std::string_view author, std::string_view text)
    : m_author{ author }
    , m_reactions{ std::make_shared<Reactions>() }
{
    if (text.empty())
    {
        throw EmptyTextError{ "текст публикации" };
    }

    m_text = std::string(text);
    m_id = NextId();
    std::cout << "[BaseContent] создаётся: #" << m_id << " [" << m_author << "]" << std::endl;
}

BaseContent::BaseContent(const BaseContent& other)
    : BaseContent{ other, CopyMode::Deep }
{}

BaseContent::BaseContent(const BaseContent& other, CopyMode mode)
    : m_id{ NextId() }
    , m_author{ other.m_author }
    , m_text{ other.m_text }
    , m_reactions{ mode == CopyMode::Shallow ? other.m_reactions
                                             : std::make_shared<Reactions>(*other.m_reactions) }
{
    std::cout << "[BaseContent] копия "
              << (mode == CopyMode::Shallow ? "(поверхностная, реакции общие)" : "(глубокая, свои реакции)")
              << ": #" << m_id << " <- #" << other.m_id << std::endl;
}

BaseContent::BaseContent(BaseContent&& other) noexcept
    : m_id{ other.m_id }
    , m_reportsCount{ other.m_reportsCount }
    , m_author{ std::move(other.m_author) }
    , m_text{ std::move(other.m_text) }
    , m_reactions{ std::move(other.m_reactions) }
{
    std::cout << "[BaseContent] перемещение: #" << m_id << std::endl;
}

BaseContent& BaseContent::operator=(const BaseContent& other)
{
    if (this == &other)
    {
        std::cout << "[BaseContent] самоприсваивание #" << m_id << ", ничего не делаем" << std::endl;
        return *this;
    }

    m_author = other.m_author;
    m_text = other.m_text;
    m_reactions = std::make_shared<Reactions>(*other.m_reactions);
    std::cout << "[BaseContent] присваивание: #" << m_id << " <- #" << other.m_id << std::endl;
    return *this;
}

BaseContent& BaseContent::operator=(BaseContent&& other) noexcept
{
    if (this == &other)
    {
        return *this;
    }

    m_author = std::move(other.m_author);
    m_text = std::move(other.m_text);
    m_reactions = std::move(other.m_reactions);
    m_reportsCount = other.m_reportsCount;
    std::cout << "[BaseContent] перемещающее присваивание: #" << m_id << " <- #" << other.m_id << std::endl;
    return *this;
}

BaseContent::~BaseContent() noexcept
{
    std::cout << "[BaseContent] уничтожается: #" << m_id << std::endl;
}

std::string BaseContent::Header() const
{
    return "#" + std::to_string(m_id) + " [" + m_author + "] " + m_text;
}

std::string BaseContent::Describe() const
{
    return Header() + ", лайков: " + std::to_string(GetLikesCount());
}

void BaseContent::AddLike()
{
    m_reactions->AddLike();
}

void BaseContent::EditText(std::string_view newText)
{
    if (newText.empty())
    {
        throw EmptyTextError{ "текст публикации" };
    }

    m_text = std::string(newText);
}

void BaseContent::RegisterReport(std::string_view reporter, std::string_view reason)
{
    if (reporter == m_author)
    {
        throw SelfReportError{ reporter };
    }

    ++m_reportsCount;
    std::cout << "[BaseContent] жалоба на #" << m_id << " от " << reporter << " (" << reason
              << "), всего жалоб: " << m_reportsCount << std::endl;
}

int BaseContent::ReportsCount() const
{
    return m_reportsCount;
}

std::string BaseContent::GetKind() const
{
    return "публикация";
}

int BaseContent::GetLikesCount() const
{
    return m_reactions->GetLikesCount();
}

bool BaseContent::ContainsWord(std::string_view word) const
{
    return m_text.find(word) != std::string::npos;
}

Reactions BaseContent::GetReactions() const
{
    return *m_reactions;
}

std::string BaseContent::Preview() const
{
    return Preview(3);
}

std::string BaseContent::Preview(std::size_t wordCount) const
{
    if (wordCount == 0)
    {
        return "...";
    }

    std::size_t position = 0;
    for (std::size_t i = 0; i < wordCount; ++i)
    {
        position = m_text.find(' ', position);
        if (position == std::string::npos)
        {
            return m_text;
        }
        ++position;
    }

    return m_text.substr(0, position - 1) + "...";
}

bool BaseContent::SameAuthor(const BaseContent& other) const
{
    return m_author == other.m_author;
}

int BaseContent::GetCreatedCount()
{
    return m_lastId;
}

std::ostream& operator<<(std::ostream& out, const BaseContent& content)
{
    return out << content.Describe();
}

} // namespace social_network
