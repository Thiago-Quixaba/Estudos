package questao3;

public class Main {
    public static void main(String[] args) {
        ContaBancaria c = new ContaBancaria("0001", "Ana");
        c.depositar(5000);
        System.out.println(c.sacar(800)); // true
        System.out.println(c.sacar(1200)); // false (limite)
        System.out.println(c.sacar(9999)); // false (saldo)
        System.out.println(c.getSaldo()); // 4200.0
    }
}
