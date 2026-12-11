package socialnetwork;

public class Main {
    public static void main(String[] args) {
        System.out.println("===== 1. Порядок конструкторов: сначала база, затем наследник =====");
        Comment comment = new Comment("anna", "Первый!");
        comment.inspect();
        System.out.println();

        System.out.println("===== 2. Поверхностная и глубокая копия =====");
        Comment original = new Comment("masha", "Классный пост");
        System.out.println("--- поверхностная копия (общие реакции):");
        Comment shallow = new Comment(original, CopyMode.SHALLOW);
        shallow.addLike();
        System.out.println("Лайк поставлен через копию. Оригинал и копия:");
        original.inspect();
        shallow.inspect();
        System.out.println("--- глубокая копия (свои реакции):");
        Comment deep = new Comment(original);
        deep.addLike();
        System.out.println("Лайк поставлен через глубокую копию. Оригинал и копия:");
        original.inspect();
        deep.inspect();
        System.out.println();

        System.out.println("===== 3. Массив BaseContent, @Override, copy() =====");
        Post first = new Post("ivan", "Хей это первая запись");
        first.addComment("anna", "Первый!");
        first.addComment("boris", "Второй");

        BaseContent[] contents = new BaseContent[3];
        contents[0] = first;
        contents[1] = new Comment("masha", "Классный пост");
        contents[2] = new Post("petr", "Второй пост");

        System.out.println("--- inspect() через ссылку на базовый класс:");
        for (BaseContent item : contents) {
            item.inspect();
        }

        System.out.println("--- describe(): у поста дополняет базовый (super.describe()), у комментария заменяет:");
        for (BaseContent item : contents) {
            System.out.println(item.describe());
        }

        System.out.println("--- copy() записи с комментариями:");
        BaseContent twin = contents[0].copy();
        twin.addLike();
        System.out.println("Лайк поставлен копии. Оригинал и копия:");
        contents[0].inspect();
        twin.inspect();
        System.out.println();

        System.out.println("===== 4. equals и hashCode =====");
        System.out.println("copy.equals(original): " + twin.equals(contents[0]));
        System.out.println("copy == original: " + (twin == contents[0]));
        System.out.println("hashCode совпадают: " + (twin.hashCode() == contents[0].hashCode()));
        System.out.println("запись.equals(комментарий): " + contents[0].equals(contents[1]));
        System.out.println();

        System.out.println("===== 5. Строки, static, this =====");
        System.out.println("Есть слово «первая»: " + contents[0].containsWord("первая"));
        System.out.println("Есть слово «вторая»: " + contents[0].containsWord("вторая"));
        System.out.println("preview(2): " + contents[0].preview(2));
        System.out.println("Один автор у записей 0 и 1: " + contents[0].sameAuthor(contents[1]));
        System.out.println("Создано публикаций (static): " + BaseContent.getCreatedCount());
        System.out.println();

        System.out.println("===== 6. Иерархия и User (агрегация) =====");
        User ivan = new User("ivan34");
        ivan.changeBio("люблю запах напалма по утрам");
        ivan.addPost(first);
        ivan.showFeed();
    }
}
