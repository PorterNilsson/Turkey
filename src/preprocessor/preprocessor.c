#include <stdio.h>

typedef enum {
    NORMAL,
    STRING,
    COMMENT,
    BACKSLASH,
    PRECOMMENT
} State;

int main(void) {

    FILE *input = fopen("../../tests/preprocessor/preprocessor_test.trky", "r");
    FILE *output = fopen("../../tests/preprocessor/preprocessor_test_preprocessed.trky", "w");

    State state = NORMAL;
    State returnState = NORMAL;
    int character;

    while ((character = fgetc(input)) != EOF) {
        switch (state) {
            case NORMAL:
                if (character == '\\') {
                    returnState = state;
                    state = BACKSLASH;
                }
                if (character == '"') {
                    state = STRING;
                }
                if (character == '/') {
                    state = PRECOMMENT;
                    returnState = NORMAL;
                    break;
                }
                fputc(character, output);
                break;
            case STRING:
                if (character == '\\') {
                    returnState = state;
                    state = BACKSLASH;
                }
                if (character == '"') {
                    state = NORMAL;
                }
                fputc(character, output);
                break;
            case PRECOMMENT:
                if (character == '/') {
                    state = COMMENT;
                    break;
                }
                state = returnState;
                fputc('/', output);
                fputc(character, output);
                break;
            case COMMENT:
                if (character == '\n') {
                    fputc(character, output);
                    state = NORMAL;
                }
                break;
            case BACKSLASH:
                fputc(character, output);
                state = returnState;
                break;
        }
    }

    fclose(input);
    fclose(output);

    return 0;
}
