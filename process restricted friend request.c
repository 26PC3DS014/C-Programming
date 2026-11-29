#include <stdlib.h>
#include <stdbool.h>

int find(int parent[], int x) {
    if (parent[x] != x)
        parent[x] = find(parent, parent[x]);
    return parent[x];
}

bool* friendRequests(int n, int** restrictions, int restrictionsSize,
                     int* restrictionsColSize, int** requests,
                     int requestsSize, int* requestsColSize,
                     int* returnSize) {

    int* parent = (int*)malloc(n * sizeof(int));
    int* rank = (int*)calloc(n, sizeof(int));
    bool* ans = (bool*)malloc(requestsSize * sizeof(bool));

    for (int i = 0; i < n; i++)
        parent[i] = i;

    *returnSize = requestsSize;

    for (int i = 0; i < requestsSize; i++) {
        int u = find(parent, requests[i][0]);
        int v = find(parent, requests[i][1]);

        if (u == v) {
            ans[i] = true;
            continue;
        }

        bool allowed = true;

        for (int j = 0; j < restrictionsSize; j++) {
            int a = find(parent, restrictions[j][0]);
            int b = find(parent, restrictions[j][1]);

            if ((a == u && b == v) || (a == v && b == u)) {
                allowed = false;
                break;
            }
        }

        if (allowed) {
            ans[i] = true;

            if (rank[u] < rank[v]) {
                parent[u] = v;
            } else if (rank[u] > rank[v]) {
                parent[v] = u;
            } else {
                parent[v] = u;
                rank[u]++;
            }
        } else {
            ans[i] = false;
        }
    }

    free(parent);
    free(rank);

    return ans;
}