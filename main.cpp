#include "basecontent.hpp"
#include "comment.hpp"
#include "post.hpp"
#include "user.hpp"

#include <iostream>
#include <memory>
#include <utility>

using namespace social_network;

int main()
{
    #ifdef _WIN32
    system("chcp 65001 > nul");
#else
    setlocale(LC_ALL, "ru_RU.UTF-8");
#endif

    std::cout << "===== 1. Порядок конструкторов и деструкторов (объект на стеке) =====" << std::endl;
    {
        Comment comment{ "anna", "Первый!" };
        std::cout << "Объект создан, выходим из блока:" << std::endl;
    }
    std::cout << std::endl;

    std::cout << "===== 2. Конструктор по умолчанию: make_unique<Post[]> =====" << std::endl;
    {
        auto posts = std::make_unique<Post[]>(2);
        posts[0].EditText("Пост 1");
        posts[1].EditText("Пост 2");
        posts[0].Inspect();
        posts[1].Inspect();
        std::cout << "Выходим из блока:" << std::endl;
    }
    std::cout << std::endl;

    std::cout << "===== 3. Копирование и перемещение =====" << std::endl;
    {
        Comment original{ "masha", "Классный пост" };
        std::cout << "--- копирование:" << std::endl;
        Comment copy{ original };
        std::cout << "--- перемещение:" << std::endl;
        Comment moved{ std::move(copy) };
        moved.Inspect();
        std::cout << "Выходим из блока:" << std::endl;
    }
    std::cout << std::endl;

    std::cout << "===== 4. Виртуальный деструктор: уничтожение через unique_ptr<BaseContent> =====" << std::endl;
    {
        std::unique_ptr<BaseContent> item = std::make_unique<Post>("ivan", "Запись под указателем на базу");
        std::cout << "Уничтожаем через указатель на базовый класс:" << std::endl;
        item.reset();
        std::cout << "Указатель пуст: " << (item == nullptr ? "да" : "нет") << std::endl;
    }
    std::cout << std::endl;

    std::cout << "===== 5. Поверхностная и глубокая копия =====" << std::endl;
    {
        Comment original{ "masha", "Классный пост" };
        std::cout << "--- поверхностная копия (общие реакции):" << std::endl;
        Comment shallow{ original, CopyMode::Shallow };
        shallow.AddLike();
        std::cout << "Лайк поставлен через копию. Оригинал:" << std::endl;
        original.Inspect();
        shallow.Inspect();

        std::cout << "--- глубокая копия (свои реакции):" << std::endl;
        Comment deep{ original };
        deep.AddLike();
        std::cout << "Лайк поставлен через глубокую копию. Оригинал:" << std::endl;
        original.Inspect();
        deep.Inspect();
        std::cout << "Выходим из блока:" << std::endl;
    }
    std::cout << std::endl;

    std::cout << "===== 6. Массив unique_ptr<BaseContent>, override, Clone() =====" << std::endl;
    {
        auto first = std::make_unique<Post>("ivan", "Хей это первая запись");
        first->AddComment("anna", "Первый!");
        first->AddComment("boris", "Второй");

        std::unique_ptr<BaseContent> contents[3];
        contents[0] = std::move(first);
        contents[1] = std::make_unique<Comment>("masha", "Классный пост");
        contents[2] = std::make_unique<Post>("petr", "Второй пост");

        std::cout << "--- Inspect() через указатель на базу:" << std::endl;
        for (const auto& item : contents)
        {
            item->Inspect();
        }

        std::cout << "--- Describe(): у поста дополняет базовый, у комментария заменяет:" << std::endl;
        for (const auto& item : contents)
        {
            std::cout << item->Describe() << std::endl;
        }

        std::cout << "--- Clone() записи с комментариями:" << std::endl;
        auto twin = contents[0]->Clone();
        twin->AddLike();
        std::cout << "Лайк поставлен клону. Оригинал и клон:" << std::endl;
        contents[0]->Inspect();
        twin->Inspect();

        std::cout << "--- Строки:" << std::endl;
        std::cout << "Есть слово «первая»: " << (contents[0]->ContainsWord("первая") ? "да" : "нет") << std::endl;
        std::cout << "Есть слово «вторая»: " << (contents[0]->ContainsWord("вторая") ? "да" : "нет") << std::endl;
        std::cout << "Preview(2): " << contents[0]->Preview(2) << std::endl;
        std::cout << "Один автор у записей 0 и 1: " << (contents[0]->SameAuthor(*contents[1]) ? "да" : "нет")
                  << std::endl;
        std::cout << "Создано публикаций (static): " << BaseContent::GetCreatedCount() << std::endl;
        std::cout << "Выходим из блока:" << std::endl;
    }
    std::cout << std::endl;

    std::cout << "===== 7. Присваивание: проверка самоприсваивания и возврат *this =====" << std::endl;
    {
        Post a;
        Post b{ "petr", "Запись для присваивания" };
        Post c;
        std::cout << "--- c = a = b (цепочка работает благодаря return *this):" << std::endl;
        c = a = b;
        std::cout << "--- самоприсваивание:" << std::endl;
        Post& alias = a;
        a = alias;
        std::cout << "Выходим из блока:" << std::endl;
    }
    std::cout << std::endl;

    std::cout << "===== 8. Иерархия и существующие классы: User =====" << std::endl;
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
