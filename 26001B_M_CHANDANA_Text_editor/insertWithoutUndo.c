#include "text_editor.h"

/* function definition to insert without undo the text */
int insertWithoutUndo(TextEditor *editor, const char *text, int line)
{
    // create a node
    Node *newNode = createNode(text);

    if (newNode == NULL)
    {
        return FAILURE;
    }

    // editor is empty
    if (editor->head == NULL)
    {
        editor->head = newNode;
        editor->tail = newNode;
        editor->cursor = newNode;
        editor->cursorLine = 1;
        editor->cursorPos = strlen(text);

        return SUCCESS;
    }

    //Insert at the beginning
    if(line == 1)
    {
        newNode->next = editor->head;
        newNode->prev = NULL;

        editor->head->prev = newNode;
        editor->head = newNode;

        editor->cursor = newNode;
        editor->cursorLine = 1;
        editor->cursorPos = strlen(text);

        return SUCCESS;
    }

    //find the node currently at the required line
    Node *temp = editor->head;
    int currentLine = 1;

    while(temp != NULL && currentLine < line)
    {
        temp = temp->next;
        currentLine++;
    }

    //insert at the end
    if(temp == NULL)
    {
        newNode->prev = editor->tail;
        newNode->next = NULL;

        editor->tail->next = newNode;
        editor->tail = newNode;

        editor->cursor = newNode;
        editor->cursorLine = line;
        editor->cursorPos = strlen(text);

        return SUCCESS;

    }

    //insert before temp
    newNode->prev = temp->prev;
    newNode->next = temp;

    temp->prev->next = newNode;
    temp->prev = newNode;

    editor->cursor = newNode;
    editor->cursorLine = line;
    editor->cursorPos = strlen(text);

    return SUCCESS;
}