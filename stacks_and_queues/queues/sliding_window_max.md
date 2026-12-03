# Sliding Window Maximum

This solution finds the maximum value in every contiguous subarray (window) of size $k$ in linear time using a **Monotonic Deque** (double-ended queue). Instead of storing array values, the deque stores **indices** so we can easily track when an element slides out of the current window.

---

## Core Intuition & How the Deque Works

1. **The deque always stays in decreasing order:**
   From front to back, the array values corresponding to the indices inside `dq` are strictly non-increasing (`nums[dq.front()]` is the largest, followed by smaller values).

2. **We remove all elements *smaller* than the current element before adding it:**
   When `nums[dq.back()] < nums[i]`, that older, smaller element can never be the maximum for the current window or any future window because `nums[i]` is both larger and remains in the window longer. Popping smaller elements from the back maintains the decreasing order.

3. **The front always gives us the maximum:**
   Because smaller elements behind larger ones are discarded and expired indices are evicted, `dq.front()` is guaranteed to hold the index of the largest element inside the current window.

4. **Out-of-window maximums are evicted from the front:**
   At index `i`, the valid window covers indices from `i - k + 1` to `i`. If `dq.front() < i - k + 1`, that maximum has fallen behind the sliding window and is removed using `pop_front()`.

---

## Algorithm Steps

1. **Initialize structures:** Create an empty `deque<int>` (`dq`) to store indices and a `vector<int>` (`answer`) to store window maximums.
2. **Build the first window (indices `0` to `k - 1`):**
   * Push index `0` into `dq`.
   * Loop `i` from `1` to `k - 1`:
     * While `dq` is not empty and `nums[dq.back()] < nums[i]`, pop from the back of `dq`.
     * Push `i` to the back of `dq`.
   * Append `nums[dq.front()]` to `answer` as the maximum of the first window.
3. **Slide the window across the remaining array (indices `k` to `n - 1`):**
   * Loop `i` from `k` to `n - 1`:
     * While `dq` is not empty and `nums[dq.back()] < nums[i]`, pop from the back of `dq`.
     * Push `i` to the back of `dq`.
     * Check if the front index is outside the current window (`i - k + 1 > dq.front()`). If so, pop from the front of `dq`.
     * Append `nums[dq.front()]` to `answer`.
4. **Return result:** Return the `answer` vector.

## Complexity Analysis

* **Time Complexity: $O(n)$**
  Although there is a `while` loop nested inside the `for` loops, each element's index is pushed onto the deque **at most once** and popped from the deque **at most once**. Across the entire run of the algorithm, there are at most $n$ pushes and $n$ pops, resulting in $O(2n) = O(n)$ amortized time.

* **Space Complexity: $O(k)$**
  The deque holds at most $k$ indices at any given moment (the size of the sliding window). *(Note: The `answer` vector takes $O(n - k + 1)$ space to store the required output, leaving $O(k)$ auxiliary space).*