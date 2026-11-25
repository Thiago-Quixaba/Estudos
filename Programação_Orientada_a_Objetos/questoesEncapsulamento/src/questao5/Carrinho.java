package questao5;

import java.util.ArrayList;
import java.util.Collections;
import java.util.List;

public class Carrinho {
    private ArrayList<Produto> itens;

    public Carrinho() {
        this.itens = new ArrayList<>();
    }

    public void adicionar(Produto produto) {
        if (produto == null) {
            throw new IllegalArgumentException("Produto não pode ser null.");
        }

        this.itens.add(produto);
    }

    public boolean remover(Produto produto) {
        return this.itens.remove(produto);
    }

    public double getTotal() {
        double total = 0;

        for (Produto produto : this.itens) {
            total += produto.getPreco();
        }

        return total;
    }

    public List<Produto> getItens() {
        return Collections.unmodifiableList(new ArrayList<>(this.itens));
    }
}