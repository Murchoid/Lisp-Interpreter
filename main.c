#include <stdlib.h>
#include <stdio.h>
#include "gc.h"
#include "object.h"

int main() {
    VM* vm = newVM();

    Object* a = newNumber(vm, 10);
    Object* b = newSymbol(vm, "hello");
    Object* pair = newPair(vm, a, b);

    push(vm, pair);

    printf("Before GC:\n");
    printObject(pair);
    printf("\n");

    gc_collect(vm);

    printf("After GC:\n");
    printObject(pair);
    printf("\n");

    pop(vm);
    gc_collect(vm);

    printf("After popping roots:\n");
    printObject(pair);
    
    free(vm);
}
