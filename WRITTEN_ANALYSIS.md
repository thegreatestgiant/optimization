# Cache and Optimization Analysis

Name:

## 1. Struct layout

Explain why `Tile` contains padding. Identify each padding region and explain why it exists.
Because it is a struct, the char is 1 byte and the next value is a short which must be 2-aligned, the next free after type is not 2-aligned so you pad
1-2 - type - short
50-51 - between short and int
58-60, must be

## 2. Policy report

Run:

```bash
make policy-report
```

Paste the twelve result rows below.

```text
replacement,write policy,store-miss policy,hits,misses,evictions,write backs,lower writes,total cost
FIFO,write-through,write-allocate,21348,540,532,0,8064,452088
FIFO,write-through,no-write-allocate,21240,648,532,0,8064,457488
FIFO,write-back,write-allocate,21348,540,532,540,540,75888
FIFO,write-back,no-write-allocate,21240,648,532,540,648,86688
LRU,write-through,write-allocate,21348,540,532,0,8064,452088
LRU,write-through,no-write-allocate,21240,648,532,0,8064,457488
LRU,write-back,write-allocate,21348,540,532,540,540,75888
LRU,write-back,no-write-allocate,21240,648,532,540,648,86688
Random,write-through,write-allocate,21284,604,596,0,8064,455288
Random,write-through,no-write-allocate,21166,722,596,0,8064,461188
Random,write-back,write-allocate,21284,604,596,593,593,81738
Random,write-back,no-write-allocate,21166,722,596,593,711,93538
```

## 3. Replacement policy

Which replacement policy did you choose in `choose_cache_configuration`? Use your measured hits, misses, and evictions to explain why it was appropriate for this workload. If two policies tied, explain why the access pattern made their decisions equivalent.
    choice.replacement_policy = REPLACEMENT_FIFO;
    choice.write_policy = WRITE_BACK;
    choice.allocation_policy = WRITE_ALLOCATE;
Lower writes was lower, that's what made it faster. 
21348 hits
540 misses
532 evictions
It maximises hits over misses. It has a low amount of evictions. These are good things. I never really went back and used the same cache line multiple times so no diff

Total cost is the same

## 4. Write policy

Did write-through or write-back perform better? Explain the result using dirty bits, repeated writes, write backs, and lower-level writes.
0,8064 vs 540,540
write-back. Whenever it wanted to "overwrite" it would just make it a dirty bit.
You have repeated writes to the same line for values and then also the checksums/dirty bits again.
Having so many writes for the values makes write-thorugh stupid

## 5. Store-miss policy

Did write-allocate or no-write-allocate perform better? Explain whether a line written on a miss was reused soon afterward.
write-allocate
Except for delta reads, all other reads were then written to right after

## 6. Program organization

Compare the supplied naive simulated workload with your optimized simulated workload. Explain how your order of accesses changed temporal and spatial locality.
I accessed via row then column, every tile then became spatially local and then you'll have just used the cache line if they are close enough

## 7. 2D traversal

Explain how the real C grid is laid out in memory. Compare the address jump made by moving to the next column with the address jump made by moving to the next row while keeping the same column.
contigously. If you move to next column continously you are accessing in-order, if you jump around with the column, then you jump around the array;

## 8. Loop unrolling

What loop-control work is performed once per four values in your unrolled checksum but once per value in a normal scalar loop?
the compare. It changes the amount of assembly per n.


## 9. SIMD

How many `short` lanes are processed by your 128-bit SSE2 operation? Why do the final four lanes need separate scalar handling? 
8. THey don't fit in one 128 bit line

## 10. Final benchmark

Paste your result from:

```bash
make benchmark
```

```text
Naive median:     0.037429 seconds
Optimized median: 0.003338 seconds
Improvement:      91.1%
PASS: performance target reached
```

Explain which parts of the speedup come from better memory locality and which parts come from reducing instruction overhead or processing multiple values per instruction.

Not sure how to break it down. All of it came from mine being better. I used all the things.

## 11. Inlining tradeoff

Would inlining a tiny helper always improve the program? Explain the possible benefit and the possible instruction-cache/code-size cost discussed in lecture.
Yes, it removes the call on stack. You get rid of prolouge and epilouge. The issue might be if the helper is not tiny, then if it's copied a large amount of times, the size of your program explodes...