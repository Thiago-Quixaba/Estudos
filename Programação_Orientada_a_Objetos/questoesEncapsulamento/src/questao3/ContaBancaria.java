package questao3;

public class ContaBancaria {
    private final String titular;
    private final String numero;
    private double saldo = 0;
    public static final double LIMITE_SAQUE = 1000;

    public ContaBancaria(String titular, String numero) {
        this.titular = titular;
        this.numero = numero;
    }

    public String getTitular() {
        return this.titular;
    }

    public String getNumero() {
        return this.numero;
    } 

    public double getSaldo() {
        return this.saldo;
    } 

    public boolean depositar(double valor) {
        if (valor > 0) {
            this.saldo += valor;
            return true;
        }
        return false;
    }

    public boolean sacar(double valor) {
        if (valor > 0 && valor <= LIMITE_SAQUE) {
            this.saldo -= valor;
            return true;
        }
        return false;
    }
}
