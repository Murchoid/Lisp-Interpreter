#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include "gc.h"

VM* newVM() {
    VM* vm = malloc(sizeof(VM));
    if(vm == NULL){
        exit(1);
    }

    //initialize the values to nulls and 0s
    vm->stackSize = 0;
    vm->firstObject = NULL;
    vm->numObjects = 0;
    vm->maxObjects = 8;

    return vm;
}

void push(VM* vm, Object* value) {
    if(vm == NULL || value == NULL) {
        return;
    }

    if(vm->stackSize == STACK_MAX) {
        printf("\nStack overflow!\n");
        return;
    }

    vm->stack[vm->stackSize++] = value;
    
    return;
}

Object* pop(VM* vm) {
    if(vm == NULL) {
        return NULL;
    }
    if(vm->stackSize == 0) {
        printf("\nStack underflow!\n");
        return NULL;
    }    

   return vm->stack[--vm->stackSize];
}

void gc_collect(VM* vm) {
    markAll(vm);
    sweep(vm);
}

void markAll(VM* vm) {
    if(vm == NULL) {
        return;
    }
    for(int i = 0; i < vm->stackSize; i++) {
        mark(vm->stack[i]);
    }

    return;
}

void mark(Object* obj) {
    if(obj == NULL || obj->marked) {
        return;
    }
    obj->marked = true;

    if(obj->type == OBJ_PAIR) {
        mark(obj->head);
        mark(obj->tail);
    }
}

void sweep(VM* vm) {
    Object* prev = NULL;
    Object* obj = vm->firstObject;

    while(obj != NULL) {
        if(obj->marked == false) {
            Object* unreachable = obj;

            if(prev != NULL) {
                prev->next = obj;
            } else{
                vm->firstObject = obj;
            } 
                
            obj = obj->next;
            if(unreachable->type == OBJ_SYMBOL && unreachable->symbol != NULL) {
                free(unreachable->symbol);
            }

            free(unreachable);
            vm->numObjects--;
        } else {
            obj->marked = false;
            prev = obj;
            obj = obj->next;
        }
    }

    return;
}
