#pragma once

#include <cstddef>
#include <memory>
#include <string>
#include <string_view>
#include <vector>

namespace social_network
{

class Post;

class User
{
private:
    std::string m_username{};
    std::string m_bio{};
    std::vector<std::weak_ptr<Post>> m_posts{};

public:
    User(std::string_view username);
    User(const User&)            = delete;
    User& operator=(const User&) = delete;
    ~User() noexcept;

    void ChangeBio(std::string_view bio);
    void Inspect() const;
    void AddPost(const std::shared_ptr<Post>& post);
    void ShowFeed() const;

    [[nodiscard]] std::size_t CountAlivePosts() const;

    [[nodiscard]] std::string_view GetUsername() const
    {
        return m_username;
    }

    [[nodiscard]] std::string_view GetBio() const
    {
        return m_bio;
    }
};

} // namespace social_network
