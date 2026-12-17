package socialnetwork;

public class EmptyTextException extends SocialNetworkException {
    public EmptyTextException(String subject) {
        super(subject + " не может быть пустым");
    }
}
