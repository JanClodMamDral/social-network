package socialnetwork;

public class Reactions implements Comparable<Reactions> {
    private int likesCount;

    public Reactions() {
    }

    public Reactions(Reactions other) {
        this.likesCount = other.likesCount;
    }

    public void addLike() {
        likesCount = Math.incrementExact(likesCount);
    }

    public int getLikesCount() {
        return likesCount;
    }

    public Reactions plus(Reactions other) {
        Reactions result = new Reactions();
        result.likesCount = Math.addExact(likesCount, other.likesCount);
        return result;
    }

    public Reactions times(int factor) {
        if (factor < 0) {
            throw new IllegalArgumentException("множитель не может быть отрицательным");
        }
        Reactions result = new Reactions();
        result.likesCount = Math.multiplyExact(likesCount, factor);
        return result;
    }

    @Override
    public int compareTo(Reactions other) {
        return Integer.compare(likesCount, other.likesCount);
    }

    @Override
    public boolean equals(Object other) {
        return other instanceof Reactions reactions && likesCount == reactions.likesCount;
    }

    @Override
    public int hashCode() {
        return Integer.hashCode(likesCount);
    }

    @Override
    public String toString() {
        return "лайков: " + likesCount;
    }
}
