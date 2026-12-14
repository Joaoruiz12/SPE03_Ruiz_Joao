
#include <stdio.h>

#define MAX_PROCESOS 10
#define MAX_SEGMENTOS 10000

typedef struct {
    int llegada;
    int rafaga;
    int restante;
    int fin;
    int respuesta;
    int primera;
    int retorno;
    int espera;
} Proceso;

typedef struct {
    int proceso;
    int inicio;
    int fin;
} Segmento;

int main(void) {
    Proceso p[MAX_PROCESOS];
    Segmento gantt[MAX_SEGMENTOS];

    int cola[MAX_PROCESOS];
    int frente = 0;
    int final = 0;
    int cantidad = 0;

    int n, q;
    int tiempo = 0;
    int completados = 0;
    int siguiente = 0;
    int total_segmentos = 0;

    double suma_ret = 0;
    double suma_esp = 0;
    double suma_resp = 0;

    printf("Numero de procesos (1-10): ");
    if (scanf("%d", &n) != 1 || n < 1 || n > MAX_PROCESOS) {
        printf("Numero de procesos invalido.\n");
        return 1;
    }

    for (int i = 0; i < n; i++) {
        printf("Llegada y rafaga de P%d: ", i + 1);

        if (scanf("%d %d", &p[i].llegada, &p[i].rafaga) != 2 ||
            p[i].llegada < 0 || p[i].rafaga <= 0) {
            printf("Datos invalidos.\n");
            return 1;
        }

        if (i > 0 && p[i].llegada < p[i - 1].llegada) {
            printf("Los procesos deben estar ordenados por llegada.\n");
            return 1;
        }

        p[i].restante = p[i].rafaga;
        p[i].fin = 0;
        p[i].respuesta = 0;
        p[i].primera = 1;
        p[i].retorno = 0;
        p[i].espera = 0;
    }

    printf("Quantum: ");
    if (scanf("%d", &q) != 1 || q <= 0) {
        printf("Quantum invalido.\n");
        return 1;
    }

    while (completados < n) {

        /* Agregar procesos que ya llegaron */
        while (siguiente < n && p[siguiente].llegada <= tiempo) {
            cola[final] = siguiente;
            final = (final + 1) % MAX_PROCESOS;
            cantidad++;
            siguiente++;
        }

        /* CPU inactiva si no hay procesos listos */
        if (cantidad == 0) {
            tiempo = p[siguiente].llegada;
            continue;
        }

        /* Sacar el primer proceso de la cola */
        int actual = cola[frente];
        frente = (frente + 1) % MAX_PROCESOS;
        cantidad--;

        if (p[actual].primera) {
            p[actual].respuesta = tiempo - p[actual].llegada;
            p[actual].primera = 0;
        }

        int ejecutar = q;
        if (p[actual].restante < q) {
            ejecutar = p[actual].restante;
        }

        int inicio = tiempo;
        tiempo += ejecutar;
        p[actual].restante -= ejecutar;

        /* Guardar segmento del Gantt */
        if (total_segmentos >= MAX_SEGMENTOS) {
            printf("Se excedio el limite de segmentos.\n");
            return 1;
        }

        gantt[total_segmentos].proceso = actual;
        gantt[total_segmentos].inicio = inicio;
        gantt[total_segmentos].fin = tiempo;
        total_segmentos++;

        /* Llegadas durante el turno, incluso al instante final */
        while (siguiente < n && p[siguiente].llegada <= tiempo) {
            cola[final] = siguiente;
            final = (final + 1) % MAX_PROCESOS;
            cantidad++;
            siguiente++;
        }

        if (p[actual].restante > 0) {
            /* El proceso vuelve al final de la cola */
            cola[final] = actual;
            final = (final + 1) % MAX_PROCESOS;
            cantidad++;
        } else {
            p[actual].fin = tiempo;
            completados++;
        }
    }

    /* Calcular metricas */
    for (int i = 0; i < n; i++) {
        p[i].retorno = p[i].fin - p[i].llegada;
        p[i].espera = p[i].retorno - p[i].rafaga;

        suma_ret += p[i].retorno;
        suma_esp += p[i].espera;
        suma_resp += p[i].respuesta;
    }

    printf("\nDIAGRAMA DE GANTT\n");
    for (int i = 0; i < total_segmentos; i++) {
        printf("P%d[%d-%d] ",
               gantt[i].proceso + 1,
               gantt[i].inicio,
               gantt[i].fin);
    }

    printf("\n\nMETRICAS\n");
    printf("Proceso Fin Retorno Espera Respuesta\n");

    for (int i = 0; i < n; i++) {
        printf("P%d       %d      %d      %d       %d\n",
               i + 1,
               p[i].fin,
               p[i].retorno,
               p[i].espera,
               p[i].respuesta);
    }

    printf("\nPROMEDIOS\n");
    printf("Retorno: %.2f\n", suma_ret / n);
    printf("Espera: %.2f\n", suma_esp / n);
    printf("Respuesta: %.2f\n", suma_resp / n);

    return 0;
}
