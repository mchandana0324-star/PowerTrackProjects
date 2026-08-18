/* header guards */
#ifndef TEXT_EDITOR_H
#define TEXT_EDITOR_H

/* header files */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define SUCCESS 0
#define FAILURE -1

#define INITIAL_CAPACITY 4

/* structure for node */
typedef struct node
{
    char *line;
    struct node *prev;
    struct node *next;
}Node;

/* operation type */
typedef enum
{
    INSERT,
    DELETE
} Operation;

/* structure for action */
typedef struct action
{
    Operation operation;
    char *text;
    int line;
}Action;

/* structure for stack */
typedef struct
{
    Action *actions;
    int top;
    int capacity;
}Stack;

/* structure for text editor */
typedef struct 
{
    Node *head;
    Node *tail;
    Node *cursor;

    int cursorLine;
    int cursorPos;

    Stack undoStack;
    Stack redoStack;
}TextEditor;

/* function declaration for initialize the editor */
void initEditor(TextEditor *editor);

/* function declaration for creating the node */
Node *createNode(const char *text);

/* function declaration for inserting the text */
int insertText(TextEditor *editor, const char *text);

/* function declaration for deleting the text */
int deleteText(TextEditor *editor);

/* function declaration to undo the text */
int undo(TextEditor *editor);

/* function declaration to redo the text */
int redo(TextEditor *editor);

/* function declaration to display the text */
void displayText(TextEditor *editor);

/* function declaration for moving the cursor up */
void moveCursorUp(TextEditor *editor);

/* function declaration for moving the cursor down */
void moveCursorDown(TextEditor *editor);

/* function declaration for moving the cursor to left */
void moveCursorLeft(TextEditor *editor);

/* function declaration for moving the cursor to right */
void moveCursorRight(TextEditor *editor);

/* function declaration to initialize the stack */
void initStack(Stack *stack);

/* function declartion to push the text into the stack */
int push(Stack *stack, Action action);

/* function declartion to pop the text from the stack */
int pop(Stack *stack, Action *action);

/* function declaration to check stack is empty or not*/
int isEmpty(Stack *stack);

/* function declaration to clear the stack */
void clearStack(Stack *stack);

/* function declaration to insert without undo the text */
int insertWithoutUndo(TextEditor *editor, const char *text, int line);

/* function declaration to delete without undo the text */
int deleteWithoutUndo(TextEditor *editor, int line);

/*function declaration to free all the dynamically allocated memory*/
void freeEditor(TextEditor *editor);

#endif