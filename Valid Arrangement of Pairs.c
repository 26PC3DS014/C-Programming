
#include <stdlib.h>

int cmp(const void *a, const void *b) {
    return (*(int *)a > *(int *)b) -
           (*(int *)a < *(int *)b);
}

int findIndex(int *arr, int n, int x) {
    int l = 0, r = n - 1;

    while (l <= r) {
        int mid = l + (r - l) / 2;

        if (arr[mid] == x)
            return mid;
        if (arr[mid] < x)
            l = mid + 1;
        else
            r = mid - 1;
    }
    return -1;
}

int** validArrangement(int** pairs, int pairsSize,
                       int* pairsColSize,
                       int* returnSize,
                       int** returnColumnSizes) {

    int n = pairsSize;
    int *values = malloc(2 * n * sizeof(int));

    for (int i = 0; i < n; i++) {
        values[2 * i] = pairs[i][0];
        values[2 * i + 1] = pairs[i][1];
    }

    qsort(values, 2 * n, sizeof(int), cmp);

    int m = 0;
    for (int i = 0; i < 2 * n; i++) {
        if (i == 0 || values[i] != values[i - 1])
            values[m++] = values[i];
    }

    int *head = malloc(m * sizeof(int));
    int *in = calloc(m, sizeof(int));
    int *out = calloc(m, sizeof(int));
    int *to = malloc(n * sizeof(int));
    int *next = malloc(n * sizeof(int));

    for (int i = 0; i < m; i++)
        head[i] = -1;

    int start = 0;

    for (int i = 0; i < n; i++) {
        int u = findIndex(values, m, pairs[i][0]);
        int v = findIndex(values, m, pairs[i][1]);

        to[i] = v;
        next[i] = head[u];
        head[u] = i;

        out[u]++;
        in[v]++;
    }

    for (int i = 0; i < m; i++) {
        if (out[i] - in[i] == 1) {
            start = i;
            break;
        }
    }

    int *stack = malloc((n + 1) * sizeof(int));
    int *path = malloc((n + 1) * sizeof(int));

    int top = 0, count = 0;
    stack[top++] = start;

    while (top > 0) {
        int u = stack[top - 1];

        if (head[u] != -1) {
            int e = head[u];
            head[u] = next[e];
            stack[top++] = to[e];
        } else {
            path[count++] = stack[--top];
        }
    }

    int **ans = malloc(n * sizeof(int *));
    *returnColumnSizes = malloc(n * sizeof(int));

    for (int i = 0; i < n; i++) {
        ans[i] = malloc(2 * sizeof(int));
        (*returnColumnSizes)[i] = 2;

        ans[i][0] = values[path[n - i]];
        ans[i][1] = values[path[n - i - 1]];
    }

    *returnSize = n;

    free(values);
    free(head);
    free(in);
    free(out);
    free(to);
    free(next);
    free(stack);
    free(path);

    return ans;
}


input:pairs = [[5,1],[4,5],[11,9],[9,4]]



output:[[11,9],[9,4],[4,5],[5,1]]