package questao2;

public class Termometro {
    private double temperatura = 20;

    public double getTemperatura() {
        return temperatura;
    }

    public void aquecer(double graus) {
        if (graus <= 0) {
            throw new IllegalArgumentException("O valor do aquecimento deve ser maior que 0");
        }
        if (temperatura + graus >= 150) {
            throw new IllegalArgumentException("A temperatura deve ficar abaixo de 150.");
        }
        temperatura += graus;
    }

    public void resfriar(double graus) {
        if (graus <= 0) {
            throw new IllegalArgumentException("O valor do aquecimento deve ser maior que 0");
        }
        if (temperatura - graus <= -50) {
            throw new IllegalArgumentException("A temperatura deve ficar abaixo de 150.");
        }
        temperatura += graus;
    }
}
