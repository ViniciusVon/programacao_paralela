

#include <iostream>
#include <vector>
#include <omp.h>
#include <cmath>
#include <string>
// Modularizando o projeto para ficar mais organizado
#include "exercicios.h"
using namespace std;

/*
Exercício 1 — “Hello World” Paralelo
a) Crie uma região paralela com #pragma omp parallel.
b) Cada thread deve imprimir uma mensagem indicando
    seu número (omp_get_thread_num()) e
    o total de threads (omp_get_num_threads()).
c) Configure o programa para rodar com 4 threads.
*/

// c) Configurar o programa para rodar com 4 threads
#define NUMERO_THREADS_EXERCICIO_01 4

#define TAMANHO_VETOR_EXERCICIO_02 100
#define TAMANHO_VETOR_EXERCICIO_03 1000000

std::string separadorExercicios = "===================================\n";

void exercicio1()
{
    // a) Criar uma região para paralela com a função de paralelização do openmp
    cout << "\nExercicio 01:\n"
         << endl;
#pragma omp parallel for num_threads(NUMERO_THREADS_EXERCICIO_01)
    for (int i = 0; i < NUMERO_THREADS_EXERCICIO_01; i++)
    {
        // b) Cada Thread deve imprimir uma mensagem indicando seu número e o total de threads a cada iteração
        printf_s("Thread numero: %d -> Numero Total de Threads: %d \n",
                 omp_get_thread_num(), omp_get_num_threads());
    }
}

/*
Exercício 2 — Paralelizando um for simples
a) Crie um vetor v de tamanho 100 e inicialize todos os elementos com o valor 1.
b) Escreva um loop sequencial que soma todos os elementos.
c) Refaça o loop com #pragma omp parallel for reduction(+:soma).
d) Compare os resultados e explique por que a diretiva reduction é necessária.
*/

void exercicio2()
{
    // a) Criando um vetor v (formato array) e inicializando todos com o valor de 1
    vector<vector<int>> vetor(TAMANHO_VETOR_EXERCICIO_02, vector<int>(1));

    int somaSequencial = 0, somaParalela = 0;

#pragma omp parallel
    {
        // Inicializa o vetor com todos os elementos contendo o valor de 1.
#pragma omp for
        for (int i = 0; i < TAMANHO_VETOR_EXERCICIO_02; i++)
        {
            vetor[i][0] = 1;
        }
    }

    // b) Escreva um loop sequencial que soma todos os elementos.
    for (int i = 0; i < TAMANHO_VETOR_EXERCICIO_02; i++)
    {
        somaSequencial += vetor[i][0];
    }

#pragma omp parallel
    {
        // c) refazer o loop utilizando o for reduction(+:soma)
#pragma omp for reduction(+ : somaParalela)
        for (int i = 0; i < TAMANHO_VETOR_EXERCICIO_02; i++)
            somaParalela += vetor[i][0];
    }

    cout << separadorExercicios
         << "\nExercicio 02:\n"
         << "Soma sequencial: " << somaSequencial << "\n"
         << "Soma Paralela: " << somaParalela << "\n"
         << endl;

    // d) Compare os resultados e explique por que a diretiva reduction é necessária.
    // Utilizando o reduction podemos garantir que as threads não irão sobrescrever umas às outras.
    // Com isso, o problema de threads em paralelo tentarem acessar o mesmo valor e causar concorrência não acontece mais.
}

/*
Exercício 3 — Expressão Vetorial
Implemente a expressão: a[i] = x[i]^2 + y[i]^2 + z[i]^2 para vetores de tamanho 1.000.000.
a) Faça a versão sequencial.
b) Paralelize com #pragma omp parallel for schedule(static).
c) Mostre o tempo total de execução em cada versão.
*/

void exercicio3()
{
    // a) Faça a versão sequencial
    vector<vector<int>> variaveis(TAMANHO_VETOR_EXERCICIO_03, vector<int>(3));           // x y z
    vector<vector<int>> resultadoSequencial(TAMANHO_VETOR_EXERCICIO_03, vector<int>(1)); // a -> Sequencial
    vector<vector<int>> resultadoParalelo(TAMANHO_VETOR_EXERCICIO_03, vector<int>(1));   // a -> Paralelo
    int entradaX, entradaY, entradaZ;

    // Entrada dos valores de x, y, z iniciais

    cout << separadorExercicios;
    cout << "Exercicio 3:\n";
    cout << "Qual o valor para x? ";
    cin >> entradaX;
    cout << "Qual o valor para y? ";
    cin >> entradaY;
    cout << "Qual o valor para z? ";
    cin >> entradaZ;

// For com a inicialização de todos os elementos do vetor a partir de X Y Z inseridos pelo usuário
#pragma omp parallel
    {
#pragma omp for
        for (int i = 0; i < TAMANHO_VETOR_EXERCICIO_03; i++)
        {
            variaveis[i][0] = entradaX;
            variaveis[i][1] = entradaY;
            variaveis[i][2] = entradaZ;
        }
    }

    double inicioSequencial = omp_get_wtime();
    // Sequencial
    for (int i = 0; i < TAMANHO_VETOR_EXERCICIO_03; i++)
    {
        resultadoSequencial[i][0] = pow(variaveis[i][0], 2) + pow(variaveis[i][1], 2) + pow(variaveis[i][2], 2);
    }

    double fimSequencial = omp_get_wtime();
    // b) Paralelize com #pragma omp parallel for schedule(static)
    double inicioParalelo = omp_get_wtime();
#pragma omp parallel
    {
#pragma omp for schedule(static)
        for (int i = 0; i < TAMANHO_VETOR_EXERCICIO_03; i++)
        {
            resultadoParalelo[i][0] = pow(variaveis[i][0], 2) + pow(variaveis[i][1], 2) + pow(variaveis[i][2], 2);
        }
    }
    double fimParalelo = omp_get_wtime();

    // c) Mostre o tempo total de execução em cada versão
    cout << "\nTempo Sequencial: " << (fimSequencial - inicioSequencial) << "\n"
         << "Resultado Sequencial: " << resultadoSequencial[0][0] << "\n" // Visto que o resultado será o mesmo para cada linha
         << "Tempo Paralelo: " << (fimParalelo - inicioParalelo) << "\n"
         << "Resultado Sequencial: " << resultadoParalelo[0][0] << "\n" // Visto que o resultado será o mesmo para cada linha
         << separadorExercicios
         << endl;
}

/*
Exercício 4 — Medindo tempo por thread
Adapte o código do exercício anterior para:
a) Medir e exibir o tempo total de execução.
b) Medir e exibir o tempo gasto por cada thread.
c) Mostrar quantas threads foram utilizadas no cálculo.
*/

void exercicio4()
{
    // a) Faça a versão sequencial
    vector<vector<int>> variaveis(TAMANHO_VETOR_EXERCICIO_03, vector<int>(3));           // x y z
    vector<vector<int>> resultadoSequencial(TAMANHO_VETOR_EXERCICIO_03, vector<int>(1)); // a -> Sequencial
    vector<vector<int>> resultadoParalelo(TAMANHO_VETOR_EXERCICIO_03, vector<int>(1));   // a -> Paralelo
    int entradaX, entradaY, entradaZ, numThreads;
    int totalThreadsSequencial = 0, totalThreadsParalelo = 0;

    // Entrada dos valores de x, y, z iniciais

    cout << separadorExercicios;
    cout << "Exercicio 4:\n";
    cout << "Qual o valor para x? ";
    cin >> entradaX;
    cout << "Qual o valor para y? ";
    cin >> entradaY;
    cout << "Qual o valor para z? ";
    cin >> entradaZ;

// For com a inicialização de todos os elementos do vetor a partir de X Y Z inseridos pelo usuário
#pragma omp parallel
    {
#pragma omp for
        for (int i = 0; i < TAMANHO_VETOR_EXERCICIO_03; i++)
        {
            variaveis[i][0] = entradaX;
            variaveis[i][1] = entradaY;
            variaveis[i][2] = entradaZ;
        }
    }

    double inicioSequencial = omp_get_wtime();
#pragma omp parallel
    {
        // Para buscar corretamente o valor do index do meu vetor e para calcular o valor por thread
        int id = omp_get_thread_num();
        double inicioThread = omp_get_wtime();

#pragma omp for
        // Sequencial ? para buscar os dados das threads acredito que precisa de utilizar o paralelismo
        for (int i = 0; i < TAMANHO_VETOR_EXERCICIO_03; i++)
        {
            resultadoSequencial[i][0] = pow(variaveis[i][0], 2) + pow(variaveis[i][1], 2) + pow(variaveis[i][2], 2);
        }

        double fimThread = omp_get_wtime();

#pragma omp critical
        {
            cout << "Thread " << id << " levou " << (fimThread - inicioThread) << " segundos.\n";
        }
    }
    totalThreadsSequencial = omp_get_max_threads();

    double fimSequencial = omp_get_wtime();
    // b) Paralelize com #pragma omp parallel for schedule(static)
    double inicioParalelo = omp_get_wtime();
#pragma omp parallel
    {
        // Para buscar corretamente o valor do index do meu vetor e para calcular o valor por thread
        int idParalelo = omp_get_thread_num();
        double inicioThreadParalelo = omp_get_wtime();
#pragma omp for schedule(static)
        for (int i = 0; i < TAMANHO_VETOR_EXERCICIO_03; i++)
        {
            resultadoParalelo[i][0] = pow(variaveis[i][0], 2) + pow(variaveis[i][1], 2) + pow(variaveis[i][2], 2);
        }

        double fimThreadParalelo = omp_get_wtime();
#pragma omp critical
        {
            cout << "Thread " << idParalelo << " levou " << (fimThreadParalelo - inicioThreadParalelo) << " segundos.\n";
        }

#pragma omp barrier
#pragma omp master
        {
            totalThreadsParalelo = omp_get_max_threads();
        }
    }
    double fimParalelo = omp_get_wtime();

    // c) Mostre o tempo total de execução em cada versão
    cout << "\nTempo Execucao Sequencial: " << (fimSequencial - inicioSequencial) << "\n"
         << "Total Threads Sequencial: " << totalThreadsSequencial << "\n"
         << "Resultado Sequencial: " << resultadoSequencial[0][0] << "\n" // Visto que o resultado será o mesmo para cada linha
         << "Tempo Execucao Paralelo: " << (fimParalelo - inicioParalelo) << "\n"
         << "Total Threads Paralelo: " << totalThreadsParalelo << "\n"
         << "Resultado Sequencial: " << resultadoParalelo[0][0] << "\n" // Visto que o resultado será o mesmo para cada linha
         << separadorExercicios
         << endl;
}

/*
Exercício 5 — Escalonamento
Use novamente o cálculo de a[i] = x[i]^2 + y[i]^2 + z[i]^2, mas:
a) Execute com schedule(static) e schedule(dynamic, 1000).
b) Compare os tempos em diferentes quantidades de threads (2, 4, 8).
c) Explique em quais situações static e dynamic são mais adequados.
*/

void exercicio5()
{
    cout << separadorExercicios;
    cout << "Exercicio 5 - Escalonamento:\n";

    // --- Declaração das variáveis e vetores ---
    vector<vector<int>> variaveis(TAMANHO_VETOR_EXERCICIO_03, vector<int>(3)); // x, y, z
    vector<vector<int>> resultado(TAMANHO_VETOR_EXERCICIO_03, vector<int>(1)); // resultado a[i]

    int entradaX, entradaY, entradaZ;

    cout << "Qual o valor para x? ";
    cin >> entradaX;
    cout << "Qual o valor para y? ";
    cin >> entradaY;
    cout << "Qual o valor para z? ";
    cin >> entradaZ;

    // Inicializa todos os elementos com os valores informados
#pragma omp parallel for
    for (int i = 0; i < TAMANHO_VETOR_EXERCICIO_03; i++)
    {
        variaveis[i][0] = entradaX;
        variaveis[i][1] = entradaY;
        variaveis[i][2] = entradaZ;
    }

    // --- Parte principal: testar escalonamentos com diferentes threads ---
    int numThreadsList[] = {2, 4, 8};

    for (int t : numThreadsList)
    {
        cout << "\n=== Testando com " << t << " threads ===\n";
        omp_set_num_threads(t);

        // a) Escalonamento STATIC
        double inicioStatic = omp_get_wtime();

#pragma omp parallel for schedule(static)
        for (int i = 0; i < TAMANHO_VETOR_EXERCICIO_03; i++)
        {
            resultado[i][0] = pow(variaveis[i][0], 2) + pow(variaveis[i][1], 2) + pow(variaveis[i][2], 2);
        }

        double fimStatic = omp_get_wtime();

        // b) Escalonamento DYNAMIC (com chunk de 1000)
        double inicioDynamic = omp_get_wtime();

#pragma omp parallel for schedule(dynamic, 1000)
        for (int i = 0; i < TAMANHO_VETOR_EXERCICIO_03; i++)
        {
            resultado[i][0] = pow(variaveis[i][0], 2) + pow(variaveis[i][1], 2) + pow(variaveis[i][2], 2);
        }

        double fimDynamic = omp_get_wtime();

        cout << "Tempo com schedule(static): " << (fimStatic - inicioStatic) << " segundos\n";
        cout << "Tempo com schedule(dynamic, 1000): " << (fimDynamic - inicioDynamic) << " segundos\n";
        cout << "Resultado exemplo: " << resultado[0][0] << "\n";
    }

    cout << separadorExercicios << endl;

    // c) Explicação conceitual
    /*
    Explicacao:
    schedule(static): divide as iteracoes igualmente entre as threads no inicio.
    Ideal quando cada iteracao leva aproximadamente o mesmo tempo de execucao.
    schedule(dynamic, 1000): distribui blocos de 1000 iteracoes conforme as threads terminam.
    Ideal quando as iteracoes tem duracao desigual, evitando que threads fiquem ociosas.
    */
}
