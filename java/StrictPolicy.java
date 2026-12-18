package socialnetwork;

public final class StrictPolicy implements ReportPolicy {
    private static final int THRESHOLD = 1;

    @Override
    public boolean shouldHide(int reportsCount) {
        return reportsCount >= THRESHOLD;
    }

    @Override
    public String getName() {
        return "строгое: скрыть после 1 жалобы";
    }
}
