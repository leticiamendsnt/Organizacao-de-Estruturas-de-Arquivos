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

int compara(const void *a, const void *b) {
	return strncmp(((indiceEndereco *)a)->cep,
	               ((indiceEndereco *)b)->cep, 8);
}

int main() {
	FILE *f, *s;
	Endereco e;
	indiceEndereco *ind;
	int c = 0;

	f = fopen("cep.dat", "rb");
	s = fopen("indice.dat", "wb");

	if (!f || !s) {
		perror("Erro ao abrir arquivos");
		return 1;
	}

	fseek(f, 0, SEEK_END);
	long total = ftell(f) / sizeof(Endereco);

	ind = (indiceEndereco*) malloc(total * sizeof(indiceEndereco));

	rewind(f);

	while (fread(&e, sizeof(Endereco), 1, f) == 1) {

		// CORREÇÃO 1
		memcpy(ind[c].cep, e.cep, 8);

		// CORREÇÃO 2 (posição correta)
		ind[c].posicao = ftell(f) - sizeof(Endereco);

		c++;
	}

	qsort(ind, c, sizeof(indiceEndereco), compara);

	fwrite(ind, sizeof(indiceEndereco), c, s);

	printf("Indice criado com %d registros\n", c);

	fclose(f);
	fclose(s);
	free(ind);

	return 0;
}