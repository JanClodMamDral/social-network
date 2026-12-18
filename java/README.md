# ЛР 6, часть 2. Статический полиморфизм на Java

Консольная социальная сеть. Программа показывает короткое описание записи, сравнивает реакции и считает долю лайков от просмотров. Статистика отдельно учитывает записи и комментарии.

Запускайте команды из этой папки. Все исходники сохранены в UTF-8.

## Сборка и запуск

Нужен JDK 21 или новее. Точка входа — `socialnetwork.Main`.

Bash или Git Bash

```bash
javac --release 21 -encoding UTF-8 -d out src/socialnetwork/*.java
java -Dstdout.encoding=UTF-8 -cp out socialnetwork.Main
```

PowerShell

```powershell
chcp 65001
javac --release 21 -encoding UTF-8 -d out (Get-ChildItem src/socialnetwork -Filter *.java).FullName
java "-Dstdout.encoding=UTF-8" -cp out socialnetwork.Main
```

## Где что находится

Исходники находятся в `src/socialnetwork`.

- `Main.java` — демонстрация по пунктам задания.
- `BaseContent.java`, `Post.java`, `Comment.java` — общая часть публикации, запись и комментарий.
- `Reactions.java` — операции над числами лайков.
- `Statistics.java` и `ContentStats.java` — доля лайков от просмотров и статистика по типам публикаций.

Метод `BaseContent.getReactions()` доступен внутри пакета. Он возвращает копию счётчика для расчёта статистики.
