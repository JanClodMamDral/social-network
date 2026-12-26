package socialnetwork;

public abstract class BaseContent {
    private static int lastId = 0;

    private final int id;
    private final String author;
    private String text;
    private final Reactions reactions;
    private int reportsCount;

    protected BaseContent(String author, String text) {
        if (text == null || text.isBlank()) {
            throw new EmptyTextException("текст публикации");
        }
        this.id = nextId();
        this.author = author;
        this.text = text;
        this.reactions = new Reactions();
        System.out.println("[BaseContent] создаётся: #" + id + " [" + author + "]");
    }

    protected BaseContent(BaseContent other, CopyMode mode) {
        this.id = nextId();
        this.author = other.author;
        this.text = other.text;
        if (mode == CopyMode.SHALLOW) {
            this.reactions = other.reactions;
        } else {
            this.reactions = new Reactions(other.reactions);
        }
        System.out.println("[BaseContent] копия "
                + (mode == CopyMode.SHALLOW ? "(поверхностная, реакции общие)" : "(глубокая, свои реакции)")
                + ": #" + id + " <- #" + other.id);
    }

    private static int nextId() {
        return ++lastId;
    }

    public static int getCreatedCount() {
        return lastId;
    }

    public static String kind() {
        return "публикация";
    }

    protected final void registerReport(String reporter, String reason) {
        if (author.equals(reporter)) {
            throw new SelfReportException(reporter);
        }
        reportsCount++;
        System.out.println("[BaseContent] жалоба на #" + id + " от " + reporter + " (" + reason
                + "), всего жалоб: " + reportsCount);
    }

    protected final int reports() {
        return reportsCount;
    }

    protected final String header() {
        return "#" + id + " [" + author + "] " + text;
    }

    public abstract void inspect();

    public abstract BaseContent copy();

    public String describe() {
        return header() + ", лайков: " + getLikesCount();
    }

    public void addLike() {
        reactions.addLike();
    }

    public void editText(String newText) {
        if (newText == null || newText.isBlank()) {
            throw new EmptyTextException("текст публикации");
        }
        text = newText;
    }

    public int getId() {
        return id;
    }

    public String getAuthor() {
        return author;
    }

    public int getLikesCount() {
        return reactions.getLikesCount();
    }

    public boolean containsWord(String word) {
        return text.indexOf(word) >= 0;
    }

    Reactions getReactions() {
        return new Reactions(reactions);
    }

    public String preview() {
        return preview(3);
    }

    @Override
    public String toString() {
        return describe();
    }

    public String preview(int wordCount) {
        if (wordCount <= 0) {
            return "...";
        }
        int position = 0;
        for (int i = 0; i < wordCount; i++) {
            position = text.indexOf(' ', position);
            if (position < 0) {
                return text;
            }
            position++;
        }
        return text.substring(0, position - 1) + "...";
    }

    public boolean sameAuthor(BaseContent other) {
        return author.equals(other.author);
    }

    @Override
    public boolean equals(Object o) {
        if (this == o) {
            return true;
        }
        if (o == null || getClass() != o.getClass()) {
            return false;
        }
        BaseContent other = (BaseContent) o;
        return author.equals(other.author) && text.equals(other.text);
    }

    @Override
    public int hashCode() {
        return 31 * author.hashCode() + text.hashCode();
    }
}
