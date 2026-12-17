#include "moderator.hpp"

#include "errors.hpp"

#include <iostream>
#include <stdexcept>
#include <utility>

namespace social_network
{

Moderator::Moderator(std::string_view name, std::unique_ptr<IReportPolicy> policy)
    : m_name{ name }
    , m_policy{ std::move(policy) }
{
    if (m_policy == nullptr)
    {
        throw std::invalid_argument{ "правило модерации не задано" };
    }

    std::cout << "[Moderator] создан: " << m_name << ", правило: " << m_policy->GetName() << std::endl;
}

Moderator::~Moderator() noexcept
{
    std::cout << "[Moderator] уничтожается: " << m_name << std::endl;
}

void Moderator::SetPolicy(std::unique_ptr<IReportPolicy> policy)
{
    if (policy == nullptr)
    {
        throw std::invalid_argument{ "правило модерации не задано" };
    }

    m_policy = std::move(policy);
    std::cout << "[Moderator] " << m_name << ": правило заменено на «" << m_policy->GetName() << "»"
              << std::endl;
}

void Moderator::HandleComplaint(IReportable& target, std::string_view reporter, std::string_view reason) const
{
    try
    {
        target.Report(reporter, reason);
    }
    catch (const SelfReportError& error)
    {
        std::cout << "[Moderator] жалоба отклонена: " << error.what() << std::endl;
        return;
    }

    Review(target);
}

bool Moderator::Review(const IReportable& target) const
{
    const int reports = target.GetReportsCount();
    const bool hide = m_policy->ShouldHide(reports);
    std::cout << "[Moderator] " << m_name << " (" << m_policy->GetName() << "): жалоб " << reports
              << " -> " << (hide ? "скрыть" : "оставить") << std::endl;
    return hide;
}

} // namespace social_network
