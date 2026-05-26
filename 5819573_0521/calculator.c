#include "calculator.h"
#include "ArrayStack.h"
#include <ctype.h>
#include <string.h>

int infixToPostfix(char* infix, char* postfix) 
{
    int idx = 0;
    int p_idx = 0;
    ArrayStack* opStack = createArrayStack(100, CHARACTER);
    stackElement item;

    printf("Transform:\n");

    for (idx = 0; infix[idx] != '\0'; idx++)
    {
        char ch = infix[idx];

        
        if (ch == ' ') continue;

        if (isdigit(ch)) 
        {
            postfix[p_idx++] = ch;
            postfix[p_idx++] = ' ';

            printf("- Postfix: %s| Stack: ", postfix);
            printArrayStack(opStack);
            printf("\n");
        }
        else if (ch == '(') 
        {
            item.operator = ch;
            pushArrayStack(opStack, item);
        }
        else if (ch == ')') 
        {
            while (!emptyArrayStack(opStack) && peekArrayStack(opStack).operator != '(') 
            {
                postfix[p_idx++] = popArrayStack(opStack).operator;
                postfix[p_idx++] = ' ';
            }
            popArrayStack(opStack); // '(' 제거
        }
        else if (ch == '+' || ch == '-' || ch == '*' || ch == '/') 
        {
            
            while (!emptyArrayStack(opStack) &&
                (precedence(peekArrayStack(opStack).operator) >= precedence(ch)))
            {
                postfix[p_idx++] = popArrayStack(opStack).operator;
                postfix[p_idx++] = ' ';
            }
            item.operator = ch;
            pushArrayStack(opStack, item);

            printf("- Postfix: %s| Stack: ", opStack->top == -1 ? postfix : postfix); // 포맷 조정
            printf("- Postfix: %s| Stack: ", postfix);
            printArrayStack(opStack);
            printf("\n");
        }
    }

    while (!emptyArrayStack(opStack))
    {
        postfix[p_idx++] = popArrayStack(opStack).operator;
        postfix[p_idx++] = ' ';
    }

    if (p_idx > 0) postfix[p_idx - 1] = '\0';
    else postfix[0] = '\0';

    printf("- Postfix: %s | Stack: \n", postfix);
    printf("\n- Result: %s\n\n", postfix);

    free(opStack->data);
    free(opStack);
    return 1;
}

int evalPostfix(char* postfix)
{
    ArrayStack* valueStack = createArrayStack(100, INTEGER);
    int idx = 0;
    stackElement item;

    printf("Eval:\n");
    printf("- Postfix: %s\n", postfix);

    for (idx = 0; postfix[idx] != '\0'; idx++) 
    {
        char ch = postfix[idx];

        if (ch == ' ') continue;

        if (isdigit(ch)) 
        {
            item.value = ch - '0';
            pushArrayStack(valueStack, item);

            printf("- Current: %c | Stack: ", ch);
            printArrayStack(valueStack);
            printf("\n");
        }
        else if (ch == '+' || ch == '-' || ch == '*' || ch == '/') 
        {
            
            int t1 = popArrayStack(valueStack).value;
            int t2 = popArrayStack(valueStack).value;
            int result = 0;

            switch (ch) 
            {
            case '+': result = t2 + t1; break;
            case '-': result = t2 - t1; break;
            case '*': result = t2 * t1; break;
            case '/': result = t2 / t1; break;
            }
            item.value = result;
            pushArrayStack(valueStack, item);

            printf("- Current: %c | Stack: ", ch);
            printArrayStack(valueStack);
            printf("\n");
        }
    }

    int final_res = popArrayStack(valueStack).value;
    printf("\n- Result: %d\n", final_res);

    free(valueStack->data);
    free(valueStack);
    return final_res;
}

int precedence(char op) 
{
    switch (op) 
    {
    case '(': case ')': return 0;
    case '+': case '-': return 1;
    case '*': case '/': return 2;
    default: return -1;
    }
}