# More Data Structures

## The Stack

We looked at linked lists in the [memory management](../MemoryManagement/memory_management.md) section.

Here we will look at another common data structure `The Stack`. A stack is a Last In First Out (LIFO) data structure, as opposed to a queue, which is a First In First Out (FIFO).

Have you ever seen a pound coin holder (or am I the only one old enough)? A tube with a plate sat on a spring. As you push each coin in it is pushed lower down. The last one you put on is the first one to come off. It is a stack.

### Implementing a stack using an array
To implement this in C we would have to

    - initialise the stack
    - allow an item to be put on (push)
    - get an item off (pop)
    - do any necessary checks to make sure it isn't full

First lets declare the stack itself.

```C++
#define MAX_STACK_SIZE 10

typedef struct
{
    int items[MAX_STACK_SIZE];
    int top;
} IntStack;
```
Here I am creating a typedef that inside has an array (I've used a constant to set the size of the array), it also had an integer which is going to hold the index of the top of the stack. Note we are implementing a stack using the tools we have. Here I'm using an array, so the maximum sized stack is already defined. I could make this more efficient by using memory allocation and pointers, and I will later.


Here is a Markdown table and structured breakdown showing both stack representations after pushing `10`, `20`, and `30` (with `30` at the top).

### Array-Based Stack (`IntStack`, `top = 2`)

| Index | `0` | `1` | `2` | `3` | `4` .. `MAX - 1` |
| --- | --- | --- | --- | --- | --- |
| **Value** | `10` | `20` | `30` | *(unused)* | *(unused)* |
| **Pointer / Index** |  |  | **Top (`top = 2`)** |  |  |

* **Push:** Increment `top`, then write the new item into `items[top]`.
* **Pop:** Read `items[top]`, then decrement `top`.
* **Limit:** Capped by `MAX_STACK_SIZE`.

The way this is implemented, using arrays,  top` is moving and pointing always at the top of the stack and hence at the next item to be `popped`.

We need something to initialise the stack.
```C++
//pass in a pointer to the stack
void init_stack(IntStack *stack)
{
    stack->top = -1; //indicate that nothing is in it
}
```
Check to see if the stack is empty.
```C++
int is_empty(const IntStack *stack)
{
    if (stack->top == -1)
    {
        return 1; //true
    }

    return 0; //false
}
```

Now check to see if it is full.
```c++
int is_full(const IntStack *stack)
{
    if (stack->top == MAX_STACK_SIZE - 1)
    {
        return 1;
    }

    return 0;
}
```
Add something to the stack (push).
```C++
int push(IntStack *stack, int value)
{
    if (is_full(stack))
    {
        printf("Stack overflow: cannot push %d\n", value);
        return 0;
    }

    stack->top++; //put it at the next empty cell
    stack->items[stack->top] = value;
    return 1;
}
```
Get an item from the stack (the top item). Pop.

```c++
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
```

Now we can use those functions to creat and use a stack.

```c++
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
```

---

## A pointer-based stack
We didn't get the advantages of dynamic memory allocation by using an array, but you got to understand how a stack worked. A better solution is to only use the memory you need, i.e. the stack grows and shrinks. **included here for completeness only**, the above is fine for this module.

Using pointers adds moderate complexity. You move from a simple index (`top`) into a fixed array to managing **pointer arithmetic** or **dynamically allocated heap nodes**.

### Two Ways to Use Pointers

**Linked list with `malloc()` and `free()` (noticeably more complex but more efficient):** Each item is a heap-allocated `Node` holding a `value` and a `next` pointer. You no longer have a fixed capacity or `is_full()` check, but you must check `malloc()` for `NULL`, update `next` pointers carefully on `push()` and `pop()`, and `free()` nodes so memory does not leak.

### Example: Pointer-Based Stack with `malloc()` and `free()`

```c++
#include <stdio.h>
#include <stdlib.h>

typedef struct Node
{
    int value;
    struct Node *next;
} Node;

typedef struct
{
    Node *top;
} PointerStack;

void init_stack(PointerStack *stack)
{
    stack->top = NULL;
}

int is_empty(const PointerStack *stack)
{
    if (stack->top == NULL)
    {
        return 1;
    }

    return 0;
}

int push(PointerStack *stack, int value)
{
    Node *new_node = malloc(sizeof(*new_node));
    if (new_node == NULL)
    {
        printf("Memory allocation failed\n");
        return 0;
    }

    new_node->value = value;
    new_node->next = stack->top;
    stack->top = new_node;
    return 1;
}

int pop(PointerStack *stack, int *out_value)
{
    if (is_empty(stack))
    {
        printf("Stack underflow: stack is empty\n");
        return 0;
    }

    Node *old_top = stack->top;
    *out_value = old_top->value;
    stack->top = old_top->next;
    free(old_top);
    return 1;
}

void clear_stack(PointerStack *stack)
{
    int discarded = 0;

    while (!is_empty(stack))
    {
        pop(stack, &discarded);
    }
}

int main(void)
{
    PointerStack stack;
    int value = 0;

    init_stack(&stack);

    push(&stack, 10);
    push(&stack, 20);
    push(&stack, 30);

    while (!is_empty(&stack))
    {
        if (pop(&stack, &value))
        {
            printf("Popped: %d\n", value);
        }
    }

    clear_stack(&stack);
    return 0;
}

```

### Extra Things You Must Watch Out For

* **Order of pointer updates in `push()` and `pop()`:** Save `old_top` before advancing `stack->top = old_top->next;`, otherwise you lose the address needed to call `free()`.
* **Null pointer checks:** Always check `new_node == NULL` after `malloc()` and `stack->top == NULL` before reading `stack->top->value`.
* **Cleanup on exit:** Any unpopped nodes left on the heap need `free()` before the program exits.
### Pointer-Based Stack (`PointerStack`, `top` -> `30`)

| Node Role | Top Node | Middle Node | Bottom Node | End |
| --- | --- | --- | --- | --- |
| **Address / Link** | `stack->top` | `node_30->next` | `node_20->next` | `NULL` |
| **Stored Value** | `30` | `20` | `10` | — |

* **Push:** Allocate a new `Node`, set `new_node->next = stack->top`, and set `stack->top = new_node`.
* **Pop:** Read `stack->top->value`, save `old_top = stack->top`, advance `stack->top = old_top->next`, and `free(old_top)`.
* **Limit:** Grows dynamically on the heap until memory runs out.