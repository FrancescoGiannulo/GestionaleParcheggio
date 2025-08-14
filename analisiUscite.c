#include "managementVeicoli.h"
#include <stdio.h>
#include "analisiUscite.h"
#include <stdlib.h>


void calcolaStatisticheUscite(RegistroUscita *registro[])
{
    float somme = 0;
    float max = -1;
    float min = __FLT_MAX__;
    float valori[100];
    int n = 0;

    // Estrai valori validi e calcola somma, max, min
    for (int i = 0; i < 100 && registro[i] != NULL; i++)
    {
        float t = registro[i]->tariffa;
        valori[n] = t;
        somme += t;
        if (t > max)
            max = t;
        if (t < min)
            min = t;
        n++;
    }

    if (n == 0)
    {
        printf("Nessuna uscita registrata.\n");
        return;
    }

    // Calcolo moda
    int modaIndice = 0, modaFrequenza = 0;
    for (int i = 0; i < n; i++)
    {
        int conta = 1;
        for (int j = i + 1; j < n; j++)
        {
            if (valori[i] == valori[j])
                conta++;
        }
        if (conta > modaFrequenza)
        {
            modaFrequenza = conta;
            modaIndice = i;
        }
    }

    // Calcolo mediana
    for (int i = 0; i < n - 1; i++)
    {
        for (int j = i + 1; j < n; j++)
        {
            if (valori[i] > valori[j])
            {
                float tmp = valori[i];
                valori[i] = valori[j];
                valori[j] = tmp;
            }
        }
    }

    float mediana;
    if (n % 2 == 1)
    {
        mediana = valori[n / 2];
    }
    else
    {
        mediana = (valori[n / 2 - 1] + valori[n / 2]) / 2.0f;
    }

    // Output
    printf("\nStatistiche Uscite:\n");
    printf("Numero uscite: %d\n", n);
    printf("Guadagno totale: %.2f\n", somme);
    printf("Guadagno medio: %.2f\n", somme / n);
    printf("Guadagno massimo: %.2f\n", max);
    printf("Guadagno minimo: %.2f\n", min);
    printf("Mediana tariffe: %.2f\n", mediana);
    printf("Moda tariffe: %.2f (frequenza %d)\n", valori[modaIndice], modaFrequenza);
}