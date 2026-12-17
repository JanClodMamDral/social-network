package socialnetwork;

public class Post extends BaseContent implements Reportable, Commentable, Comparable<Post> {
    private Comment[] comments;
    private int commentsCount;

    public Post(String author, String text) {
        super(author, text);
        this.comments = new Comment[4];
        System.out.println("[Post] создаётся: " + header());
    }

    public Post(Post other) {
        this(other, CopyMode.DEEP);
    }

    public Post(Post other, CopyMode mode) {
        super(other, mode);
        this.comments = new Comment[other.comments.length];
        for (int i = 0; i < other.commentsCount; i++) {
            this.comments[i] = new Comment(other.comments[i]);
        }
        this.commentsCount = other.commentsCount;
        System.out.println("[Post] копия: " + header()
                + " (комментариев скопировано: " + commentsCount + ")");
    }

    @Override
    public void addComment(String author, String commentText) {
        if (commentsCount == comments.length) {
            Comment[] bigger = new Comment[comments.length * 2];
            for (int i = 0; i < commentsCount; i++) {
                bigger[i] = comments[i];
            }
            comments = bigger;
        }
        Comment comment = new Comment(author, commentText);
        comments[commentsCount] = comment;
        commentsCount++;
        comment.attachTo(this);
    }

    public void editComment(int index, String newText) {
        if (index < 0 || index >= commentsCount) {
            throw new NoSuchCommentException(index);
        }
        comments[index].editText(newText);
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
        for (int i = 0; i < commentsCount; i++) {
            System.out.print("    ");
            comments[i].inspect();
        }
    }

    @Override
    public BaseContent copy() {
        return new Post(this);
    }

    @Override
    public String describe() {
        return super.describe() + ", комментариев: " + commentsCount;
    }
}
