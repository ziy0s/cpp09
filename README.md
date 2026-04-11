# Ford-Johnson Algorithm (Merge-Insertion Sort)

- In this repo we solve one of the most comples exercises in C++ days, CPP module 09 it contains the most comples exercise ex02, which discusses programming a program that sorts numbers using the Ford-Jhonson algorithm.
```
So we need to answer this questions:
    - What is Ford-Johnson Algorithm ?
    - How does the Ford–Johnson algorithm actually sort numbers? ?
    - What is the best two containers to solve this exercise ?
```

### What is Ford-Jhonson Algorithm
- Ford-Johnson Algorithm (Merge-Insertion Sort) is a comparison-based sorting algorithm designed to **minimize the absolute number of comparisons required to sort a sequence**. Introduced in 1959, it held the record for the fewest comparisons for over 20 years. The reason on why this algorithm is not well known is that it's neither fast, nor the best minimum sort algorithm. [wikipedia](https://en.wikipedia.org/wiki/Merge-insertion_sort)

### How does the Ford–Johnson algorithm actually sort numbers?
- The Ford–Johnson algorithm works in 3 main steps.
```
 1 -> Pairs elements and compares them.
 2 -> Recursively sorts only the winners.
 3 -> Inserts the losers (the clever part)
```

#### 1. Pairs elements and compares them.
- We have this numbers => [7, 2, 5, 1, 6, 3], first we need to make it group into pairs [(7, 2), (5, 1), (6, 3)], If there’s an odd number, one element is left alone (we ignore that for now). Now compare inside each pair:

winners[0] = [7, 5, 6]
losers[0] = [2, 1, 3]

#### 2. Recursive Sort of Winners
- We perform the same step as before here until we reach two numbers (or one) as Winners.
[7, 5, 6]
Winners[1] = [7, 6]
Losers[1] = [5]
- Now we have two Winners let's sort them => 7 > 6 => [7, 6], already sort

#### 3. Inserts the losers (the clever part)
- Now we need to inserts losers in the best position using binary search to find the correct position. Now we need to use binary search which is Log2(M + 1) [ M is the size of elements].
For one element we need just one comparison, but what if we need to insert 50 or 3000 element then we need:

```C
    Log2(3000 + 1) = 12
```
we need at least 12 comparisons. Often, we will make pointless comparisons, and remamber that the move new elements we add, the more comparisons we will make, because M + 1. If se leave things as they are, the algorithm loses its meaning, which is to minimize the number of comparisons.
- So we need something to minimize comparisons as much as possible, this is where Jacobsthal numbers becomes apparent.
```
Jn = J(n-1) + 2 * J(n-2)
=========================

J0 = 0;
J1 = 1;
J2 = J1 + 2 * J0 = 1 + 2 * 0 = 1
J3 = J2 + 2 * J1 = 1 + 2 * 1 = 3
J4 = J3 + 2 * J2 = 3 + 2 * 1 = 5
J5 = J4 + 2 * J3 = 5 + 2 * 3 = 11
...
```

- Now let's inserts the losers on [7, 6, 5]
```
W = [7, 6, 5]
L0 = [2, 1, 3]
Jacobstal N'{1, 3}
we should to insets Losers by this order index = 1 then [3, 2];

            With Jacobstal                                          Without Jacobstal

insert [2] (index 1)                            |       insert [2] (index 1)
[ 2 < 6] yes => [2 < 5] yes                     |       [ 2 < 6] yes => [2 < 5] yes
                                                |       
W = [7, 6, 5, 2]                                |       W = [7, 6, 5, 2]
                                                |
insert [3] (index 3)                            |       insert [1] (index 2)
[3 < 5] yes => [3 < 2 ] No                      |       [5 > 1] yes => [2 > 1] yes 
W = [7, 6, 5, 3, 2]                             |       W = [7, 6, 5, 2, 1]
                                                |
insert [1] (index 2)                            |       insert [3] (index 3)
[5 > 1] yes => [2 > 1] yes                      |       [3 > 5] No => [3 > 1] yes => [3 > 2] yes ❗️❗️❗️ (3 comparisons)
W = [7, 6, 5, 3, 2, 1] (sorted)                 |       W = [7, 6, 5, 3, 2, 1] (sorted)
```

### What is the best two containers to solve this exercise ?
- In the context of PmergeMe (Exercise 02) and the Ford-Johnson (merge-insertion) algorithm, the choice of std::vector and std::deque over std::list, std::stack, or std::map is not arbitrary. It is dictated by algorithmic requirements, STL iterator categories, memory layout, and subject constraints.

- Random Access Iterators: Ford-Johnson relies heavily on binary insertion (std::lower_bound / std::upper_bound) to place "loser" elements into sorted chains. Binary search requires RandomAccessIterator to achieve O(log N) complexity. Both vector and deque provide this.

- Contiguous/Chunked Memory: 
vector: Single contiguous block → excellent CPU cache locality, fast iteration, minimal overhead.
deque: Chunks of contiguous arrays → still supports O(1) indexing and random access, but with slightly different allocation behavior. This makes it perfect for comparing performance (as the subject requires).

- Algorithm Compatibility: Ford-Johnson requires frequent indexing, slicing, and middle insertion. Both containers support these operations efficiently enough for the algorithm to run within reasonable time for N ≥ 3000.