package socialnetwork;

public final class Comment extends BaseContent implements Reportable {
    public Comment(String author, String text) {
        super(author, text);
        System.out.println("[Comment] создаётся: " + header());
    }

    public Comment(Comment other) {
        this(other, CopyMode.DEEP);
    }

    public Comment(Comment other, CopyMode mode) {
        super(other, mode);
        System.out.println("[Comment] копия: " + header());
    }

    @Override
    public void inspect() {
        System.out.println(describe());
    }

    @Override
    public BaseContent copy() {
        return new Comment(this);
    }

    @Override
    public String describe() {
        return "Комментарий " + header() + " (лайков: " + getLikesCount() + ")";
    }

    public static String kind() {
        return "комментарий";
    }

    @Override
    public void report(String reporter, String reason) {
        registerReport(reporter, reason);
    }

    @Override
    public int getReportsCount() {
        return reports();
    }

    public void attachTo(BaseContent parent) {
        System.out.println("[Comment] прикреплён к записи «" + parent.preview(3) + "»");
    }
}
