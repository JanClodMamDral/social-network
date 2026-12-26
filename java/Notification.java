package socialnetwork;

public sealed interface Notification
        permits Notification.LikeNotice, Notification.ReplyNotice, Notification.ReportNotice {
    record LikeNotice(int postId, String user) implements Notification {}
    record ReplyNotice(int postId, String author, String text) implements Notification {}
    record ReportNotice(int contentId, String reason) implements Notification {}

    static void print(Notification notification) {
        String message = switch (notification) {
            case LikeNotice like -> "[Лайк] " + like.user() + " оценил запись #" + like.postId();
            case ReplyNotice reply -> "[Ответ к #" + reply.postId() + "] " + reply.author()
                    + ": " + reply.text();
            case ReportNotice report -> "[Жалоба на #" + report.contentId() + "] " + report.reason();
        };
        System.out.println(message);
    }
}
