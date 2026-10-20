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
int comparar(Veiculo a, Veiculo b){
    if(a.consumoEstrada < b.consumoEstrada){ // a tem menor consumo na estrada que b
        return -1; // a tem menor consumo na estrada que b
    } else if(a.consumoEstrada > b.consumoEstrada){
        return 1; // a tem maior consumo na estrada que b
    } else {
        return strcmp(a.marca, b.marca);  // desempata por marca se o consumo na estrada for igual
    }
}
void swap(Veiculo* v, int i, int j){ // troca os elementos i e j do array de veículos
    Veiculo temp = v[i]; 
    v[i] = v[j];
    v[j] = temp;
}
Veiculo mediana(Veiculo* v, int esq, int dir){ // ordena o primeiro, o do meio e o ultimo e retorna a mediana
    int meio = (esq + dir) / 2;
    if(comparar(v[esq], v[meio]) > 0){
        swap(v, esq, meio); // primeiro tem que ser <= meio
    }
    if(comparar(v[esq], v[dir]) > 0){
        swap(v, esq, dir); // primeiro tem que ser <= ultimo
    }
    if(comparar(v[meio], v[dir]) > 0){
        swap(v, meio, dir); // meio tem que ser <= ultimo
    }
    return v[meio]; // depois das trocas o do meio e a mediana
}
void quicksort(Veiculo* v, int esq, int dir){ // ordena o array de veículos usando quicksort
    if(esq < dir){
        int i = esq; 
        int j = dir;
        Veiculo pivo = mediana(v, esq, dir); // escolhe o pivô como a mediana de três elementos
        while(i <= j){
            while(comparar(v[i], pivo) < 0) i++; // avança i enquanto v[i] for menor que o pivô
            while(comparar(v[j], pivo) > 0) j--; // recua j enquanto v[j] for maior que o pivô
            if(i <= j){ // se i ainda não ultrapassou j vai troca os elementos avança i e recua j
                swap(v, i, j);
                i++;
                j--;
            }
        }
        quicksort(v, esq, j); // ordena a parte esquerda do pivô
        quicksort(v, i, dir); // ordena a parte direita do pivô
    }
}
int main(){
    int n; 
    Veiculo* veiculos = lerCsv("/tmp/veiculos.csv", &n); // lê os veículos do arquivo CSV
    Veiculo* veiculosOrdenados = (Veiculo*) malloc(sizeof(Veiculo) * n); // aloca memória para os veículos ordenados
    int qtdOrdenados = 0;
    int id;
    while(scanf("%d", &id) && id != -1){ // lê os IDs dos veículos a serem ordenados até encontrar -1
        for(int i=0; i<n; i++){ // procura o veículo com o ID lido
            if(veiculos[i].id == id){ 
                veiculosOrdenados[qtdOrdenados] = veiculos[i]; // adiciona o veículo ao array de ordenados
                qtdOrdenados++;
                break;
            }
        }
    }
    quicksort(veiculosOrdenados, 0, qtdOrdenados - 1); // ordena os veículos selecionados usando quicksort 
    for(int i = 0; i < qtdOrdenados; i++){ // imprime os veículos ordenados
        char buffer[5000]; // buffer para armazenar a representação formatada do veículo
        formatVeiculo(veiculosOrdenados[i], buffer); // formata o veículo para impressão
        printf("%s\n", buffer); // imprime o veículo formatado
    }
    free(veiculos);
    free(veiculosOrdenados);
    return 0;
}