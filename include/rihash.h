/*
 * rihash
 *
 * A simple, easy-to-use hash table library in C with a clear and
 * understandable API. This is a single-header library.
 *
 * Features:
 *   - Single-header, easy to integrate
 *   - Standards compliance
 *   - Portability
 *   - Minimal dependencies
 *
 * License:
 * MIT License
 *
 * Disclaimer:
 *
 * This library is the author's first attempt at a data structure library in C.
 * As a beginner, the author cannot guarantee the absence of bugs or defects.
 * The software is provided "as is", without warranty of any kind, express or
 * implied. Use at your own risk. Feedback and discussion are welcome.
 *
 * Usage:
 *
 * #define RIHASH_IMPLEMENTATION
 * #include "rihash.h"
 *
 * int main(void) {
 *     hash_table table;
 *     hash_table_init(&table);
 *
 *     hash_table_insert("score", 100, &table);
 *     int *value = hash_table_get_int("score", table);
 *     if (value) {
 *         printf("%d\n", *value);
 *     }
 *     printf("%zu\n", table.size);
 *
 *     // Re-inserting an existing key overwrites its value.
 *     hash_table_insert("score", 10.0, &table);
 *     double *d = hash_table_get_double("score", table);
 *     if (d) {
 *         printf("%lf\n", *d);
 *     }
 *
 *     hash_table_delete("score", &table);
 *     printf("%zu\n", table.size);
 *
 *     return 0;
 * }
 */

#ifndef RIHASH_H
#define RIHASH_H

#include <stddef.h>

#define INIT_CAPACITY 64
#define LOAD_FACTOR 0.75

#define hash_table_insert(key, value, table) _Generic((value), \
    int: hash_table_insert_int, \
    long: hash_table_insert_long, \
    float: hash_table_insert_float, \
    double: hash_table_insert_double, \
    char*: hash_table_insert_string \
    )(key, value, table)

typedef enum {SLOT_EMPTY, SLOT_OCCUPIED, SLOT_TOMB} slot_state;
typedef enum {SLOT_FOUND, SLOT_NOT_FOUND, SLOT_FULL} find_result;

typedef struct {
    size_t size;
    size_t capacity;
    size_t tomb_number;
    char **key;
    void **value;
    slot_state *state;
} hash_table;


int hash_table_init(hash_table *table);


int hash_table_insert_int(const char *key, int value, hash_table *table);
int hash_table_insert_long(const char *key, long value, hash_table *table);
int hash_table_insert_float(const char *key, float value, hash_table *table);
int hash_table_insert_double(const char *key, double value, hash_table *table);
int hash_table_insert_string(const char *key, char *value, hash_table *table);

int *hash_table_get_int(const char *key, const hash_table *table);
long *hash_table_get_long(const char *key, const hash_table *table);
float *hash_table_get_float(const char *key, const hash_table *table);
double *hash_table_get_double(const char *key, const hash_table *table);
char **hash_table_get_string(const char *key, const hash_table *table);

int hash_table_contain(const char *key, const hash_table *table);
size_t hash_table_size(const hash_table *table);
int hash_table_delete(const char *key, hash_table *table);
int hash_table_free(hash_table *table);
int hash_table_clear(hash_table *table);
#endif

#ifdef RIHASH_IMPLEMENTATION
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <stdio.h>

static int check_capacity(hash_table *table);
static size_t hash_function(const char *string, size_t capacity);
static find_result find_slot(const char *key, const hash_table *table, size_t *index);

int hash_table_init(hash_table *table) {
    table->size = 0;
    table->capacity = INIT_CAPACITY;
    table->tomb_number = 0;
    table->key = (char **)calloc(table->capacity, sizeof(char*));
    table->value = (void **)calloc(table->capacity, sizeof(void*));
    table->state = (slot_state *)calloc(table->capacity, sizeof(slot_state));

    if (!table->key || !table->value || !table->state) {
        free(table->key); free(table->value); free(table->state);
        fprintf(stderr, "Function: hash_table_init.\n"
                        "info: Malloc failed!\n"
                        "errno = %d: %s\n", errno, strerror(errno));
        return -1;
    }
    return 0;
}

int hash_table_insert_int(const char *key, int value, hash_table *table) {
    if (check_capacity(table)) {
        fprintf(stderr, "Function: hash_table_insert_int.\n"
                        "Info: check_capacity error.\n");
        return -1;
    }

    size_t index;
    find_result result = find_slot(key, table, &index);
    if (result == SLOT_FOUND) {
        int *new_value = (int *)malloc(sizeof(int));
        if (!new_value) {
            fprintf(stderr, "Function: hash_table_insert_int.\n"
                            "Info: malloc failed!\n");
            return -2;
        }
        free(table->value[index]);
        table->value[index] = new_value;
        *(int *)table->value[index] = value;
        return 0;
    }
    else if (result == SLOT_NOT_FOUND) {
        table->key[index] = (char *)malloc(strlen(key) + 1);
        table->value[index] = malloc(sizeof(int));
        if (!table->key[index] || !table->value[index]) {
            free(table->key[index]); free(table->value[index]);
            fprintf(stderr, "Function: hash_table_insert_int.\n"
                            "info: Malloc failed!\n"
                            "errno = %d: %s\n", errno, strerror(errno));
            return -2;
        }

        strcpy(table->key[index], key);
        *(int *)table->value[index] = value;
        if (table->state[index] == SLOT_TOMB) {
            table->tomb_number--;
        }
        table->state[index] = SLOT_OCCUPIED;
        table->size++;
        return 0;
    }
    else {
        fprintf(stderr, "Function: hash_table_insert_int."
                        "Info: The hash table is already full.");
        return -3;
    }
}

int hash_table_insert_long(const char *key, long value, hash_table *table) {
    if (check_capacity(table)) {
        fprintf(stderr, "Function: hash_table_insert_long.\n"
                        "Info: check_capacity error.\n");
        return -1;
    }

    size_t index;
    find_result result = find_slot(key, table, &index);
    if (result == SLOT_FOUND) {
        long *new_value = (long *)malloc(sizeof(long));
        if (!new_value) {
            fprintf(stderr, "Function: hash_table_insert_int.\n"
                            "Info: malloc failed!\n");
            return -2;
        }
        free(table->value[index]);
        table->value[index] = new_value;
        *(long *)table->value[index] = value;
        return 0;
    }
    else if (result == SLOT_NOT_FOUND) {
        table->key[index] = (char *)malloc(strlen(key) + 1);
        table->value[index] = malloc(sizeof(long));
        if (!table->key[index] || !table->value[index]) {
            free(table->key[index]); free(table->value[index]);
            fprintf(stderr, "Function: hash_table_insert_long.\n"
                            "info: Malloc failed!\n"
                            "errno = %d: %s\n", errno, strerror(errno));
            return -2;
        }

        strcpy(table->key[index], key);
        *(long *)table->value[index] = value;
        if (table->state[index] == SLOT_TOMB) {
            table->tomb_number--;
        }
        table->state[index] = SLOT_OCCUPIED;
        table->size++;
        return 0;
    }
    else {
        fprintf(stderr, "Function: hash_table_insert_long."
                        "Info: The hash table is already full.");
        return -3;
    }
}

int hash_table_insert_float(const char *key, float value, hash_table *table) {
    if (check_capacity(table)) {
        fprintf(stderr, "Function: hash_table_insert_float.\n"
                        "Info: check_capacity error.\n");
        return -1;
    }

    size_t index;
    find_result result = find_slot(key, table, &index);
    if (result == SLOT_FOUND) {
        float *new_value = (float *)malloc(sizeof(float));
        if (!new_value) {
            fprintf(stderr, "Function: hash_table_insert_float.\n"
                            "Info: malloc failed!\n");
            return -2;
        }
        free(table->value[index]);
        table->value[index] = new_value;
        *(float *)table->value[index] = value;
        return 0;
    }
    else if (result == SLOT_NOT_FOUND) {
        table->key[index] = (char *)malloc(strlen(key) + 1);
        table->value[index] = malloc(sizeof(float));
        if (!table->key[index] || !table->value[index]) {
            free(table->key[index]); free(table->value[index]);
            fprintf(stderr, "Function: hash_table_insert_float.\n"
                            "info: Malloc failed!\n"
                            "errno = %d: %s\n", errno, strerror(errno));
            return -2;
        }

        strcpy(table->key[index], key);
        *(float *)table->value[index] = value;
        if (table->state[index] == SLOT_TOMB) {
            table->tomb_number--;
        }
        table->state[index] = SLOT_OCCUPIED;
        table->size++;
        return 0;
    }
    else {
        fprintf(stderr, "Function: hash_table_insert_float."
                        "Info: The hash table is already full.");
        return -3;
    }
}

int hash_table_insert_double(const char *key, double value, hash_table *table) {
    if (check_capacity(table)) {
        fprintf(stderr, "Function: hash_table_insert_double.\n"
                        "Info: check_capacity error.\n");
        return -1;
    }
    size_t index;
    find_result result = find_slot(key, table, &index);
    if (result == SLOT_FOUND) {
        double *new_value = (double *)malloc(sizeof(double));
        if (!new_value) {
            fprintf(stderr, "Function: hash_table_insert_double.\n"
                            "Info: malloc failed!\n");
            return -2;
        }
        free(table->value[index]);
        table->value[index] = new_value;
        *(double *)table->value[index] = value;
        return 0;
    }
    else if (result == SLOT_NOT_FOUND) {
        table->key[index] = (char *)malloc(strlen(key) + 1);
        table->value[index] = malloc(sizeof(double));
        if (!table->key[index] || !table->value[index]) {
            free(table->key[index]); free(table->value[index]);
            fprintf(stderr, "Function: hash_table_insert_double.\n"
                            "info: Malloc failed!\n"
                            "errno = %d: %s\n", errno, strerror(errno));
            return -2;
        }
        strcpy(table->key[index], key);
        *(double *)table->value[index] = value;
        if (table->state[index] == SLOT_TOMB) {
            table->tomb_number--;
        }
        table->state[index] = SLOT_OCCUPIED;
        table->size++;
        return 0;
    }
    else {
        fprintf(stderr, "Function: hash_table_insert_double."
                        "Info: The hash table is already full.");
        return -3;
    }
}

int hash_table_insert_string(const char *key, char *value, hash_table *table) {
    if (check_capacity(table)) {
        fprintf(stderr, "Function: hash_table_insert_string.\n"
                        "Info: check_capacity error.\n");
        return -1;
    }
    size_t index;
    find_result result = find_slot(key, table, &index);
    if (result == SLOT_FOUND) {
        char **new_value = (char **)malloc(sizeof(char *));
        if (!new_value) {
            fprintf(stderr, "Function: hash_table_insert_string.\n"
                            "Info: malloc failed!\n");
            return -2;
        }
        free(table->value[index]);
        table->value[index] = new_value;
        *(char **)table->value[index] = value;
        return 0;
    }
    else if (result == SLOT_NOT_FOUND) {
        table->key[index] = (char *)malloc(strlen(key) + 1);
        table->value[index] = malloc(sizeof(char *));
        if (!table->key[index] || !table->value[index]) {
            free(table->key[index]); free(table->value[index]);
            fprintf(stderr, "Function: hash_table_insert_string.\n"
                            "info: Malloc failed!\n"
                            "errno = %d: %s\n", errno, strerror(errno));
            return -2;
        }
        strcpy(table->key[index], key);
        *(char **)table->value[index] = value;
        if (table->state[index] == SLOT_TOMB) {
            table->tomb_number--;
        }
        table->state[index] = SLOT_OCCUPIED;
        table->size++;
        return 0;
    }
    else {
        fprintf(stderr, "Function: hash_table_insert_string."
                        "Info: The hash table is already full.");
        return -3;
    }
}

static size_t hash_function(const char *key, size_t capacity) {
    size_t hash = 0;
    while (*key) {
        hash = (hash * 31 + *key) % capacity;
        key++;
    }
    return hash;
}

// 检查是否需要扩容。
static int check_capacity(hash_table *table) {
    if ((float)(table->size + table->tomb_number) / table->capacity > LOAD_FACTOR) {
        size_t old_capacity = table->capacity;
        size_t new_capacity = table->capacity * 2;

        char **key_ptr = (char **)calloc(new_capacity, sizeof(char *));
        void **value_ptr = (void **)calloc(new_capacity, sizeof(void *));
        slot_state *state_ptr = (slot_state *)calloc(new_capacity, sizeof(slot_state));

        if (!key_ptr || !value_ptr || !state_ptr) {
            free(key_ptr); free(value_ptr); free(state_ptr);
            fprintf(stderr, "Function: check_capacity.\n"
                            "info: Malloc failed!\n"
                            "errno = %d: %s\n", errno, strerror(errno));
            return -1;
        }

        for (size_t i = 0; i < old_capacity; i++) {
            if (table->state[i] != SLOT_OCCUPIED) continue;
            size_t index;

            index = hash_function(table->key[i], new_capacity);
            while(state_ptr[index] == SLOT_OCCUPIED) index = (index + 1) % new_capacity;
            key_ptr[index] = table->key[i];
            value_ptr[index] = table->value[i];
            state_ptr[index] = SLOT_OCCUPIED;
        }

        free(table->key);
        free(table->value);
        free(table->state);

        table->capacity = new_capacity;
        table->tomb_number = 0;
        table->key = key_ptr;
        table->value = value_ptr;
        table->state = state_ptr;
    }
    return 0;
}

int *hash_table_get_int(const char *key, const hash_table *table) {
    size_t index;
    if (find_slot(key, table, &index) == SLOT_FOUND) {
        return (int*)table->value[index];
    }
    else {
        return NULL;
    }
}

long *hash_table_get_long(const char *key, const hash_table *table) {
    size_t index;
    if (find_slot(key, table, &index) == SLOT_FOUND) {
        return (long*)table->value[index];
    }
    else {
        return NULL;
    }
}

float *hash_table_get_float(const char *key, const hash_table *table) {
    size_t index;
    if (find_slot(key, table, &index) == SLOT_FOUND) {
        return (float*)table->value[index];
    }
    else {
        return NULL;
    }
}

double *hash_table_get_double(const char *key, const hash_table *table) {
    size_t index;
    if (find_slot(key, table, &index) == SLOT_FOUND) {
        return (double*)table->value[index];
    }
    else {
        return NULL;
    }
}

char **hash_table_get_string(const char *key, const hash_table *table) {
    size_t index;
    if (find_slot(key, table, &index) == SLOT_FOUND) {
        return (char**)table->value[index];
    }
    else {
        return NULL;
    }
}

int hash_table_contain(const char *key, const hash_table *table) {
    size_t index;
    if (find_slot(key, table, &index) == SLOT_FOUND) {
        return 1;
    }
    return 0;
}

size_t hash_table_size(const hash_table *table) {
    return table->size;
}

int hash_table_delete(const char *key, hash_table *table) {
    size_t index;
    if (find_slot(key, table, &index) == SLOT_FOUND) {
        free(table->key[index]);
        free(table->value[index]);
        table->key[index] = NULL;
        table->value[index] = NULL;
        table->size--;
        table->state[index] = SLOT_TOMB;
        table->tomb_number++;
        return 0;
    }
    else {
        fprintf(stderr, "Function: hash_table_delete.\n"
                        "Can't delete a key does't exist!\n");
        return -1;
    }
}
int hash_table_free(hash_table *table) {
    for (size_t i = 0; i < table->capacity; i++) {
        free(table->key[i]);
        table->key[i] = NULL;
        free(table->value[i]);
        table->value[i] = NULL;
    }
    free(table->state);
    table->state = NULL;
    free(table->key);
    table->key = NULL;
    free(table->value);
    table->value = NULL;
    return 0;
}

// NOTICE: This will not change the capacity.
int hash_table_clear(hash_table *table) {
    for (size_t i = 0; i < table->capacity; i++) {
        table->state[i] = SLOT_EMPTY;
    }
    table->size = 0;
    table->tomb_number = 0;
    return 0;
}

// INTRO: This function tries to find an available slot and return the find result.
static find_result find_slot(const char *key, const hash_table *table, size_t *index) {
    size_t first_tomb;
    size_t capacity = table->capacity;
    size_t start = hash_function(key, capacity);
    int encounter_first_tomb = 0;
    for (size_t step = 0; step < capacity; step++) {
        size_t i = (start + step) % capacity;
        if (table->state[i] == SLOT_OCCUPIED) {
            if (!strcmp(table->key[i], key)) {
                *index = i;
                return SLOT_FOUND;
            }
        }
        else if (table->state[i] == SLOT_EMPTY) {
            if (encounter_first_tomb) {
                *index = first_tomb;
                return SLOT_NOT_FOUND;
            }
            else {
                *index = i;
                return SLOT_NOT_FOUND;
            }
        }
        else {
            if (!encounter_first_tomb) {
                first_tomb = i;
                encounter_first_tomb = 1;
            }
        }
    }
    if (encounter_first_tomb) {
        *index = first_tomb;
        return SLOT_NOT_FOUND;
    }
    return SLOT_FULL;
}
#endif

// rikkah will always be by your side!
