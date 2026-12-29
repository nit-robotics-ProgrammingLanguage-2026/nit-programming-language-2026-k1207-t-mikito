#include <stdio.h>

#define SIZE 10

int main(void)
{
    int table[SIZE];
    for (int i = 0; i < SIZE; i++) table[i] = -1;

    int q, x;
    char cmd[10];
    if (scanf("%d", &q) != 1) return 0;
    
    for (int i = 0; i < q; i++) {
        scanf("%s %d", cmd, &x);
        
        if (cmd[0] == 'i') {
            int del = -1;
        for (int step = 0; step < SIZE; step++) {
            int pos = ((x % SIZE) + SIZE + step) % SIZE;
            if (table[pos] == x) { del = -1; break; }
            if (table[pos] == -2 && del == -1) del = pos; 
            if (table[pos] == -1) {
                   if (del == -1) del = pos;
                   break;
            }
        }
        if (del != -1) table[del] = x;
        
        } else if (cmd[0] == 'd') {
        int step;
    for (step = 0; step < SIZE; step++) {
        int pos = ((x % SIZE) + SIZE + step) % SIZE;
        if (table[pos] == -1) break;
        if (table[pos] == x) { table[pos] = -2; break; }
        }
    }else if (cmd[0] == 'f') {
        int step;
        for (step = 0; step < SIZE; step++) {
            int pos = ((x % SIZE) + SIZE + step) % SIZE;
            if (table[pos] == -1) { step = SIZE; break; }
            if (table[pos] == x) break;
        }
        printf("%s\n", step < SIZE ? "FOUND" : "NOT_ FOUND");
        }
    }
    return 0;
}
