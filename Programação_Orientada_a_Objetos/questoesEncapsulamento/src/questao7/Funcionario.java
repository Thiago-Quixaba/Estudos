package questao7;

public class Funcionario {
    private final String id;
    private String nome;
    private double salario;

    private static int proximoId = 1;

    public Funcionario(String nome, double salario) {
        if (nome == null || nome.isBlank()) {
            throw new IllegalArgumentException("Nome inválido.");
        }

        if (salario <= 0) {
            throw new IllegalArgumentException("Salário deve ser maior que zero.");
        }

        this.id = String.format("F%03d", proximoId);
        proximoId++;

        this.nome = nome;
        this.salario = salario;
    }

    public void aumentar(double percentual) {
        if (percentual <= 0 || percentual > 100) {
            throw new IllegalArgumentException("Percentual deve estar entre 0 e 100.");
        }

        this.salario += this.salario * (percentual / 100);
    }

    public String getId() {
        return this.id;
    }

    public String getNome() {
        return this.nome;
    }

    public double getSalario() {
        return this.salario;
    }
}