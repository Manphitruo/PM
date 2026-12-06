
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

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

void	del(meds **medicamentos, drw **gavetas, int n_meds)
{
	int	i;

	for (i = 0; i < n_meds; i++)
	{
		(*medicamentos)[i].identificador = 0;
		for (int j = 0; j < 50; j++)
			(*medicamentos)[i].nome[j] = 0;
		(*medicamentos)[i].custo = 0;
		(*medicamentos)[i].preco = 0;
		(*medicamentos)[i].receita_med = 0;
		(*medicamentos)[i].stock = 0;
		(*medicamentos)[i].vendas = 0;
		(*medicamentos)[i].receita_ganha = 0;
		(*medicamentos)[i].lucro_ganho = 0;
	}
	for (i = 0; i < 200; i++)
	{
		(*gavetas)[i].identificador = 0;
		(*gavetas)[i].quantidade = 0;
	}
}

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
		if (*medicamentos != NULL || *gavetas != NULL)
		{
			del(medicamentos, gavetas, n_meds);
			free(*medicamentos);
			free(*gavetas);
		}
		*medicamentos = calloc(n_meds, sizeof(meds));
		*gavetas = calloc(200, sizeof(drw));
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
	char	c;
	int		n_lines;
	int		i;
	int		j;
	int		k;
	int		add;

	printf("\nQual o ficheiro txt(Max 50 chars): ");
	scanf("%49s", file);
	bin = fopen(file , "r");
	if (!bin)
	{
		printf("Error in file opening");
		return (-1);
	}
	n_lines = 0;
	while(c != EOF)
	{
		c = fgetc(bin);
		if (c == '\n')
		{
			n_lines++;
			c = fgetc(bin);
		}
	}
	repo = malloc(sizeof(meds) * n_lines);
	repo_gav = malloc(sizeof(drw) * n_lines);
	i = 0;
	rewind(bin);
	while (i < n_lines)
	{
		fscanf(bin, "%s", repo[i].nome);
		fscanf(bin, "%2i", &repo_gav[i].quantidade);
		fscanf(bin, "%4f", &repo[i].custo);
		fscanf(bin, "%4f", &repo[i].preco);
		fscanf(bin, "%1i", &repo[i].receita_med);
		fscanf(bin, "%i", &repo[i].stock);
		i++;
	}
	i = 0;
	while (i < n_lines)
	{
		j = 0;
		k = 0;
		while (j < n_meds && !strcmp((*medicamentos)[j].nome, repo[i].nome))
			j++;
		if (j == n_meds)
		{
			*medicamentos = realloc(*medicamentos ,sizeof(medicamentos) + sizeof(meds));
			if (!(*medicamentos))
			{
				printf("Erro no realloc");
				return (-1);
			}
			(*medicamentos)[j].identificador = (*medicamentos)[j - 1].identificador + 1;
			n_meds++;
		}
		while ((*medicamentos)[j].identificador != (*gavetas)[k].identificador && (*gavetas)[k].identificador)
			k++;
		(*gavetas)[k].identificador = (*medicamentos)[j].identificador;
		printf("%s: entrada de %i unidades.\n", (*medicamentos)[j].nome, repo_gav[i].quantidade);
		while (repo_gav[i].quantidade != 0)
		{
			add = 0;
			while (repo_gav[i].quantidade != 0 && (*gavetas)[k].quantidade + 1 <= 15)
			{
				(*gavetas)[k].quantidade++;
				add++;
				repo_gav[i].quantidade--;
			}
			if (add != 0)
				printf("Gaveta (%i,%i): +%i (fica com %i).\n", (k / 20), (k % 20), add, (*gavetas)[k].quantidade);
			if (k < 200 && (*gavetas)[k].quantidade == 15)
				k++;
			while (k < 200 && ((*gavetas)[k].identificador != 0 && ((*gavetas)[k].identificador != (*medicamentos)[j].identificador) && (*gavetas)[k].quantidade + 1 <= 15))
				k++;
			if ((*gavetas)[k].identificador == 0)
				(*gavetas)[k].identificador = (*medicamentos)[j].identificador;
		}
		(*medicamentos)[j].custo = repo[i].custo;
		(*medicamentos)[j].preco = repo[i].preco;
		(*medicamentos)[j].receita_med = repo[i].receita_med;
		(*medicamentos)[j].stock = repo[i].stock;
		
		i++;
	}
	fclose(bin);
	return (n_lines);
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
		case 4: Encomenda(&medicamentos, &gavetas, n_meds);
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