// Only for the browser demo. It replaces fgets() and getchar() for keyboard
// input, so the program in src/main.c runs on the web page without any change.

#include <emscripten.h>
#include <stdio.h>
#include <stdlib.h>

EM_JS_DEPS(web_input, "$stringToNewUTF8");

EM_ASYNC_JS(char *, waitForLine, (void), {
    const line = await Module.readLine();
    return stringToNewUTF8(line + "\n");
});

char *__real_fgets(char *text, int size, FILE *file);

static char *line = NULL;
static int position = 0;

int __wrap_getchar(void) {
    if (line == NULL || line[position] == '\0') {
        free(line);
        line = waitForLine();
        position = 0;
    }

    return (unsigned char) line[position++];
}

char *__wrap_fgets(char *text, int size, FILE *file) {
    if (file != stdin)
        return __real_fgets(text, size, file);

    int length = 0;

    while (length < size - 1) {
        char c = (char) __wrap_getchar();
        text[length++] = c;

        if (c == '\n')
            break;
    }

    text[length] = '\0';

    return text;
}
