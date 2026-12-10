#pragma once

#include "basecontent.hpp"

#include <memory>
#include <string>
#include <string_view>

namespace social_network
{

class Comment final : public BaseContent
{
public:
    Comment(std::string_view author, std::string_view text);
    Comment(const Comment& other);
    Comment(const Comment& other, CopyMode mode);
    Comment(Comment&& other) noexcept = default;
    Comment& operator=(const Comment& other) = default;
    Comment& operator=(Comment&& other) noexcept = default;
    ~Comment() override;

    void Inspect() const override;
    [[nodiscard]] std::unique_ptr<BaseContent> Clone() const override;
    [[nodiscard]] std::string Describe() const override;

    void AttachTo(const BaseContent& parent) const;
};

} // namespace social_network
