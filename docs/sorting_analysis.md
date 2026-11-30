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


## Merge Sort vs. Quick Sort

Throughout this section, **n** is the number of values being sorted.

### At a Glance

| | Merge Sort | Quick Sort (my middle-pivot version) |
|---|---|---|
| Best case | O(n log n) | O(n log n) |
| Average case | O(n log n) | O(n log n) |
| Worst case | O(n log n) | O(n²) |
| Extra memory | O(n) buffer for merging, plus O(log n) stack | O(log n) stack on average, O(n) at worst |
| Sorts in place? | No | Yes |
| Stable? | Yes | No |
| How deep it recurses | ⌈log₂ n⌉ levels | About log₂ n levels on average, n at worst |

Note that both of my public functions make a copy of the input before sorting, because the tests require the original vector to stay unchanged. That copy costs O(n) for both, but it comes from the function design, not from the algorithms.

### How Merge Sort Behaves

Merge sort never makes a decision based on the data. It always cuts the range down the middle, sorts the left half and the right half, then merges the two sorted halves back together. Cutting in half every time means there are only about log₂ n levels of recursion, and each level does one pass over all n values while merging. That works out to **O(n log n) no matter what**, whether the input starts sorted, reversed or completely random.

The catch is memory. My `merge` function builds a temporary vector to hold the combined result, so merge sort needs **O(n) extra space** and does not sort in place.

Merge sort is **stable**, meaning equal values come out in the same order they went in. This is because `merge` checks `<=`, so when two values tie it takes the one from the left half first. Duplicates are no problem for it: they're simply copied over in order, and the running time stays the same. Because its speed is guaranteed and it reads data in order from start to finish, merge sort holds up well on huge inputs, and it's the usual pick for linked lists or data stored on disk.

### How Quick Sort Behaves

Quick sort does the hard work up front. It chooses a **pivot**, then **partitions** the range by moving everything smaller than the pivot to the left side and everything else to the right. After that, the pivot sits exactly where it belongs in the final order. Quick sort then recurses on the left and right sides. Nothing has to be merged afterward, because partitioning already put the values on the correct sides.

- **Good splits (best and average case):** if the pivot lands near the middle each time, the range keeps getting cut roughly in half. That gives about log₂ n levels of O(n) partitioning work, so O(n log n) total.
- **Bad splits (worst case):** if the pivot keeps being the smallest or largest value, each partition only peels off one element. The recursion goes n levels deep, which costs O(n²) time and O(n) stack space.

### Why the Pivot Choice Matters

The pivot is what decides between a fast sort and a slow one:

- A version that always uses the **first or last element** as the pivot does terribly on input that's **already sorted or reverse-sorted**. The pivot is always the minimum or the maximum, so every split is as uneven as possible, which means O(n²).
- My version uses the **middle element** instead. On sorted or reversed input, the middle value is the median of its range, so the splits come out even and those inputs stay at O(n log n).
- Other options include taking the **median of three** (the first, middle and last elements) or picking a **random pivot**. Both make consistently bad splits very unlikely.

My version still has one weak spot: values equal to the pivot always go to the right side. So input with **lots of repeated values**, like every element being the same, still splits unevenly and slows down toward O(n²). A three-way partition, which keeps the values equal to the pivot together in the middle, would solve that.

### Why Quick Sort Usually Wins in Practice

Even though both have the same average Big-Oh, quick sort is typically faster on a real computer:

- It rearranges values **in place**, so there's no extra buffer to allocate and nothing to copy back.
- Partitioning walks through a small, contiguous section of memory, which keeps the data in the CPU cache.
- Its main loop is just one comparison and sometimes a swap.

The downside is that quick sort **isn't stable**. Partitioning can swap values that are far apart, so equal values may come out in a different order than they went in.

### Picking the Right One

| Scenario | Use | Why |
|---|---|---|
| General random data, tight on memory | Quick sort | Fast on average and needs almost no extra space |
| Need a guaranteed upper bound on time | Merge sort | Never worse than O(n log n) |
| Equal items must stay in their original order | Merge sort | It's stable |
| Input that's already sorted or reversed | Merge sort, or quick sort with a smart pivot | A naive pivot makes quick sort O(n²) |
| Lots of duplicate values | Merge sort, or a three-way quick sort | A basic partition slows down on duplicates |
| Huge datasets, linked lists, data on disk | Merge sort | Reads data sequentially and performs predictably |

### Wrap-Up

Merge sort spends O(n) extra memory to guarantee O(n log n) time and a stable result. Quick sort barely uses any extra memory and is usually the faster of the two, but only when its pivot choices produce reasonably even splits. Choosing the middle element keeps sorted and reversed input fast, while heavily repeated values remain its main weakness.