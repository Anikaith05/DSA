# Rotting Oranges — Multi-Source BFS Approach

## Problem Overview

Given an `m x n` grid where:
- `0` represents an empty cell,
- `1` represents a fresh orange, and
- `2` represents a rotten orange,

every minute, any fresh orange that is **4-directionally adjacent** to a rotten orange becomes rotten. The objective is to return the minimum number of minutes that must elapse until no cell has a fresh orange, or `-1` if it is impossible.

---

## Approach: Multi-Source Breadth-First Search (BFS)

Because all initially rotten oranges rot their adjacent neighbors **simultaneously** during each minute, this problem models a shortest-path spread across an unweighted grid. **Multi-Source BFS** solves this cleanly:

1. **Simultaneous Start:** Every cell starting with `2` is placed into the queue at `time = 0`.
2. **Level-by-Level Expansion:** Processing the queue one level at a time (`s = q.size()`) captures the exact spread within a single minute.
3. **Final Verification:** Once the queue empties, a final pass checks whether any isolated `1`s remain unreachable.

---

## Critical Design Detail: Marking Visited Before `push()` vs. After `front()`

In standard unweighted BFS, **a cell must be marked as rotten (`grid[r][c] = 2`) immediately before pushing it into the queue**, rather than waiting until it is popped via `q.front()`.

### Why Marking After `front()` Fails

1. **Incorrect Time Calculation (Same-Level Re-Pushing):**
   Suppose two adjacent cells `(1, 0)` and `(1, 1)` are both pushed into the queue during Minute 1. If they stay marked as `1` while waiting in the queue:
   - During Minute 2, `(1, 0)` is popped first, checks right, sees `(1, 1)` is still `1`, and pushes a **duplicate** copy of `(1, 1)` into the queue for Minute 3.
   - Even after `(1, 1)` is popped and all oranges are rotten, that duplicate keeps the queue non-empty (`!q.empty()`), causing `time` to falsely increment by an extra minute.

2. **Exponential Queue Blowup (TLE / MLE):**
   Without marking on `push()`, multiple neighbors in the same wavefront see the same unvisited cell as `1` and enqueue duplicate copies of it. On large dense grids, duplicate entries grow exponentially ($\binom{d}{d/2}$), causing Time Limit Exceeded or Memory Limit Exceeded errors.

### Why Marking Before `push()` Works
Because every step in unweighted BFS has an equal cost of `1 minute`, the **first** rotten orange to reach a fresh orange always does so in the minimum possible time. Marking it as `2` immediately upon discovery guarantees that each cell enters the queue **at most once**.

---

## Step-by-Step Algorithm

1. **Initialize Dimensions & Queue:**
   - Record the grid dimensions `m` (rows) and `n` (columns).
   - Create an empty FIFO queue `q` to store coordinates `(i, j)` of rotten oranges.

2. **Enqueue All Initial Sources:**
   - Traverse every cell `(i, j)` in the `m x n` grid.
   - Whenever `grid[i][j] == 2`, push `(i, j)` into `q`.

3. **Run Level-Order BFS:**
   - Initialize `time = 0`.
   - While `q` is not empty:
     - Record the current level size `s = q.size()` (the exact batch of oranges rotting in the current minute).
     - Loop `s` times:
       - Read and pop the front coordinate `(i, j)` from `q`.
       - Inspect its 4-directional neighbors: Down `(i+1, j)`, Up `(i-1, j)`, Right `(i, j+1)`, and Left `(i, j-1)`.
       - If a neighbor is within grid bounds and equals `1` (fresh):
         - **Immediately mark it rotten** (`grid[ni][nj] = 2`).
         - Push `(ni, nj)` into `q`.
     - After processing all `s` items in the current level, if `q` is still non-empty (meaning at least one fresh orange rotted during this minute), increment `time` by `1`.

4. **Check for Unreachable Fresh Oranges:**
   - Scan the entire grid one final time.
   - If any cell still has `grid[i][j] == 1`, return `-1`.

5. **Return Result:**
   - Return `time`.

---

## Dry Run

Consider the input grid (`4 x 2`):
```text
Row 0: [ 2, 2 ]
Row 1: [ 1, 1 ]
Row 2: [ 0, 0 ]
Row 3: [ 2, 0 ]
```

### Step 1: Initial Scan
- **Cells with `2`:** `(0,0)`, `(0,1)`, and `(3,0)`
- **Queue `q`:** `[(0,0), (0,1), (3,0)]`
- **`time`:** `0`

### Step 2: Minute 1 (`s = 3`)
1. **Pop `(0,0)`:**
   - Down `(1,0)` is `1` -> mark `grid[1][0] = 2`, push `(1,0)`.
   - Right `(0,1)` is `2` -> skip.
2. **Pop `(0,1)`:**
   - Down `(1,1)` is `1` -> mark `grid[1][1] = 2`, push `(1,1)`.
   - Left `(0,0)` is `2` -> skip.
3. **Pop `(3,0)`:**
   - Up `(2,0)` is `0`, Right `(3,1)` is `0` -> push nothing.

- **End of Level 1:**
  - `q` is `[(1,0), (1,1)]` (non-empty) -> **`time` becomes `1`**.
  - Grid state:
    ```text
    [ 2, 2 ]
    [ 2, 2 ]
    [ 0, 0 ]
    [ 2, 0 ]
    ```

### Step 3: Minute 2 (`s = 2`)
1. **Pop `(1,0)`:**
   - Neighbors `(0,0)` (`2`), `(2,0)` (`0`), `(1,1)` (`2`) -> no `1`s found, push nothing.
2. **Pop `(1,1)`:**
   - Neighbors `(0,1)` (`2`), `(2,1)` (`0`), `(1,0)` (`2`) -> no `1`s found, push nothing.

- **End of Level 2:**
  - `q` is empty `[]` -> `time` remains **`1`**.

### Step 4: Final Verification
- Scan grid: no `1`s remain.
- **Final Output:** `1`

---

## Complexity Analysis

| Metric | Complexity | Explanation |
| :--- | :--- | :--- |
| **Time Complexity** | **$O(m \times n)$** | The initial scan visits every cell once ($O(m \cdot n)$). Because each cell is marked `2` before pushing, every cell enters and leaves the queue **at most once**, performing $O(1)$ work (checking 4 neighbors) per pop. The final verification scan also takes $O(m \cdot n)$. |
| **Space Complexity** | **$O(m \times n)$** | In the worst case (e.g., a grid completely filled with rotten oranges `2`), all $m \times n$ cells are held in the queue simultaneously. Updating `grid` in-place avoids allocating a separate `visited` matrix. |