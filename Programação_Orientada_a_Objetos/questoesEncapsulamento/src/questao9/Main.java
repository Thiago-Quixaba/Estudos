package questao9;

public class Main {
    public static void main(String[] args) {
        Estoque e = new Estoque();
        e.entrada(10);
        e.saida(3);
        try {
            e.saida(50);
        } catch (IllegalArgumentException ex) { 
            
        }
        System.out.println(e.getQuantidade()); // 7
        System.out.println(e.getHistorico()); // [ENTRADA 10, SAIDA 3]
    }
}
