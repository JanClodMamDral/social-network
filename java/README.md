# ЛР 7, часть 2. Контейнеры, алгоритмы и лямбда-функции на Java

Консольная социальная сеть. В общей ленте хранятся записи и комментарии. Пользователь открывает закладки, выбирает популярные публикации и получает уведомления. Модератор проверяет одну жалобу по двум правилам.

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
- `Notification.java` — закрытый набор вариантов уведомлений и их вывод через `switch`.
- `Moderator.java` — заменяемое правило с типом `Function<Integer, Boolean>`.

Строка `limit = 3;` в разделе 5 оставлена в комментарии. При её включении компилятор отклонит захват изменяемой локальной переменной.
