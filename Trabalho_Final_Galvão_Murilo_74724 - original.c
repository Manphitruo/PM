
#include <stdio.h>
#include <stdlib.h>

typedef struct	medicamento
{
	int		identificador;
	char	nome[50];
	float	custo;
	float	preco;
	int		receita_med;
	int		stock;
	int		vendas;
	float	receita_ganha;
	float	lucro_ganho;
}				meds;

typedef struct	drawer
{
	int	identificador;
	int	quantidade;
}	drw;

void	Read_bin(FILE *bin, int	n_meds, meds	**medicamentos, drw		**gavetas)
{
	int	i;

	printf("read bin");
	*medicamentos = malloc(sizeof(meds)*n_meds);
	*gavetas = malloc(sizeof(drw)*200);
	if (!(*medicamentos) || !(*gavetas))
	{
		printf("Erro ao ler bin");
		return;
	}
	i = 0;
	while (i < n_meds)
	{
		if (fread(&(*medicamentos)[i].identificador, sizeof(int), 1, bin) != 1)
			{printf("Erro ao ler ficheiro"); return;}
		if (fread((*medicamentos)[i].nome, sizeof(char), 50, bin) != 50)
			{printf("Erro ao ler ficheiro"); return;}
		if (fread(&(*medicamentos)[i].custo, sizeof(float), 1, bin) != 1)
			{printf("Erro ao ler ficheiro"); return;}
		if (fread(&(*medicamentos)[i].preco, sizeof(float), 1, bin) != 1)
			{printf("Erro ao ler ficheiro"); return;}
		if (fread(&(*medicamentos)[i].receita_med, sizeof(int), 1, bin) != 1)
			{printf("Erro ao ler ficheiro"); return;}
		if (fread(&(*medicamentos)[i].stock, sizeof(int), 1, bin) != 1)
			{printf("Erro ao ler ficheiro"); return;}
		if (fread(&(*medicamentos)[i].vendas, sizeof(int), 1, bin) != 1)
			{printf("Erro ao ler ficheiro"); return;}
		if (fread(&(*medicamentos)[i].receita_ganha, sizeof(float), 1, bin) != 1)
			{printf("Erro ao ler ficheiro"); return;}
		if (fread(&(*medicamentos)[i].lucro_ganho, sizeof(float), 1, bin) != 1)
			{printf("Erro ao ler ficheiro"); return;}
		i++;
	}
	i = 0;
	while (i < 200)
	{
		fread(&(*gavetas)[i].identificador, sizeof(int), 1, bin);
		fread(&(*gavetas)[i].quantidade, sizeof(int), 1, bin);
		i++;
	}
}

int	Carregar_Farmacia(char file_argv[], meds	*medicamentos, drw		*gavetas)
{
	FILE	*bin;
	char	file[50];
	int		*n_meds;

	n_meds = NULL;
	printf("Carregando");
	/*if (!file_argv)
	{
		printf("\nQual o ficheiro bin(Max 50 chars): ");
		scanf("%49s", file);
		bin = fopen(file , "r");
		if (!bin)
		{
			printf("Error in file opening");
			return (-1);
		}
		if (fread(n_meds, sizeof(int), 1, bin) == 1)
			//Read_bin(bin, *n_meds, &medicamentos, &gavetas);
		fclose(bin);
		return (*n_meds);
	}
	/*bin = fopen(file_argv , "r");
	printf("file opened");
	if (!bin)
	{
		printf("Error in file opening");
		return (-1);
	}
	if (fread(n_meds, sizeof(int), 1, bin) == 1)
			Read_bin(bin, *n_meds, &medicamentos, &gavetas);
	*/fclose(bin);
	return (*n_meds);
}

void	Mostrar_Armazen(drw *gavetas)
{
	int	stock;
	int	temp;

	if (!gavetas)
	{
		printf("Carregar Farmacia primeiro");
		return ;
	}
	printf("\n===== ARMAZEN =====\n");
	printf("\t\t0\t1\t2\t3\t4\t5\t6\t7\t8\t9\t10\t11\t12\t13\t14\t15\t16\t17\t18\t19");
	for (int i = 0; i < 10; i++)
	{
		printf("\n %d |\t", i);
		for (int j = 0; j < 20; j++)
		{
			temp = gavetas[j].quantidade;
			while (temp > 0)
			{
				printf("%i\t", gavetas[j].identificador);
				stock++;
				temp--;
			}
			if (temp == 0)
				printf(".\t");
		}
	}
	printf("\nGavetas ocupadas: %d de 200", stock);
}

void	Listar_Stock(meds	*medicamentos, int	n_meds, drw *gavetas)
{
	int	i = 0;
	int	total;

	if (!medicamentos || !gavetas)
	{
		printf("Carregar Farmacia primeiro");
		return ;
	}
	printf("ID\tMedicamento\t\tStock\tPreço\tReceita\tGavetas\tMinimo");
	while (i < n_meds)
	{
		total = 0;
		printf("%i\t%49s\t\t%i\t%f\t%s\t%i\t%i", medicamentos[i].identificador, medicamentos[i].nome, total, medicamentos[i].preco, medicamentos[i].receita_med? "Yes": "No", gavetas[i].quantidade, medicamentos[i].stock);
	}
}

int	main(int argc, char *argv[])
{
	printf("Program starts");
	meds* medicamentos=NULL;
	drw		*gavetas=NULL;
	int		n_meds;
	int		op = -1;

	printf("Program starts");
	printf ("%s",argv[1]);
	if (argc == 2)
		//n_meds = Carregar_Farmacia(argv[1], medicamentos, gavetas);
		n_meds = Carregar_Farmacia(argv[1]);
	while (op != 0)
	{
		printf("\n***** MENU *****");
		printf("\n1 - Carregar Farmácia");
		printf("\n2 - Mostrar Armazén");
		printf("\n3 - Listar Stock");
		printf("\n4 - Receber Encomenda do Fornecedor");
		printf("\n5 - Realizar Venda");
		printf("\n6 - Consultar Histórico de Operações");
		printf("\n7 - Devolver Medicamento");
		printf("\n8 - Apresentar Estatísticas");
		printf("\n9 - Otimizar Armazén");
		printf("\n0 - Guardar e Sair\n");
		scanf("%i", &op);
		switch (op)
		{
		case 1: //n_meds = Carregar_Farmacia(NULL, medicamentos, gavetas);
			break;
		case 2: Mostrar_Armazen(gavetas);
			break;
		case 3: Listar_Stock(medicamentos, n_meds, gavetas);
			break;
		case 4:
			break;
		case 5:
			break;
		case 6:
			break;
		case 7:
			break;
		case 8:
			break;
		case 9:
			break;
		case 0: break;
		default:	printf("\nOpção Invalida");
		}
	}
	//free(medicamentos);
	//free(gavetas);
}