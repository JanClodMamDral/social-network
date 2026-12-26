package socialnetwork;

import java.util.ArrayList;
import java.util.List;

public class User {
    private final String username;
    private String bio = "";
    private final List<Post> posts = new ArrayList<>();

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
        posts.add(post);
    }

    public void showFeed() {
        System.out.println("---Лента пользователя " + username + "---");
        System.out.println("О себе: " + bio);
        posts.forEach(Post::inspect);
    }
}
