package questao21;

public class Produto {
    private String nome;
    private double preco;

    public Produto(String nome, double preco) {
        this.nome = nome;
        this.preco = preco;
    }

    public Produto(String nome) {
        this(nome, 0);
    }

    public void exibir() {
        System.out.println(this.nome + " - R$ " + this.preco);
    }
}