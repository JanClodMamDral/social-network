#pragma once

#include <cstddef>
#include <stdexcept>
#include <string>
#include <string_view>

namespace social_network
{

class SocialNetworkError : public std::runtime_error
{
public:
    explicit SocialNetworkError(const std::string& message)
        : std::runtime_error{ message }
    {}
};

class EmptyTextError : public SocialNetworkError
{
public:
    explicit EmptyTextError(std::string_view subject)
        : SocialNetworkError{ std::string(subject) + " не может быть пустым" }
    {}
};

class SelfReportError : public SocialNetworkError
{
public:
    explicit SelfReportError(std::string_view reporter)
        : SocialNetworkError{ "нельзя пожаловаться на самого себя: " + std::string(reporter) }
    {}
};

class NoSuchCommentError : public SocialNetworkError
{
public:
    explicit NoSuchCommentError(std::size_t index)
        : SocialNetworkError{ "комментария с номером " + std::to_string(index) + " не существует" }
    {}
};

} // namespace social_network
