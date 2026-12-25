# Exact ternary dot products on one virtual CPU

Run on December 25, 2026 with GCC 14.2.0, Linux x86-64, AVX-512BW, signed byte inputs restricted to −1, 0, 1. The dot products use integer arithmetic. Timing and statistics use floating point. Test only on supported hardware. No arrays here require a sum larger than INT_MAX.

## Reproduction

    g++ -O3 -march=native scale.cpp -o scale
    for seed in 25 26 27; do taskset -c 5 ./scale "$seed" > "$seed.csv"; done
    g++ -O3 -march=native dense.cpp -o dense
    taskset -c 5 ./dense 30 > dense.csv
    g++ -O3 -march=native -fno-tree-vectorize dense.cpp -o control
    taskset -c 5 ./control 30 > control.csv
    g++ -O3 -march=native packed.cpp -o packed
    taskset -c 5 ./packed > packed.csv
    python3 analyze.py
    python3 periods.py
    python3 graph.py

Choose an available CPU in place of CPU 5. Python dependencies are pandas, numpy and matplotlib. Keep assertions enabled. Times are per complete dot product, reported in nanoseconds. Each matched ratio uses baseline time divided by explicit kernel time. Median of ratios need not equal ratio of medians. Data initialization and correctness checks precede the scale sweep. Input order and kernel order vary. VM scheduling, other work including a build during the follow-ups, cache state and frequency are uncontrolled. These are repeat measurements in one VM.

## Findings

The broad sweep covers 112 distinct lengths from 6 to 134217728, with 3 inputs and 9 rounds per input. The byte kernel peaked at 58.09 billion trit pairs per second at 8192 trits. It reached 11.33 billion at the largest size. The VM reports 64 KiB L1d, 512 KiB L2 and 16 MiB L3 for this virtual CPU. Two full byte vectors at 8388608 trits total 16 MiB. Actual cache residency is unknown.

Dense sweep from 128 through 512, increment 1. Correlation of successive timing differences separated by 32 samples for baseline was 0.922, falling to 0.091 without compiler vectorization. For the explicit loop the 64-step correlation remained 0.933 and 0.936. This points to block size and remainder handling. At large sizes local rebounds in the speed ratio did not restore earlier absolute throughput.

Separate packed test uses two bit planes per input, active and negative, for exact products of valid trits in blocks of 64. Time the same input addresses, cycling the order, 9 rounds. At 134217728, prepacked throughput was 66.4 billion pairs/s or 3.76 times its same-run byte kernel. Repacking both every time reduced the ratio to 0.66. A prepacked vector pair at that size uses 64 MiB instead of 256 MiB. This test assumes full valid arrays. Represent missing or unresolved inputs separately. Compare retained representations with the same address pattern and include packing in single-use workloads.
