#include <stdio.h>

#define MAX_STACK_SIZE 10

typedef struct
{
    int items[MAX_STACK_SIZE];
    int top;
} IntStack;

void init_stack(IntStack *stack)
{
    stack->top = -1;
}

int is_empty(const IntStack *stack)
{
    if (stack->top == -1)
    {
        return 1;
    }

    return 0;
}

int is_full(const IntStack *stack)
{
    if (stack->top == MAX_STACK_SIZE - 1)
    {
        return 1;
    }

    return 0;
}

int push(IntStack *stack, int value)
{
    if (is_full(stack))
    {
        printf("Stack overflow: cannot push %d\n", value);
        return 0;
    }

    stack->top++;
    stack->items[stack->top] = value;
    return 1;
}

int pop(IntStack *stack, int *out_value)
{
    if (is_empty(stack))
    {
        printf("Stack underflow: stack is empty\n");
        return 0;
    }

    *out_value = stack->items[stack->top];
    stack->top--;
    return 1;
}

int main(void)
{
    IntStack stack;
    int value = 0;

    init_stack(&stack);

    push(&stack, 10);
    push(&stack, 20);
    push(&stack, 30);

    while (!is_empty(&stack))
    {
        pop(&stack, &value);
        printf("Popped: %d\n", value);
    }

    return 0;
}