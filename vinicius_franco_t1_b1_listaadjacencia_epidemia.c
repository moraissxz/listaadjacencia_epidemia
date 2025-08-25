#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

typedef struct Individuo {
    char* nome;
    int categoria;
    struct Conexao* conexoes;
    struct Individuo* seguinte;
} Individuo;

typedef struct Conexao {
    Individuo* destino;
    struct Conexao* proximo;
} Conexao;

typedef struct Rede {
    Individuo* individuos;
} Rede;

int calcularProbabilidade(int catOrigem, int catDestino) {
    if (catOrigem == 0 && catDestino == 2) return 50;
    if (catOrigem == 0 && catDestino == 3) return 100;
    if (catOrigem == 1 && catDestino == 2) return 25;
    if (catOrigem == 1 && catDestino == 3) return 50;
    if (catOrigem >= 2) return 100;
    return 0;
}

Individuo* criarIndividuo(char* nome, int categoria) {
    Individuo* novo = (Individuo*)malloc(sizeof(Individuo));
    novo->nome = strdup(nome);
    novo->categoria = categoria;
    novo->conexoes = NULL;
    novo->seguinte = NULL;
    return novo;
}

Conexao* criarConexao(Individuo* destino) {
    Conexao* nova = (Conexao*)malloc(sizeof(Conexao));
    nova->destino = destino;
    nova->proximo = NULL;
    return nova;
}

Rede* criarRede() {
    Rede* rede = (Rede*)malloc(sizeof(Rede));
    rede->individuos = NULL;
    return rede;
}

Individuo* buscarIndividuo(Rede* rede, char* nome) {
    for (Individuo* atual = rede->individuos; atual; atual = atual->seguinte)
        if (strcmp(atual->nome, nome) == 0) return atual;
    return NULL;
}

void adicionarIndividuo(Rede* rede, char* nome, int categoria) {
    if (buscarIndividuo(rede, nome)) return;
    Individuo* novo = criarIndividuo(nome, categoria);
    novo->seguinte = rede->individuos;
    rede->individuos = novo;
}

void adicionarConexao(Rede* rede, char* origem, char* destino) {
    Individuo* indOrigem = buscarIndividuo(rede, origem);
    Individuo* indDestino = buscarIndividuo(rede, destino);
    if (!indOrigem || !indDestino) return;
    Conexao* nova = criarConexao(indDestino);
    nova->proximo = indOrigem->conexoes;
    indOrigem->conexoes = nova;
}

void carregarCSV(Rede* rede, const char* caminho) {
    FILE* arquivo = fopen(caminho, "r");
    if (!arquivo) return;
    char linha[128], origem[32], destino[32];
    int catOrigem, catDestino;
    while (fgets(linha, sizeof(linha), arquivo)) {
        sscanf(linha, "%[^,],%d,%[^,],%d", origem, &catOrigem, destino, &catDestino);
        adicionarIndividuo(rede, origem, catOrigem);
        adicionarIndividuo(rede, destino, catDestino);
        adicionarConexao(rede, origem, destino);
        adicionarConexao(rede, destino, origem);
    }
    fclose(arquivo);
}

void gerarTimestamp(char* buffer, size_t size) {
    time_t tempo;
    struct tm *info;
    time(&tempo);
    info = localtime(&tempo);
    strftime(buffer, size, "%Y%m%d%H%M%S%z", info);
}

// Funções auxiliares para ordenação alfabética dos indivíduos
int compararIndividuos(const void* a, const void* b) {
    Individuo* indA = *(Individuo**)a;
    Individuo* indB = *(Individuo**)b;
    return strcmp(indA->nome, indB->nome);
}

Individuo** obterIndividuosOrdenados(Rede* rede, int* tamanho) {
    int count = 0;
    for (Individuo* atual = rede->individuos; atual; atual = atual->seguinte)
        count++;
    
    Individuo** lista = malloc(count * sizeof(Individuo*));
    int i = 0;
    for (Individuo* atual = rede->individuos; atual; atual = atual->seguinte)
        lista[i++] = atual;
    
    qsort(lista, count, sizeof(Individuo*), compararIndividuos);
    *tamanho = count;
    return lista;
}

// Função auxiliar para ordenação das conexões de um indivíduo (por nome do destino)
int compararConexoes(const void* a, const void* b) {
    Conexao* conA = *(Conexao**)a;
    Conexao* conB = *(Conexao**)b;
    return strcmp(conA->destino->nome, conB->destino->nome);
}

// Saída com todas as conexões, agora em ordem alfabética tanto dos indivíduos quanto das conexões
void registrarProbabilidades(Rede* rede) {
    char timestamp[20], nomeArquivo[100];
    gerarTimestamp(timestamp, sizeof(timestamp));
    snprintf(nomeArquivo, sizeof(nomeArquivo), "vinicius_franco_t1_b1_listaadjacencia_epidemia.total.saida.%s", timestamp);
    FILE* arquivo = fopen(nomeArquivo, "w");
    if (!arquivo) return;
    
    int tamanho;
    Individuo** lista = obterIndividuosOrdenados(rede, &tamanho);
    for (int i = 0; i < tamanho; i++) {
        Individuo* atual = lista[i];
        
        // Coleta as conexões deste indivíduo em um vetor
        int count = 0;
        for (Conexao* con = atual->conexoes; con; con = con->proximo)
            count++;
        
        if (count > 0) {
            Conexao** arrCon = malloc(count * sizeof(Conexao*));
            int j = 0;
            for (Conexao* con = atual->conexoes; con; con = con->proximo)
                arrCon[j++] = con;
            
            // Ordena as conexões pelo nome do destino
            qsort(arrCon, count, sizeof(Conexao*), compararConexoes);
            
            // Imprime as conexões ordenadas
            for (int j = 0; j < count; j++) {
                fprintf(arquivo, "%s -> %s %d%% \n", atual->nome, arrCon[j]->destino->nome, 
                        calcularProbabilidade(atual->categoria, arrCon[j]->destino->categoria));
            }
            free(arrCon);
        }
    }
    fclose(arquivo);
    free(lista);
}

// Saída com a maior probabilidade por indivíduo, em ordem alfabética
void registrarMaiorProbabilidade(Rede* rede) {
    char timestamp[20], nomeArquivo[100];
    gerarTimestamp(timestamp, sizeof(timestamp));
    snprintf(nomeArquivo, sizeof(nomeArquivo), "vinicius_franco_t1_b1_listaadjacencia_epidemia.1por1.saida.%s", timestamp);
    FILE* arquivo = fopen(nomeArquivo, "w");
    if (!arquivo) return;
    
    int tamanho;
    Individuo** lista = obterIndividuosOrdenados(rede, &tamanho);
    for (int i = 0; i < tamanho; i++) {
        Individuo* atual = lista[i];
        int maior = 0;
        for (Conexao* con = atual->conexoes; con; con = con->proximo) {
            int prob = calcularProbabilidade(atual->categoria, con->destino->categoria);
            if (prob > maior) maior = prob;
        }
        fprintf(arquivo, "%s -> %d%%\n", atual->nome, maior);
    }
    fclose(arquivo);
    free(lista);
}

void liberarRede(Rede* rede) {
    Individuo* atual;
    while ((atual = rede->individuos)) {
        Conexao* con;
        while ((con = atual->conexoes)) {
            atual->conexoes = con->proximo;
            free(con);
        }
        rede->individuos = atual->seguinte;
        free(atual->nome);
        free(atual);
    }
    free(rede);
}

int main() {
    Rede* rede = criarRede();
    carregarCSV(rede, "vinicius_franco_t1_b1_listaadjacencia_epidemia.csv");
    registrarProbabilidades(rede);
    registrarMaiorProbabilidade(rede);
    liberarRede(rede);
    return 0;
}
