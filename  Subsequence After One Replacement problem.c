
#include <stdbool.h>
#include <string.h>
#include <stdlib.h>

bool canMakeSubsequence(char* s, char* t) {
    int n = strlen(s);
    int m = strlen(t);

    if (n > m) return false;

    int *left = malloc((n + 1) * sizeof(int));
    int *right = malloc((n + 1) * sizeof(int));

    left[0] = 0;
    int j = 0;

    for (int i = 0; i < n; i++) {
        while (j < m && s[i] != t[j])
            j++;

        if (j == m) {
            left[i + 1] = -1;
            for (int k = i + 2; k <= n; k++)
                left[k] = -1;
            break;
        }

        j++;
        left[i + 1] = j;
    }

    right[n] = m;
    j = m - 1;

    for (int i = n - 1; i >= 0; i--) {
        while (j >= 0 && s[i] != t[j])
            j--;

        if (j < 0) {
            right[i] = -1;
            for (int k = i - 1; k >= 0; k--)
                right[k] = -1;
            break;
        }

        right[i] = j;
        j--;
    }

    bool ans = false;

    for (int i = 0; i < n; i++) {
        if (left[i] != -1 &&
            right[i + 1] != -1 &&
            left[i] < right[i + 1]) {
            ans = true;
            break;
        }
    }

    free(left);
    free(right);

    return ans;
}



input:s = "cat"
t = "chat"



output:true


Time Complexity: o(n+m) (with string lengths cached for strict linear time).
Space Complexity: 0(1)