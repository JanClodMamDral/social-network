package socialnetwork;

public class User {
    private final String username;
    private String bio = "";
    private Post[] posts = new Post[4];
    private int postsCount;

    public User(String username) {
        if (username == null || username.isBlank()) {
            throw new EmptyTextException("имя пользователя");
        }
        this.username = username;
    }

    public void changeBio(String bio) {
        this.bio = bio;
    }

    public void addPost(Post post) {
        if (post == null) {
            throw new IllegalArgumentException("нельзя добавить пустую ссылку вместо записи");
        }
        if (postsCount == posts.length) {
            Post[] bigger = new Post[posts.length * 2];
            for (int i = 0; i < postsCount; i++) {
                bigger[i] = posts[i];
            }
            posts = bigger;
        }
        posts[postsCount] = post;
        postsCount++;
    }

    public void showFeed() {
        System.out.println("---Лента пользователя " + username + "---");
        System.out.println("О себе: " + bio);
        for (int i = 0; i < postsCount; i++) {
            posts[i].inspect();
        }
    }
}
