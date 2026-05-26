#ifndef ARRAY_STACK_H
#define ARRAY_STACK_H

#include <stdio.h>
#include <stdlib.h>

typedef enum 
{
    CHARACTER, INTEGER
} stackType;

typedef union 
{
    char operator;
    int value;
} stackElement;

typedef struct arrayStack 
{
    stackElement* data;
    int top;
    int size;
    stackType type;
} ArrayStack;

ArrayStack* createArrayStack(int size, stackType type);
int pushArrayStack(ArrayStack* s, stackElement item);
stackElement popArrayStack(ArrayStack* s);
void printArrayStack(ArrayStack* s);
int emptyArrayStack(ArrayStack* s);
int fullArrayStack(ArrayStack* s);
stackElement peekArrayStack(ArrayStack* s);