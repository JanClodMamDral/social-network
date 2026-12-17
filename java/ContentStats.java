package socialnetwork;

public class ContentStats<T extends BaseContent> {
    private Reactions total = new Reactions();

    public void add(T content) {
        total = total.plus(content.getReactions());
    }

    public Reactions getTotal() {
        return new Reactions(total);
    }

    public <U extends BaseContent> Reactions totalWith(ContentStats<U> other) {
        return total.plus(other.getTotal());
    }
}
