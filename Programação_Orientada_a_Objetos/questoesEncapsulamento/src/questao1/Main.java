package questao1;

public class Main {
    public static void main(String[] args) {
        new Livro("Java", 300);
        new Livro("POO", 200);
        try {
            new Livro("", 10); 
        } catch (IllegalArgumentException e) {
            System.out.println("recusado");
        }
        System.out.println(Livro.getTotalLivros());
    }

}