import java.util.Scanner;

public class ArvoreBicolor {
    static class No {
        int valor;
        boolean cor;
        No esq, dir;

        No(int valor, boolean cor) {
            this.valor = valor;
            this.cor = cor;
        }
    }

    static class Arvore {
        private No raiz;

        boolean pesquisar(int valor) {
            No i = raiz;
            while (i != null && valor != i.valor) {
                i = valor < i.valor ? i.esq : i.dir;
            }
            return i != null;
        }

        void inserir(int valor) {
            if (raiz == null) {
                raiz = new No(valor, false);
            } else if (!pesquisar(valor)) {
                inserir(valor, null, null, null, raiz);
            }
        }

        private void inserir(int valor, No bisavo, No avo, No pai, No i) {
            if (i == null) {
                i = new No(valor, true);
                if (valor < pai.valor) {
                    pai.esq = i;
                } else {
                    pai.dir = i;
                }
                if (pai.cor) {
                    balancear(bisavo, avo, pai, i);
                }
                return;
            }

            if (i.esq != null && i.dir != null && i.esq.cor && i.dir.cor) {
                i.cor = i != raiz;
                i.esq.cor = i.dir.cor = false;
                if (pai != null && pai.cor) {
                    balancear(bisavo, avo, pai, i);
                }
            }
            if (valor < i.valor) {
                inserir(valor, avo, pai, i, i.esq);
            } else {
                inserir(valor, avo, pai, i, i.dir);
            }
        }

        private No rotacaoEsq(No i) {
            No filho = i.dir;
            i.dir = filho.esq;
            filho.esq = i;
            return filho;
        }

        private No rotacaoDir(No i) {
            No filho = i.esq;
            i.esq = filho.dir;
            filho.dir = i;
            return filho;
        }

        private No rotacaoDirEsq(No i) {
            i.dir = rotacaoDir(i.dir);
            return rotacaoEsq(i);
        }

        private No rotacaoEsqDir(No i) {
            i.esq = rotacaoEsq(i.esq);
            return rotacaoDir(i);
        }

        private void balancear(No bisavo, No avo, No pai, No i) {
            if (pai.valor > avo.valor) {
                avo = i.valor > pai.valor ? rotacaoEsq(avo) : rotacaoDirEsq(avo);
            } else {
                avo = i.valor < pai.valor ? rotacaoDir(avo) : rotacaoEsqDir(avo);
            }
            if (bisavo == null) {
                raiz = avo;
            } else if (avo.valor < bisavo.valor) {
                bisavo.esq = avo;
            } else {
                bisavo.dir = avo;
            }
            avo.cor = false;
            avo.esq.cor = avo.dir.cor = true;
        }

        int altura() {
            return altura(raiz);
        }

        private int altura(No i) {
            if (i == null) {
                return -1;
            }
            int esq = altura(i.esq);
            int dir = altura(i.dir);
            return 1 + (esq > dir ? esq : dir);
        }

        int contarNos() {
            return contarNos(raiz);
        }

        private int contarNos(No i) {
            if (i == null) return 0;
            return 1 + contarNos(i.esq) + contarNos(i.dir);
        }

        int contarFolhas() {
            return contarFolhas(raiz);
        }

        private int contarFolhas(No i) {
            if (i == null) return 0;
            if (i.esq == null && i.dir == null) return 1;
            return contarFolhas(i.esq) + contarFolhas(i.dir);
        }

        int contarColoridos() {
            return contarColoridos(raiz);
        }

        private int contarColoridos(No i) {
            if (i == null) return 0;
            return (i.cor ? 1 : 0) + contarColoridos(i.esq) + contarColoridos(i.dir);
        }

        boolean isVazia() {
            return raiz == null;
        }

        Integer menor() {
            No i = raiz;
            if (i == null) return null;
            while (i.esq != null) i = i.esq;
            return i.valor;
        }

        Integer maior() {
            No i = raiz;
            if (i == null) return null;
            while (i.dir != null) i = i.dir;
            return i.valor;
        }

        // Busca a maior chave estritamente menor que valor.
        Integer antecessor(int valor) {
            No i = raiz;
            No candidato = null;
            while (i != null) {
                if (i.valor < valor) {
                    candidato = i;
                    i = i.dir;
                } else {
                    i = i.esq;
                }
            }
            return candidato == null ? null : candidato.valor;
        }

        // Busca a menor chave estritamente maior que valor.
        Integer sucessor(int valor) {
            No i = raiz;
            No candidato = null;
            while (i != null) {
                if (i.valor > valor) {
                    candidato = i;
                    i = i.esq;
                } else {
                    i = i.dir;
                }
            }
            return candidato == null ? null : candidato.valor;
        }

        int nivel(int valor) {
            int nivel = 0;
            No i = raiz;
            while (i != null && i.valor != valor) {
                i = valor < i.valor ? i.esq : i.dir;
                nivel++;
            }
            return i == null ? -1 : nivel;
        }

        // Conta os nós sem cor da raiz até uma folha nula, sem contar a folha nula.
        // Retorna -1 se os caminhos tiverem contagens diferentes ou cores inválidas.
        int alturaPreta() {
            if (raiz != null && raiz.cor) return -1;
            return alturaPreta(raiz);
        }

        private int alturaPreta(No i) {
            if (i == null) return 0;
            if (i.cor && ((i.esq != null && i.esq.cor) || (i.dir != null && i.dir.cor))) {
                return -1;
            }
            int esq = alturaPreta(i.esq);
            int dir = alturaPreta(i.dir);
            if (esq < 0 || esq != dir) return -1;
            return esq + (i.cor ? 0 : 1);
        }

        boolean isBicolorValida() {
            return alturaPreta() >= 0 && emOrdem(raiz, Long.MIN_VALUE, Long.MAX_VALUE);
        }

        private boolean emOrdem(No i, long minimo, long maximo) {
            return i == null || (i.valor > minimo && i.valor < maximo
                && emOrdem(i.esq, minimo, i.valor) && emOrdem(i.dir, i.valor, maximo));
        }

        String caminharPorNivel() {
            if (isVazia()) return "";

            No[] fila = new No[contarNos()];
            int inicio = 0;
            int fim = 0;
            fila[fim++] = raiz;
            String saida = "";

            while (inicio < fim) {
                No i = fila[inicio++];
                saida = juntar(saida, formatar(i));
                if (i.esq != null) fila[fim++] = i.esq;
                if (i.dir != null) fila[fim++] = i.dir;
            }
            return saida;
        }

        private String juntar(String a, String b) {
            if (a.length() == 0) return b;
            if (b.length() == 0) return a;
            return a + " " + b;
        }

        private String formatar(No i) {
            return i.valor + "(cor=" + (i.cor ? 1 : 0) + ")";
        }

        String caminharPre() {
            return caminharPre(raiz);
        }

        private String caminharPre(No i) {
            if (i == null) return "";
            return juntar(formatar(i), juntar(caminharPre(i.esq), caminharPre(i.dir)));
        }

        String caminharCentral() {
            return caminharCentral(raiz);
        }

        private String caminharCentral(No i) {
            if (i == null) return "";
            return juntar(juntar(caminharCentral(i.esq), formatar(i)), caminharCentral(i.dir));
        }

        String caminharPos() {
            return caminharPos(raiz);
        }

        private String caminharPos(No i) {
            if (i == null) return "";
            return juntar(juntar(caminharPos(i.esq), caminharPos(i.dir)), formatar(i));
        }
    }

    public static void main(String[] args) {
        Scanner entrada = new Scanner(System.in);
        boolean estudo = args.length > 0 && args[0].equals("estudo");
        while (entrada.hasNext()) { // Continua enquanto a entrada não chegou ao EOF.
            int n = entrada.nextInt();
            Arvore arvore = new Arvore();
            for (int i = 0; i < n; i++) {
                arvore.inserir(entrada.nextInt());
            }
            System.out.println(arvore.caminharCentral());
            if (estudo) {
                System.out.println("Pre-ordem: " + arvore.caminharPre());
                System.out.println("Pos-ordem: " + arvore.caminharPos());
                System.out.println("Por nivel: " + arvore.caminharPorNivel());
                System.out.println("Altura: " + arvore.altura());
                System.out.println("Altura preta: " + arvore.alturaPreta());
                System.out.println("Nos: " + arvore.contarNos());
                System.out.println("Folhas: " + arvore.contarFolhas());
                System.out.println("Coloridos: " + arvore.contarColoridos());
                System.out.println("Menor: " + arvore.menor());
                System.out.println("Maior: " + arvore.maior());
                System.out.println("Bicolor valida: " + arvore.isBicolorValida());
                while (entrada.hasNextInt()) {
                    System.out.println(arvore.pesquisar(entrada.nextInt()) ? "Sim" : "Nao");
                }
                break;
            }
        }
        entrada.close();
    }
}
