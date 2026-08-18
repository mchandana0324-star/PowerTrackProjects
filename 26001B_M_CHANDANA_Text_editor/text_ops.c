#include "text_editor.h"

/* function definition for creating the node */
Node *createNode(const char *text)
{
    // create a node using DMA
    Node *newNode = malloc(sizeof(Node));

    if (newNode == NULL)
    {
        return NULL;
    }

    // memory allocation for line
    newNode->line = malloc(strlen(text) + 1);

    if (newNode->line == NULL)
    {
        free(newNode);
        return NULL;
    }

    // copy text to line
    strcpy(newNode->line, text);

    newNode->prev = NULL;
    newNode->next = NULL;

    return newNode;
}

/* function definition for inserting the text */
int insertText(TextEditor *editor, const char *text)
{
    // create a node
    Node *newNode = createNode(text);

    if (newNode == NULL)
    {
        return FAILURE;
    }

    // create an action
    Action action;
    action.operation = INSERT;

    // empty editor
    if (editor->head == NULL)
        action.line = 1;

    else // non empty editor
        action.line = editor->cursorLine + 1;

    // dynamically allocated copy
    action.text = malloc(strlen(text) + 1);

    if (action.text == NULL)
    {
        free(newNode->line);
        free(newNode);
        return FAILURE;
    }

    strcpy(action.text, text);

    // push the action
    if (push(&editor->undoStack, action) == FAILURE)
    {
        free(action.text);
        free(newNode->line);
        free(newNode);
        return FAILURE;
    }

    // new opeartion makes old redo history invalid
    clearStack(&editor->redoStack);

    // editor is empty
    if (editor->head == NULL)
    {
        editor->head = newNode;
        editor->tail = newNode;
        editor->cursor = newNode;
        editor->cursorLine = 1;
    }

    // cursor is on the last line
    else if (editor->cursor == editor->tail)
    {
        newNode->prev = editor->tail;
        editor->tail->next = newNode;
        editor->tail = newNode;
        editor->cursor = newNode;
        editor->cursorLine++;
    }

    // insert after the cursor like in the middle
    else
    {
        newNode->next = editor->cursor->next;
        newNode->prev = editor->cursor;

        editor->cursor->next->prev = newNode;
        editor->cursor->next = newNode;

        editor->cursor = newNode;
        editor->cursorLine++;
    }

    editor->cursorPos = strlen(text);

    return SUCCESS;
}

/* function definition for deleting the text */
int deleteText(TextEditor *editor)
{
    // editor is empty
    if (editor->head == NULL)
    {
        return FAILURE;
    }

    Node *temp = editor->cursor;

    // create delete action
    Action action;
    action.operation = DELETE;
    action.line = editor->cursorLine;

    // dynamically allocated copy
    action.text = malloc(strlen(temp->line) + 1);

    if (action.text == NULL)
    {
        return FAILURE;
    }
    strcpy(action.text, temp->line);

    // push the action
    if (push(&editor->undoStack, action) == FAILURE)
    {
        free(action.text);
        return FAILURE;
    }

    // new opeartion makes old redo history invalid
    clearStack(&editor->redoStack);

    // only one node
    if (editor->head == editor->tail)
    {
        editor->head = NULL;
        editor->tail = NULL;
        editor->cursor = NULL;
        editor->cursorLine = 1;
    }

    // deleting the head
    else if (editor->cursor == editor->head)
    {
        editor->head = editor->head->next;
        editor->head->prev = NULL;
        editor->cursor = editor->head;
        editor->cursorLine = 1;
    }

    // deleting the tail
    else if (editor->cursor == editor->tail)
    {
        editor->tail = editor->tail->prev;
        editor->tail->next = NULL;
        editor->cursor = editor->tail;
        editor->cursorLine--;
    }
    // deleting the middle node
    else
    {
        temp->prev->next = temp->next;
        temp->next->prev = temp->prev;
        editor->cursor = temp->next;
    }

    free(temp->line);
    free(temp);

    editor->cursorPos = 0;

    return SUCCESS;
}

/* function definition to undo the text */
int undo(TextEditor *editor)
{
    Action action;

    // check if undo is empty
    if (pop(&editor->undoStack, &action) == FAILURE)
    {
        return FAILURE;
    }

    // if the original operation was insert
    // undo->delete
    if (action.operation == INSERT)
    {
        if (deleteWithoutUndo(editor, action.line) == FAILURE)
        {
            // Restore the action back to undo stack
            push(&editor->undoStack, action);
            return FAILURE;
        }
    }

    // if the original operation was delete
    // undo->insert
    else if (action.operation == DELETE)
    {
        if (insertWithoutUndo(editor, action.text, action.line) == FAILURE)
        {
            // Restore the action back to undo stack
            push(&editor->undoStack, action);
            return FAILURE;
        }
    }

    // Move the action to redo stack
    if (push(&editor->redoStack, action) == FAILURE)
    {
        free(action.text);
        return FAILURE;
    }

    return SUCCESS;
}

/* function definition to redo the text */
int redo(TextEditor *editor)
{
    Action action;

    // check if redo is empty
    if (pop(&editor->redoStack, &action) == FAILURE)
    {
        return FAILURE;
    }

    // if the original operation was insert
    // Redo INSERT -> INSERT again
    if (action.operation == INSERT)
    {
        if (insertWithoutUndo(editor, action.text, action.line) == FAILURE)
        {
            // Restore the action back to redo stack
            push(&editor->redoStack, action);
            return FAILURE;
        }
    }

    // if the original operation was delete
    // Redo DELETE -> DELETE again
    else if (action.operation == DELETE)
    {
        if (deleteWithoutUndo(editor, action.line) == FAILURE)
        {
            // Restore the action back to redo stack
            push(&editor->redoStack, action);
            return FAILURE;
        }
    }

    // Move the action to undo stack
    if (push(&editor->undoStack, action) == FAILURE)
    {
        return FAILURE;
    }

    return SUCCESS;
}

/*function definition to free all the dynamically allocated memory*/
void freeEditor(TextEditor *editor)
{
    Node *temp = editor->head;

    // free all linked-list nodes
    while (temp != NULL)
    {
        Node *next = temp->next;

        free(temp->line);
        free(temp);

        temp = next;
    }

    // Free undo stack memory
    clearStack(&editor->undoStack);
    free(editor->undoStack.actions);

    // Free redo stack memory
    clearStack(&editor->redoStack);
    free(editor->redoStack.actions);
    
    //Reset editor pointers
    editor->head = NULL;
    editor->tail = NULL;
    editor->cursor = NULL;
}