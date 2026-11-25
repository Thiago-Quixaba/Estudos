package questao8;

public class Cpf {
    private final String numero;

    public Cpf(String numero) {
        if (numero == null || !numero.matches("[0-9]{11}")) {
            throw new IllegalArgumentException("CPF deve possuir exatamente 11 dígitos numéricos.");
        }

        this.numero = numero;
    }

    @Override
    public boolean equals(Object obj) {
        if (this == obj) {
            return true;
        }

        if (!(obj instanceof Cpf)) {
            return false;
        }

        Cpf outro = (Cpf) obj;

        return this.numero.equals(outro.numero);
    }

    @Override
    public int hashCode() {
        return this.numero.hashCode();
    }

    @Override
    public String toString() {
        return String.format("%s.%s.%s-%s", this.numero.substring(0, 3), this.numero.substring(3, 6), this.numero.substring(6, 9), this.numero.substring(9));
    }
}