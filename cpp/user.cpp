#include "user.hpp"

#include "post.hpp"

#include "errors.hpp"

#include <algorithm>
#include <iostream>
#include <stdexcept>
#include <utility>

namespace social_network
{

User::User(std::string_view username)
{
    if (username.empty())
    {
        throw EmptyTextError{ "имя пользователя" };
    }

    m_username = std::string(username);
}

User::~User() noexcept
{
    std::cout << "[User] уничтожается: " << m_username
              << " (записей в ленте: " << m_posts.size() << ")" << std::endl;
}

void User::ChangeBio(std::string_view bio)
{
    m_bio = std::string(bio);
}

void User::Inspect() const
{
    std::cout << "О себе: " << m_bio << std::endl;
}

void User::AddPost(const std::shared_ptr<Post>& post)
{
    if (post == nullptr)
    {
        throw std::invalid_argument{ "нельзя добавить пустой указатель вместо записи" };
    }

    m_posts.emplace_back(post);
}

void User::ShowFeed() const
{
    std::cout << "---Лента пользователя " << m_username << "---" << std::endl;
    Inspect();
    std::ranges::for_each(m_posts, [](const auto& entry) {
        if (const auto post = entry.lock())
        {
            post->Inspect();
        }
        else
        {
            std::cout << "[запись удалена]" << std::endl;
        }
    });
}

std::size_t User::CountAlivePosts() const
{
    return std::ranges::count_if(m_posts, [](const auto& entry) {
        return !entry.expired();
    });
}

} // namespace social_network
