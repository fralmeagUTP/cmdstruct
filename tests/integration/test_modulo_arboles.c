#include <stdio.h>

// Declaraciones externas para los runners de pruebas unitarias
extern void test_abb_run(void);
extern void test_avl_run(void);
extern void test_rn_run(void);
extern void test_tabla_hash_run(void);
extern void test_monticulo_binario_run(void);

int main(void) {
    printf("==========================================\n");
    printf(" INICIANDO PRUEBAS DEL MODULO DE ARBOLES\n");
    printf("==========================================\n\n");

    test_abb_run();
    printf("\n");
    
    test_avl_run();
    printf("\n");

    test_rn_run();
    printf("\n");

    test_tabla_hash_run();
    printf("\n");

    test_monticulo_binario_run();
    printf("\n");

    printf("==========================================\n");
    printf(" TODAS LAS PRUEBAS PASARON EXITOSAMENTE\n");
    printf("==========================================\n");

    return 0;
}
