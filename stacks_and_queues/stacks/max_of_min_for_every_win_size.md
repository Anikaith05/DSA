# Maximum of Minimum for Every Window Size

A C++ solution that finds the maximum of the minimums across all contiguous subarrays for every window size from `1` to `n` in linear time using monotonic stacks.

---

## Problem Overview

Given an integer array `arr` of size `n`, determine the maximum possible minimum value among all contiguous windows of size `k`, for every `k` from `1` to `n`.

- **Input:** `arr = [10, 20, 30, 50, 10, 70, 30]`
- **Output:** `[70, 30, 20, 10, 10, 10, 10]`

---

## Core Intuition

Evaluating every subarray directly takes $O(n^2)$ or $O(n^3)$ time. Instead of asking *"What is the minimum of each window?"*, invert the question:

> **For each element `arr[i]`, what is the largest window size in which `arr[i]` is the minimum element?**

An element `arr[i]` remains the minimum of a subarray as long as that subarray does not extend to include a smaller element on either side. Using two monotonic stacks, we locate the nearest smaller elements to the left and right of every index in $O(n)$ time.

---

## Step-by-Step Approach

### 1. Next Smaller Element (`next_smaller`)
- Traverse the array from right to left (`n - 1` down to `0`) while maintaining a strictly increasing monotonic stack of indices.
- Pop indices from the stack while `arr[st.top()] >= arr[i]`.
- The remaining top of the stack is the index of the first smaller element to the right (`nse[i]`). If the stack is empty, no smaller element exists on the right, so `nse[i] = n`.

### 2. Previous Smaller Element (`prev_smaller`)
- Traverse the array from left to right (`0` to `n - 1`) using the same monotonic stack pattern.
- Pop indices while `arr[st.top()] >= arr[i]`.
- The remaining top of the stack is the index of the first smaller element to the left (`pse[i]`). If the stack is empty, `pse[i] = -1`.

### 3. Maximum Window Size per Element
For each index `i`, the widest subarray where `arr[i]` is the minimum spans from `pse[i] + 1` to `nse[i] - 1`. Its length is:

$$\text{win\_size}[i] = \text{nse}[i] - \text{pse}[i] - 1$$

### 4. Populate Initial Candidates
Because `ans` is 0-indexed (`ans[k]` stores the result for window size `k + 1`), record each element as a candidate for its maximum window length:

```cpp
ans[len - 1] = max(ans[len - 1], arr[i]);
```

### 5. Propagate Maximums Right-to-Left
Some window sizes may not correspond to any element's maximal span, leaving `0`s in `ans`. Additionally, if a window of size `k + 1` has minimum `X`, any sub-window of size `k` inside it has a minimum at least as large as `X`.

Traverse `ans` backwards from `n - 2` down to `0` to fill gaps and enforce monotonicity:

```cpp
ans[i] = max(ans[i], ans[i + 1]);
```

---

## Dry Run

For `arr = [10, 20, 30, 50, 10, 70, 30]` (`n = 7`):

| Index `i` | `arr[i]` | `pse[i]` | `nse[i]` | `win_size[i]` | Updates |
| :---: | :---: | :---: | :---: | :---: | :--- |
| `0` | `10` | `-1` | `7` | `7` | `ans[6] = max(0, 10) = 10` |
| `1` | `20` | `0` | `4` | `3` | `ans[2] = max(0, 20) = 20` |
| `2` | `30` | `1` | `4` | `2` | `ans[1] = max(0, 30) = 30` |
| `3` | `50` | `2` | `4` | `1` | `ans[0] = max(0, 50) = 50` |
| `4` | `10` | `-1` | `7` | `7` | `ans[6] = max(10, 10) = 10` |
| `5` | `70` | `4` | `6` | `1` | `ans[0] = max(50, 70) = 70` |
| `6` | `30` | `4` | `7` | `2` | `ans[1] = max(30, 30) = 30` |

1. **After candidate placement:** `ans = [70, 30, 20, 0, 0, 0, 10]`
2. **After right-to-left propagation:** `ans = [70, 30, 20, 10, 10, 10, 10]`

---

## Complexity Analysis

| Metric | Complexity | Reason |
| :--- | :---: | :--- |
| **Time Complexity** | $O(n)$ | Each index is pushed onto and popped from the stack at most once in `next_smaller` and `prev_smaller`, followed by three linear loops. |
| **Space Complexity** | $O(n)$ | Auxiliary arrays (`nse`, `pse`, `win_size`, `ans`) and the monotonic stack each use up to $O(n)$ memory. |

---

## Edge Cases & Notes

- **Duplicate Elements:** Using `>=` in both monotonic stack comparisons allows duplicate minimums to claim the full combined window without missing any valid span.
- **Negative Numbers:** The current `ans` vector is initialized with `0`, which assumes positive array elements. If `arr` can contain negative values, initialize `ans` with `INT_MIN` instead.