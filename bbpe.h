#ifndef BBPE_H
#define BBPE_H

#include <stddef.h>
#define HASH_TABLE_IMPLEMENTATION
#include "../inc/rihash.h"
#define RIQSORT_IMPLEMENTATION
#include "../inc/riqsort.h"

typedef struct {
   char **data;
   size_t *len;
   size_t size;
} token_list;

#define VACABULARY_SIZE 1000

int vacabulary_init(token_list *list);
int token_list_init(token_list *list);
int tokenize(char *text, size_t len, int *jump_table, hash_table *freq_table, token_list *list);
int token_list_free(token_list *list);
int bbpe(const char *path);
#endif

#ifdef BBPE_IMPLEMENTATION
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int bbpe(const char *path) {
    // Get the size of the file.
    FILE *fd = fopen(path, "r");
    if (fd == NULL) {
        exit(1);
    }
    fseek(fd, 0, SEEK_END);
    long len = ftell(fd);
    long len_with_0 = len + 1;
    rewind(fd);

    // Read the file into memory.
    char *data= (char*)calloc(len_with_0, sizeof(char));
    long read_len = fread(data, 1, len, fd);
    if (read_len != len) {
        fprintf(stderr, "Less read!");
        exit(1);
    }
    data[len] = '\0';

    // printf("%s\n", data);
    hash_table freq_table;
    hash_table_init(&freq_table);

    token_list list;
    token_list_init(&list);
    vacabulary_init(&list);

    int *jump_table = calloc(len, sizeof(int));
    for (size_t i = 0; i < len; i++) {
        jump_table[i] = 1;
    }
    jump_table[len - 1] = 0;
    tokenize(data, len, jump_table, &freq_table, &list);

    for (size_t i = 0; i < list.size; i++) {
        printf("%s\n", list.data[i]);
    }

    // Release the resource.
    free(data);
    free(jump_table);
    fclose(fd);
    hash_table_free(&freq_table);
    token_list_free(&list);
    return 0;
}

// 我们不应该猜测调用者没有初始化过，如果我们在第一行对传进来的结构体做初始化，可能double init。
int tokenize(char *text, size_t len, int *jump_table, hash_table *freq_table, token_list *list) {
    for (size_t i = 0; i + 256 < VACABULARY_SIZE; i++) {
        hash_table_clear(freq_table);
        // 统计频率。
        for (size_t j = 0; ; ) {
            int bype_pair_len = jump_table[j] + jump_table[jump_table[j] + j];
            if (bype_pair_len == 0) break;
            char *bype_pair = calloc(1, bype_pair_len + 1);
            memcpy(bype_pair, text + j, bype_pair_len);
            bype_pair[bype_pair_len] = '\0';

            // jump_table update.
            if (!strcmp(bype_pair, list->data[list->size - 1])) {
                jump_table[j] += jump_table[j + jump_table[j]];
                bype_pair_len = jump_table[j] + jump_table[jump_table[j] + j];
                free(bype_pair);
                bype_pair = calloc(1, bype_pair_len + 1);
                memcpy(bype_pair, text + j, bype_pair_len);
                bype_pair[bype_pair_len] = '\0';
            }

            // Frequency update.
            if (hash_table_contain(bype_pair, freq_table)){
                long *value = hash_table_get_long(bype_pair, freq_table);
                (*value)++;
            }
            else {
                // 此时必须加else，否则就会全都插入，如果if里面有return，就可能不用用else分支了。
                hash_table_insert(bype_pair, (long)1, freq_table);
            }

            free(bype_pair);
            j += jump_table[j];
        }

        long max = 0;
        char *key = NULL;
        for (size_t j = 0; j < freq_table->capacity; j++) {
            if (freq_table->state[j] == SLOT_OCCUPIED) {
                if (*(long *)freq_table->value[j] > max) {
                    max = *(long *)freq_table->value[j];
                    key = freq_table->key[j];
                }
            }
        }

        if (max <= 2) {
            break;
        }

        // list update.
        list->data[list->size] = calloc(1, strlen(key) + 1);
        memcpy(list->data[list->size], key, strlen(key) + 1);
        list->len[list->size] = strlen(key);
        list->size++;

        printf("Iter: %zu\n", i);
    }
    return 0;
}

int token_list_init(token_list *list) {
    list->data = calloc(VACABULARY_SIZE, sizeof(char *));
    list->len = calloc(VACABULARY_SIZE, sizeof(size_t));
    list->size = 256;
    return 0;
}

// Here we use BBPE algrithm to initialize.
int vacabulary_init(token_list *list) {
    list->data[0] = calloc(1, sizeof(char *));
    *list->data[0] = 0;
    for (unsigned char i = 1; i; i++) {
        list->data[i] = calloc(1, sizeof(char *));
        *list->data[i] = i;
    }
    return 0;
}

int token_list_free(token_list *list) {
    for (size_t i =0; i < list->size; i++) {
        free(list->data[i]);
    }
    return 0;
}
#endif
// rikkah will always be by your side!
