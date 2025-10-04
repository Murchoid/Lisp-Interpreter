#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include "gc.h"
#include "object.h"

Object* newObject(VM* vm, ObjectType type) {
    if (vm->numObjects == vm->maxObjects) {
        gc_collect(vm);
    }

    Object* object = malloc(sizeof(Object));

    if(object == NULL) {
        return NULL;
    }

    switch(type) {
        case OBJ_PAIR:
            object->head = NULL;
            object->tail = NULL;
        break;
        case OBJ_SYMBOL:
            object->symbol = NULL;
        break;
        case OBJ_NUMBER:
            object->number = 0;
        break;
    }

    object->type = type;
    object->marked = false;

    // Link into VM’s object list
    object->next = vm->firstObject;
    vm->firstObject = object;
    vm->numObjects++;

    return object;
}

//Object helepes
Object* newNumber(VM *vm, int number) {
    Object* newObj = newObject(vm, OBJ_NUMBER);
    if(newObj == NULL) {
        return NULL;
    }

    newObj->number = number;

    return newObj;
}

Object* newSymbol(VM *vm,const char* symbol) {
    Object* newObj = newObject(vm, OBJ_SYMBOL);
    if(newObj == NULL) {
        return NULL;
    }

    newObj->symbol = strdup(symbol);

    return newObj;
}

Object* newPair(VM *vm,Object* p1, Object* p2) {
    if(p1 == NULL || p2 == NULL) {
        return NULL;
    }

    Object* newObj = newObject(vm, OBJ_PAIR);
    if(newObj == NULL) {
        return NULL;
    }

    newObj->head = p1;
    newObj->tail = p2;

    return newObj;
}

void printObject(Object* obj) {
    if (obj == NULL) {
        printf("nil");
        return;
    }

    switch (obj->type) {
        case OBJ_NUMBER:
            printf("%d", obj->number);
            break;
        case OBJ_SYMBOL:
            printf("%s", obj->symbol);
            break;
        case OBJ_PAIR:
            printPair(obj);
            break;
    }
}

void printPair(Object* obj) {
    printf("(");
    printObject(obj->head);
    printf(" . ");
    printObject(obj->tail);
    printf(")");
}
