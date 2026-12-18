package socialnetwork;

public final class Statistics {
    private Statistics() {
    }

    public static <T extends Number> double likeRate(T likes, T views) {
        if (views.doubleValue() <= 0 || likes.doubleValue() < 0) {
            throw new IllegalArgumentException("некорректное число лайков или просмотров");
        }
        return 100.0 * likes.doubleValue() / views.doubleValue();
    }
}
