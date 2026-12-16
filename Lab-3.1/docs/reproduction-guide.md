# Reproduction Guide

Run these commands from the repository directory.

## 1. Compile

    gcc -g -Wall -Wextra -std=c11 Lab-3.1/source/demo2.c -o Lab-3.1/source/demo2

## 2. Run the program

    ./Lab-3.1/source/demo2

## 3. Start GDB

    gdb ./Lab-3.1/source/demo2

## 4. Inspect the executable

    break main
    run
    info files
    print &data_global_var
    x/wx &data_global_var
    print text_string_literal
    x/s text_string_literal
    disassemble check_execution
    disassemble main
    x/4xb &data_global_var

## 5. Exit GDB

    quit

The output can be compared with the screenshots stored in
the Lab-3.1/screenshots directory.
