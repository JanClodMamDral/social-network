package socialnetwork;

public class Main {
    public static void main(String[] args) {
        Post post = new Post("ivan", "В субботу идём на озеро");
        Comment comment = new Comment("masha", "Где встречаемся?");
        post.addLike();
        post.addLike();
        post.addLike();
        comment.addLike();
        comment.addLike();

        System.out.println("\n===== 1. Перегрузка preview =====");
        System.out.println("Обычное превью: " + post.preview());
        System.out.println("Первые два слова: " + post.preview(2));

        System.out.println("\n===== 2. Методы класса Reactions =====");
        Reactions postLikes = post.getReactions();
        Reactions commentLikes = comment.getReactions();
        Reactions sum = postLikes.plus(commentLikes);
        System.out.println("После plus: " + sum);
        System.out.println("Если удвоить результат записи, " + postLikes.times(2));
        System.out.println("Суммы равны: " + sum.equals(commentLikes.plus(postLikes)));
        System.out.println("У комментария меньше лайков: " + (commentLikes.compareTo(postLikes) < 0));

        System.out.println("\n===== 3. Вывод через toString =====");
        BaseContent first = post;
        BaseContent second = comment;
        System.out.println("У записи " + postLikes);
        System.out.println(first);
        System.out.println(second);

        System.out.println("\n===== 4. Доля лайков от просмотров =====");
        System.out.println("У записи за 12 просмотров: " + Statistics.likeRate(post.getLikesCount(), 12) + "%");
        System.out.println("По средним за день: " + Statistics.likeRate(2.5, 20.0) + "%");

        System.out.println("\n===== 5. Статистика записей и комментариев =====");
        ContentStats<Post> posts = new ContentStats<>();
        ContentStats<Comment> comments = new ContentStats<>();
        posts.add(post);
        comments.add(comment);
        System.out.println("Записи, " + posts.getTotal());
        System.out.println("Комментарии, " + comments.getTotal());
        System.out.println("Всего " + posts.totalWith(comments));
    }
}
