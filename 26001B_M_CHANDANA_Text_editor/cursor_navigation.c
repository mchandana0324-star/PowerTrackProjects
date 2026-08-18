#include "text_editor.h"

/* function definition for moving the cursor up */
void moveCursorUp(TextEditor *editor)
{
    // editor is empty
    if (editor->head == NULL)
    {
        return;
    }

    // cursor is already in 1st line
    if (editor->cursor->prev == NULL)
    {
        return;
    }

    // cursor is somwhere below the first line
    editor->cursor = editor->cursor->prev;
    editor->cursorLine--;

    if (editor->cursorPos > (int)strlen(editor->cursor->line))
        editor->cursorPos = (int)strlen(editor->cursor->line);
}

/* function definition for moving the cursor down */
void moveCursorDown(TextEditor *editor)
{
    // editor is empty
    if (editor->head == NULL)
    {
        return;
    }

    // cursor is already in last line
    if (editor->cursor->next == NULL)
    {
        return;
    }

    editor->cursor = editor->cursor->next;
    editor->cursorLine++;

    if (editor->cursorPos > (int)strlen(editor->cursor->line))
        editor->cursorPos = (int)strlen(editor->cursor->line);
}

/* function definition for moving the cursor to left */
void moveCursorLeft(TextEditor *editor)
{
    // editor is empty
    if (editor->head == NULL)
    {
        return;
    }

    //cursorpos == 0
    if(editor->cursorPos == 0)
    {
        return;
    }

    editor->cursorPos--;
}

/* function definition for moving the cursor to right */
void moveCursorRight(TextEditor *editor)
{
    // editor is empty
    if (editor->head == NULL)
    {
        return;
    }

    //cursor pos is end of the current line
    if(editor->cursorPos == (int)strlen(editor->cursor->line))
    {
        return;
    }

    editor->cursorPos++;
}