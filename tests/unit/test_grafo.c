#include "tads/grafo.h"
#include <assert.h>
#include <stdio.h>

static void test_grafo_dirigido_conteos(void)
{
    Grafo *g = grafo_crear(true);
    assert(g != NULL);

    assert(grafo_orden(g) == 0U);
    assert(grafo_tamano(g) == 0U);

    assert(grafo_insertar_vertice(g, 1) == GRAFO_OK);
    assert(grafo_insertar_vertice(g, 2) == GRAFO_OK);
    assert(grafo_insertar_vertice(g, 3) == GRAFO_OK);
    assert(grafo_orden(g) == 3U);
    assert(grafo_tamano(g) == 0U);

    assert(grafo_insertar_arista(g, 1, 2, 10) == GRAFO_OK);
    assert(grafo_insertar_arista(g, 2, 3, 20) == GRAFO_OK);
    assert(grafo_insertar_arista(g, 3, 1, 30) == GRAFO_OK);
    assert(grafo_tamano(g) == 3U);

    assert(grafo_eliminar_arista(g, 2, 3) == GRAFO_OK);
    assert(grafo_tamano(g) == 2U);

    assert(grafo_eliminar_vertice(g, 1) == GRAFO_OK);
    assert(grafo_orden(g) == 2U);
    assert(grafo_tamano(g) == 0U);

    grafo_destruir(&g);
    assert(g == NULL);
}

static void test_grafo_no_dirigido_conteos(void)
{
    Grafo *g = grafo_crear(false);
    assert(g != NULL);

    assert(grafo_insertar_vertice(g, 1) == GRAFO_OK);
    assert(grafo_insertar_vertice(g, 2) == GRAFO_OK);
    assert(grafo_insertar_vertice(g, 3) == GRAFO_OK);

    assert(grafo_insertar_arista(g, 1, 2, 5) == GRAFO_OK);
    assert(grafo_insertar_arista(g, 2, 3, 7) == GRAFO_OK);
    assert(grafo_tamano(g) == 2U);

    assert(grafo_existe_arista(g, 1, 2) == true);
    assert(grafo_existe_arista(g, 2, 1) == true);
    assert(grafo_eliminar_arista(g, 1, 2) == GRAFO_OK);
    assert(grafo_existe_arista(g, 1, 2) == false);
    assert(grafo_existe_arista(g, 2, 1) == false);
    assert(grafo_tamano(g) == 1U);

    assert(grafo_eliminar_vertice(g, 2) == GRAFO_OK);
    assert(grafo_orden(g) == 2U);
    assert(grafo_tamano(g) == 0U);

    grafo_destruir(&g);
    assert(g == NULL);
}

static void test_grafo_no_dirigido_bucle(void)
{
    Grafo *g = grafo_crear(false);
    assert(g != NULL);

    assert(grafo_insertar_vertice(g, 1) == GRAFO_OK);
    assert(grafo_insertar_vertice(g, 2) == GRAFO_OK);

    assert(grafo_insertar_arista(g, 1, 1, 9) == GRAFO_OK);
    assert(grafo_insertar_arista(g, 1, 2, 4) == GRAFO_OK);
    assert(grafo_tamano(g) == 2U);

    assert(grafo_eliminar_vertice(g, 1) == GRAFO_OK);
    assert(grafo_orden(g) == 1U);
    assert(grafo_tamano(g) == 0U);

    grafo_destruir(&g);
    assert(g == NULL);
}

void test_grafo_run(void)
{
    printf("--- Ejecutando pruebas unitarias de Grafo ---\n");
    test_grafo_dirigido_conteos();
    test_grafo_no_dirigido_conteos();
    test_grafo_no_dirigido_bucle();
    printf("Pruebas de Grafo pasaron OK.\n");
}
