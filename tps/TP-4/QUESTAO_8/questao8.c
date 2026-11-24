#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
typedef struct {
    int ano;
    int mes;
    int dia;
} Data; // struct data 
Data parseData(char* str){
    Data d;
    sscanf(str, "%d-%d-%d", &d.ano, &d.mes, &d.dia); // parse a string no formato ano mes dia para a struct Data
    return d;
}
void formatData(Data d, char* buffer){
    sprintf(buffer, "%02d/%02d/%04d", d.dia, d.mes, d.ano); // formata a struct Data para uma string no formato dia mes ano
}
typedef struct {
    int id;
    char marca[5000]; 
    char modelo[5000];
    int ano;
    char categoria[5000]; 
    char combustivel[3][5000]; // array para armazenar até 3 tipos de combustíveis embora um carro so pode ter 2 no máximo
    int cilindros;
    double cilindrada;
    int qtdCombustivel; // colocando aqui a qtd de combustivel porque precisamos saber quantos combustiveis foram lidos
    char transmissao[5000];
    char tracao[5000]; 
    double consumoCidade;
    double consumoEstrada;
    double co2;
    bool turbo;
    Data dataRegistro;
} Veiculo;
Veiculo parseVeiculo(char* str){
    Veiculo v;
    v.qtdCombustivel = 0; // inicializa a quantidade de combustíveis lidos como 0
    char copia[5000]; // cria uma cópia da string de entrada para manipulação segura
    sprintf(copia, "%s", str); // copia a string de entrada para a variável copia
    int len = 0;
    while(copia[len] != '\0') {
        len++; // conta o número de caracteres na string copia
    }
    while(len > 0 && (copia[len-1] == '\n' || copia[len-1] == '\r')) {
        copia[len-1] = '\0';
        len--;
    } // remove possíveis caracteres de nova linha ou retorno de carro do final da string copia
    char* token = strtok(copia, ","); // inicia a tokenização da string copia usando vírgula como delimitador
    v.id = atoi(token); // converte o token para inteiro e atribui ao id do veículo
    token = strtok(NULL, ",");
    sprintf(v.marca, "%s", token); // copia o token para o campo marca do veículo
    token = strtok(NULL, ",");
    sprintf(v.modelo, "%s", token); // copia o token para o campo modelo do veículo
    token = strtok(NULL, ",");
    v.ano = atoi(token); // converte o token para inteiro e atribui ao ano do veículo
    token = strtok(NULL, ",");
    sprintf(v.categoria, "%s", token); // copia o token para o campo categoria do veículo
    token = strtok(NULL, ",");
    char combustivelBruto[5000]; // cria uma string para armazenar os combustíveis brutos separados por ;
    sprintf(combustivelBruto, "%s", token); // copia o token para a string combustivelBruto
    int inicio = 0;
    int i = 0;
    while(combustivelBruto[i] != '\0'){ // percorre a string combustivelBruto
        if(combustivelBruto[i] == ';'){ // verifica se o caractere atual é ;
            combustivelBruto[i] = '\0'; // substitui ; por \0 para terminar a string
            sprintf(v.combustivel[v.qtdCombustivel], "%s", combustivelBruto + inicio); // copia o combustível para o array de combustíveis do veículo
            v.qtdCombustivel++; // incrementa a quantidade de combustíveis lidos
            inicio = i + 1; // atualiza o início do próximo combustível
        }
        i++;
    }
    sprintf(v.combustivel[v.qtdCombustivel], "%s", combustivelBruto + inicio); // copia o último combustível
    v.qtdCombustivel++; // incrementa a quantidade de combustíveis lidos 
    token = strtok(NULL, ","); // obtém o próximo token da string de entrada    
    v.cilindros = atoi(token); // converte o token para inteiro e atribui ao número de cilindros do veículo
    token = strtok(NULL, ",");
    v.cilindrada = atof(token); // converte o token para float e atribui à cilindrada do veículo
    token = strtok(NULL, ",");
    sprintf(v.transmissao, "%s", token); // copia o token para o campo transmissao do veículo
    token = strtok(NULL, ",");
    sprintf(v.tracao, "%s", token); // copia o token para o campo tracao do veículo
    token = strtok(NULL, ",");
    v.consumoCidade = atof(token); // converte o token para float e atribui ao consumo na cidade do veículo
    token = strtok(NULL, ",");
    v.consumoEstrada = atof(token); // converte o token para float e atribui ao consumo na estrada do veículo   
    token = strtok(NULL, ",");
    v.co2 = atof(token); // converte o token para float e atribui ao CO2 do veículo
    token = strtok(NULL, ",");
    v.turbo = (strcmp(token, "true") == 0); // verifica se o token é "true" e atribui ao campo turbo do veículo
    token = strtok(NULL, ",");
    v.dataRegistro = parseData(token); // converte o token para Data e atribui ao campo dataRegistro do veículo
    return v;
}
void formatVeiculo(Veiculo v, char* buffer){
    char combustiveis[5000];
    int posicao = 0;
    for(int i = 0; i < v.qtdCombustivel; i++){
    posicao += sprintf(combustiveis + posicao, "%s", v.combustivel[i]); // sem ; nem , aqui
    if(i < v.qtdCombustivel - 1){
        posicao += sprintf(combustiveis + posicao, ","); // vírgula só entre eles
        }
    }
    char dataRegistro[12];
    formatData(v.dataRegistro, dataRegistro); // formata a data de registro do veículo para uma string
    sprintf(buffer, "[%d ## %s ## %s ## %d ## %s ## [%s] ## %d ## %.1f ## %s ## %s ## %.2f ## %.2f ## %.1f ## %s ## %s]",
        v.id, v.marca, v.modelo, v.ano, v.categoria, combustiveis, v.cilindros, v.cilindrada,
        v.transmissao, v.tracao, v.consumoCidade, v.consumoEstrada, v.co2,
        v.turbo ? "true" : "false", dataRegistro); // armazena todas as informações do veículo no buffer 
}
Veiculo* lerCsv(char* caminhoArquivo, int* n){
    FILE* arquivo = fopen(caminhoArquivo, "r"); 
    if(arquivo == NULL){
        printf("Erro\n");
        *n = 0; // indica que nenhum veículo foi lido 
        return NULL;
    }
    char linha[5000];
    int total = 0;
    // aloca o array do tamanho exato
    Veiculo* veiculos = (Veiculo*) malloc(sizeof(Veiculo) * 5000);
    fgets(linha, 5000, arquivo); // pula o cabeçalho de novo
    while(fgets(linha, 5000, arquivo) != NULL){
        veiculos[total] = parseVeiculo(linha); // parse a linha do CSV e armazena as informações no array 
        total++;
    }
    fclose(arquivo);
    *n = total;
    return veiculos;
}
typedef struct No {
    Veiculo* elemento; // guarda o ponteiro do veiculo
    bool cor; // false = preto; true = vermelho
    struct No* esq;
    struct No* dir;
} No;
No* raiz;

No* novoNo(Veiculo* v, bool cor){
    No* novo = (No*) malloc(sizeof(No)); // aloca memoria para o novo no
    novo->elemento = v;
    novo->cor = cor;
    novo->esq = novo->dir = NULL;
    return novo;
}
void start(){
    raiz = NULL;
}
bool contem(char* modelo, No* i){ // pesquisa sem imprimir
    bool resp;
    if(i == NULL){
        resp = false;
    } else if(strcmp(modelo, i->elemento->modelo) == 0){
        resp = true;
    } else if(strcmp(modelo, i->elemento->modelo) < 0){
        resp = contem(modelo, i->esq);
    } else {
        resp = contem(modelo, i->dir);
    }
    return resp;
}
No* rotacaoDir(No* no){
    No* filho = no->esq;
    no->esq = filho->dir;
    filho->dir = no;
    return filho;
}
No* rotacaoEsq(No* no){
    No* filho = no->dir;
    no->dir = filho->esq;
    filho->esq = no;
    return filho;
}
No* rotacaoDirEsq(No* no){
    no->dir = rotacaoDir(no->dir);
    return rotacaoEsq(no);
}
No* rotacaoEsqDir(No* no){
    no->esq = rotacaoEsq(no->esq);
    return rotacaoDir(no);
}
void balancear(No* bisavo, No* avo, No* pai, No* i){
    if(strcmp(pai->elemento->modelo, avo->elemento->modelo) > 0){
        if(strcmp(i->elemento->modelo, pai->elemento->modelo) > 0){
            avo = rotacaoEsq(avo);
        } else {
            avo = rotacaoDirEsq(avo);
        }
    } else {
        if(strcmp(i->elemento->modelo, pai->elemento->modelo) < 0){
            avo = rotacaoDir(avo);
        } else {
            avo = rotacaoEsqDir(avo);
        }
    }
    if(bisavo == NULL){
        raiz = avo; // a rotacao mudou a raiz
    } else if(strcmp(avo->elemento->modelo, bisavo->elemento->modelo) < 0){
        bisavo->esq = avo;
    } else {
        bisavo->dir = avo;
    }
    avo->cor = false; // elemento central fica preto
    avo->esq->cor = avo->dir->cor = true; // filhos ficam vermelhos
}
bool isNoTipoQuatro(No* i){
    return i->esq != NULL && i->dir != NULL && i->esq->cor && i->dir->cor;
}
void fragmentar(No* i){
    i->cor = true;
    i->esq->cor = i->dir->cor = false;
}
void inserirRec(Veiculo* v, No* bisavo, No* avo, No* pai, No* i){
    if(i == NULL){
        if(strcmp(v->modelo, pai->elemento->modelo) < 0){
            i = pai->esq = novoNo(v, true);
        } else {
            i = pai->dir = novoNo(v, true);
        }
        if(pai->cor == true){
            balancear(bisavo, avo, pai, i); // corrige dois vermelhos seguidos
        }
    } else {
        if(isNoTipoQuatro(i)){ // fragmenta o 4-no durante a descida
            fragmentar(i);
            if(i == raiz){
                i->cor = false;
            } else if(pai->cor == true){
                balancear(bisavo, avo, pai, i);
            }
        }
        if(strcmp(v->modelo, i->elemento->modelo) < 0){
            inserirRec(v, avo, pai, i, i->esq);
        } else if(strcmp(v->modelo, i->elemento->modelo) > 0){
            inserirRec(v, avo, pai, i, i->dir);
        }
    }
}
void inserir(Veiculo* v){
    if(!contem(v->modelo, raiz)){ // nao altera a arvore quando o modelo ja existe
        if(raiz == NULL){
            raiz = novoNo(v, false);
        } else {
            inserirRec(v, NULL, NULL, NULL, raiz);
        }
        raiz->cor = false; // a raiz sempre fica preta
    }
}
bool pesquisarRec(char* modelo, No* i){
    bool resp;
    if(i == NULL){
        resp = false;
    } else if(strcmp(modelo, i->elemento->modelo) == 0){
        resp = true;
    } else if(strcmp(modelo, i->elemento->modelo) < 0){
        printf("esq "); // mostra o caminho antes de descer
        resp = pesquisarRec(modelo, i->esq);
    } else {
        printf("dir ");
        resp = pesquisarRec(modelo, i->dir);
    }
    return resp;
}
bool pesquisar(char* modelo){
    printf("raiz ");
    return pesquisarRec(modelo, raiz);
}
void caminharCentralRec(No* i){
    if(i != NULL){
        caminharCentralRec(i->esq); // elementos da esquerda
        char buffer[5000];
        formatVeiculo(*(i->elemento), buffer);
        printf("%s\n", buffer); // imprime o veiculo formatado
        caminharCentralRec(i->dir); // elementos da direita
    }
}
void caminharCentral(){
    caminharCentralRec(raiz);
}
void liberarRec(No* i){
    if(i != NULL){
        liberarRec(i->esq);
        liberarRec(i->dir);
        free(i); // libera so o no, o veiculo pertence ao array do CSV
    }
}
void liberar(){
    liberarRec(raiz);
    raiz = NULL;
}
int main(){
    int n;
    Veiculo* veiculos = lerCsv("/tmp/veiculos.csv", &n);
    start();
    int id;
    while(scanf("%d", &id) == 1 && id != -1){
        for(int i = 0; i < n; i++){
            if(veiculos[i].id == id){
                inserir(&veiculos[i]); // insere pela chave modelo
                break;
            }
        }
    }
    char modelo[5000];
    fgets(modelo, 5000, stdin); // consome o restante da linha do -1
    while(fgets(modelo, 5000, stdin) != NULL){
        int tamanho = 0;
        while(modelo[tamanho] != '\0') tamanho++;
        while(tamanho > 0 && (modelo[tamanho - 1] == '\n' || modelo[tamanho - 1] == '\r')){
            modelo[tamanho - 1] = '\0'; // tira so a quebra de linha
            tamanho--;
        }
        if(strcmp(modelo, "FIM") == 0) break;
        bool encontrado = pesquisar(modelo);
        printf("%s\n", encontrado ? "SIM" : "NAO");
    }
    caminharCentral(); // mostra os veiculos em ordem pelo modelo
    liberar(); // libera a memoria da arvore
    free(veiculos); // libera a memoria do array
    return 0;
}
