package socialnetwork;

import java.util.ArrayList;
import java.util.Collections;
import java.util.Comparator;
import java.util.LinkedList;
import java.util.List;
import java.util.Map;
import java.util.TreeMap;
import java.util.function.Predicate;

public class Main {
    public static void main(String[] args) {
        System.out.println("===== 1. Лента, закладки и причины жалоб =====");
        String[] reasons = { "спам", "оскорбление", "реклама" };
        Post post = new Post("ivan", "В субботу идём на озеро");
        Comment reply = new Comment("masha", "Где встречаемся?");
        Post news = new Post("boris", "Расписание автобусов до озера");
        post.addComment(reply);
        post.addComment("ivan", "У главного входа в десять");

        post.addLike();
        post.addLike();
        post.addLike();
        reply.addLike();
        news.addLike();
        news.addLike();

        List<BaseContent> feed = new ArrayList<>(List.of(post, reply, news));
        Map<Integer, BaseContent> byId = new TreeMap<>();
        feed.forEach(item -> byId.put(item.getId(), item));
        LinkedList<Integer> bookmarks = new LinkedList<>(List.of(post.getId(), news.getId()));
        bookmarks.addFirst(reply.getId());
        System.out.println("Первая закладка: " + byId.get(bookmarks.getFirst()));
        System.out.println("Первые два элемента ленты:");
        showFeed(feed.subList(0, 2));

        System.out.println("\n===== 2. Поиск и сортировка =====");
        Comparator<BaseContent> byLikes = Comparator.comparingInt(item -> item.getLikesCount());
        if (!feed.isEmpty()) {
            System.out.println("Меньше всего лайков: " + Collections.min(feed, byLikes));
            System.out.println("Больше всего лайков: " + Collections.max(feed, byLikes));
        }

        if (bookmarks.contains(reply.getId())) {
            System.out.println("Закладка #" + reply.getId() + " найдена");
            bookmarks.remove(Integer.valueOf(reply.getId()));
        }
        System.out.println("Осталось закладок: " + bookmarks.size());

        feed.stream()
                .filter(item -> item.containsWord("автобус"))
                .findFirst()
                .ifPresent(item -> System.out.println("Поиск по тексту: " + item));

        List<BaseContent> sorted = new ArrayList<>(feed);
        sorted.sort(byLikes);
        System.out.println("По возрастанию числа лайков:");
        showFeed(sorted);

        System.out.println("\n===== 3. Уведомления =====");
        post.addLike();
        Notification like = new Notification.LikeNotice(post.getId(), "petr");
        Notification answer = new Notification.ReplyNotice(post.getId(), reply.getAuthor(), reply.preview());
        news.report("anna", reasons[2]);
        Notification report = new Notification.ReportNotice(news.getId(), reasons[2]);
        Notification.print(like);
        Notification.print(answer);
        Notification.print(report);

        System.out.println("\n===== 4. Подборка для ivan =====");
        int limit = 2;
        Predicate<BaseContent> popularEnough = item -> item.getLikesCount() >= limit;
        List<BaseContent> popular = new ArrayList<>(feed.stream().filter(popularEnough).toList());
        System.out.println("От двух лайков: " + popular.size());
        popular.removeIf(item -> item.getAuthor().equals("ivan"));
        System.out.println("Без собственных публикаций:");
        showFeed(popular);
        System.out.println("Есть публикация с четырьмя лайками или больше: "
                + feed.stream().anyMatch(item -> item.getLikesCount() >= 4));

        List<Integer> counts = feed.stream().map(item -> item.getLikesCount()).toList();
        System.out.print("Лайки в порядке ленты:");
        counts.forEach(count -> System.out.print(" " + count));
        System.out.println();

        System.out.println("Превью публикаций от двух лайков:");
        feed.stream()
                .filter(popularEnough)
                .map(item -> item.preview(2))
                .forEach(System.out::println);

        System.out.println("\n===== 5. Захват переменных =====");
        // limit = 3;  // После присваивания limit перестанет быть effectively final
        int newLimit = 3;
        Predicate<BaseContent> higherLimit = item -> item.getLikesCount() >= newLimit;
        System.out.println("Исходный порог 2: " + feed.stream().filter(popularEnough).count());
        System.out.println("Новый порог 3: " + feed.stream().filter(higherLimit).count());
        System.out.println("Ответов автора в обсуждении: " + post.countAuthorReplies());

        System.out.println("\n===== 6. Правило модерации =====");
        Moderator moderator = new Moderator("Алиса", reports -> reports >= 3);
        moderator.review(news);
        moderator.setPolicy(reports -> reports >= 1);
        moderator.review(news);

        System.out.println("\n===== 7. Обобщённый метод =====");
        ContentStats<Post> posts = new ContentStats<>();
        posts.add(post);
        posts.add(news);
        print(reply);
        System.out.print("Всего у записей ");
        print(posts.getTotal());
    }

    private static void showFeed(List<BaseContent> feed) {
        feed.forEach(System.out::println);
    }

    private static <T> void print(T value) {
        System.out.println(value);
    }
}
