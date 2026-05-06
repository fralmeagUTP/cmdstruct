#include "app/app.h"
#include <stdlib.h>
#include <stdio.h>

int main(void) {
    setvbuf(stdout, NULL, _IONBF, 0);
    app_ejecutar();
    return EXIT_SUCCESS;
}
