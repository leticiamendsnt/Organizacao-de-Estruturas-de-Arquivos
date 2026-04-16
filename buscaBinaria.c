#include <stdio.h>
#include <string.h>

typedef struct _Endereco {
    char logradouro[72];
    char bairro[72];
    char cidade[72];
    char uf[72];
    char sigla[2];
    char cep[8];
    char lixo[2];
} Endereco;

int main(int argc, char *argv[]) {
    FILE *arquivo;
    Endereco registro;
    int c = 0;

    if (argc != 2) {
        fprintf(stderr, "Uso correto: %s [CEP]\n", argv[0]);
        return 1;
    }

    arquivo = fopen("cep_ordenado.dat", "rb");
    if (arquivo == NULL) {
        perror("Erro ao abrir o arquivo");
        return 1;
    }

    int inicio = 0;
    int fim;

    fseek(arquivo, 0, SEEK_END);
    fim = (ftell(arquivo) / sizeof(Endereco)) - 1;

    printf("Tamanho do registro: %ld bytes\n", sizeof(Endereco));
    printf("Quantidade de registros: %d\n\n", fim + 1);

    while (inicio <= fim) {

        int meio = (inicio + fim) / 2;

        fseek(arquivo, meio * sizeof(Endereco), SEEK_SET);
        if (fread(&registro, sizeof(Endereco), 1, arquivo) != 1) {
            break;
        }

        int resultado = strncmp(argv[1], registro.cep, 8);

        if (resultado == 0) {
            printf("\n=== CEP encontrado ===\n");
            printf("%.72s\n%.72s\n%.72s\n%.72s\n%.2s\n%.8s\n",
                   registro.logradouro,
                   registro.bairro,
                   registro.cidade,
                   registro.uf,
                   registro.sigla,
                   registro.cep);

            printf("Registros lidos: %d\n", c);
            fclose(arquivo);
            return 0;
        } 
        else if (resultado > 0) {
            inicio = meio + 1;
        } 
        else {
            fim = meio - 1;
        }
    }

    printf("\nCEP não encontrado. Registros lidos: %d\n", c);
    fclose(arquivo);
    return 0;
}