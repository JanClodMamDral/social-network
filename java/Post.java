package socialnetwork;

import java.util.ArrayList;
import java.util.List;

public class Post extends BaseContent implements Reportable, Commentable, Comparable<Post> {
    private final List<Comment> comments = new ArrayList<>();

    public Post(String author, String text) {
        super(author, text);
        System.out.println("[Post] создаётся: " + header());
    }

    public Post(Post other) {
        this(other, CopyMode.DEEP);
    }

    public Post(Post other, CopyMode mode) {
        super(other, mode);
        other.comments.stream().map(Comment::new).forEach(comments::add);
        System.out.println("[Post] копия: " + header()
                + " (комментариев скопировано: " + comments.size() + ")");
    }

    @Override
    public void addComment(String author, String commentText) {
        addComment(new Comment(author, commentText));
    }

    public void addComment(Comment comment) {
        if (comment == null) {
            throw new IllegalArgumentException("нельзя добавить пустой комментарий");
        }
        comments.add(comment);
        comment.attachTo(this);
    }

    public long countAuthorReplies() {
        return comments.stream().filter(comment -> this.sameAuthor(comment)).count();
    }

    public void editComment(int index, String newText) {
        if (index < 0 || index >= comments.size()) {
            throw new NoSuchCommentException(index);
        }
        comments.get(index).editText(newText);
    }

    public static String kind() {
        return "запись";
    }

    @Override
    public void report(String reporter, String reason) {
        registerReport(reporter, reason);
    }

    @Override
    public int getReportsCount() {
        return reports();
    }

    @Override
    public int compareTo(Post other) {
        return Integer.compare(getLikesCount(), other.getLikesCount());
    }

    @Override
    public void inspect() {
        System.out.println(describe());
        comments.forEach(comment -> {
            System.out.print("    ");
            comment.inspect();
        });
    }

    @Override
    public BaseContent copy() {
        return new Post(this);
    }

    @Override
    public String describe() {
        return super.describe() + ", комментариев: " + comments.size();
    }
}
