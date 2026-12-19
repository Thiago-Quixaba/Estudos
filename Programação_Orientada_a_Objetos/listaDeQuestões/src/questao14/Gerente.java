package questao14;

public class Gerente extends Funcionario {
    private String departamento;

    public Gerente(String nome, double salario, String departamento) {
        super(nome, salario);
        this.departamento = departamento;
    }

    public void gerenciar() {
        System.out.println(this.nome + " gerencia " + this.departamento);
    }
}