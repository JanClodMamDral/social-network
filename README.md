# ЛР 5, часть 2 — полиморфизм на Java (консольная социальная сеть)

Перенос части 1 (C++) на Java: интерфейсы, множественное наследование, раннее и позднее
связывание, `instanceof`, `Comparable`, объект поведения и исключения с блоком `finally`.

## Структура

```
lab5-java/
├── src/socialnetwork/
│   ├── Reportable.java            — интерфейс «можно пожаловаться»
│   ├── Commentable.java           — интерфейс «можно комментировать»
│   ├── ReportPolicy.java          — интерфейс объекта поведения
│   ├── StrictPolicy.java          — правило: скрыть после 1 жалобы
│   ├── StandardPolicy.java        — правило: скрыть после 3 жалоб
│   ├── Moderator.java             — хранит ReportPolicy, обрабатывает жалобы (try/catch/finally)
│   ├── SocialNetworkException.java, EmptyTextException.java,
│   │   SelfReportException.java, NoSuchCommentException.java — свои исключения
│   ├── CopyMode.java, Reactions.java — из ЛР 4
│   ├── BaseContent.java           — абстрактный базовый класс
│   ├── Comment.java               — final: extends BaseContent implements Reportable
│   ├── Post.java                  — extends BaseContent implements Reportable, Commentable, Comparable<Post>
│   ├── User.java                  — пользователь
│   └── Main.java                  — демонстрационная программа
└── README.md
```

## Где что находится

| Пункт задания | Где |
|---|---|
| `interface` без префикса `I` | `Reportable`, `Commentable`, `ReportPolicy` |
| Работа через интерфейс | `Moderator.handleComplaint(Reportable ...)`, `Moderator.review(Reportable)` |
| Множественное наследование | `class Post extends BaseContent implements Reportable, Commentable, Comparable<Post>` |
| Раннее связывание | `static`-метод `kind()` скрывается в `Post` и `Comment`; вызов через ссылку `BaseContent` выбирает версию по типу ссылки |
| Позднее связывание | `describe()` (все обычные методы Java виртуальны) |
| `instanceof` | `Main.tryComment()`: `content instanceof Commentable` |
| `Comparable` | `Post.compareTo()` (по числу лайков), `Arrays.sort(posts)` |
| Динамическое конфигурирование | `Moderator.setPolicy()`, `StrictPolicy` / `StandardPolicy` |
| Свои исключения | наследники `SocialNetworkException extends RuntimeException` |
| `finally` | `Moderator.handleComplaint()`, `Main.editAndReport()` |

## Как получить раннее связывание в Java

Все обычные методы Java виртуальны, поэтому раннее связывание даёт только то, что нельзя
переопределить: `static`-методы (они скрываются, а не переопределяются, и выбираются по типу
ссылки), `private` и `final` методы, а также обращение к полям.

## Требования

JDK 11 или новее (используется `String.isBlank`). Проверить: `javac -version`.
Единственный импорт: `java.util.Arrays` (для `Arrays.sort`).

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

1. `Moderator` принимает жалобы на `Post` и `Comment` через `Reportable`.
2. Динамическое конфигурирование: то же число жалоб, другое правило, другой вердикт.
3. Жалоба автора на себя: исключение перехватывает `Moderator`, `finally` всё равно выполняется.
4. Раннее (`kind()`) и позднее (`describe()`) связывание через ссылку `BaseContent`.
5. `instanceof`: запись можно комментировать, комментарий нет.
6. `Comparable`: сортировка записей по числу лайков.
7. Исключения: успех и нарушения правил, `finally` после успеха и после исключения.
8. Иерархия вместе с `User`.
