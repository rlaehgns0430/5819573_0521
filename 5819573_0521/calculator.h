#ifndef CALCULATOR_H
#define CALCULATOR_H

#include <stdio.h>
#include <stdlib.h>

extern int infixToPostfix(char* infix, char* postfix);
extern int evalPostfix(char* postfix);
int precedence(char op);
