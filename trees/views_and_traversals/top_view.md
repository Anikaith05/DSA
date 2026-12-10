# Top View of Binary Tree

**Platform:** GeeksforGeeks  
**Difficulty:** Medium  
**Topics:** Binary Tree, Breadth-First Search (BFS), Hash Map / Ordered Map  

---

## Problem Statement

Given a binary tree, return its **top view**—the set of nodes visible when looking at the tree from directly above, ordered from leftmost to rightmost.

* Each node is assigned a **horizontal distance (`dist`)** from the root:
  * Root has `dist = 0`
  * Left child has `dist - 1`
  * Right child has `dist + 1`
* If multiple nodes share the same horizontal distance, only the **shallowest** node (closest to the root) is visible from the top.

---

## Approach: Level-Order Traversal (BFS) + Ordered Map

Using **Breadth-First Search (BFS)** alongside `std::map<int, vector<int>>` guarantees that the shallowest node at every horizontal distance is captured first:

1. **Top-to-Bottom Guarantee:**  
   BFS processes the tree strictly level by level (increasing depth). Therefore, the **first** node encountered at any horizontal distance `dist` is guaranteed to have the minimum depth for that column. Any subsequent nodes at the same `dist` lie directly underneath it and are hidden from above.
2. **First-Element Extraction (`it.second[0]`):**  
   Appending every visited node into `node_dist[dist]` records nodes at each horizontal distance in top-to-bottom order. Selecting `it.second[0]` picks the topmost node for every column.
3. **Left-to-Right Ordering:**  
   `std::map` automatically keeps keys sorted in ascending order (from the most negative `dist` on the left to the most positive `dist` on the right).

> **Space Optimization Note:** Since only `it.second[0]` is ever read, `map<int, vector<int>>` can optionally be simplified to `map<int, int>` by inserting only when `node_dist.find(dist) == node_dist.end()`.

---

## English Pseudocode

1. Initialize an empty result list `answer`, an ordered map `node_dist` (`horizontal_distance -> list of node values`), and a queue `q` storing `{node, horizontal_distance}`.
2. Push `{root, 0}` into `q`.
3. While `q` is not empty:
   * Record the current level size `len = q.size()`.
   * Loop `len` times:
     * Pop the front pair `{curr, dist}`.
     * Append `curr->data` to `node_dist[dist]`.
     * If `curr->left` exists, push `{curr->left, dist - 1}` into `q`.
     * If `curr->right` exists, push `{curr->right, dist + 1}` into `q`.
4. Iterate through `node_dist` from smallest `dist` to largest `dist` and append `it.second[0]` to `answer`.
5. Return `answer`.

---

## Dry Run

**Input:** `root = [1, 2, 3, N, 4, N, N, N, 5, N, 6]`

```text
        1 (0)
       /     \
    2 (-1)   3 (+1)
      \
       4 (0)
        \
         5 (+1)
          \
           6 (+2)
```

| Level | Popped `{Node, dist}` | `node_dist[dist]` After Push | Queue State After Push |
| :--- | :--- | :--- | :--- |
| **0** | `{1, 0}` | `node_dist[0] = [1]` | `[{2, -1}, {3, 1}]` |
| **1** | `{2, -1}` | `node_dist[-1] = [2]` | `[{3, 1}, {4, 0}]` |
| **1** | `{3, 1}` | `node_dist[1] = [3]` | `[{4, 0}]` |
| **2** | `{4, 0}` | `node_dist[0] = [1, 4]` | `[{5, 1}]` |
| **3** | `{5, 1}` | `node_dist[1] = [3, 5]` | `[{6, 2}]` |
| **4** | `{6, 2}` | `node_dist[2] = [6]` | `[]` |

**Final Sorted Map (`node_dist`) & First-Element Selection:**
* `-1 -> [2]` $\rightarrow$ `it.second[0] = 2`
* ` 0 -> [1, 4]` $\rightarrow$ `it.second[0] = 1` *(4 is hidden beneath 1)*
* ` 1 -> [3, 5]` $\rightarrow$ `it.second[0] = 3` *(5 is hidden beneath 3)*
* ` 2 -> [6]` $\rightarrow$ `it.second[0] = 6`

**Output:** `[2, 1, 3, 6]`

## Complexity Analysis

* **Time Complexity:** $\mathcal{O}(N \log N)$  
  Every node is pushed and popped from the queue once ($\mathcal{O}(N)$), and each `std::map` lookup/insertion takes $\mathcal{O}(\log W)$ time, where $W \le N$ is the maximum horizontal width of the tree.
* **Space Complexity:** $\mathcal{O}(N)$  
  The BFS queue holds up to $\mathcal{O}(N)$ nodes at the widest level, and `node_dist` stores all $N$ node values across its vectors.