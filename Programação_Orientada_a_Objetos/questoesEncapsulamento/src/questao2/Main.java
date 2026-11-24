package questao2;

public class Main {
    public static void main(String[] args) {
        Termometro t = new Termometro();
        t.aquecer(100);
        System.out.println(t.getTemperatura()); 
        try {
            t.aquecer(50);
        } catch (IllegalArgumentException e) {

        }
        System.out.println(t.getTemperatura()); 
    }
}
