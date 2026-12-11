# ЛР 4, часть 2 — иерархия классов на Java (консольная социальная сеть)

Перенос иерархии из части 1 (C++): абстрактный класс `BaseContent`
и его наследники `Post` (запись с комментариями) и `Comment` (комментарий).
Классы без импортов: коллекции из `java.util` не используются, массивы растут вручную.

## Структура

```
lab4-java/
├── src/socialnetwork/
│   ├── CopyMode.java     — режим копирования: SHALLOW / DEEP
│   ├── Reactions.java    — счётчик «нравится» (вложенный объект)
│   ├── BaseContent.java  — абстрактный базовый класс
│   ├── Comment.java      — наследник (final)
│   ├── Post.java         — наследник, содержит Comment
│   ├── User.java         — пользователь, хранит ссылки на Post
│   └── Main.java         — демонстрационная программа
└── README.md
```

## Иерархия

```
BaseContent (abstract: inspect(), copy())
├── Post             — inspect() выводит запись и её комментарии
└── Comment (final)  — inspect() выводит одну строку
```

## Где что находится

| Тема | Где |
|---|---|
| `abstract`, абстрактные методы | `BaseContent.inspect()`, `BaseContent.copy()` |
| `protected` | `BaseContent.header()`, конструкторы `BaseContent(...)` |
| Вызов конструктора базы | `super(author, text)` первой строкой в `Post` и `Comment` |
| `@Override` с `super.method()` | `Post.describe()` |
| `@Override` без вызова базы | `Comment.describe()` |
| `final` | `final class Comment`, `protected final String header()` |
| Поверхностная копия | `CopyMode.SHALLOW`: копия и оригинал делят один `Reactions` |
| Глубокая копия | `CopyMode.DEEP`, конструкторы `Post(Post)`, `Comment(Comment)`, метод `copy()` |
| `this` | `this.author = author`, `this(other, CopyMode.DEEP)`, `comment.attachTo(this)` |
| `static` | `BaseContent.lastId`, `BaseContent.getCreatedCount()` |
| `equals` и `hashCode` | `BaseContent`: публикации равны, если совпадают класс, автор и текст |
| Строки | `header()`, `containsWord()` (`indexOf`), `preview()` (`substring`), `sameAuthor()` (`equals`) |

## Важно про protected в Java

В Java `protected` открывает член не только наследникам, но и **всему пакету**.
`Main` лежит в том же пакете `socialnetwork`, поэтому формально `comment.header()`
из `Main` скомпилируется. Из другого пакета этот вызов даёт ошибку
`header() has protected access`. В C++ `protected` пакетов не знает.

## Что отличается от C++ версии

- Нет деструкторов, виртуального деструктора и правила трёх/пяти/нуля: память освобождает сборщик мусора.
- Нет конструкторов по умолчанию и перемещения: они нигде не нужны.
- Вместо `unique_ptr`/`shared_ptr` обычные ссылки: «общий» вложенный объект получается просто копированием ссылки.
- Вместо `Clone()` метод `copy()`, вместо `Inspect()`/`Describe()` с `const` обычные методы.

## Требования

JDK 11 или новее (используется `String.isBlank`). Проверить: `javac -version`.

## Сборка

PowerShell (Windows):

```powershell
javac -encoding UTF-8 -d out (Get-ChildItem src -Recurse -Filter *.java).FullName
```

bash (Linux / macOS):

```bash
javac -encoding UTF-8 -d out src/socialnetwork/*.java
```

Если файлы `.java` лежат прямо в папке проекта (без `src`), в PowerShell:

```powershell
javac -encoding UTF-8 -d out (Get-ChildItem *.java).FullName
```

## Запуск

PowerShell (Windows):

```powershell
chcp 65001
java -cp out socialnetwork.Main
```

Если вместо русских букв кракозябры:

```powershell
java "-Dfile.encoding=UTF-8" "-Dstdout.encoding=UTF-8" -cp out socialnetwork.Main
```

(кавычки обязательны, иначе PowerShell разрезает аргумент по точке).

Linux / macOS:

```
java -cp out socialnetwork.Main
```

## Что показывает программа

1. Порядок конструкторов: сначала база, затем наследник.
2. Поверхностная и глубокая копия: лайк через копию виден (или не виден) у оригинала.
3. Массив `BaseContent` из постов и комментариев, `@Override`, `copy()`.
4. `equals` и `hashCode`: копия равна оригиналу по содержимому, но это другой объект.
5. Строки, `static`, `this`.
6. Иерархия вместе с `User`.
