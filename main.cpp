#include "basecontent.hpp"
#include "comment.hpp"
#include "errors.hpp"
#include "icommentable.hpp"
#include "moderator.hpp"
#include "post.hpp"
#include "reportpolicies.hpp"
#include "user.hpp"

#include <iostream>
#include <memory>
#include <stdexcept>
#include <string_view>

using namespace social_network;

namespace
{

void ShowBinding(const BaseContent& content)
{
    std::cout << "  GetKind()  (не виртуальный, по типу ссылки): " << content.GetKind() << std::endl;
    std::cout << "  Describe() (виртуальный, по типу объекта):   " << content.Describe() << std::endl;
}

void TryComment(BaseContent& content, std::string_view author, std::string_view text)
{
    if (auto* commentable = dynamic_cast<ICommentable*>(&content))
    {
        commentable->AddComment(author, text);
        std::cout << "Комментарий добавлен" << std::endl;
    }
    else
    {
        std::cout << "[Отказ] К «" << content.Preview(2) << "» комментарии не добавляются" << std::endl;
    }
}

} // namespace

int main()
{
    #ifdef _WIN32
    system("chcp 65001 > nul");
#else
    setlocale(LC_ALL, "ru_RU.UTF-8");
#endif

    std::cout << "===== 1. Интерфейс IReportable: Moderator работает с Post и Comment, не зная классов ====="
              << std::endl;
    Post post{ "ivan", "Хей это первая запись" };
    Comment comment{ "masha", "Классный пост" };
    Moderator moderator{ "Алиса", std::make_unique<StandardPolicy>() };
    std::cout << "--- жалобы на запись:" << std::endl;
    moderator.HandleComplaint(post, "anna", "оскорбление");
    moderator.HandleComplaint(post, "boris", "спам");
    std::cout << "--- жалоба на комментарий:" << std::endl;
    moderator.HandleComplaint(comment, "anna", "спам");
    std::cout << "--- ещё жалоба на запись:" << std::endl;
    moderator.HandleComplaint(post, "petr", "реклама");
    std::cout << std::endl;

    std::cout << "===== 2. Динамическое конфигурирование: смена объекта поведения =====" << std::endl;
    std::cout << "--- обычное правило:" << std::endl;
    static_cast<void>(moderator.Review(comment));
    moderator.SetPolicy(std::make_unique<StrictPolicy>());
    std::cout << "--- то же самое количество жалоб, другое правило:" << std::endl;
    static_cast<void>(moderator.Review(comment));
    std::cout << std::endl;

    std::cout << "===== 3. Жалоба автора на себя: исключение перехватывает Moderator =====" << std::endl;
    moderator.HandleComplaint(post, "ivan", "жалоба на свою запись");
    std::cout << std::endl;

    std::cout << "===== 4. Раннее и позднее связывание (вызов через ссылку на BaseContent) =====" << std::endl;
    std::cout << "Запись:" << std::endl;
    ShowBinding(post);
    std::cout << "Комментарий:" << std::endl;
    ShowBinding(comment);
    std::cout << "Для сравнения, вызов GetKind() через настоящий тип: " << post.GetKind() << ", "
              << comment.GetKind() << std::endl;
    std::cout << std::endl;

    std::cout << "===== 5. dynamic_cast: комментировать можно только ICommentable =====" << std::endl;
    TryComment(post, "anna", "Первый!");
    TryComment(comment, "boris", "Ответ на комментарий");
    post.Inspect();
    std::cout << std::endl;

    std::cout << "===== 6. Исключения: успех и нарушения правил =====" << std::endl;
    std::cout << "--- запись создаётся и правится, затем пустая правка:" << std::endl;
    try
    {
        Post draft{ "petr", "Черновик" };
        draft.EditText("Черновик, версия 2");
        draft.Inspect();
        draft.EditText("");
        std::cout << "эта строка не выполнится" << std::endl;
    }
    catch (const EmptyTextError& error)
    {
        std::cout << "Перехвачено EmptyTextError: " << error.what() << std::endl;
    }
    catch (const SocialNetworkError& error)
    {
        std::cout << "Перехвачено SocialNetworkError: " << error.what() << std::endl;
    }
    catch (const std::exception& error)
    {
        std::cout << "Перехвачено std::exception: " << error.what() << std::endl;
    }

    std::cout << "--- создание записи с пустым текстом:" << std::endl;
    try
    {
        auto bad = std::make_unique<Post>("ivan", "");
        std::cout << "эта строка не выполнится" << std::endl;
    }
    catch (const EmptyTextError& error)
    {
        std::cout << "Перехвачено EmptyTextError: " << error.what() << std::endl;
    }

    std::cout << "--- пустой комментарий: запись остаётся прежней (строгая гарантия):" << std::endl;
    try
    {
        post.AddComment("anon", "");
    }
    catch (const SocialNetworkError& error)
    {
        std::cout << "Перехвачено SocialNetworkError: " << error.what() << std::endl;
    }
    post.Inspect();

    std::cout << "--- правка несуществующего комментария:" << std::endl;
    try
    {
        post.EditComment(0, "Первый, исправлено");
        std::cout << "Комментарий 0 исправлен" << std::endl;
        post.EditComment(10, "несуществующий");
    }
    catch (const NoSuchCommentError& error)
    {
        std::cout << "Перехвачено NoSuchCommentError: " << error.what() << std::endl;
    }

    std::cout << "--- жалоба автора на свою запись напрямую (без Moderator):" << std::endl;
    try
    {
        post.Report("ivan", "сам на себя");
    }
    catch (const SelfReportError& error)
    {
        std::cout << "Перехвачено SelfReportError: " << error.what() << std::endl;
    }

    std::cout << "--- пользователь: пустое имя и пустой указатель вместо записи:" << std::endl;
    try
    {
        User nobody{ "" };
    }
    catch (const EmptyTextError& error)
    {
        std::cout << "Перехвачено EmptyTextError: " << error.what() << std::endl;
    }

    try
    {
        User ivan{ "ivan34" };
        std::shared_ptr<Post> nothing{};
        ivan.AddPost(nothing);
    }
    catch (const SocialNetworkError& error)
    {
        std::cout << "Перехвачено SocialNetworkError: " << error.what() << std::endl;
    }
    catch (const std::invalid_argument& error)
    {
        std::cout << "Перехвачено std::invalid_argument: " << error.what() << std::endl;
    }
    std::cout << std::endl;

    std::cout << "===== 7. Иерархия вместе с User =====" << std::endl;
    {
        auto shared = std::make_shared<Post>("ivan34", "Пост в ленте пользователя");
        shared->AddComment("masha", "Читаю");
        User ivan{ "ivan34" };
        ivan.ChangeBio("люблю запах напалма по утрам");
        ivan.AddPost(shared);
        ivan.ShowFeed();
        std::cout << "Выходим из блока:" << std::endl;
    }
    std::cout << std::endl;

    std::cout << "===== Конец main =====" << std::endl;
    return 0;
}
