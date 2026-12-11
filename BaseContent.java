package socialnetwork;

public abstract class BaseContent {
    private static int lastId = 0;

    private final int id;
    private final String author;
    private String text;
    private final Reactions reactions;

    protected BaseContent(String author, String text) {
        this.id = nextId();
        this.author = author;
        this.reactions = new Reactions();
        if (text == null || text.isBlank()) {
            System.out.println("Ошибка: текст публикации не может быть пустым");
            this.text = "[пустой текст отклонён]";
        } else {
            this.text = text;
        }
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

    public boolean editText(String newText) {
        if (newText == null || newText.isBlank()) {
            System.out.println("[Отказ] Текст публикации не может быть пустым, правка отклонена");
            return false;
        }
        text = newText;
        return true;
    }

    public int getLikesCount() {
        return reactions.getLikesCount();
    }

    public boolean containsWord(String word) {
        return text.indexOf(word) >= 0;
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
