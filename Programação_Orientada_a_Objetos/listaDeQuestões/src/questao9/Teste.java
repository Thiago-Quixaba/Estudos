package questao9;

public class Teste {
    public static void main(String[] args) {
        Carro c = new Carro();

        c.marca = "Fiat";
        c.ano = 2020;
        c.portas = 4;

        c.exibir();
        c.mostrarPortas();
    }
}