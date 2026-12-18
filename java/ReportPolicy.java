package socialnetwork;

public interface ReportPolicy {
    boolean shouldHide(int reportsCount);

    String getName();
}
