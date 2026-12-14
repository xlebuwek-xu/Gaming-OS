#ifndef PMM_H
#define PMM_H

#include <stdbool.h>
#include <stdint.h>
#include "limine.h"

struct pmm_stats
{
    uint64_t total_pages;
    uint64_t free_pages;
    uint64_t managed_pages;
};

bool pmm_init(const struct limine_memmap_response *memory_map);
uint64_t pmm_alloc_page(void);
bool pmm_free_page(uint64_t physical_address);
void pmm_get_stats(struct pmm_stats *stats);

#endif
