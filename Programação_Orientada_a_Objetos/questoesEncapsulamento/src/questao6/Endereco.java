package questao6;

public record Endereco(String rua, String cidade, String cep) {

    public Endereco {
        if (rua == null || rua.isBlank()) {
            throw new IllegalArgumentException("'rua' não pode ser vazia.");
        }

        if (cidade == null || cidade.isBlank()) {
            throw new IllegalArgumentException("'cidade' não pode ser vazia.");
        }

        if (cep == null || !cep.matches("[0-9]{8}")) {
            throw new IllegalArgumentException("'cep' deve possuir exatamente 8 dígitos numéricos.");
        }
    }

    public String cepFormatado() {
        return this.cep.substring(0, 5) + "-" + this.cep.substring(5);
    }
}