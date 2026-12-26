# ЛР 7, часть 1. Контейнеры, алгоритмы и лямбда-функции на C++

Консольная социальная сеть. В общей ленте хранятся записи и комментарии. Пользователь открывает закладки, выбирает популярные публикации и получает уведомления. Модератор проверяет одну жалобу по двум правилам.

Запускайте команды из этой папки. Все исходники сохранены в UTF-8.

## Сборка и запуск

Нужны компилятор и стандартная библиотека с поддержкой C++20.

GCC, Bash или Git Bash

```bash
g++ -std=c++20 -Wall -Wextra -finput-charset=UTF-8 -fexec-charset=UTF-8 basecontent.cpp comment.cpp main.cpp moderator.cpp notification.cpp post.cpp reactions.cpp user.cpp -o app
./app
```

Visual Studio 2022, x64 Native Tools Command Prompt

```bat
cl /EHsc /std:c++20 /utf-8 basecontent.cpp comment.cpp main.cpp moderator.cpp notification.cpp post.cpp reactions.cpp user.cpp /Fe:app.exe
app.exe
```

## Где что находится

- `main.cpp` — демонстрация по пунктам задания.
- `basecontent.hpp`, `post.hpp`, `comment.hpp` — общая часть публикации, запись и комментарий.
- `reactions.hpp` — реакции, сложение, сравнение и вывод.
- `statistics.hpp` — числовой концепт, функция `LikeRate` и класс `ContentStats<T>`.
- `notification.hpp` и `notification.cpp` — три типа уведомлений и обработка через `std::visit`.
- `post.cpp` — подсчёт ответов автора с захватом `[this]`.
- `moderator.hpp` и `moderator.cpp` — замена правила через `std::function`.
