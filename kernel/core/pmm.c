#include <stdbool.h>
#include <stdint.h>
#include "pmm.h"

#define PAGE_SIZE 4096ULL
#define MAX_PHYSICAL_ADDRESS (8ULL * 1024ULL * 1024ULL * 1024ULL)
#define MAX_PAGES (MAX_PHYSICAL_ADDRESS / PAGE_SIZE)
#define BITMAP_BYTES (MAX_PAGES / 8ULL)
#define FIRST_ALLOCATABLE_PAGE (0x100000ULL / PAGE_SIZE)

static uint8_t used_bitmap[BITMAP_BYTES];
static uint8_t managed_bitmap[BITMAP_BYTES];
static uint64_t total_pages;
static uint64_t free_pages;
static uint64_t managed_pages;
static uint64_t allocation_hint = FIRST_ALLOCATABLE_PAGE;
static bool initialized;

static bool bit_get(const uint8_t *bitmap, uint64_t page)
{
    return (bitmap[page >> 3] & (uint8_t)(1U << (page & 7U))) != 0;
}

static void bit_set(uint8_t *bitmap, uint64_t page)
{
    bitmap[page >> 3] |= (uint8_t)(1U << (page & 7U));
}

static void bit_clear(uint8_t *bitmap, uint64_t page)
{
    bitmap[page >> 3] &= (uint8_t)~(1U << (page & 7U));
}

bool pmm_init(const struct limine_memmap_response *memory_map)
{
    if (memory_map == 0 || memory_map->entries == 0 ||
        memory_map->entry_count == 0)
    {
        return false;
    }

    for (uint64_t i = 0; i < BITMAP_BYTES; i++)
    {
        used_bitmap[i] = 0xFF;
        managed_bitmap[i] = 0;
    }

    total_pages = 0;
    free_pages = 0;
    managed_pages = 0;
    allocation_hint = FIRST_ALLOCATABLE_PAGE;

    for (uint64_t i = 0; i < memory_map->entry_count; i++)
    {
        const struct limine_memmap_entry *entry = memory_map->entries[i];

        if (entry == 0 || entry->type != LIMINE_MEMMAP_USABLE ||
            entry->length == 0 || entry->base >= MAX_PHYSICAL_ADDRESS)
        {
            continue;
        }

        uint64_t region_end;
        if (entry->length > MAX_PHYSICAL_ADDRESS - entry->base)
        {
            region_end = MAX_PHYSICAL_ADDRESS;
        }
        else
        {
            region_end = entry->base + entry->length;
        }

        uint64_t first_page = entry->base / PAGE_SIZE;
        if ((entry->base % PAGE_SIZE) != 0)
        {
            first_page++;
        }

        uint64_t end_page = region_end / PAGE_SIZE;
        if (first_page < FIRST_ALLOCATABLE_PAGE)
        {
            first_page = FIRST_ALLOCATABLE_PAGE;
        }
        if (end_page > MAX_PAGES)
        {
            end_page = MAX_PAGES;
        }

        for (uint64_t page = first_page; page < end_page; page++)
        {
            if (!bit_get(managed_bitmap, page))
            {
                bit_set(managed_bitmap, page);
                bit_clear(used_bitmap, page);
                managed_pages++;
                free_pages++;
            }
        }
    }

    total_pages = managed_pages;
    initialized = (managed_pages != 0);
    return initialized;
}

uint64_t pmm_alloc_page(void)
{
    if (!initialized || free_pages == 0)
    {
        return 0;
    }

    uint64_t page = allocation_hint;

    for (uint64_t pass = 0; pass < 2; pass++)
    {
        uint64_t end = (pass == 0) ? MAX_PAGES : allocation_hint;
        uint64_t start = (pass == 0) ? allocation_hint : FIRST_ALLOCATABLE_PAGE;

        for (page = start; page < end; page++)
        {
            if (bit_get(managed_bitmap, page) && !bit_get(used_bitmap, page))
            {
                bit_set(used_bitmap, page);
                free_pages--;
                allocation_hint = page + 1;
                if (allocation_hint >= MAX_PAGES)
                {
                    allocation_hint = FIRST_ALLOCATABLE_PAGE;
                }
                return page * PAGE_SIZE;
            }
        }
    }

    return 0;
}

bool pmm_free_page(uint64_t physical_address)
{
    if (!initialized || physical_address == 0 ||
        (physical_address % PAGE_SIZE) != 0)
    {
        return false;
    }

    uint64_t page = physical_address / PAGE_SIZE;
    if (page < FIRST_ALLOCATABLE_PAGE || page >= MAX_PAGES ||
        !bit_get(managed_bitmap, page) || !bit_get(used_bitmap, page))
    {
        return false;
    }

    bit_clear(used_bitmap, page);
    free_pages++;

    if (page < allocation_hint)
    {
        allocation_hint = page;
    }

    return true;
}

void pmm_get_stats(struct pmm_stats *stats)
{
    if (stats == 0)
    {
        return;
    }

    stats->total_pages = total_pages;
    stats->free_pages = free_pages;
    stats->managed_pages = managed_pages;
}
