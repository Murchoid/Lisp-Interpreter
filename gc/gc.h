#ifndef GC_H
#define GC_H
#include "object.h"

#define STACK_MAX 256

typedef struct VirtualMachine{
    Object* firstObject;       // Head of all allocated objects
    Object* stack[STACK_MAX];  // Root stack
    int stackSize;
    int numObjects;
    int maxObjects;
} VM;

VM* newVM();
void push(VM* vm, Object* value);
Object* pop(VM* vm);
void gc_collect(VM* vm);
void markAll(VM* vm);
void mark(Object* obj);
void sweep(VM* vm);

#endif
