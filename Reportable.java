package socialnetwork;

public interface Reportable {
    void report(String reporter, String reason);

    int getReportsCount();
}
