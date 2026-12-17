#include "cache_project.h"

void process_grid_optimized_simulated(Tile *grid,
                                      int rows,
                                      int columns,
                                      Cache *cache)
{
    int column;
    int row;
    int lane;
    for (row = 0; row < rows; row++)
    {
        for (column = 0; column < columns; column++)
        {
            Tile *tile = &grid[row * columns + column];
            int sum = 0;
            int dc[TILE_LANES];
            for (lane = 0; lane < TILE_LANES; lane++)
            {
                long delta_address = delta_byte_offset(row, column, lane, columns);

                cache_access(cache, (int)delta_address, 0);
                dc[lane] = tile->deltas[lane];
            }
            for (lane = 0; lane < TILE_LANES; lane++)
            {
                long value_address = value_byte_offset(row, column, lane, columns);

                cache_access(cache, (int)value_address, 0);
                short value = tile->values[lane];

                short val = (short)(value + dc[lane]);

                cache_access(cache, (int)value_address, 1);
                tile->values[lane] = val;
                sum += val;
            }
            cache_access(cache,
                         (int)checksum_byte_offset(row, column, columns),
                         1);
            tile->checksum = sum;
            cache_access(cache,
                         (int)dirty_byte_offset(row, column, columns),
                         1);
            tile->dirty = 1;
        }
    }
}

CacheChoice choose_cache_configuration(void)
{
    CacheChoice choice;

    /* TODO: choose one supported replacement, write, and allocation policy. */
    choice.replacement_policy = REPLACEMENT_FIFO;
    choice.write_policy = WRITE_BACK;
    choice.allocation_policy = WRITE_ALLOCATE;
    return choice;
}
