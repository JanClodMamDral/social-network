#include "comment.hpp"
#include "moderator.hpp"
#include "notification.hpp"
#include "post.hpp"
#include "statistics.hpp"

#include <algorithm>
#include <array>
#include <iostream>
#include <iterator>
#include <list>
#include <map>
#include <memory>
#include <ranges>
#include <span>
#include <string>
#include <string_view>
#include <vector>

#ifdef _WIN32
#include <windows.h>
#endif

using namespace social_network;

namespace
{

using ContentPtr = std::shared_ptr<BaseContent>;

void ShowFeed(std::span<const ContentPtr> feed)
{
    std::ranges::for_each(feed, [](const ContentPtr& item) {
        std::cout << *item << std::endl;
    });
}

} // namespace

int main()
{
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
#endif

    std::cout << "===== 1. Лента, закладки и причины жалоб =====" << std::endl;
    const std::array<std::string_view, 3> reasons{ "спам", "оскорбление", "реклама" };
    auto post = std::make_shared<Post>("ivan", "В субботу идём на озеро");
    auto reply = std::make_shared<Comment>("masha", "Где встречаемся?");
    auto news = std::make_shared<Post>("boris", "Расписание автобусов до озера");
    post->AddComment(reply);
    post->AddComment("ivan", "У главного входа в десять");

    post->AddLike();
    post->AddLike();
    post->AddLike();
    reply->AddLike();
    news->AddLike();
    news->AddLike();

    const std::vector<ContentPtr> feed{ post, reply, news };
    std::map<int, ContentPtr> byId;
    std::ranges::for_each(feed, [&byId](const ContentPtr& item) {
        byId.emplace(item->GetId(), item);
    });
    std::list<int> bookmarks{ post->GetId(), news->GetId() };
    bookmarks.push_front(reply->GetId());
    std::cout << "Первая закладка: " << *byId.at(bookmarks.front()) << std::endl;
    std::cout << "Первые два элемента ленты:" << std::endl;
    ShowFeed(std::span{ feed }.first(2));

    std::cout << "\n===== 2. Поиск и сортировка =====" << std::endl;
    const auto byLikes = [](const ContentPtr& left, const ContentPtr& right) {
        return left->GetLikesCount() < right->GetLikesCount();
    };
    const auto least = std::ranges::min_element(feed, byLikes);
    const auto most = std::ranges::max_element(feed, byLikes);
    if (!feed.empty())
    {
        std::cout << "Меньше всего лайков: " << **least << std::endl;
        std::cout << "Больше всего лайков: " << **most << std::endl;
    }

    if (std::ranges::find(bookmarks, reply->GetId()) != bookmarks.end())
    {
        std::cout << "Закладка #" << reply->GetId() << " найдена" << std::endl;
        std::erase(bookmarks, reply->GetId());
    }
    std::cout << "Осталось закладок: " << bookmarks.size() << std::endl;

    const auto found = std::ranges::find_if(feed, [](const ContentPtr& item) {
        return item->ContainsWord("автобус");
    });
    if (found != feed.end())
    {
        std::cout << "Поиск по тексту: " << **found << std::endl;
    }

    std::vector<ContentPtr> sorted;
    std::ranges::copy(feed, std::back_inserter(sorted));
    std::ranges::sort(sorted, byLikes);
    std::cout << "По возрастанию числа лайков:" << std::endl;
    ShowFeed(sorted);

    std::cout << "\n===== 3. Уведомления =====" << std::endl;
    post->AddLike();
    const Notification like = LikeNotice{ post->GetId(), "petr" };
    const Notification answer = ReplyNotice{ post->GetId(), std::string(reply->GetAuthor()), reply->Preview() };
    news->Report("anna", reasons[2]);
    const Notification report = ReportNotice{ news->GetId(), std::string(reasons[2]) };
    PrintNotification(like);
    PrintNotification(answer);
    PrintNotification(report);

    std::cout << "\n===== 4. Подборка для ivan =====" << std::endl;
    int limit = 2;
    const auto savedLimit = [limit](const ContentPtr& item) {
        return item->GetLikesCount() >= limit;
    };
    const auto currentLimit = [&limit](const ContentPtr& item) {
        return item->GetLikesCount() >= limit;
    };
    std::vector<ContentPtr> popular;
    std::ranges::copy_if(feed, std::back_inserter(popular), savedLimit);
    std::cout << "От двух лайков: " << popular.size() << std::endl;
    std::erase_if(popular, [](const ContentPtr& item) {
        return item->GetAuthor() == "ivan";
    });
    std::cout << "Без собственных публикаций:" << std::endl;
    ShowFeed(popular);
    std::cout << std::boolalpha << "Есть публикация с четырьмя лайками или больше: "
              << std::ranges::any_of(feed, [](const ContentPtr& item) {
                     return item->GetLikesCount() >= 4;
                 }) << std::endl;

    std::vector<int> counts;
    std::ranges::transform(feed, std::back_inserter(counts), [](const ContentPtr& item) {
        return item->GetLikesCount();
    });
    std::cout << "Лайки в порядке ленты:";
    std::ranges::for_each(counts, [](int count) { std::cout << " " << count; });
    std::cout << std::endl;

    auto previews = feed | std::views::filter(savedLimit)
                         | std::views::transform([](const ContentPtr& item) {
                               return item->Preview(2);
                           });
    std::cout << "Превью публикаций от двух лайков:" << std::endl;
    std::ranges::for_each(previews, [](const std::string& text) { std::cout << text << std::endl; });

    std::cout << "\n===== 5. Захват переменных =====" << std::endl;
    limit = 3;
    std::cout << "По значению (порог 2): " << std::ranges::count_if(feed, savedLimit) << std::endl;
    std::cout << "По ссылке (порог 3): " << std::ranges::count_if(feed, currentLimit) << std::endl;
    std::cout << "Ответов автора в обсуждении: " << post->CountAuthorReplies() << std::endl;

    std::cout << "\n===== 6. Правило модерации =====" << std::endl;
    Moderator moderator{ "Алиса", [](int reports) { return reports >= 3; } };
    moderator.Review(*news);
    moderator.SetPolicy([](int reports) { return reports >= 1; });
    moderator.Review(*news);

    std::cout << "\n===== 7. Обобщённая лямбда =====" << std::endl;
    const auto print = [](const auto& value) {
        std::cout << value << std::endl;
    };
    ContentStats<Post> posts;
    posts.Add(*post);
    posts.Add(*news);
    print(*reply);
    std::cout << "Всего у записей ";
    print(posts.GetTotal());
}
