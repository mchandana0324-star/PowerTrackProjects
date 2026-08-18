/*
    NAME: M CHANDANA
    DATE: 18/08/2026
    BATCH: 26001B_145
    PROJECT NAME: TEXT EDITOR
    DESCRIPTION: This project is a Text Editor implementation in C using a doubly linked list to manage text lines.
    It support text insertion, deletion, cursor movement, and text display operations. It provide Undo and Redo 
    Functionality using dynal=mically resizable stacks. Dynamic memory allocation and proper memory cleanup are 
    used for efficient memory management.

*/

#include "text_editor.h"

/* function definition for initializing the editor */
void initEditor(TextEditor *editor)
{
    editor->head = NULL;
    editor->tail = NULL;
    editor->cursor = NULL;
    editor->cursorLine = 1; // treat first line as line1
    editor->cursorPos = 0;

    //initialize both stacks
    initStack(&editor->undoStack);
    initStack(&editor->redoStack);
}

/* main function */
int main()
{
    TextEditor editor;
    int choice;

    char text[1000];
    initEditor(&editor);

    while(1)
    {
        printf("\n=========== TEXT EDITOR ===========\n\n");
        printf("1. Insert Text\n");
        printf("2. Delete Text\n");
        printf("3. Move Cursor Up\n");
        printf("4. Move Cursor Down\n");
        printf("5. Move Cursor Left\n");
        printf("6. Move Cursor Right\n");
        printf("7. Undo\n");
        printf("8. Redo\n");
        printf("9. Display Text\n");
        printf("10. Exit\n");
        printf("\n===================================\n");

        printf("Enter your choice: ");
        scanf("%d", &choice);
        getchar();

        switch(choice)
        {
            //Insert Text
            case 1:
            {
                printf("Enter text: ");
                fgets(text, sizeof(text), stdin);

                text[strcspn(text, "\n")] = '\0';//remove the newline

                if(insertText(&editor, text) == SUCCESS)
                    printf("Text inserted successfully.\n");
                
                else
                    printf("Insertion failed.\n");

                break;
            }

            //Delete Text
            case 2:
            {
                if(deleteText(&editor) == SUCCESS)
                    printf("Text deleted successfully.\n");

                else
                    printf("Editor is Empty\n");

                break;
            }

            //Move cursor UP
            case 3:
                moveCursorUp(&editor);
                break;

            //Move cursor down
            case 4:
                moveCursorDown(&editor);
                break;

            //Move cursor left
            case 5:
                moveCursorLeft(&editor);
                break;

            //Move cursor right
            case 6:
                moveCursorRight(&editor);
                break;

            //undo the text
            case 7:
            {
                if(undo(&editor) == SUCCESS)
                    printf("Undo Successful.\n");
                else
                    printf("Nothing to undo.\n");
                break;
            }

            //redo the text
            case 8:
            {
                if(redo(&editor) == SUCCESS)
                    printf("Redo Successful.\n");
                else
                    printf("Nothing to redo.\n");
                break;
            }

            //display
            case 9:
                displayText(&editor);
                break;

            //Exit from the editor
            case 10:
                printf("Exiting editor...\n");

                freeEditor(&editor);
                 
                return 0;

            default:
                printf("Invalid choice!\n");
        }

    }

    return 0;
}


