#include "cache_project.h"

int tile_size_bytes(void)
{
    return 60;
}

int tile_type_offset(void)
{
    return 0;
}

int tile_values_offset(void)
{
    return 2;
}

int tile_deltas_offset(void)
{
    return 26;
}

int tile_checksum_offset(void)
{
    return 52;
}

int tile_dirty_offset(void)
{
    return 56;
}

long tile_byte_offset(int row, int column, int columns)
{
    return (row * columns + column) * tile_size_bytes();
}

long value_byte_offset(int row, int column, int lane, int columns)
{
    int start = tile_values_offset();
    int off = tile_byte_offset(row, column, columns);
    return off + start + (lane * 2);
}

long delta_byte_offset(int row, int column, int lane, int columns)
{
    int start = tile_deltas_offset();
    int off = tile_byte_offset(row, column, columns);
    return off + start + (lane * 2);
}

long checksum_byte_offset(int row, int column, int columns)
{
    int start = tile_checksum_offset();
    int off = tile_byte_offset(row, column, columns);
    return off + start;
}

long dirty_byte_offset(int row, int column, int columns)
{
    int start = tile_dirty_offset();
    int off = tile_byte_offset(row, column, columns);
    return off + start;
}
