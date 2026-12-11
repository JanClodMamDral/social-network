package socialnetwork;

public final class StandardPolicy implements ReportPolicy {
    private static final int THRESHOLD = 3;

    @Override
    public boolean shouldHide(int reportsCount) {
        return reportsCount >= THRESHOLD;
    }

    @Override
    public String getName() {
        return "обычное: скрыть после 3 жалоб";
    }
}
