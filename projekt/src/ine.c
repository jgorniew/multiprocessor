#include "ine.h"

int ine_find_free_slot(const ine_node_t *nodes, size_t capacity){
    if (nodes == NULL)
    {
        return -1;
    }
    for (size_t i = 0; i < capacity; i++)
    {
        if (!nodes[i].used)
        {
            return (int)i;
        }
    }
    return -1;
}

int ine_find_node_by_addr(const ine_node_t *nodes, size_t capacity, const struct sockaddr_in *addr)
{
    if (nodes == NULL || addr == NULL)
    {
        return -1;
    }

    for (size_t i = 0; i < capacity; i++)
    {
        if (nodes[i].used && nodes[i].addr.sin_addr.s_addr == addr->sin_addr.s_addr && nodes[i].addr.sin_port == addr->sin_port)
        {
            return (int)i;
        }
    }
    return -1;
}


int ine_register_node(ine_node_t *nodes, size_t capacity, const struct sockaddr_in *addr, lip_node_type_t node_type)
{
    if (nodes == NULL || addr == NULL)
    {
        return -1;
    }

    int existing_index = ine_find_node_by_addr(nodes, capacity, addr);
    if (existing_index != -1)
    {
        return existing_index;
    }
    int free_index = ine_find_free_slot(nodes, capacity);
    if (free_index == -1)
    {
        return -1;
    }

    nodes[free_index].used = true;
    nodes[free_index].node_type = node_type;
    nodes[free_index].addr = *addr;
    nodes[free_index].node_id = (uint16_t)(free_index + 1);

    return free_index;
}