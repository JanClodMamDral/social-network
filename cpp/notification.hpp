#pragma once

#include <string>
#include <variant>

namespace social_network
{

struct LikeNotice
{
    int postId{};
    std::string user{};
};

struct ReplyNotice
{
    int postId{};
    std::string author{};
    std::string text{};
};

struct ReportNotice
{
    int contentId{};
    std::string reason{};
};

using Notification = std::variant<LikeNotice, ReplyNotice, ReportNotice>;

void PrintNotification(const Notification& notification);

} // namespace social_network
