package questao4;

public class Main {
    public static void main(String[] args) {
        Turma t = new Turma("POO", 2);
        System.out.println(t.matricular("Ana")); // true
        System.out.println(t.matricular("Ana")); // false
        System.out.println(t.matricular("Bia")); // true
        System.out.println(t.matricular("Caio")); // false
        try { 
            t.getAlunos().add("Davi"); 
        } catch (UnsupportedOperationException e) {
            System.out.println("protegido"); 
        }
        System.out.println(t.getAlunos()); // [Ana, Bia]
    }
}
