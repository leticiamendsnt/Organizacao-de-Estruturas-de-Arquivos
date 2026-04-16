#include <stdio.h>
#include <string.h>
#include <stdlib.h>

typedef struct {
	char logradouro[72];
	char bairro[72];
	char cidade[72];
	char uf[72];
	char sigla[2];
	char cep[8];
	char lixo[2];
} Endereco;

typedef struct {
	char cep[8];
	unsigned int posicao;
} indiceEndereco;

int main(int argc, char **argv) {

	if (argc != 2) {
		fprintf(stderr, "USO: %s [CEP]\n", argv[0]);
		return 1;
	}

	FILE *cep, *ind;
	Endereco e;
	indiceEndereco reg;

	int inicio = 0, final, c = 0;

	cep = fopen("cep.dat", "rb");
	ind = fopen("indice.dat", "rb");

	if (!cep || !ind) {
		perror("Erro ao abrir arquivos");
		return 1;
	}

	fseek(ind, 0, SEEK_END);
	final = (ftell(ind) / sizeof(indiceEndereco)) - 1;

	while (inicio <= final) {
		c++;
		int meio = (inicio + final) / 2;

		fseek(ind, meio * sizeof(indiceEndereco), SEEK_SET);

		if (fread(&reg, sizeof(indiceEndereco), 1, ind) != 1)
			break;

		int cmp = strncmp(argv[1], reg.cep, 8);

		printf("CEP lido: %.8s\n", reg.cep);

		if (cmp == 0) {

			fseek(cep, reg.posicao, SEEK_SET);

			if (fread(&e, sizeof(Endereco), 1, cep) != 1) {
				printf("Erro ao ler registro\n");
				break;
			}

			printf("\n ENCONTRADO \n");
			printf("%.72s\n%.72s\n%.72s\n%.72s\n%.2s\n%.8s\n",
			       e.logradouro, e.bairro, e.cidade,
			       e.uf, e.sigla, e.cep);

			printf("Tentativas: %d\n", c);

			fclose(cep);
			fclose(ind);
			return 0;
		}
		else if (cmp > 0) {
			inicio = meio + 1;
		}
		else {
			final = meio - 1;
		}
	}

	printf("\nCEP não encontrado. Tentativas: %d\n", c);

	fclose(cep);
	fclose(ind);
	return 0;
}