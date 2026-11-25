package questao9;

import java.util.ArrayList;
import java.util.List;
import java.util.Collections;

public class Estoque {
    private int quantidade = 0;
    private ArrayList<String> historico = new ArrayList<>();

    public Estoque() {}

    public int getQuantidade() {
        return this.quantidade;
    }

    public List<String> getHistorico() {
        return Collections.unmodifiableList(new ArrayList<>(this.historico));
    }

    public void entrada(int valor) {
        if (valor <= 0) {
            throw new IllegalArgumentException("O valor de entrada deve ser maior que 0.");
        }

        this.quantidade += valor;
        historico.add("ENTRADA " + valor);
    }

    public void saida(int valor) {
        if (valor <= 0) {
            throw new IllegalArgumentException("O valor de saida deve ser maior que 0.");
        }

        if (this.quantidade - valor < 0) {
            throw new IllegalArgumentException("O valor de saida deve ser menor ou igual à 'quantidade' em estoque.");
        }

        this.quantidade -= valor;
        historico.add("SAIDA " + valor);
    }
}
