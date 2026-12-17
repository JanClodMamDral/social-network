# ЛР 6, часть 1. Статический полиморфизм на C++

Консольная социальная сеть. Программа показывает короткое описание записи, сравнивает реакции и считает долю лайков от просмотров. Статистика отдельно учитывает записи и комментарии.

Запускайте команды из этой папки. Все исходники сохранены в UTF-8.

## Сборка и запуск

Нужны компилятор и стандартная библиотека с поддержкой C++20.

GCC, Bash или Git Bash

```bash
g++ -std=c++20 -Wall -Wextra -finput-charset=UTF-8 -fexec-charset=UTF-8 basecontent.cpp comment.cpp main.cpp moderator.cpp post.cpp reactions.cpp user.cpp -o app
./app
```

Visual Studio 2022, x64 Native Tools Command Prompt

```bat
cl /EHsc /std:c++20 /utf-8 basecontent.cpp comment.cpp main.cpp moderator.cpp post.cpp reactions.cpp user.cpp /Fe:app.exe
app.exe
```

## Где что находится

- `main.cpp` — демонстрация по пунктам задания.
- `basecontent.hpp`, `post.hpp`, `comment.hpp` — общая часть публикации, запись и комментарий.
- `reactions.hpp` — реакции, сложение, сравнение и вывод.
- `statistics.hpp` — числовой концепт, функция `LikeRate` и класс `ContentStats<T>`.

Вызов `LikeRate("3", "12")` в разделе 4 закомментирован. Для проверки ограничения `Numeric` можно раскомментировать его и повторить сборку.
