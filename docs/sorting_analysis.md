# Sorting Algorithms Laboratory

## Objective
This lab focuses on two classic divide-and-conquer sorting strategies:

- merge sort
- quick sort

Students must implement both algorithms, compare their behavior, and reason about their asymptotic complexity.

## Required tasks
Students must implement the following operations:

- `mergeSort(values)`
- `quickSort(values)`
- helper routines for merge and partition logic
- checks for whether a vector is sorted

## Analysis expectations
Students should explain:

- the runtime complexity of merge sort in best, average, and worst cases;
- the runtime complexity of quick sort in best, average, and worst cases;
- why merge sort is stable and quick sort is often faster in practice on average;
- space complexity differences between the two algorithms;
- the effect of pivot selection on quick sort performance;
- when each algorithm is preferable for different input distributions.

## Important comparison points
Students should discuss:

- recursive structure and recursion depth;
- whether the algorithm is in-place or requires auxiliary storage;
- worst-case behavior on already sorted or reverse-sorted inputs;
- the role of partitioning in quick sort;
- how merge sort handles duplicates and large input sizes efficiently.

## Analysis

Merge sort and quick sort are both divide-and-conquer algorithms, but they do their main work at different points. Merge sort splits the range in half, sorts each half, and then merges the two sorted halves, while quick sort first partitions the range around a pivot, which puts the pivot in its final position, and then sorts the values on each side. Merge sort is O(n log n) in the best, average, and worst cases because it always halves the input, giving about log2 n levels that each do O(n) merging work, so already sorted, reverse-sorted, or random data makes no difference to its growth rate. Quick sort is O(n log n) in the best and average cases, when the pivots split the range fairly evenly, but O(n^2) in the worst case, when each pivot is the smallest or largest value and only one element is removed per call. Pivot selection therefore matters a lot: always choosing the first or last element makes sorted and reverse-sorted input hit the worst case, so this implementation uses the middle element, which handles those two inputs well although other arrangements can still trigger O(n^2). Because it uses a Lomuto partition that sends only values smaller than the pivot to the left, an input where every value is equal also takes O(n^2), and a three-way partition would fix that. Merge sort needs O(n) auxiliary storage for merging plus O(log n) recursion depth, while quick sort partitions in place and only needs stack space, which is O(log n) on average and O(n) in the worst case (both functions here also copy the input so the original is not changed, which adds O(n) to each). Merge sort is stable because on a tie it takes the element from the left half first, so duplicates keep their original relative order, whereas quick sort is not stable because its long-distance swaps can reorder equal elements. Quick sort is still often faster in practice because it works in place with good cache locality and does not repeatedly copy into temporary buffers. Quick sort is the better choice for in-memory data in mostly random order when memory is limited and stability is not needed, while merge sort is better when a guaranteed O(n log n) bound or stability is required, when there are many duplicates, or when the data is very large, stored on disk, or in a linked list, since merging reads the data sequentially.
