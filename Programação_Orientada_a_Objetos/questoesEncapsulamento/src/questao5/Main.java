package questao5;

public class Main {
    public static void main(String[] args) {
        Carrinho c = new Carrinho();
        Produto caneta = new Produto("Caneta", 3.50);
        c.adicionar(new Produto("Caderno", 18.90));
        c.adicionar(caneta);
        System.out.println(c.getTotal()); // 22.4
        System.out.println(c.remover(caneta)); // true
        System.out.println(c.getTotal()); // 18.9
    }
}
