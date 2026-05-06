#include "controllers/controlador_grafo.h"
#include "tads/grafo.h"
#include "ui/salida_consola.h"
#include "utils/entrada.h"
#include "utils/errores.h"
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

static Grafo *g_grafo = NULL;

void controlador_grafo_crear(void) {
    int dirigido_opt;
    if (g_grafo != NULL) {
        grafo_destruir(&g_grafo);
        exito_mostrar("Grafo anterior destruido.");
    }
    
    if (entrada_leer_entero("Crear grafo dirigido? (1 = Si, 0 = No): ", &dirigido_opt)) {
        g_grafo = grafo_crear(dirigido_opt == 1);
        if (g_grafo) {
            exito_mostrar("Grafo creado correctamente.");
        } else {
            error_mostrar("Error al crear el grafo (memoria?).");
        }
    }
    entrada_pausar();
}

void controlador_grafo_agregar_vertice(void) {
    if (!g_grafo) {
        error_mostrar("Primero debe crear un grafo.");
        entrada_pausar();
        return;
    }
    int vertice;
    if (entrada_leer_entero("Ingrese el ID del vertice: ", &vertice)) {
        GrafoEstado estado = grafo_insertar_vertice(g_grafo, vertice);
        if (estado == GRAFO_OK) {
            exito_mostrar("Vertice agregado.");
        } else {
            error_mostrar(grafo_estado_cadena(estado));
        }
    }
    entrada_pausar();
}

void controlador_grafo_agregar_arista(void) {
    if (!g_grafo) {
        error_mostrar("Primero debe crear un grafo.");
        entrada_pausar();
        return;
    }
    int origen, destino, peso;
    if (entrada_leer_entero("Vertice origen: ", &origen) &&
        entrada_leer_entero("Vertice destino: ", &destino) &&
        entrada_leer_entero("Peso: ", &peso)) {
        
        GrafoEstado estado = grafo_insertar_arista(g_grafo, origen, destino, peso);
        if (estado == GRAFO_OK) {
            exito_mostrar("Arista agregada.");
        } else {
            error_mostrar(grafo_estado_cadena(estado));
        }
    }
    entrada_pausar();
}

void controlador_grafo_bfs(void) {
    if (!g_grafo) {
        error_mostrar("Primero debe crear un grafo.");
        entrada_pausar();
        return;
    }
    int inicio;
    if (entrada_leer_entero("Vertice de inicio: ", &inicio)) {
        GrafoRecorrido rec = grafo_bfs(g_grafo, inicio);
        if (rec.estado == GRAFO_OK) {
            printf("\nRecorrido BFS: ");
            for (size_t i = 0; i < rec.cantidad; i++) {
                printf("%d ", rec.vertices[i]);
            }
            printf("\n");
            grafo_liberar_recorrido(&rec);
        } else {
            error_mostrar(grafo_estado_cadena(rec.estado));
        }
    }
    entrada_pausar();
}

void controlador_grafo_dfs(void) {
    if (!g_grafo) {
        error_mostrar("Primero debe crear un grafo.");
        entrada_pausar();
        return;
    }
    int inicio;
    if (entrada_leer_entero("Vertice de inicio: ", &inicio)) {
        GrafoRecorrido rec = grafo_dfs(g_grafo, inicio);
        if (rec.estado == GRAFO_OK) {
            printf("\nRecorrido DFS: ");
            for (size_t i = 0; i < rec.cantidad; i++) {
                printf("%d ", rec.vertices[i]);
            }
            printf("\n");
            grafo_liberar_recorrido(&rec);
        } else {
            error_mostrar(grafo_estado_cadena(rec.estado));
        }
    }
    entrada_pausar();
}

void controlador_grafo_dijkstra(void) {
    if (!g_grafo) {
        error_mostrar("Primero debe crear un grafo.");
        entrada_pausar();
        return;
    }
    int origen, destino;
    if (entrada_leer_entero("Vertice origen: ", &origen) &&
        entrada_leer_entero("Vertice destino: ", &destino)) {
        GrafoCamino cam = grafo_dijkstra(g_grafo, origen, destino);
        if (cam.estado == GRAFO_OK) {
            if (cam.existe) {
                printf("\nCamino encontrado (costo total: %d)\n", cam.costo_total);
                for (size_t i = 0; i < cam.cantidad; i++) {
                    printf("(%d -> %d) peso: %d\n", cam.aristas[i].origen, cam.aristas[i].destino, cam.aristas[i].peso);
                }
            } else {
                error_mostrar("No existe camino entre esos vertices.");
            }
            grafo_liberar_camino(&cam);
        } else {
            error_mostrar(grafo_estado_cadena(cam.estado));
        }
    }
    entrada_pausar();
}

void controlador_grafo_bellman_ford(void) {
    if (!g_grafo) {
        error_mostrar("Primero debe crear un grafo.");
        entrada_pausar();
        return;
    }
    int origen, destino;
    if (entrada_leer_entero("Vertice origen: ", &origen) &&
        entrada_leer_entero("Vertice destino: ", &destino)) {
        GrafoCamino cam = grafo_bellman_ford(g_grafo, origen, destino);
        if (cam.estado == GRAFO_OK) {
            if (cam.existe) {
                printf("\nCamino encontrado (costo total: %d)\n", cam.costo_total);
                for (size_t i = 0; i < cam.cantidad; i++) {
                    printf("(%d -> %d) peso: %d\n", cam.aristas[i].origen, cam.aristas[i].destino, cam.aristas[i].peso);
                }
            } else {
                error_mostrar("No existe camino entre esos vertices.");
            }
            grafo_liberar_camino(&cam);
        } else {
            error_mostrar(grafo_estado_cadena(cam.estado));
        }
    }
    entrada_pausar();
}

void controlador_grafo_prim(void) {
    if (!g_grafo) {
        error_mostrar("Primero debe crear un grafo.");
        entrada_pausar();
        return;
    }
    int inicio;
    if (entrada_leer_entero("Vertice de inicio: ", &inicio)) {
        GrafoCamino cam = grafo_prim(g_grafo, inicio);
        if (cam.estado == GRAFO_OK) {
            if (cam.existe) {
                printf("\nMST encontrado (costo total: %d)\n", cam.costo_total);
                for (size_t i = 0; i < cam.cantidad; i++) {
                    printf("(%d - %d) peso: %d\n", cam.aristas[i].origen, cam.aristas[i].destino, cam.aristas[i].peso);
                }
            } else {
                error_mostrar("No se pudo formar el MST desde ese vertice (grafo desconectado?).");
            }
            grafo_liberar_camino(&cam);
        } else {
            error_mostrar(grafo_estado_cadena(cam.estado));
        }
    }
    entrada_pausar();
}

void controlador_grafo_kruskal(void) {
    if (!g_grafo) {
        error_mostrar("Primero debe crear un grafo.");
        entrada_pausar();
        return;
    }
    GrafoCamino cam = grafo_kruskal(g_grafo);
    if (cam.estado == GRAFO_OK) {
        if (cam.existe) {
            printf("\nMST encontrado (costo total: %d)\n", cam.costo_total);
            for (size_t i = 0; i < cam.cantidad; i++) {
                printf("(%d - %d) peso: %d\n", cam.aristas[i].origen, cam.aristas[i].destino, cam.aristas[i].peso);
            }
        } else {
            error_mostrar("No se pudo formar el MST (grafo desconectado o vacio).");
        }
        grafo_liberar_camino(&cam);
    } else {
        error_mostrar(grafo_estado_cadena(cam.estado));
    }
    entrada_pausar();
}

void controlador_grafo_mostrar(void) {
    if (!g_grafo) {
        error_mostrar("Primero debe crear un grafo.");
        entrada_pausar();
        return;
    }
    size_t V = grafo_orden(g_grafo);
    size_t E = grafo_tamano(g_grafo);
    bool dirigido = grafo_es_dirigido(g_grafo);
    
    printf("\nINFORMACION DEL GRAFO:\n");
    printf("- Orden (Vertices): %zu\n", V);
    printf("- Tamano (Aristas lógicas): %zu\n", E);
    printf("- Tipo: %s\n", dirigido ? "Dirigido" : "No dirigido");
    
    int *vertices = NULL;
    size_t cant_v = 0;
    if (grafo_obtener_vertices(g_grafo, &vertices, &cant_v) == GRAFO_OK) {
        printf("- Lista de Vertices: ");
        for (size_t i = 0; i < cant_v; i++) {
            printf("%d ", vertices[i]);
        }
        printf("\n");
        free(vertices);
    }
    
    GrafoArista *aristas = NULL;
    size_t cant_e = 0;
    if (grafo_obtener_aristas(g_grafo, &aristas, &cant_e) == GRAFO_OK) {
        printf("- Lista de Aristas:\n");
        for (size_t i = 0; i < cant_e; i++) {
            printf("  %d -> %d (peso: %d)\n", aristas[i].origen, aristas[i].destino, aristas[i].peso);
        }
        free(aristas);
    }
    
    entrada_pausar();
}

void controlador_grafo_limpiar(void) {
    if (g_grafo) {
        grafo_destruir(&g_grafo);
    }
}
