#include "text_editor.h"

/* function definition to initialize the stack */
void initStack(Stack *stack)
{
    stack->actions = NULL;
    stack->top = -1;
    stack->capacity = 0;
}

/* function definition to check stack is empty or not*/
int isEmpty(Stack *stack)
{
    return (stack->top == -1);
}

/* function definition to push the text into the stack */
int push(Stack *stack, Action action)
{

    // capacity = 0
    if (stack->capacity == 0)
    {
        // allocate the capacity
        stack->actions = malloc(INITIAL_CAPACITY * sizeof(Action));

        if (stack->actions == NULL)
            return FAILURE;

        stack->capacity = INITIAL_CAPACITY;
    }

    // stack is full: resize
    if (stack->top == stack->capacity - 1)
    {
        int new_Capacity = stack->capacity * 2;

        Action *temp = realloc(stack->actions, new_Capacity * sizeof(Action));

        if (temp == NULL)
        {
            return FAILURE;
        }

        stack->actions = temp;
        stack->capacity = new_Capacity;

    }
    //push action
    stack->top++;
    stack->actions[stack->top] = action;

    return SUCCESS;
}

/* function declartion to pop the text from the stack */
int pop(Stack *stack, Action *action)
{
    //stack is empty
    if(isEmpty(stack))
        return FAILURE;

    //copy the top  action into the caller's Action
    *action = stack->actions[stack->top];
    stack->top--;

    return SUCCESS;
}

/* function definition to clear the stack */
void clearStack(Stack *stack)
{
    while(stack->top != -1)
    {
        free(stack->actions[stack->top].text);
        stack->top--;
    }

}