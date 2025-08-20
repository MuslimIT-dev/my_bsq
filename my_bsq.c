#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include "my_bsq.h"

int min(int a, int b, int c) {
    int m = a < b ? a : b;
    return m < c ? m : c;
}

char **read_map(const char *filename, int *n, int *m) {
    int fd = open(filename, 0);
    if (fd < 0) return NULL;

    char buf[10240];
    int r = read(fd, buf, sizeof(buf));
    if (r <= 0) { close(fd); return NULL; }

    int i = 0;
    *n = 0;
    while (i < r && buf[i] != '\n') {
        *n = (*n) * 10 + (buf[i] - '0');
        i++;
    }
    i++;

    *m = 0;
    while (i + *m < r && buf[i + *m] != '\n') (*m)++;

    char **map = malloc(*n * sizeof(char*));
    for (int row = 0; row < *n; row++) {
        map[row] = malloc(*m * sizeof(char));
        for (int col = 0; col < *m; col++) {
            if (i >= r) { close(fd); return NULL; }
            map[row][col] = buf[i++];
        }
        if (buf[i] == '\n') i++;
    }

    close(fd);
    return map;
}

void find_largest_square(char **map, int n, int m, int *max_i, int *max_j, int *max_size) {
    int *prev = calloc(m, sizeof(int));
    int *curr = calloc(m, sizeof(int));
    *max_size = 0;

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            if (map[i][j] == 'o') curr[j] = 0;
            else {
                if (i == 0 || j == 0) curr[j] = 1;
                else curr[j] = 1 + min(prev[j], curr[j-1], prev[j-1]);
                if (curr[j] > *max_size) {
                    *max_size = curr[j];
                    *max_i = i;
                    *max_j = j;
                }
            }
        }
        int *tmp = prev; prev = curr; curr = tmp;
    }
    free(prev);
    free(curr);
}

void fill_square(char **map, int max_i, int max_j, int size) {
    for (int i = max_i - size + 1; i <= max_i; i++)
        for (int j = max_j - size + 1; j <= max_j; j++)
            map[i][j] = 'x';
}

void print_map(char **map, int n, int m) {
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++)
            write(1, &map[i][j], 1);
        write(1, "\n", 1);
    }
}

void free_map(char **map, int n) {
    for (int i = 0; i < n; i++)
        free(map[i]);
    free(map);
}

int my_bsq(int argc, char *argv[]) {
    if (argc != 2) {
        const char *msg = "Usage: ./my_bsq map_file\n";
        write(2, msg, 28);
        return 1;
    }

    int n, m;
    char **map = read_map(argv[1], &n, &m);
    if (!map) {
        const char *msg = "Error reading file\n";
        write(2, msg, 19);
        return 1;
    }

    int max_i, max_j, max_size;
    find_largest_square(map, n, m, &max_i, &max_j, &max_size);
    fill_square(map, max_i, max_j, max_size);
    print_map(map, n, m);
    free_map(map, n);

    return 0;
}
