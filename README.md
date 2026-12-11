
# ЛР 4, часть 1 — иерархия классов на C++ (консольная социальная сеть)

Абстрактный класс `BaseContent` (публикация: автор, текст, номер, реакции)
и его наследники `Post` (запись с комментариями) и `Comment` (комментарий).
Классы `User` и `weak_ptr` из ЛР 3 сохранены.


## Структура

```

├── reactions.hpp / reactions.cpp     — Reactions: счётчик «нравится» (вложенный объект)
├── basecontent.hpp / basecontent.cpp — BaseContent: абстрактный базовый класс
├── comment.hpp / comment.cpp         — Comment (final): наследник
├── post.hpp / post.cpp               — Post: наследник, содержит Comment
├── user.hpp / user.cpp               — User: наблюдает за Post через weak_ptr (из ЛР 3)
├── main.cpp                          — демонстрационная программа
=======

└── README.md
```

## Иерархия

```

BaseContent (абстрактный: Inspect(), Clone() = 0)
├── Post             — Inspect() выводит запись и её комментарии
└── Comment (final)  — Inspect() выводит одну строку
```

Запись и комментарий — оба «являются» публикацией, поэтому здесь наследование.
`User` публикацией не является: он «имеет» записи (агрегация), наследования нет.

## Где что находится

| Тема | Где |
|---|---|
| Абстрактный класс, `= 0` | `BaseContent::Inspect()`, `BaseContent::Clone()` |
| `protected` | `BaseContent::Header()`, конструкторы копирования и перемещения, конструктор по умолчанию |
| Конструктор базы в списке инициализации | `Post(author, text) : BaseContent{ author, text }`, то же у `Comment` |
| Виртуальный деструктор | `virtual ~BaseContent()` |
| Поверхностная копия | `CopyMode::Shallow`: копия делит `shared_ptr<Reactions>` |
| Глубокая копия | `CopyMode::Deep`, конструктор копирования, `Clone()` |
| `override` с вызовом базы / без | `Post::Describe()` / `Comment::Describe()` |
| `final` | `class Comment final` |
| Строки | `Header()` (конкатенация), `ContainsWord()` (`find`), `Preview()` (`substr`), `SameAuthor()` (сравнение) |
| `this` | самоприсваивание и `return *this` в `operator=`, передача `*this` в `Comment::AttachTo()` |
| `static` | `BaseContent::m_lastId`, `BaseContent::GetCreatedCount()` |
| Правило пяти | `BaseContent`, `Post`, `Comment` |
| Правило нуля | `Reactions` |

## Требования

Компилятор с поддержкой C++17.

## Сборка

MSVC (Developer PowerShell):

```powershell
cl /EHsc /std:c++17 /utf-8 main.cpp user.cpp post.cpp comment.cpp basecontent.cpp reactions.cpp /Fe:app.exe
```

g++:

```
g++ -std=c++17 main.cpp user.cpp post.cpp comment.cpp basecontent.cpp reactions.cpp -o app
```

## Запуск

```powershell
chcp 65001
.\app.exe
```

## Что показывает main.cpp

1. Порядок конструкторов и деструкторов: база создаётся первой, уничтожается последней.
2. Конструктор по умолчанию: `make_unique<Post[]>(2)`.
3. Копирование и перемещение `Comment`.
4. Уничтожение наследника через `unique_ptr<BaseContent>` (виртуальный деструктор).
5. Поверхностная и глубокая копия: лайк через копию виден (или не виден) у оригинала.
6. Массив `unique_ptr<BaseContent>` из разных наследников, `override`, `Clone()`, строки, `static`.
7. Присваивание: проверка самоприсваивания, цепочка `c = a = b`.
8. Иерархия вместе с `User` из ЛР 3.
=======
