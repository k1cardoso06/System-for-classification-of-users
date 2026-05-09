#include <stdio.h>

void leitura_de_usuario(int id_user[], int acessos_dia[], int tempo_minutos[], int paginas_visitadas[], int numero_usuarios);
void classificacao_engajamento(int tempo_minutos[],int paginas_visitadas[],char classificacao_de_engajamento[], int numero_usuarios);
float calculo_media_tempo(int tempo_minutos[],int numero_usuarios);
float calculo_media_paginas(int paginas_visitadas[],int numero_usuarios);
int verificar_maior_tempo(int id_user[],int tempo_minutos[],int numero_usuarios);
int verificar_maior_paginas(int id_user[],int paginas_visitadas[],int numero_usuarios);
float calculo_altamente_engajados(char classificacao_de_engajamento[],int numero_usuarios);
void relatorio(int numero_usuarios, int maior_tempo_uso, int maior_paginas, float media_tempo_geral, float media_paginas_visitadas, float user_altamente_engajados);

int main()
{
    int opcao, numero_usuarios;

    printf("///////BEM-VINDO AO SISTEMA DE ENGAJAMENTO/////// \n");
    printf("Vamos fazer o seu primeiro cadastro, por favor digite os seguintes dados: \n");
    printf("\n");

    do
    {
        printf("Quantos usuarios gostaria de cadastrar? \n");
        scanf("%d", &numero_usuarios);
        printf("\n");

        while (numero_usuarios <= 0)
        {
            printf("Numero de usuarios invalido! Digite pelo menos 1: \n");
            scanf("%d", &numero_usuarios);
            printf("\n");
        }
        
        int id_user[numero_usuarios];
        int maior_tempo_uso, maior_paginas;
        int acessos_dia[numero_usuarios];
        int tempo_minutos[numero_usuarios];
        int paginas_visitadas[numero_usuarios];
        char classificacao_de_engajamento[numero_usuarios];
        float media_tempo_geral, media_paginas_visitadas, user_altamente_engajados;

        leitura_de_usuario(id_user,acessos_dia,tempo_minutos,paginas_visitadas,numero_usuarios);
        classificacao_engajamento(tempo_minutos,paginas_visitadas,classificacao_de_engajamento, numero_usuarios);
        media_tempo_geral = calculo_media_tempo(tempo_minutos,numero_usuarios);
        maior_tempo_uso = verificar_maior_tempo(id_user,tempo_minutos,numero_usuarios);
        media_paginas_visitadas = calculo_media_paginas(paginas_visitadas,numero_usuarios);
        maior_paginas = verificar_maior_paginas(id_user,paginas_visitadas,numero_usuarios);
        user_altamente_engajados = calculo_altamente_engajados(classificacao_de_engajamento,numero_usuarios);
        relatorio(numero_usuarios,maior_tempo_uso,maior_paginas,media_tempo_geral,media_paginas_visitadas,user_altamente_engajados);

        printf("Gostaria de cadastrar novamente? \n");
        printf("1 - SIM \n");
        printf("2 - NAO \n");
        scanf("%d", &opcao);

        while (opcao > 2 || opcao < 1)
        {
            printf("Opcao invalida, por favor escolha uma das disponiveis: \n");
            printf("1 - SIM \n");
            printf("2 - NAO \n");
            scanf("%d", &opcao);
        }
    } while (opcao != 2);
    
    return 0;
}

//leitura dos dados de cada usuario//
void leitura_de_usuario(int id_user[], int acessos_dia[], int tempo_minutos[], int paginas_visitadas[], int numero_usuarios){

    for (int i = 0; i < numero_usuarios; i++)
    {
        printf("Qual o ID do usuario? \n");
        int repetido;

        do
        {
            repetido = 0;
            scanf("%d", &id_user[i]);
            printf("\n");

            if (id_user[i] <= 0)
            {
                printf("Numero de id para usuario invalido, por favor digite um valor maior que 0! \n");
                repetido = 1;
                continue;
            }

            for (int j = 0; j < i; j++)
            {
                if (id_user[i] == id_user[j])
                {
                    printf("Id de usuario já existe, digite outra id! \n");
                    repetido = 1;
                    break;
                }
            }
        } while (repetido != 0);
        
        printf("Quantos acessos teve no dia? \n");
        scanf("%d", &acessos_dia[i]);
        printf("\n");

        while (acessos_dia[i] < 0)
        {
            printf("Numero de acessos eh invalido, por favor digite um valor sendo 0 ou maior! \n");
            scanf("%d", &acessos_dia[i]);
        }
        
        if (acessos_dia[i] == 0)
        {
            tempo_minutos[i] = 0;
            paginas_visitadas[i] = 0;
        }
        else
        {
            printf("Qual o tempo(minutos) do usuario? \n");
            scanf("%d", &tempo_minutos[i]);
            printf("\n");

            while (tempo_minutos[i] <= 0)
            {
                printf("Numero de minutos eh invalido, por favor digite um valor maior que 0! \n");
                scanf("%d", &tempo_minutos[i]);
            }
            
            printf("Quantas paginas visitou o usuario? \n");
            scanf("%d", &paginas_visitadas[i]);
            printf("\n");
            
            while (paginas_visitadas[i] <= 0)
            {
                printf("Numero de paginas eh invalido, por favor digite um valor sendo 1 ou maior! \n");
                scanf("%d", &paginas_visitadas[i]);
            }
        }
    }
}

//classificacao de cada usuario//
void classificacao_engajamento(int tempo_minutos[],int paginas_visitadas[],char classificacao_de_engajamento[], int numero_usuarios){

    for (int i = 0; i < numero_usuarios; i++)
    {
        if (tempo_minutos[i] >= 60 && paginas_visitadas[i] >= 10)
        {
            classificacao_de_engajamento[i] = 'A';
        }
        else if (tempo_minutos[i] >= 30 && tempo_minutos[i] < 60)
        {
            classificacao_de_engajamento[i] = 'M';
        }
        else
        {
            classificacao_de_engajamento[i] = 'P';
        }
    }
}

//calculo para saber media de tempo de todos//
float calculo_media_tempo(int tempo_minutos[],int numero_usuarios){

    float media_tempo_geral = 0;
    for (int i = 0; i < numero_usuarios; i++)
    {
        media_tempo_geral = media_tempo_geral + tempo_minutos[i];
    }
    
    return media_tempo_geral / numero_usuarios;
}

//calculo para saber media de paginas de todos//
float calculo_media_paginas(int paginas_visitadas[],int numero_usuarios){
    
    float media_paginas = 0;
    for (int i = 0; i < numero_usuarios; i++)
    {
        media_paginas = media_paginas + paginas_visitadas[i];
    }
    
    return media_paginas / numero_usuarios;
}

//verificar qual o usuario com maior tempo//
int verificar_maior_tempo(int id_user[],int tempo_minutos[],int numero_usuarios){
    int maior = tempo_minutos[0];
    int user = id_user[0];
    for (int i = 1; i < numero_usuarios; i++)
    {
        if (tempo_minutos[i] > maior)
        {
            maior = tempo_minutos[i];
            user = id_user[i];
        }
    }
    return user;
}

//verificar qual o usuario com maior paginas visitadas//
int verificar_maior_paginas(int id_user[],int paginas_visitadas[],int numero_usuarios){
    int maior = paginas_visitadas[0];
    int user = id_user[0];
    for (int i = 1; i < numero_usuarios; i++)
    {
        if (paginas_visitadas[i] > maior)
        {
            maior = paginas_visitadas[i];
            user = id_user[i];
        }
    }
    return user;
}

//calculo de porcentagem para altamente engajados//
float calculo_altamente_engajados(char classificacao_de_engajamento[],int numero_usuarios){
    int classificacao_a = 0;

    for (int i = 0; i < numero_usuarios; i++)
    {
        if (classificacao_de_engajamento[i] == 'A')
        {
            classificacao_a++;
        }
    }
    
    return (classificacao_a * 100.0) / numero_usuarios;
}

//relatorio final//
void relatorio(int numero_usuarios, int maior_tempo_uso, int maior_paginas, float media_tempo_geral, float media_paginas_visitadas, float user_altamente_engajados){

    printf("///////RELATORIO FINAL///////");
    printf("\n");

    printf("Numero de usuarios totais cadastrados: %d \n", numero_usuarios);
    printf("\n");

    printf("Usuario com maior tempo de uso: %d \n", maior_tempo_uso);
    printf("Usuario com maior numero de paginas visitadas: %d \n", maior_paginas);
    printf("Tempo medio de uso por parte dos usuarios: %.2f \n", media_tempo_geral);
    printf("Numero medio de paginas visitadas por usuarios: %.2f \n", media_paginas_visitadas);
    printf("Porcentagem de usuarios considerados altamente engajados: %.2f%% \n", user_altamente_engajados);
    printf("\n");
}