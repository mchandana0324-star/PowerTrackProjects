#include "text_editor.h"

/* function definition to delete without undo the text */
int deleteWithoutUndo(TextEditor *editor, int line)
{
    if (editor->head == NULL)
        return FAILURE;

    Node *temp = editor->head;
    int currentLine = 1;

    // Find the required line
    while (temp != NULL && currentLine < line)
    {
        temp = temp->next;
        currentLine++;
    }

    if (temp == NULL)
    {
        return FAILURE;
    }

    // Deleting the only node

    if (temp == editor->head && temp == editor->tail)
    {
        editor->head = NULL;
        editor->tail = NULL;
        editor->cursor = NULL;
        editor->cursorLine = 1;
        editor->cursorPos = 0;
    }

    // Deleting the 1st node
    else if (temp == editor->head)
    {
        editor->head = temp->next;
        editor->head->prev = NULL;
        editor->cursor = editor->head;
        editor->cursorLine = 1;
        editor->cursorPos = 0;
    }

    // Deleting the last node
    else if (temp == editor->tail)
    {
        editor->tail = temp->prev;
        editor->tail->next = NULL;
        editor->cursor = editor->tail;
        editor->cursorLine = line - 1;
        editor->cursorPos = 0;
    }

    //Deleting the middle node
    else
    {
        temp->prev->next = temp->next;
        temp->next->prev = temp->prev;
        editor->cursor = temp->next;
        editor->cursorLine = line;
        editor->cursorPos = 0;
    }

    free(temp->line);
    free(temp);

    return SUCCESS;
}