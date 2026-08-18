# Text Editor in C

## Description

This project is a menu-driven Text Editor implemented in C using a doubly linked list.
It supports text insertion, deletion, cursor navigation, and displaying the current text.
Undo and Redo operations are implemented using dynamically resizable stacks.
The project also demonstrates dynamic memory allocation and proper memory management.

## Features

- Insert text
- Delete text
- Move cursor up
- Move cursor down
- Move cursor left
- Move cursor right
- Display text
- Undo operation
- Redo operation
- Clear redo history after a new edit
- Dynamic memory allocation
- Proper memory deallocation
- Makefile-based compilation

## Data Structures Used

### Doubly Linked List

Each line of text is stored in a node containing:

- Text of the line
- Pointer to the previous node
- Pointer to the next node

### Stack

Two dynamically resizable stacks are used:

- `undoStack` - stores previous editing operations
- `redoStack` - stores undone operations that can be reapplied

## Project Structure

```text
text_editor/
│
├── main.c
├── text_editor.h
├── text_ops.c
├── cursor_navigation.c
├── deleteWithoutUndo.c
├── insertWithoutUndo.c
├── stack.c
├── display.c
├── Makefile
└── README.md
