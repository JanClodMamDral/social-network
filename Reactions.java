package socialnetwork;

public class Reactions {
    private int likesCount;

    public Reactions() {
    }

    public Reactions(Reactions other) {
        this.likesCount = other.likesCount;
    }

    public void addLike() {
        likesCount++;
    }

    public int getLikesCount() {
        return likesCount;
    }
}
