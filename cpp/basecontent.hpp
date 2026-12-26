#pragma once

#include "reactions.hpp"

#include <cstddef>
#include <iosfwd>
#include <memory>
#include <string>
#include <string_view>

namespace social_network
{

enum class CopyMode
{
    Shallow,
    Deep
};

class BaseContent
{
private:
    inline static int m_lastId{ 0 };

    int m_id{ 0 };
    int m_reportsCount{ 0 };
    std::string m_author{};
    std::string m_text{};
    std::shared_ptr<Reactions> m_reactions{};

    static int NextId();

protected:
    BaseContent();
    BaseContent(const BaseContent& other);
    BaseContent(const BaseContent& other, CopyMode mode);
    BaseContent(BaseContent&& other) noexcept;
    BaseContent& operator=(const BaseContent& other);
    BaseContent& operator=(BaseContent&& other) noexcept;

    void RegisterReport(std::string_view reporter, std::string_view reason);
    [[nodiscard]] int ReportsCount() const;
    [[nodiscard]] std::string Header() const;

public:
    BaseContent(std::string_view author, std::string_view text);
    virtual ~BaseContent() noexcept;

    virtual void Inspect() const = 0;
    [[nodiscard]] virtual std::unique_ptr<BaseContent> Clone() const = 0;
    [[nodiscard]] virtual std::string Describe() const;

    void AddLike();
    void EditText(std::string_view newText);

    [[nodiscard]] int GetId() const
    {
        return m_id;
    }

    [[nodiscard]] std::string_view GetAuthor() const
    {
        return m_author;
    }

    [[nodiscard]] std::string GetKind() const;
    [[nodiscard]] int GetLikesCount() const;
    [[nodiscard]] bool ContainsWord(std::string_view word) const;
    [[nodiscard]] Reactions GetReactions() const;
    [[nodiscard]] std::string Preview() const;
    [[nodiscard]] std::string Preview(std::size_t wordCount) const;
    [[nodiscard]] bool SameAuthor(const BaseContent& other) const;

    [[nodiscard]] static int GetCreatedCount();
};

std::ostream& operator<<(std::ostream& out, const BaseContent& content);

} // namespace social_network
