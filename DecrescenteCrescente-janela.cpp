#include <stdio.h>
#include <locale.h>
#include <windows.h>

// --- VARIÁVEIS GLOBAIS
int Numero[10];

// --- PROTÓTIPOS
void gotoxy(int x, int y);
void Janela(int Col, int Lin, int Colunas, int Linhas, char Char);
int LerOpcao(int x);
void LinhaHorizontal(int Col, int Lin, int Colunas, char Char);
void LinhaVertical(int Col, int Lin, int Colunas, int Linhas, char Char);
void TextoJanela();

void DesenharCampos();
void LerNumeros();
void Ordenar();
void Mostrar();

// --- MAIN
int main()
{
    int Opcao, Col, Lin, Colunas, Linhas;
    char Char;

    setlocale(LC_ALL,"");
    system("color F0");
    system("MODE con cols=90 lines=25");

    do
    {
        system("cls");

        Janela(Col, Lin, Colunas, Linhas, Char);

        // ?? CORPO DO PROGRAMA
        DesenharCampos();
        LerNumeros();
        Ordenar();
        Mostrar();

        Opcao = LerOpcao(Opcao);

    } while (Opcao == 1);

    system("cls");
    system("pause>null");

    return 0;
}

// ---ENTRADA
void LerNumeros()
{
    int Col = 20;

    for (int i = 0; i < 10; i++)
    {
        gotoxy(Col+1,9); // dentro da caixa
        scanf("%d", &Numero[i]);
        Col += 6;
    }
}

// --- PROCESSAMENTO
void Ordenar()
{
    for (int i = 0; i < 9; i++)
    {
        for (int j = 0; j < 9 - i; j++)
        {
            if (Numero[j] > Numero[j+1])
            {
                int temp = Numero[j];
                Numero[j] = Numero[j+1];
                Numero[j+1] = temp;
            }
        }
    }
}

// --- SAÍDA
void Mostrar()
{
    int Col;

    // CRESCENTE
    Col = 20;
    for (int i = 0; i < 10; i++)
    {
        gotoxy(Col+1,14);
        printf("%3d", Numero[i]);
        Col += 6;
    }

    // DECRESCENTE
    Col = 20;
    for (int i = 9; i >= 0; i--)
    {
        gotoxy(Col+1,17);
        printf("%3d", Numero[i]);
        Col += 6;
    }
}

// --- DESENHO DAS CAIXAS
void DesenharCampos()
{
    int Col;

    // ENTRADA
    Col = 20;
    for (int i = 0; i < 10; i++)
    {
        gotoxy(Col,9);
        printf("[   ]");
        Col += 6;
    }

    // CRESCENTE
    Col = 20;
    for (int i = 0; i < 10; i++)
    {
        gotoxy(Col,14);
        printf("[   ]");
        Col += 6;
    }

    // DECRESCENTE
    Col = 20;
    for (int i = 0; i < 10; i++)
    {
        gotoxy(Col,17);
        printf("[   ]");
        Col += 6;
    }
}

// --- FUNÇÕES BASE

void gotoxy(int x, int y)
{
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE),(COORD){x-1,y-1});
}

void Janela(int Col, int Lin, int Colunas, int Linhas, char Char)
{
    Col = 1;
    Lin = 1;
    Char = '=';

    Colunas = 90;

    LinhaHorizontal(Col, Lin, Colunas, Char);
    LinhaHorizontal(Col, 4, Colunas, Char);
    LinhaHorizontal(Col, 6, Colunas, Char);
    LinhaHorizontal(Col, 11, Colunas, Char);
    LinhaHorizontal(Col, 20, Colunas, Char);
    LinhaHorizontal(Col, 22, Colunas, Char);
    LinhaHorizontal(Col, 24, Colunas, Char);

    Lin = 1;
    Linhas = 24;
    Char = '*';

    LinhaVertical(Col, Lin, Colunas, Linhas, Char);

    TextoJanela();
}

int LerOpcao(int y)
{
    gotoxy(10,23);
    scanf("%d", &y);

    while (y < 1 || y > 2)
    {
        gotoxy(10,21);
        printf("Opção inválida. Tecle enter");
		system("pause>null");
	    system("cls");
		
    return y;

        gotoxy(10,23);
        printf(" ");

        gotoxy(10,21);
        for (int i=1; i<=27; i++)
            printf(" ");

        gotoxy(10,23);
        scanf("%d", &y);
    }

    return y;
}

void LinhaHorizontal(int Col, int Lin, int Colunas, char Char)
{
    gotoxy(Col,Lin);
    for (int i=0; i < Colunas; i++)
        printf("%c", Char);
}

void LinhaVertical(int Col, int Lin, int Colunas, int Linhas, char Char)
{
    for (int i = 1; i < Linhas; i++)
    {
        gotoxy(Col,Lin+i);
        printf("%c", Char);

        gotoxy(Colunas,Lin+i);
        printf("%c", Char);
    }
}

void TextoJanela()
{
    gotoxy(28,2);
    printf("CMP1046 - LABORATÓRIO DE PROGRAMAÇÃO");

    gotoxy(32,3);
    printf("Prof: Aníbal Vicente Vieira");

    gotoxy(29,5);
    printf("Números: Crescentes e Decrescentes");


    gotoxy(42,13);
    printf("ORDEM CRESCENTE");

    gotoxy(42,16);
    printf("ORDEM DECRESCENTE");

    gotoxy(4,21);
    printf("Mens [");

    gotoxy(88,21);
    printf("]");

    gotoxy(3,23);
    printf("Opção [  ]  1 - Repetir  2 - Encerrar");
}
