#include <stdio.h>

int data_global_var = 0x12345678;

const char *text_string_literal = " Text_Segment_Verification";

void check_execution(void)
{
    printf("Executing within the text segment instruction block.\n");
}

int main(void)
{
    printf("Addresses:\n");
    printf("Data (Global Initialized): %p\n", (void *)&data_global_var);
    printf("Text String (ROData): %p\n", (void *)text_string_literal);
    printf("Text Code (Function): %p\n", (void *)&check_execution);

    check_execution();

    printf("Ready for Text/Data segment inspection!\n");
    return 0;
}
