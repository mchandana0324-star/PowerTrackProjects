#include "text_editor.h"

/* function definition to display the text */
void displayText(TextEditor *editor)
{
    if(editor->head == NULL)
    {
        printf("\nEditor is empty.\n");
        return;
    }

    Node *temp = editor->head;
    int line = 1;
    printf("\n------------Text Editor--------------\n");

    while(temp != NULL)
    {
        printf("Line %d: %s", line, temp->line);

        if(temp == editor->cursor)
        {
            printf("    <-- Cursor");
        }
        printf("\n");

        temp = temp->next;
        line++;
    }
    printf("\nCurrent Position: Line %d, Column %d\n", editor->cursorLine, editor->cursorPos);
    printf("----------------------------------------\n");
}