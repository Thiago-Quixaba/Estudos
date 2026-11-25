package questao10;

public class Main {
    public static void main(String[] args) {
        Pedido p = new Pedido("P1");
        p.adicionarItem(new Item("Caderno", 2, 18.90));
        p.adicionarItem(new Item("Caneta", 5, 3.50));
        System.out.println(p.getTotal()); // 55.3
        p.fechar();
        try { p.adicionarItem(new Item("Lápis", 1, 1.0)); }
        catch (IllegalStateException e) { System.out.println("pedido fechado"); }
    }
}
