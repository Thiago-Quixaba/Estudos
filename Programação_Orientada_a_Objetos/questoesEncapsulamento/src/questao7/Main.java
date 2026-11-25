package questao7;

public class Main {
    public static void main(String[] args) {
        Funcionario a = new Funcionario("Ana", 2000);
        try { 
            new Funcionario("", 1000); 
        } catch (IllegalArgumentException e) { 
            
        }
        Funcionario b = new Funcionario("Bruno", 3000);
        System.out.println(a.getId() + " " + b.getId()); // F001 F002
        a.aumentar(10);
        System.out.println(a.getSalario()); // 2200.0
    }
}
