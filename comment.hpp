#pragma once

#include "basecontent.hpp"
#include "ireportable.hpp"

#include <memory>
#include <string>
#include <string_view>

namespace social_network
{

class Comment final : public BaseContent, public IReportable
{
public:
    Comment(std::string_view author, std::string_view text);
    Comment(const Comment& other);
    Comment(const Comment& other, CopyMode mode);
    Comment(Comment&& other) noexcept = default;
    Comment& operator=(const Comment& other) = default;
    Comment& operator=(Comment&& other) noexcept = default;
    ~Comment() noexcept override;

    void Inspect() const override;
    [[nodiscard]] std::unique_ptr<BaseContent> Clone() const override;
    [[nodiscard]] std::string Describe() const override;

    void Report(std::string_view reporter, std::string_view reason) override;
    [[nodiscard]] int GetReportsCount() const override;
    [[nodiscard]] std::string GetKind() const;

    void AttachTo(const BaseContent& parent) const;
};

} // namespace social_network
