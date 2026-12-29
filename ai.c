#include <stdio.h>
#include <string.h>

#define TABLE_SIZE 10
#define EMPTY -1
#define DELETED -2

static int hash_idx(int x) {
    int h = x % TABLE_SIZE;
    return (h < 0) ? h + TABLE_SIZE : h;
}

static void insert_key(int table[TABLE_SIZE], int x) {
    int start = hash_idx(x);
    int first_deleted = -1;

    for (int i = 0; i < TABLE_SIZE; i++) {
        int idx = (start + i) % TABLE_SIZE;
        if (table[idx] == x) {
            return; /* 既に存在すれば何もしない */
        }
        if (table[idx] == DELETED && first_deleted == -1) {
            first_deleted = idx;
        }
        if (table[idx] == EMPTY) {
            int target = (first_deleted != -1) ? first_deleted : idx;
            table[target] = x;
            return;
        }
    }

    if (first_deleted != -1) {
        table[first_deleted] = x;
    }
}

static void delete_key(int table[TABLE_SIZE], int x) {
    int start = hash_idx(x);
    for (int i = 0; i < TABLE_SIZE; i++) {
        int idx = (start + i) % TABLE_SIZE;
        if (table[idx] == EMPTY) {
            return;
        }
        if (table[idx] == x) {
            table[idx] = DELETED;
            return;
        }
    }
}

static void find_key(const int table[TABLE_SIZE], int x) {
    int start = hash_idx(x);
    for (int i = 0; i < TABLE_SIZE; i++) {
        int idx = (start + i) % TABLE_SIZE;
        if (table[idx] == EMPTY) {
            printf("NOT_FOUND\n");
            return;
        }
        if (table[idx] == x) {
            printf("FOUND\n");
            return;
        }
    }
    printf("NOT_FOUND\n");
}

int main(void) {
    int table[TABLE_SIZE];
    for (int i = 0; i < TABLE_SIZE; i++) {
        table[i] = EMPTY;
    }

    int q;
    if (scanf("%d", &q) != 1) {
        return 0;
    }

    for (int i = 0; i < q; i++) {
        char cmd[16];
        int x;
        if (scanf("%15s %d", cmd, &x) != 2) {
            break;
        }
        if (strcmp(cmd, "insert") == 0) {
            insert_key(table, x);
        } else if (strcmp(cmd, "delete") == 0) {
            delete_key(table, x);
        } else if (strcmp(cmd, "find") == 0) {
            find_key(table, x);
        }
    }

    return 0;
}
