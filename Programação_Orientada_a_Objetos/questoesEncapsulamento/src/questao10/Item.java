package questao10;

public record Item(String produto, int quantidade, double precoUnitario) {
    public Item{
        if (produto == null || produto.isBlank()) {
            throw new IllegalArgumentException("'produto' não pode ser vazia.");
        }
        if (quantidade < 0) {
            throw new IllegalArgumentException("'quantidade' não pode ser menor que 0.");
        }
        if (precoUnitario < 0) {
            throw new IllegalArgumentException("'preco' não pode ser menor que 0.");
        }
    }
}
