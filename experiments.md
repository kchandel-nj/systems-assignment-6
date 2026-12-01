# Threaded Merge Sort Experiments


## Host 1: Surface Studio with Linux

- CPU: Intel Core i5-6440HQ
- Cores: 4 cores / 4 threads
- Cache size (if known): 6 MB
- RAM: 8 GB
- Storage (if known): ~2 TB
- OS: Linux Mint 22.3 Cinnamon
- Processes running before experiments (`ps aux | wc -l`): ~238

### Input data

100,000,000 random integers between 1 and 100,000,000, generated with the provided script:
`./numbers 1 100000000 > hundred-million.txt`

`msort` sorted this input in 23.17 seconds.

### Experiments

#### 2 Threads

Command used to run experiment: `MSORT_THREADS=2 ./tmsort hundred-million.txt > /dev/null`

Sorting portion timings:

1. 12.722721 seconds
2. 12.657106 seconds
3. 12.671988 seconds
4. 12.624300 seconds

#### 4 Threads

Command used to run experiment: `MSORT_THREADS=4 ./tmsort hundred-million.txt > /dev/null`

Sorting portion timings:

1. 7.631424 seconds
2. 7.644502 seconds
3. 7.635529 seconds
4. 7.595396 seconds

#### 8 Threads

Command used to run experiment: `MSORT_THREADS=8 ./tmsort hundred-million.txt > /dev/null`

Sorting portion timings:

1. 7.691322 seconds
2. 7.708518 seconds
3. 7.693008 seconds
4. 7.699879 seconds

## Host 2: School Laptop (Windows with WSL)

- CPU: Intel Core Ultra 7 155H
- Cores: 16 cores / 22 threads
- Cache size (if known): 24 MB
- RAM: 32 GB
- Storage (if known): ~1 TB
- OS: Windows 11 Pro 25H2 (26200.9974), experiments run under WSL2
- Processes running before experiments (`ps aux | wc -l`): ~30 (inside WSL only; Windows processes are not counted)

### Input data

100,000,000 random integers between 1 and 100,000,000, generated with the provided script:
`./numbers 1 100000000 > hundred-million.txt`

`msort` sorted this input in 20.37 seconds.

### Experiments

#### 16 Threads

Command used to run experiment: `MSORT_THREADS=16 ./tmsort hundred-million.txt > /dev/null`

Sorting portion timings:

1. 4.089914 seconds
2. 4.124912 seconds
3. 3.875104 seconds
4. 4.001099 seconds

#### 22 Threads

Command used to run experiment: `MSORT_THREADS=22 ./tmsort hundred-million.txt > /dev/null`

Sorting portion timings:

1. 3.842452 seconds
2. 4.452165 seconds
3. 3.968257 seconds
4. 6.756439 seconds

#### 44 Threads

Command used to run experiment: `MSORT_THREADS=44 ./tmsort hundred-million.txt > /dev/null`

Sorting portion timings:

1. 5.848475 seconds
2. 6.477183 seconds
3. 6.053169 seconds
4. 6.460672 seconds

## Observations and Conclusions

*Reflect on the experiment results and the optimal number of threads for your concurrent merge sort implementation on different hosts or platforms. Try to explain why the performance stops improving or even starts deteriorating at certain thread counts.*

On the laptop, 16 threads was the optimal. I suspect that that was because of the CPU's 16 physical cores (since the additional six are hyperthreads). On the Surface Studio, the optimal was 4 threads. This computer does not have any additional threads, only the physical cores. I believe the performance either plateaus or deteriorates at thread counts higher than the respective CPU's thread count because the program then needs to run the "threads" concurrently on the same hardware thread, so they're actually swapping which one is actively running, and so ends up slowing the program down.