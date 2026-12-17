#pragma once

#include "basecontent.hpp"
#include "comment.hpp"
#include "icommentable.hpp"
#include "ireportable.hpp"

#include <cstddef>
#include <memory>
#include <string>
#include <string_view>

namespace social_network
{

class Post : public BaseContent, public IReportable, public ICommentable
{
private:
    std::unique_ptr<std::unique_ptr<Comment>[]> m_comments{};
    std::size_t m_commentsCount{ 0 };
    std::size_t m_commentsCapacity{ 0 };

    void GrowComments();
    void CopyCommentsFrom(const Post& other);

public:
    Post();
    Post(std::string_view author, std::string_view text);
    Post(const Post& other);
    Post(const Post& other, CopyMode mode);
    Post(Post&& other) noexcept;
    Post& operator=(const Post& other);
    Post& operator=(Post&& other) noexcept;
    ~Post() noexcept override;

    void Inspect() const override;
    [[nodiscard]] std::unique_ptr<BaseContent> Clone() const override;
    [[nodiscard]] std::string Describe() const override;

    void Report(std::string_view reporter, std::string_view reason) override;
    [[nodiscard]] int GetReportsCount() const override;
    [[nodiscard]] std::string GetKind() const;

    void AddComment(std::string_view author, std::string_view text) override;
    void AddComment(std::unique_ptr<Comment> comment);
    void EditComment(std::size_t index, std::string_view newText);
};

} // namespace social_network
