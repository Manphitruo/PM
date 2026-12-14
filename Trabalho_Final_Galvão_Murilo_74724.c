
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

int	Carregar_Farmacia(char file_argv[], meds	**medicamentos, drw		**gavetas)
{
	FILE	*bin;
	char	file[50];
	int		n_meds;
	int		i;

	if (!file_argv)
	{
		printf("\nQual o ficheiro bin(Max 50 chars): ");
		while (getchar() != '\n');
		scanf("%49[^\n]", file);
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
	M_id = medicamentos[n_meds].identificador;
	while (num < 200 && gavetas[num].identificador != M_id)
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
			if (num >= M_id)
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

int	stock(drw *gavetas, int *j, int *gav)
{
	int	total = 0;

	while (gavetas[*j].identificador == gavetas[*j + 1].identificador)
	{
		total += gavetas[*j].quantidade;
		gav++;
		(*j)++;
	}
	if (gavetas[*j].identificador == gavetas[*j - 1].identificador)
	{
		gav++;
		total += gavetas[*j].quantidade;
	}
	else if (gavetas[*j].identificador != gavetas[*j + 1].identificador && gavetas[*j].identificador != gavetas[*j - 1].identificador)
	{
		gav++;
		total += gavetas[*j].quantidade;
	}
	return (total);
}

void	Listar_Stock(meds	*medicamentos, int	n_meds, drw *gavetas)
{
	int	i = 0;
	int	j = 0;
	int	total = 0;
	int	gav = 0;

	if (!medicamentos || !gavetas)
	{
		printf("Carregar Farmacia primeiro");
		return ;
	}
	printf("%-4s %-49s %7s %8s %9s %9s %8s\n","ID", "Medicamento", "Stock", "Preço", "Receita", "Gavetas", "Minimo");
	while (i < n_meds)
	{
		gav = 0;
		total = stock(gavetas, &j, &gav);
		printf("%-4d %-49s %7i %8.2f %9s %8i %7i", medicamentos[i].identificador, medicamentos[i].nome, total, medicamentos[i].preco, medicamentos[i].receita_med? "Yes": "No", gav, medicamentos[i].stock);
		if (total <= medicamentos[i].stock)
			printf(" <- Abaixo do minimo\n");
		else
			printf("\n");
		i++;
		j++;
	}
}

int	Encomenda(meds **medicamentos, drw **gavetas, int	*n_meds)
{
	FILE	*bin;
	meds	*temp;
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
	while (getchar() != '\n');
	scanf("%49[^\n]", file);
	bin = fopen(file , "r");
	if (!bin)
	{
		printf("Error in file opening");
		return (-1);
	}
	n_lines = 0;
	c = 'a';
	while(c != EOF)
	{
		c = fgetc(bin);
		if (c == '\n')
		{
			n_lines++;
			c = fgetc(bin);
		}
	}
	repo = calloc(n_lines, sizeof(meds));
	repo_gav = calloc(n_lines, sizeof(drw));
	i = 0;
	rewind(bin);
	while (i < n_lines)
	{
		fscanf(bin, "%49s", repo[i].nome);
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
		while (j < *n_meds && strcmp((*medicamentos)[j].nome, repo[i].nome))
			j++;
		if (j == *n_meds)
		{
			(*n_meds)++;
			temp = realloc(*medicamentos , *n_meds * sizeof(meds));
			if (!(temp))
			{
				printf("Erro no realloc");
				(*n_meds)--;
				free(repo);
				free(repo_gav);
				fclose(bin);
				return (-1);
			}
			*medicamentos = temp;
			(*medicamentos)[j].identificador = (*medicamentos)[j - 1].identificador + 1;
			strcpy((*medicamentos)[j].nome, repo[i].nome);
		}
		while (k < 200 && (*medicamentos)[j].identificador != (*gavetas)[k].identificador && (*gavetas)[k].identificador)
			k++;
		if (k < 200)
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
			if (k < 200 && (*gavetas)[k].identificador == (*medicamentos)[j].identificador && (*gavetas)[k].quantidade == 15)
				k++;
			while (k < 200 && ((*gavetas)[k].identificador != 0 && (((*gavetas)[k].identificador != (*medicamentos)[j].identificador) || (*gavetas)[k].quantidade == 15)))
				k++;
			if (k < 200 && (*gavetas)[k].identificador == 0 && repo_gav[i].quantidade != 0)
				(*gavetas)[k].identificador = (*medicamentos)[j].identificador;
			if (k == 200)
			{
				printf("Espaço insuficiente.\nConteudo não armazenado:\n");
				while(i < n_lines)
					printf("%s\n", repo[i++].nome);
				break;
			}
		}
		(*medicamentos)[j].custo = repo[i].custo;
		(*medicamentos)[j].preco = repo[i].preco;
		(*medicamentos)[j].receita_med = repo[i].receita_med;
		(*medicamentos)[j].stock = repo[i].stock;
		if (k == 200)
			break;
		i++;
	}
	fclose(bin);
	free(repo);
	free(repo_gav);
	return (n_lines);
}

void	Venda(meds *medicamentos, drw *gavetas, int n_meds)
{
	char	str[50];
	//char	nif[9];
	int		op;
	int		temp;
	int		i;
	int		j;
	int		k;

	printf("\nNome do medicamento: ");
	scanf("%s", str);
	j = 0;
	while(j < n_meds && strcmp(str, medicamentos[j].nome))
		j++;
	if (j == n_meds)
	{
		op = 1;
		j = 0;
		i = 0;
		while(j < n_meds)
		{
			i = 0;
			k = 0;
			while (str[i] && medicamentos[j].nome[k] && str[i] == medicamentos[j].nome[k] && medicamentos[j].nome[k] != '_')
			{
				i++;
				k++;
			}
			if (medicamentos[j].nome[k] == '_')
			{
				temp = j;
				temp = stock(gavetas, &temp, 0);
				printf("%i - %s  Stock: %i Preco: %.2f EUR\n", op, medicamentos[j].nome, temp, medicamentos[j].preco);
				op++;
			}
			j++;
		}
		printf("Escolha o medicamento (0 para cancelar): ");
		scanf("%i", &op);
		j = 0;
		temp = 0;
		while(j < n_meds)
		{
			i = 0;
			k = 0;
			while (str[i] && medicamentos[j].nome[k] && str[i] == medicamentos[j].nome[k] && medicamentos[j].nome[k] != '_')
			{
				i++;
				k++;
			}
			if (medicamentos[j].nome[k] == '_')
			{
				temp++;
				if (temp == op)
					break;
			}
			j++;
		}
	}
	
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
		case 4: if(Encomenda(&medicamentos, &gavetas, &n_meds) == -1) {break;} 
			break;
		case 5: Venda(medicamentos, gavetas, n_meds);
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
	//if algo return -1 go to free
	free(medicamentos);
	free(gavetas);
}
