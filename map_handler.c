#include <fcntl.h>
#include <unistd.h>
#include "my_bsq.h"

static const char* parse_map_dimensions(const char *buffer, int *rows, int *cols) {
    int i = 0;
    *rows = 0;
    while (buffer[i] >= '0' && buffer[i] <= '9') {
        *rows = (*rows) * 10 + (buffer[i] - '0');
        i++;
    }
    if (buffer[i] != '\n') return NULL;
    i++;

    const char *map_start = buffer + i;
    *cols = 0;
    while (map_start[*cols] != '\n' && map_start[*cols] != '\0') {
        (*cols)++;
    }
    return map_start;
}

static int fill_map_grid(Map *map, const char *map_start) {
    map->grid = malloc(map->rows * sizeof(char*));
    if (!map->grid) return 0;

    int i = 0;
    for (int r = 0; r < map->rows; r++) {
        map->grid[r] = malloc(map->cols * sizeof(char));
        if (!map->grid[r]) {
            for (int k = 0; k < r; k++) free(map->grid[k]);
            free(map->grid);
            return 0;
        }
        for (int c = 0; c < map->cols; c++) {
            map->grid[r][c] = map_start[i++];
        }
        if (map_start[i] == '\n') i++;
    }
    return 1;
}

Map* load_map(const char *filepath) {
    char buffer[1024 * 1024];
    int fd = open(filepath, 0);
    if (fd < 0) return NULL;
    int bytes_read = read(fd, buffer, sizeof(buffer));
    close(fd);
    if (bytes_read <= 0) return NULL;
    buffer[bytes_read] = '\0';

    Map *map = malloc(sizeof(Map));
    if (!map) return NULL;

    const char *map_start = parse_map_dimensions(buffer, &map->rows, &map->cols);
    if (!map_start || map->rows == 0 || map->cols == 0) {
        free(map);
        return NULL;
    }
    if (!fill_map_grid(map, map_start)) {
        free(map);
        return NULL;
    }
    return map;
}

void print_map(const Map *map) {
    for (int i = 0; i < map->rows; i++) {
        write(1, map->grid[i], map->cols);
        write(1, "\n", 1);
    }
}

void free_map(Map *map) {
    if (!map) return;
    for (int i = 0; i < map->rows; i++) {
        free(map->grid[i]);
    }
    free(map->grid);
    free(map);
}