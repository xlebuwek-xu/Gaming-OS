# OS-10: Physical memory manager

## Memory map

The kernel requests the Limine memory map and considers only entries marked LIMINE_MEMMAP_USABLE. All other memory types remain reserved. Regions are rounded inward to complete 4 KiB pages.

The initial implementation manages physical addresses below 8 GiB. Two static bitmaps in kernel BSS track whether a page belongs to a usable region and whether it is currently allocated. Physical memory below 1 MiB is deliberately excluded.

## API

- pmm_init(memory_map): initializes page metadata from the bootloader memory map.
- pmm_alloc_page(): returns the physical address of one allocated 4 KiB page, or zero when no page is available.
- pmm_free_page(address): releases a previously allocated managed page.
- pmm_get_stats(stats): reports managed and free page counts.

The allocator uses a next-fit search hint. It returns physical addresses only; mapping pages into the kernel's virtual address space is a separate paging/HHDM task.

## Limitations

The bitmap capacity is capped at 8 GiB. The allocator is currently intended for the single-core bootstrap stage and is not SMP/concurrency safe. Callers must not free arbitrary reserved addresses or free the same page twice.

## Validation

QEMU validation should compare the reported managed/free page counts with the supplied memory map, allocate and free test pages, and verify that free counts return to their original value.
