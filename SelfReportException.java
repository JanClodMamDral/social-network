package socialnetwork;

public class SelfReportException extends SocialNetworkException {
    public SelfReportException(String reporter) {
        super("нельзя пожаловаться на самого себя: " + reporter);
    }
}
