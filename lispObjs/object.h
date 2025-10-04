#ifndef OBJECT_H
#define OBJECT_H
#include <stdbool.h>

typedef struct VirtualMachine VM;

typedef enum {
    OBJ_NUMBER,
    OBJ_SYMBOL,
    OBJ_PAIR
} ObjectType;

typedef struct Object {
    ObjectType type;
    bool marked;    // For GC
    struct Object* next;     // Linked list of all heap objects

    union {
        long number;          // If number
        char* symbol;          // If symbol
        struct {             // If pair (cons cell)
            struct Object* head;
            struct Object* tail;
        };
    };
} Object;

Object* newObject(VM* vm, ObjectType type);
Object* newNumber(VM *vm, int number);
Object* newSymbol(VM *vm,const char* symbol);
Object* newPair(VM *vm,Object* p1, Object* p2);
void printObject(Object* obj);
void printPair(Object* obj);


#endif
