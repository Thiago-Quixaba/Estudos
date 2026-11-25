package questao8;

import java.util.HashSet;
import java.util.Set;

public class Main {
    public static void main(String[] args) {
        Cpf a = new Cpf("12345678901");
        Cpf b = new Cpf("12345678901");
        System.out.println(a == b); // false
        System.out.println(a.equals(b)); // true
        Set<Cpf> set = new HashSet<>();
        set.add(a); set.add(b);
        System.out.println(set.size()); // 1
        System.out.println(a); // 123.456.789-01
    }
}
