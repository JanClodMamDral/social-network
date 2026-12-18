package socialnetwork;

import java.util.function.Function;

public class Moderator {
    private final String name;
    private Function<Integer, Boolean> policy;
    private int processedCount;

    public Moderator(String name, Function<Integer, Boolean> policy) {
        if (policy == null) {
            throw new IllegalArgumentException("правило модерации не задано");
        }
        this.name = name;
        this.policy = policy;
        System.out.println("[Moderator] создан: " + name);
    }

    public void setPolicy(Function<Integer, Boolean> policy) {
        if (policy == null) {
            throw new IllegalArgumentException("правило модерации не задано");
        }
        this.policy = policy;
        System.out.println("[Moderator] " + name + ": правило заменено");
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
        boolean hide = policy.apply(reports);
        System.out.println("[Moderator] " + name + ": жалоб " + reports
                + " -> " + (hide ? "скрыть" : "оставить"));
        return hide;
    }
}
