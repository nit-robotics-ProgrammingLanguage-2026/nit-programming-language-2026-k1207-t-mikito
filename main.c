#include <stdio.h>
#include <string.h>

#define N 10
#define EMPTY -1
#define DEL -2

int main(void) {
    int t[N];
    for (int i = 0; i < N; i++) t[i] = EMPTY;

    int q;
    if (scanf("%d", &q) != 1) return 0;

    while (q--) {
        char cmd[16];
        int x;
        if (scanf("%15s %d", cmd, &x) != 2) break;

        int h = ((x % N) + N) % N;

        if (strcmp(cmd, "insert") == 0) {
            int del_idx = -1, dup = 0;
            for (int i = 0; i < N; i++) {
                int k = (h + i) % N;
                if (t[k] == x) { dup = 1; break; }
                if (t[k] == DEL && del_idx == -1) del_idx = k;
                if (t[k] == EMPTY) {
                    t[del_idx != -1 ? del_idx : k] = x;
                    dup = 1;
                    break;
                }
            }
            if (!dup && del_idx != -1) t[del_idx] = x;
        } else if (strcmp(cmd, "delete") == 0) {
            for (int i = 0; i < N; i++) {
                int k = (h + i) % N;
                if (t[k] == EMPTY) break;
                if (t[k] == x) { t[k] = DEL; break; }
            }
        } else if (strcmp(cmd, "find") == 0) {
            int found = 0;
            for (int i = 0; i < N; i++) {
                int k = (h + i) % N;
                if (t[k] == EMPTY) break;
                if (t[k] == x) { found = 1; break; }
            }
            puts(found ? "FOUND" : "NOT_FOUND");
        }
    }
    return 0;
}