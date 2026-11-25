package questao6;

public class Main {
    public static void main(String[] args) {
        Endereco e = new Endereco("Rua A", "Paulistana", "64750000");
        System.out.println(e.cepFormatado()); // 64750-000
        System.out.println(e.equals(new Endereco("Rua A", "Paulistana", "64750000"))); // true
        new Endereco("Rua A", "Paulistana", "123"); // lança exceção
    }
}
