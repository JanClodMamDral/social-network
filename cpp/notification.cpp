#include "notification.hpp"

#include <iostream>

namespace social_network
{

namespace
{

template <typename... Handlers>
struct Visitor : Handlers...
{
    using Handlers::operator()...;
};

} // namespace

void PrintNotification(const Notification& notification)
{
    std::visit(Visitor{
        [](const LikeNotice& like) {
            std::cout << "[Лайк] " << like.user << " оценил запись #" << like.postId << std::endl;
        },
        [](const ReplyNotice& reply) {
            std::cout << "[Ответ к #" << reply.postId << "] " << reply.author << ": "
                      << reply.text << std::endl;
        },
        [](const ReportNotice& report) {
            std::cout << "[Жалоба на #" << report.contentId << "] " << report.reason << std::endl;
        }
    }, notification);
}

} // namespace social_network
