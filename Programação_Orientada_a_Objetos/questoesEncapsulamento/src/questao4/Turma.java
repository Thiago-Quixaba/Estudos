package questao4;

import java.util.ArrayList;
import java.util.Collections;
import java.util.List;

public class Turma {
    public  String nome;
    private int capacidade;
    private ArrayList<String> alunos;

    public Turma(String nome, int capacidade) {
        if (nome == null || nome.isBlank()) {
            throw new IllegalArgumentException("Nome inválido.");
        }

        if (capacidade <= 0) {
            throw new IllegalArgumentException("Capacidade inválida.");
        }

        this.nome = nome;
        this.capacidade = capacidade;
        this.alunos = new ArrayList<>();
    }

    public boolean matricular(String nome) {
        if (nome == null || nome.isBlank()) {
            return false;
        }

        if (this.alunos.size() >= this.capacidade || this.alunos.contains(nome)) {
            return false;
        }

        this.alunos.add(nome);
        return true;
    }

    public List<String> getAlunos() {
        return Collections.unmodifiableList(new ArrayList<>(this.alunos));
    }
}