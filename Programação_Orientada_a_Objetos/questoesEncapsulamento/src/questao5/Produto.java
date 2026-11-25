package questao5;

public class Produto {
    private String nome;
    private double preco;
    private int estoque; // começa em 0 (valor padrão)

    public Produto(String nome, double preco) {
        validarNome(nome);
        validarPreco(preco);
        this.nome = nome;
        this.preco = preco;
    }

    public String getNome() { 
        return nome;
    }

    public double getPreco() { 
        return preco; 
    }

    public int getEstoque() { 
        return estoque; 
    }

    public void saida(int quantidade) {
        if (quantidade <= 0 || quantidade > estoque) {
            throw new IllegalArgumentException("Quantidade inválida para saída");
        }
        estoque -= quantidade;
    }

    private void validarPreco(double preco) {
        if (preco < 0) {
            throw new IllegalArgumentException("Preço não pode ser negativo");
        }
    }

        private void validarNome(String nome) {
        if (nome == null || nome.isBlank()) {
            throw new IllegalArgumentException("O Nome não pode ser vazio");
        }
    }
}