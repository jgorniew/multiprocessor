#ifndef INE_H
#define INE_H
#include "lip.h"
#include <stdbool.h>
#include <stdint.h>
#include <netinet/in.h>
#include <stddef.h>

typedef struct {
    bool used;
    uint16_t node_id;
    lip_node_type_t node_type;
    struct sockaddr_in addr;
} ine_node_t;

int ine_find_free_slot(const ine_node_t *nodes, size_t capacity);

int ine_find_node_by_addr(const ine_node_t *nodes, size_t capacity, const struct sockaddr_in *addr);

int ine_register_node(ine_node_t *nodes, size_t capacity, const struct sockaddr_in *addr, lip_node_type_t node_type);

#endif