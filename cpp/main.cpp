#include "comment.hpp"
#include "post.hpp"
#include "statistics.hpp"

#include <iostream>

#ifdef _WIN32
#include <windows.h>
#endif

using namespace social_network;

int main()
{
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
#endif

    Post post{ "ivan", "В субботу идём на озеро" };
    Comment comment{ "masha", "Где встречаемся?" };
    post.AddLike();
    post.AddLike();
    post.AddLike();
    comment.AddLike();
    comment.AddLike();

    std::cout << "\n===== 1. Перегрузка Preview =====" << std::endl;
    std::cout << "Обычное превью: " << post.Preview() << std::endl;
    std::cout << "Первые два слова: " << post.Preview(2) << std::endl;

    std::cout << "\n===== 2. Операторы класса Reactions =====" << std::endl;
    const Reactions postLikes = post.GetReactions();
    const Reactions commentLikes = comment.GetReactions();
    const Reactions sum = postLikes + commentLikes;
    Reactions total = postLikes;
    total += commentLikes;
    std::cout << "После +: " << sum << std::endl;
    std::cout << "После +=: " << total << std::endl;
    std::cout << std::boolalpha << "Суммы равны: " << (sum == total) << std::endl;
    std::cout << "У комментария меньше лайков: " << (commentLikes < postLikes) << std::endl;

    std::cout << "\n===== 3. Вывод через operator<< =====" << std::endl;
    const BaseContent& first = post;
    const BaseContent& second = comment;
    std::cout << "У записи " << postLikes << std::endl;
    std::cout << first << std::endl;
    std::cout << second << std::endl;

    std::cout << "\n===== 4. Доля лайков от просмотров =====" << std::endl;
    std::cout << "У записи за 12 просмотров: " << LikeRate(post.GetLikesCount(), 12) << "%" << std::endl;
    std::cout << "По средним за день: " << LikeRate(2.5, 20.0) << "%" << std::endl;
    // std::cout << LikeRate("3", "12") << std::endl;

    std::cout << "\n===== 5. Статистика записей и комментариев =====" << std::endl;
    ContentStats<Post> posts;
    ContentStats<Comment> comments;
    posts.Add(post);
    comments.Add(comment);
    std::cout << "Записи, " << posts.GetTotal() << std::endl;
    std::cout << "Комментарии, " << comments.GetTotal() << std::endl;
    std::cout << "Всего " << posts.TotalWith(comments) << std::endl;
}
