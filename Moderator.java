package socialnetwork;

public class Moderator {
    private final String name;
    private ReportPolicy policy;
    private int processedCount;

    public Moderator(String name, ReportPolicy policy) {
        if (policy == null) {
            throw new IllegalArgumentException("правило модерации не задано");
        }
        this.name = name;
        this.policy = policy;
        System.out.println("[Moderator] создан: " + name + ", правило: " + policy.getName());
    }

    public void setPolicy(ReportPolicy policy) {
        if (policy == null) {
            throw new IllegalArgumentException("правило модерации не задано");
        }
        this.policy = policy;
        System.out.println("[Moderator] " + name + ": правило заменено на «" + policy.getName() + "»");
    }

    public void handleComplaint(Reportable target, String reporter, String reason) {
        try {
            target.report(reporter, reason);
            review(target);
        } catch (SelfReportException e) {
            System.out.println("[Moderator] жалоба отклонена: " + e.getMessage());
        } finally {
            processedCount++;
            System.out.println("[Moderator] finally: обработано жалоб " + processedCount);
        }
    }

    public boolean review(Reportable target) {
        int reports = target.getReportsCount();
        boolean hide = policy.shouldHide(reports);
        System.out.println("[Moderator] " + name + " (" + policy.getName() + "): жалоб " + reports
                + " -> " + (hide ? "скрыть" : "оставить"));
        return hide;
    }
}
