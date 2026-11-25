package questao10;

import java.util.ArrayList;
import java.util.List;
import java.util.Collections;

public class Pedido {
    private final String codigo; 
    private final ArrayList<Item> listaItens = new ArrayList<>();
    private boolean fechado = false;

    public Pedido(String codigo) {
        if (codigo == null || codigo.isBlank()) {
            throw new IllegalArgumentException("'codigo' não deve ser vazio.");
        }
        this.codigo = codigo;
    }

    public String getCodigo() {
        return this.codigo;
    }

    public void adicionarItem(Item item) {
        if (this.fechado) {
            throw new IllegalStateException("O pedido está fechado.");
        }

        if (item == null) {
            throw new IllegalStateException("'item' não deve ser 'null'.");
        }
    
        this.listaItens.add(item);
    }

    public void fechar() {
        if (this.listaItens.isEmpty()) {
            throw new IllegalArgumentException("O pedido não deve estar vazio.");
        }
        this.fechado = true;
    }

    public double getTotal() {
        double total = 0;

        for (Item item : this.listaItens) {
            total += item.quantidade() * item.precoUnitario();
        }

        return total;
    }

    public List<Item> getItens() {
        return Collections.unmodifiableList(new ArrayList<>(this.listaItens));
    }

}
