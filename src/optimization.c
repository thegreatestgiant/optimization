#include "cache_project.h"

long process_grid_locality(Tile grid[][GRID_COLS], int rows)
{
    int column;
    int row;
    int lane;
    long total = 0;

    /* Pass 1: update values. */
    for (row = 0; row < rows; row++)
    {
        for (column = 0; column < GRID_COLS; column++)
        {
            int sum = 0;
            for (lane = 0; lane < TILE_LANES; lane++)
            {
                short val =
                    (short)(grid[row][column].values[lane] +
                            grid[row][column].deltas[lane]);
                grid[row][column].values[lane] = val;
                sum += val;
            }
            grid[row][column].checksum = sum;
            total += sum;
            grid[row][column].dirty = 1;
        }
    }
    return total;
}

int sum_values_unrolled(const short values[TILE_LANES])
{
    int sum = 0;
    for (int i = 0; i < TILE_LANES; i += 4)
    {
        sum += values[i];
        sum += values[i + 1];
        sum += values[i + 2];
        sum += values[i + 3];
    }
    return sum;
}

void add_values_simd(short values[TILE_LANES],
                     const short deltas[TILE_LANES])
{

    __m128i vec_a = _mm_loadu_si128((const __m128i *)&values[0]);
    __m128i vec_b = _mm_loadu_si128((const __m128i *)&deltas[0]);
    __m128i vec_out = _mm_add_epi16(vec_a, vec_b);
    _mm_storeu_si128((__m128i *)&values[0], vec_out);
    for (int i = 8; i < TILE_LANES; i++)
    {
        values[i] += deltas[i];
    }
}

long process_grid_optimized(Tile grid[][GRID_COLS], int rows)
{
    /* TODO */
    (void)grid;
    (void)rows;
    return 0;
}
