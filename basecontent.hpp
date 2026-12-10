#pragma once

#include "reactions.hpp"

#include <cstddef>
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
    std::string m_author{};
    std::string m_text{};
    std::shared_ptr<Reactions> m_reactions{};

    static int NextId();

protected:
    BaseContent();//конструктор
    BaseContent(const BaseContent& other);//конструктор копирования
    BaseContent(const BaseContent& other, CopyMode mode);//конструктор копирования с выбором поверх или глуб
    BaseContent(BaseContent&& other) noexcept;//конструктор перемещения (&& ссылка на временный обьект)
    BaseContent& operator=(const BaseContent& other);//оператор возвращ ссылку на сам обьект
    BaseContent& operator=(BaseContent&& other) noexcept;

    [[nodiscard]] std::string Header() const;

public:
    BaseContent(std::string_view author, std::string_view text);
    virtual ~BaseContent();

    virtual void Inspect() const = 0;
    [[nodiscard]] virtual std::unique_ptr<BaseContent> Clone() const = 0;
    [[nodiscard]] virtual std::string Describe() const;

    void AddLike();
    bool EditText(std::string_view newText);

    [[nodiscard]] int GetLikesCount() const;
    [[nodiscard]] bool ContainsWord(std::string_view word) const;
    [[nodiscard]] std::string Preview(std::size_t wordCount) const;
    [[nodiscard]] bool SameAuthor(const BaseContent& other) const;

    [[nodiscard]] static int GetCreatedCount();
};

} // namespace social_network
