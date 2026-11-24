package questao1;

public class Livro {
    private String titulo;
    private int qtd_paginas;
    private static int qtd_livros = 0;

    public Livro(String titulo, int qtd_paginas) {
        if (titulo == null) {
            throw new IllegalArgumentException("'titulo' não deve ser 'null.'");
        }
        if (titulo.isBlank()) {
            throw new IllegalArgumentException("'titulo' não deve estar vazio.");
        }
        if (qtd_paginas <= 0) {
            throw new IllegalArgumentException("'qtd_paginas deve ser maior que 0.");
        }

        this.titulo = titulo;
        this.qtd_paginas = qtd_paginas;
        qtd_livros++;
    }

    public String getTitulo() {
        return this.titulo;
    }

    public int getQuantidadePaginas() {
        return this.qtd_paginas;
    }

    public static int getTotalLivros() {
        return qtd_livros;
    }
}
