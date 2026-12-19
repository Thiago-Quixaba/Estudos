package questao20;

public class Teste {
    public static void main(String[] args) {
        Calculadora c = new Calculadora();

        System.out.println(c.somar(2, 3));
        System.out.println(c.somar(2, 3, 4));
        System.out.println(c.somar(1.5, 2.5));
    }
}