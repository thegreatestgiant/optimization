#include "cache_project.h"

Cache *CACHE;

void cache_init(Cache *cache,
                int capacity,
                int replacement_policy,
                int write_policy,
                int allocation_policy)
{
    *cache = (Cache){0};
    cache->allocation_policy = allocation_policy;
    cache->capacity = capacity;
    cache->replacement_policy = replacement_policy;
    cache->write_policy = write_policy;
    cache->clock = 0;
    cache->random_state = 1;
    cache->hits = 0;
    cache->misses = 0;
    cache->evictions = 0;
    cache->write_backs = 0;
    cache->lower_level_writes = 0;
    CACHE = cache;
}

int cache_find_line(const Cache *cache, int line_number)
{
    const CacheLine *cl = cache->lines;
    for (int i = 0; i < cache->capacity; i++)
    {
        if (cl[i].valid && cl[i].line_number == line_number)
        {
            return i;
        }
    }
    return -1;
}

int choose_fifo(const Cache *cache)
{
    int idx = -1;
    const CacheLine *cl = cache->lines;
    for (int i = 0; i < cache->capacity; i++)
    {
        if (cl[i].valid && (idx == -1 || cl[i].inserted_at < cl[idx].inserted_at))
        {
            idx = i;
        }
    }
    return idx;
}

int choose_lru(const Cache *cache)
{
    int idx = -1;
    const CacheLine *cl = cache->lines;
    for (int i = 0; i < cache->capacity; i++)
    {
        if (cl[i].valid && (idx == -1 || cl[i].last_used_at < cl[idx].last_used_at))
        {
            idx = i;
        }
    }
    return idx;
}

int choose_random(Cache *cache)
{
    return supplied_random_slot(cache);
}

void cache_access(Cache *cache, int byte_address, int is_write)
{
    int ln = byte_address / CACHE_LINE_BYTES;
    int line = cache_find_line(cache, ln);
    cache->clock++;
    // Hit
    if (line != -1)
    {
        cache->hits++;
        cache->lines[line].last_used_at = cache->clock;
        if (is_write)
        {
            switch (cache->write_policy)
            {
            case WRITE_THROUGH:
                cache->lower_level_writes++;
                break;
            case WRITE_BACK:
                cache->lines[line].dirty = 1;
                break;
            }
        }
        return;
    }
    // All misses
    cache->misses++;
    if (!is_write)
    {
        int line = -1;
        const CacheLine *cl = cache->lines;
        for (int i = 0; i < cache->capacity; i++)
        {
            if (!cl[i].valid)
            {
                line = i;
                break;
            }
        }
        if (line == -1)
        {
            switch (cache->replacement_policy)
            {
            case REPLACEMENT_LRU:
                line = choose_lru(cache);
                break;
            case REPLACEMENT_FIFO:
                line = choose_fifo(cache);
                break;
            case REPLACEMENT_RANDOM:
                line = choose_random(cache);
            }
            cache->evictions++;
            if (cache->lines[line].dirty)
            {
                cache->write_backs++;
                cache->lower_level_writes++;
            }
        }
        cache->lines[line] = (CacheLine){
            .valid = 1,
            .line_number = ln,
            .dirty =
                0,
            .inserted_at =
                cache->clock,
            .last_used_at =
                cache->clock,
        };
        return;
    }
    switch (cache->allocation_policy)
    {
    case NO_WRITE_ALLOCATE:
        cache->lower_level_writes++;
        break;
    case WRITE_ALLOCATE:
        line = -1;
        const CacheLine *cl = cache->lines;
        for (int i = 0; i < cache->capacity; i++)
        {
            if (!cl[i].valid)
            {
                line = i;
                break;
            }
        }
        if (line == -1)
        {
            switch (cache->replacement_policy)
            {
            case REPLACEMENT_LRU:
                line = choose_lru(cache);
                break;
            case REPLACEMENT_FIFO:
                line = choose_fifo(cache);
                break;
            case REPLACEMENT_RANDOM:
                line = choose_random(cache);
            }
            cache->evictions++;
            if (cache->lines[line].dirty)
            {
                cache->write_backs++;
                cache->lower_level_writes++;
            }
        }
        cache->lines[line] = (CacheLine){
            .valid = 1,
            .line_number = ln,
            .dirty =
                0,
            .inserted_at =
                cache->clock,
            .last_used_at =
                cache->clock,
        };
        switch (cache->write_policy)
        {
        case WRITE_THROUGH:
            cache->lower_level_writes++;
            break;
        case WRITE_BACK:
            cache->lines[line].dirty = 1;
            break;
        }
    }
}

int find_free(Cache *cache)
{
    int idx = -1;
    const CacheLine *cl = cache->lines;
    for (int i = 0; i < cache->capacity; i++)
    {
        if (!cl[i].valid)
        {
            return idx;
        }
    }
    return idx;
}

void cache_flush(Cache *cache)
{
    const CacheLine *cl = cache->lines;
    for (int i = 0; i < cache->capacity; i++)
    {
        if (cl[i].valid && cl[i].dirty)
        {
            cache->write_backs++;
            cache->lower_level_writes++;
            cache->lines[i].dirty = 0;
        }
    }
}
