package socialnetwork;

public class NoSuchCommentException extends SocialNetworkException {
    public NoSuchCommentException(int index) {
        super("комментария с номером " + index + " не существует");
    }
}
