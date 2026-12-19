
#include <string.h>
#include <stdbool.h>

bool isPrefixString(char* s, char** words, int wordsSize) {
    int len = 0;
    int n = strlen(s);

    for (int i = 0; i < wordsSize; i++) {
        int k = strlen(words[i]);

        for (int j = 0; j < k; j++) {
            if (s[len] != words[i][j])
                return false;

            len++;

            if (len == n)
                return words[i][j + 1] == '\0';
        }
    }

    return false;
}






s = "iloveleetcode"
words = ["i","love","leetcode","apples"]

Output: true


Because "i" + "love" + "leetcode" = "iloveleetcode".