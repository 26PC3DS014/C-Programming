
#include <stdlib.h>
#include <string.h>

char* resultingString(char* s) {
    int n = strlen(s);
    char* stack = (char*)malloc((n + 1) * sizeof(char));
    int top = 0;

    for (int i = 0; i < n; i++) {
        if (top > 0 &&
            (abs(stack[top - 1] - s[i]) == 1 ||
             abs(stack[top - 1] - s[i]) == 25)) {
            top--;
        } else {
            stack[top++] = s[i];
        }
    }

    stack[top] = '\0';
    return stack;
}



input:s = "abc"

output:"c"