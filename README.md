
# ЛР 5, часть 1 — полиморфизм на C++ (консольная социальная сеть)

Продолжение ЛР 4: иерархия `BaseContent` → `Post`, `Comment` дополнена интерфейсами,
объектом поведения (правило модерации) и исключениями.
=======


## Структура

```

├── errors.hpp                  — исключения: SocialNetworkError и наследники
├── ireportable.hpp             — интерфейс IReportable («можно пожаловаться»)
├── icommentable.hpp            — интерфейс ICommentable («можно комментировать»)
├── ireportpolicy.hpp           — интерфейс объекта поведения IReportPolicy
├── reportpolicies.hpp          — StrictPolicy, StandardPolicy
├── moderator.hpp / .cpp        — Moderator: хранит правило в unique_ptr<IReportPolicy>
├── reactions.hpp / .cpp        — Reactions (из ЛР 4)
├── basecontent.hpp / .cpp      — BaseContent (абстрактный)
├── comment.hpp / .cpp          — Comment (final): BaseContent + IReportable
├── post.hpp / .cpp             — Post: BaseContent + IReportable + ICommentable
├── user.hpp / .cpp             — User (из ЛР 3)
├── main.cpp                    — демонстрационная программа
└── README.md
```

## Схема классов

```
                 BaseContent (абстрактный)         IReportable    ICommentable
                  ├── Post ───────────────────────────┘ ──────────────┘
                  └── Comment (final) ────────────────┘            (комментарии не комментируют)

IReportPolicy (объект поведения) ← StrictPolicy, StandardPolicy
Moderator ──владеет──▶ unique_ptr<IReportPolicy>;  работает с IReportable&
```

=======

## Где что находится

| Пункт задания | Где |
|---|---|

| Интерфейс `I*`, без полей, `virtual` деструктор | `IReportable`, `ICommentable`, `IReportPolicy` |
| Работа через интерфейс | `Moderator::HandleComplaint(IReportable&)`, `Moderator::Review(const IReportable&)` |
| Множественное наследование | `Post : BaseContent, IReportable, ICommentable`; `Comment : BaseContent, IReportable` |
| Раннее связывание | невиртуальный `GetKind()` (скрыт в `Post` и `Comment`) |
| Позднее связывание | виртуальный `Describe()` |
| `dynamic_cast` | `TryComment()` в `main.cpp`: `dynamic_cast<ICommentable*>` |
| Конфигурирование (динамическое) | `Moderator::SetPolicy()`, правила `StrictPolicy` / `StandardPolicy` |
| Свои исключения | `EmptyTextError`, `SelfReportError`, `NoSuchCommentError` (наследники `SocialNetworkError : std::runtime_error`) |
| Где создаются (`throw`) | `BaseContent` (пустой текст, жалоба на себя), `Post::EditComment`, `User`, `Moderator` |
| Где перехватываются | `Moderator::HandleComplaint` (жалоба отклоняется), блоки `try` в `main` |
| `noexcept` | деструкторы, перемещающие конструкторы и присваивания |

## Требования

Компилятор с поддержкой C++17 и RTTI (для `dynamic_cast`; в MSVC включён по умолчанию).
=======


## Сборка

PowerShell (Windows):

```powershell

cl /EHsc /std:c++17 /utf-8 main.cpp user.cpp post.cpp comment.cpp basecontent.cpp reactions.cpp moderator.cpp /Fe:app.exe
=======

```

bash (Linux / macOS):

```bash
javac -encoding UTF-8 -d out src/socialnetwork/*.java
```

g++ -std=c++17 main.cpp user.cpp post.cpp comment.cpp basecontent.cpp reactions.cpp moderator.cpp -o app
=======


```

## Запуск

PowerShell (Windows):

```powershell
chcp 65001
java -cp out socialnetwork.Main
```

Если вместо русских букв кракозябры:


1. `Moderator` принимает жалобы на `Post` и `Comment` через `IReportable`.
2. Динамическое конфигурирование: то же число жалоб, другое правило, другой вердикт.
3. Жалоба автора на себя: исключение перехватывает `Moderator`.
4. Раннее (`GetKind()`) и позднее (`Describe()`) связывание через `BaseContent&`.
5. `dynamic_cast`: запись можно комментировать, комментарий нельзя.
6. Исключения: успешное действие и нарушения правил, свёртка стека (деструктор `Post` печатается
   до перехвата), строгая гарантия (запись остаётся прежней после неудачного `AddComment`).
7. Иерархия вместе с `User`.
=======

