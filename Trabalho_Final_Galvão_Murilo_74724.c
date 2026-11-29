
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

int	Carregar_Farmacia(char file_argv[], meds	**medicamentos, drw		**gavetas)
{
	FILE	*bin;
	char	file[50];
	int		n_meds;
	int		i;

	if (!file_argv)
	{
		printf("\nQual o ficheiro bin(Max 50 chars): ");
		scanf("%49s", file);
		bin = fopen(file , "rb");
	}
	else
		bin = fopen(file_argv , "rb");
	if (!bin)
	{
		printf("Error in file opening");
		return (-1);
	}
	if (fread(&n_meds, sizeof(int), 1, bin) == 1)
	{
		*medicamentos = malloc(sizeof(meds)*n_meds);
		*gavetas = malloc(sizeof(drw)*200);
		if (!(*medicamentos) || !(*gavetas))
		{
			printf("Erro ao ler bin");
			return (-1);
		}
		i = 0;
		while (i < n_meds)
		{
			if (fread(&(*medicamentos)[i].identificador, sizeof(int), 1, bin) != 1)
				{printf("Erro ao ler ficheiro"); return (-1);}
			if (fread((*medicamentos)[i].nome, sizeof(char), 50, bin) != 50)
				{printf("Erro ao ler ficheiro"); return (-1);}
			if (fread(&(*medicamentos)[i].custo, sizeof(float), 1, bin) != 1)
				{printf("Erro ao ler ficheiro"); return (-1);}
			if (fread(&(*medicamentos)[i].preco, sizeof(float), 1, bin) != 1)
				{printf("Erro ao ler ficheiro"); return (-1);}
			if (fread(&(*medicamentos)[i].receita_med, sizeof(int), 1, bin) != 1)
				{printf("Erro ao ler ficheiro"); return (-1);}
			if (fread(&(*medicamentos)[i].stock, sizeof(int), 1, bin) != 1)
				{printf("Erro ao ler ficheiro"); return (-1);}
			if (fread(&(*medicamentos)[i].vendas, sizeof(int), 1, bin) != 1)
				{printf("Erro ao ler ficheiro"); return (-1);}
			if (fread(&(*medicamentos)[i].receita_ganha, sizeof(float), 1, bin) != 1)
				{printf("Erro ao ler ficheiro"); return (-1);}
			if (fread(&(*medicamentos)[i].lucro_ganho, sizeof(float), 1, bin) != 1)
				{printf("Erro ao ler ficheiro"); return (-1);}
			i++;
		}
		i = 0;
		while (i < 200)
		{
			if (fread(&(*gavetas)[i].identificador, sizeof(int), 1, bin) != 1)
				{printf("Erro ao ler ficheiro"); return (-1);}
			if (fread(&(*gavetas)[i].quantidade, sizeof(int), 1, bin) != 1)
				{printf("Erro ao ler ficheiro"); return (-1);}
			i++;
		}
	}
	fclose(bin);
	return (n_meds);
}

void	Mostrar_Armazen(drw *gavetas, meds *medicamentos, int n_meds)
{
	int	stock = 0;
	int	temp;
	int	num = 0;
	int	M_id;

	if (!gavetas)
	{
		printf("Carregar Farmacia primeiro");
		return ;
	}
	M_id = medicamentos[n_meds - 1].identificador;
	while (gavetas[num].identificador != M_id)
		num++;
	M_id = num;
	num = 0;
	printf("===== ARMAZEN =====\n");
	printf("\t%-2s %-2s %-2s %-2s %-2s %-2s %-2s %-2s %-2s %-2s %-2s %-2s %-2s %-2s %-2s %-2s %-2s %-2s %-2s %-2s\n","0", "1", "2", "3", "4", "5", "6", "7", "8", "9", "10", "11", "12", "13", "14", "15", "16", "17", "18", "19");
	for (int i = 0; i < 10; i++)
	{
		printf("\n %d |    ", i);
		for (int j = 0; j < 20; j++)
		{
			temp = gavetas[num].quantidade / 15;
			if (num > M_id)
				printf("%-2s ", ".");
			else if (temp == 0)
			{
				printf("%-2d ", gavetas[num].identificador);
				stock++;
			}
			while (temp > 0)
			{
				printf("%-2d ", gavetas[num].identificador);
				stock++;
				temp--;
			}
			num++;
		}
	}
	printf("\nGavetas ocupadas: %d de 200\n", stock);
}

void	Listar_Stock(meds	*medicamentos, int	n_meds, drw *gavetas)
{
	int	i = 0;
	int	j = 0;
	int	total;
	int	gav;

	if (!medicamentos || !gavetas)
	{
		printf("Carregar Farmacia primeiro");
		return ;
	}
	printf("%-4s %-49s %7s %8s %9s %9s %8s\n","ID", "Medicamento", "Stock", "Preço", "Receita", "Gavetas", "Minimo");
	while (i < n_meds)
	{
		total = 0;
		gav = 0;
		while (gavetas[j].identificador == gavetas[j + 1].identificador)
		{
			total += gavetas[j].quantidade;
			gav++;
			j++;
		}
		if (gavetas[j].identificador == gavetas[j - 1].identificador)
		{
			gav++;
			total += gavetas[j].quantidade;
		}
		else if (gavetas[j].identificador != gavetas[j + 1].identificador && gavetas[j].identificador != gavetas[j - 1].identificador)
		{
			gav++;
			total += gavetas[j].quantidade;
		}
		printf("%-4d %-49s %7i %8.2f %9s %8i %7i", medicamentos[i].identificador, medicamentos[i].nome, total, medicamentos[i].preco, medicamentos[i].receita_med? "Yes": "No", gav, medicamentos[i].stock);
		if (total <= medicamentos[i].stock)
			printf(" <- Abaixo do minimo\n");
		else
			printf("\n");
		i++;
		j++;
	}
}

int	Encomenda(meds **medicamentos, drw **gavetas, int	n_meds)
{
	FILE	*bin;
	meds	*repo;
	drw		*repo_gav;
	char	file[50];
	char	*c;
	int		n_lines;
	int		i;
	int		j;

	printf("\nQual o ficheiro txt(Max 50 chars): ");
	scanf("%49s", file);
	bin = fopen(file , "r");
	if (!bin)
	{
		printf("Error in file opening");
		return (-1);
	}
	n_lines = 0;
	while(c != '\n')
	{
		fgets(c, 1, bin);
		if (c == '\n')
		{
			n_lines++;
			fgets(c, 1, bin);
		}
	}
	repo = malloc(sizeof(meds) * n_lines);
	repo_gav = malloc(sizeof(drw) * n_lines);
	i = 0;
	while (i < n_lines)
	{
		j = 0;
		while (c != ' ')
			fgets(&repo[i].nome[j++], 1, bin);
		while (c != ' ')
			fgets(&repo_gav[i].quantidade, 2, bin);
		while (c != ' ')
			fgets(&repo[i].custo, 3, bin);
		while (c != ' ')
			fgets(&repo[i].preco, 3, bin);
		while (c != ' ')
			fgets(&repo[i].receita_med, 1, bin);
		while (c != ' ')
			fgets(&repo[i].stock, 1, bin);
		i++;
	}
	*medicamentos = realloc(sizeof(meds)*(n_meds + ));
		if (!(*medicamentos))
		{
			printf("Erro ao ler bin");
			return (-1);
		}
	fclose(bin);
	return (n_meds);
}

int	main(int argc, char *argv[])
{
	meds	*medicamentos = NULL;
	drw		*gavetas = NULL;
	int		n_meds;
	int		op = -1;

	if (argc == 2)
		n_meds = Carregar_Farmacia(argv[1], &medicamentos, &gavetas);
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
		printf("\n");
		switch (op)
		{
		case 1: n_meds = Carregar_Farmacia(NULL, &medicamentos, &gavetas);
			break;
		case 2: Mostrar_Armazen(gavetas, medicamentos, n_meds);
			break;
		case 3: Listar_Stock(medicamentos, n_meds, gavetas);
			break;
		case 4: Encomenda(&medicamentos, &gavetas);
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
	
	free(medicamentos);
	free(gavetas);
}