#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
	char logradouro[72];
	char bairro[72];
	char cidade[72];
	char uf[72];
	char sigla[2];
	char cep[8];
	char lixo[2];
} Endereco;

int compara(const void *e1, const void *e2)
{
	return strncmp(((Endereco*)e1)->cep,
	               ((Endereco*)e2)->cep, 8);
}

int main()
{
	FILE *arq;
	Endereco *buffer;

	long long tamBytes, qtdReg, porBloco;
	int k = 8;
	int sobra;

	char nome[30];

	arq = fopen("cep.dat", "rb");
	if (!arq) {
		perror("Erro ao abrir cep.dat");
		return 1;
	}

	fseek(arq, 0, SEEK_END);
	tamBytes = ftell(arq);
	qtdReg = tamBytes / sizeof(Endereco);

	porBloco = qtdReg / k;
	sobra = qtdReg % k;

	buffer = malloc(sizeof(Endereco) * (porBloco + 1));

	rewind(arq);

	for (int i = 0; i < k; i++)
	{
		int qtdAtual = porBloco + (i < sobra ? 1 : 0);

		fread(buffer, sizeof(Endereco), qtdAtual, arq);

		qsort(buffer, qtdAtual, sizeof(Endereco), compara);

		sprintf(nome, "bloco_%d.dat", i);
		FILE *saida = fopen(nome, "wb");

		fwrite(buffer, sizeof(Endereco), qtdAtual, saida);

		fclose(saida);
	}

	free(buffer);
	fclose(arq);

	int inicio = 0;
	int fim = k;

	while (inicio < fim - 1)
	{
		char arq1[30], arq2[30], arqSaida[30];

		sprintf(arq1, "bloco_%d.dat", inicio);
		sprintf(arq2, "bloco_%d.dat", inicio + 1);
		sprintf(arqSaida, "bloco_%d.dat", fim);

		FILE *a = fopen(arq1, "rb");
		FILE *b = fopen(arq2, "rb");
		FILE *saida = fopen(arqSaida, "wb");

		if (!a || !b || !saida) {
			perror("Erro na abertura de arquivos de intercalação");
			return 1;
		}

		Endereco ea, eb;

		int temA = fread(&ea, sizeof(Endereco), 1, a);
		int temB = fread(&eb, sizeof(Endereco), 1, b);

		while (temA && temB)
		{
			if (compara(&ea, &eb) <= 0)
			{
				fwrite(&ea, sizeof(Endereco), 1, saida);
				temA = fread(&ea, sizeof(Endereco), 1, a);
			}
			else
			{
				fwrite(&eb, sizeof(Endereco), 1, saida);
				temB = fread(&eb, sizeof(Endereco), 1, b);
			}
		}

		while (temA)
		{
			fwrite(&ea, sizeof(Endereco), 1, saida);
			temA = fread(&ea, sizeof(Endereco), 1, a);
		}

		while (temB)
		{
			fwrite(&eb, sizeof(Endereco), 1, saida);
			temB = fread(&eb, sizeof(Endereco), 1, b);
		}

		fclose(a);
		fclose(b);
		fclose(saida);

		inicio += 2;
		fim++;
	}

	return 0;
}