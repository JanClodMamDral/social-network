package socialnetwork;

import java.util.Arrays;

public class Main {
    public static void main(String[] args) {
        System.out.println("===== 1. Интерфейс Reportable: Moderator работает с Post и Comment, не зная классов =====");
        Post post = new Post("ivan", "Хей это первая запись");
        Comment comment = new Comment("masha", "Классный пост");
        Moderator moderator = new Moderator("Алиса", new StandardPolicy());
        System.out.println("--- жалобы на запись:");
        moderator.handleComplaint(post, "anna", "оскорбление");
        moderator.handleComplaint(post, "boris", "спам");
        System.out.println("--- жалоба на комментарий:");
        moderator.handleComplaint(comment, "anna", "спам");
        System.out.println("--- ещё жалоба на запись:");
        moderator.handleComplaint(post, "petr", "реклама");
        System.out.println();

        System.out.println("===== 2. Динамическое конфигурирование: смена объекта поведения =====");
        System.out.println("--- обычное правило:");
        moderator.review(comment);
        moderator.setPolicy(new StrictPolicy());
        System.out.println("--- то же самое количество жалоб, другое правило:");
        moderator.review(comment);
        System.out.println();

        System.out.println("===== 3. Жалоба автора на себя: исключение перехватывает Moderator, finally выполняется =====");
        moderator.handleComplaint(post, "ivan", "жалоба на свою запись");
        System.out.println();

        System.out.println("===== 4. Раннее и позднее связывание (вызов через ссылку на BaseContent) =====");
        System.out.println("Запись:");
        showBinding(post);
        System.out.println("Комментарий:");
        showBinding(comment);
        System.out.println("Для сравнения, вызов через настоящий тип: " + Post.kind() + ", " + Comment.kind());
        System.out.println();

        System.out.println("===== 5. instanceof: комментировать можно только Commentable =====");
        tryComment(post, "anna", "Первый!");
        tryComment(comment, "boris", "Ответ на комментарий");
        post.inspect();
        System.out.println();

        System.out.println("===== 6. Comparable: упорядочиваем записи по числу лайков =====");
        Post[] posts = new Post[3];
        posts[0] = new Post("anna", "Пост с двумя лайками");
        posts[0].addLike();
        posts[0].addLike();
        posts[1] = new Post("boris", "Пост без лайков");
        posts[2] = new Post("petr", "Пост с одним лайком");
        posts[2].addLike();
        System.out.println("--- до сортировки:");
        for (Post item : posts) {
            System.out.println(item.describe());
        }
        Arrays.sort(posts);
        System.out.println("--- после Arrays.sort (знает только о Comparable):");
        for (Post item : posts) {
            System.out.println(item.describe());
        }
        System.out.println();

        System.out.println("===== 7. Исключения: успех и нарушения правил =====");
        System.out.println("--- правка текста записи и пустая правка:");
        try {
            post.editText("Хей это первая запись, версия 2");
            System.out.println("Текст исправлен: " + post.describe());
            post.editText("");
            System.out.println("эта строка не выполнится");
        } catch (EmptyTextException e) {
            System.out.println("Перехвачено EmptyTextException: " + e.getMessage());
        } catch (SocialNetworkException e) {
            System.out.println("Перехвачено SocialNetworkException: " + e.getMessage());
        }

        System.out.println("--- создание записи с пустым текстом:");
        try {
            Post bad = new Post("ivan", "");
            System.out.println("эта строка не выполнится: " + bad.describe());
        } catch (EmptyTextException e) {
            System.out.println("Перехвачено EmptyTextException: " + e.getMessage());
        }

        System.out.println("--- пустой комментарий: запись остаётся прежней:");
        try {
            post.addComment("anon", "");
        } catch (SocialNetworkException e) {
            System.out.println("Перехвачено SocialNetworkException: " + e.getMessage());
        }
        post.inspect();

        System.out.println("--- правка комментария: успех и несуществующий номер, finally в обоих случаях:");
        editAndReport(post, 0, "Первый, исправлено");
        editAndReport(post, 10, "несуществующий");

        System.out.println("--- жалоба автора на свою запись напрямую (без Moderator):");
        try {
            post.report("ivan", "сам на себя");
        } catch (SelfReportException e) {
            System.out.println("Перехвачено SelfReportException: " + e.getMessage());
        }

        System.out.println("--- пользователь: пустое имя и null вместо записи:");
        try {
            new User("");
        } catch (EmptyTextException e) {
            System.out.println("Перехвачено EmptyTextException: " + e.getMessage());
        }
        try {
            User ivan = new User("ivan34");
            ivan.addPost(null);
        } catch (SocialNetworkException e) {
            System.out.println("Перехвачено SocialNetworkException: " + e.getMessage());
        } catch (IllegalArgumentException e) {
            System.out.println("Перехвачено IllegalArgumentException: " + e.getMessage());
        }
        System.out.println();

        System.out.println("===== 8. Иерархия и User =====");
        User ivan = new User("ivan34");
        ivan.changeBio("люблю запах напалма по утрам");
        ivan.addPost(post);
        ivan.showFeed();
    }

    private static void showBinding(BaseContent content) {
        System.out.println("  kind()     (static, по типу ссылки):   " + content.kind());
        System.out.println("  describe() (виртуальный, по объекту): " + content.describe());
    }

    private static void tryComment(BaseContent content, String author, String text) {
        if (content instanceof Commentable) {
            Commentable commentable = (Commentable) content;
            commentable.addComment(author, text);
            System.out.println("Комментарий добавлен");
        } else {
            System.out.println("[Отказ] К «" + content.preview(2) + "» комментарии не добавляются");
        }
    }

    private static void editAndReport(Post post, int index, String newText) {
        try {
            post.editComment(index, newText);
            System.out.println("Комментарий " + index + " исправлен");
        } catch (NoSuchCommentException e) {
            System.out.println("Перехвачено NoSuchCommentException: " + e.getMessage());
        } finally {
            System.out.println("finally: попытка правки комментария " + index + " завершена");
        }
    }
}
