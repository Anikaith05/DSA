# Bottom View of Binary Tree

**Platform:** GeeksforGeeks  
**Difficulty:** Medium  
**Topics:** Binary Tree, Breadth-First Search (BFS), Hash Map / Ordered Map  

---

## Problem Statement

Given a binary tree, return its **bottom view**—the set of nodes visible when looking at the tree from directly below.  

* Each node is assigned a **horizontal distance (`dist`)** from the root:
  * Root has `dist = 0`
  * Left child has `dist - 1`
  * Right child has `dist + 1`
* If multiple nodes share the same horizontal distance, the **deepest** node is visible.
* If two nodes share both the same horizontal distance and the same depth, the **later one in level-order traversal** (the rightmost node) is chosen.

---

## Mistake in Initial Approach (Inorder DFS + First-Element Lookup)

The initial attempt used an **Inorder DFS traversal** (`Left -> Node -> Right`) storing all nodes per horizontal distance in `map<int, vector<int>> node_dist`, then picking `it.second[0]`. This failed for two reasons:

1. **DFS Ignores Vertical Depth:**  
   Inorder traversal processes an ancestor before exploring its right subtree. If a right subtree bends back to the left and goes deeper, the shallower ancestor is still visited first.
   * *Example:* At `dist = 0`, root `1` (depth `0`) was pushed before its right-left grandchild `5` (depth `2`). Similarly, at `dist = -3`, node `7` (depth `3`) was pushed before node `13` (depth `7`) in its right subtree.
2. **Picking `it.second[0]` Locked in the Shallowest Node:**  
   Selecting index `0` always chose whichever node arrived *first* at that horizontal distance rather than the node at the greatest depth.

---

## Optimal Approach: Level-Order Traversal (BFS)

Using **Breadth-First Search (BFS)** solves both issues naturally without needing to explicitly track depth:

1. **Top-to-Bottom Guarantee:**  
   BFS visits nodes strictly level by level (increasing depth). Whenever a node is visited at horizontal distance `dist`, its depth is guaranteed to be greater than or equal to any previously visited node at that same `dist`.
2. **Automatic Tie-Breaking:**  
   Within each level, nodes are processed from left to right. Simply overwriting `node_dist[dist] = curr->data` ensures that:
   * Deeper nodes overwrite shallower nodes.
   * Among nodes at the exact same depth and `dist`, the later (rightmost) node overwrites the earlier one.
3. **Sorted Output:**  
   Storing entries in a `std::map<int, int>` keeps horizontal distances sorted from leftmost (most negative) to rightmost (most positive).

---

## English Pseudocode

1. If `root` is `NULL`, return `{-1}`.
2. Initialize an ordered map `node_dist` (`horizontal_distance -> node_value`) and a queue `q` storing `{node, horizontal_distance}`.
3. Push `{root, 0}` into `q`.
4. While `q` is not empty:
   * Pop the front pair `{curr, dist}`.
   * Overwrite `node_dist[dist] = curr->data`.
   * If `curr->left` exists, push `{curr->left, dist - 1}` into `q`.
   * If `curr->right` exists, push `{curr->right, dist + 1}` into `q`.
5. Iterate through `node_dist` in ascending key order and append each value (`it.second`) to `answer`.
6. Return `answer`.

---

## Dry Run

**Input:** `root = [1, 2, 3, 4, 5, N, 6]`

```text
        1 (0)
       /     \
    2 (-1)   3 (+1)
    /    \       \
 4 (-2)  5 (0)   6 (+2)
```

| Level | Popped `{Node, dist}` | Action on `node_dist` | Queue State After Push |
| :--- | :--- | :--- | :--- |
| **0** | `{1, 0}` | `node_dist[0] = 1` | `[{2, -1}, {3, 1}]` |
| **1** | `{2, -1}` | `node_dist[-1] = 2` | `[{3, 1}, {4, -2}, {5, 0}]` |
| **1** | `{3, 1}` | `node_dist[1] = 3` | `[{4, -2}, {5, 0}, {6, 2}]` |
| **2** | `{4, -2}` | `node_dist[-2] = 4` | `[{5, 0}, {6, 2}]` |
| **2** | `{5, 0}` | `node_dist[0] = 5` *(overwrites `1`)* | `[{6, 2}]` |
| **2** | `{6, 2}` | `node_dist[2] = 6` | `[]` |

**Final Sorted Map (`node_dist`):**
* `-2 -> 4`
* `-1 -> 2`
* ` 0 -> 5`
* ` 1 -> 3`
* ` 2 -> 6`

**Output:** `[4, 2, 5, 3, 6]`

## Complexity Analysis

* **Time Complexity:** $\mathcal{O}(N \log N)$  
  Every node is pushed and popped from the queue once ($\mathcal{O}(N)$), and each `std::map` insertion/update takes $\mathcal{O}(\log W)$ time, where $W \le N$ is the maximum horizontal width of the tree.
* **Space Complexity:** $\mathcal{O}(N)$  
  In the worst case, the BFS queue holds up to $\mathcal{O}(N)$ nodes at the widest level, and `node_dist` stores up to $\mathcal{O}(N)$ entries.