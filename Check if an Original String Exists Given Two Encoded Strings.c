
#include <string.h>
#include <stdbool.h>
#include <ctype.h>

int memo[41][41][2001];

bool dfs(char *s1, char *s2, int i, int j, int diff)
{
    if (i == strlen(s1) && j == strlen(s2))
        return diff == 0;

    if (memo[i][j][diff + 1000] != -1)
        return memo[i][j][diff + 1000];

    bool ans = false;
    int n1 = strlen(s1);
    int n2 = strlen(s2);

    if (diff == 0 && i < n1 && j < n2 &&
        isalpha(s1[i]) && isalpha(s2[j]))
    {
        if (s1[i] == s2[j])
            ans = dfs(s1, s2, i + 1, j + 1, 0);
    }

    int num = 0;

    for (int k = i; k < n1 && k < i + 3 &&
         isdigit(s1[k]); k++)
    {
        num = num * 10 + s1[k] - '0';

        if (dfs(s1, s2, k + 1, j, diff + num))
            ans = true;
    }

    num = 0;

    for (int k = j; k < n2 && k < j + 3 &&
         isdigit(s2[k]); k++)
    {
        num = num * 10 + s2[k] - '0';

        if (dfs(s1, s2, i, k + 1, diff - num))
            ans = true;
    }

    if (diff > 0 && j < n2 && isalpha(s2[j]))
    {
        if (dfs(s1, s2, i, j + 1, diff - 1))
            ans = true;
    }

    if (diff < 0 && i < n1 && isalpha(s1[i]))
    {
        if (dfs(s1, s2, i + 1, j, diff + 1))
            ans = true;
    }

    return memo[i][j][diff + 1000] = ans;
}

bool possiblyEquals(char* s1, char* s2)
{
    memset(memo, -1, sizeof(memo));

    return dfs(s1, s2, 0, 0, 0);
}



input:s1 = "internationalization"
s2 = "i18n"



output:true