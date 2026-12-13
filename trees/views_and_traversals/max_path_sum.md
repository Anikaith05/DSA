# 124. Binary Tree Maximum Path Sum

**Difficulty:** Hard  
**Topics:** Binary Tree, DFS, Recursion, Tree Dynamic Programming  
**Language:** C++

## Problem Statement

Given the root of a binary tree, find the maximum path sum among all possible non-empty paths.

A path is a sequence of connected nodes where:
- Each pair of adjacent nodes is connected by an edge.
- A node can appear at most once.
- The path does not necessarily have to pass through the root.

## Approach: Recursive DFS (Postorder Traversal)

The key observation is that **a maximum path can pass through any node, not necessarily the root.**

For every node, we calculate two things:

1. **Maximum path sum through the current node:** This can include both left and right subtrees.
2. **Maximum contribution to the parent:** This can include only one subtree because a path extending to the parent cannot branch into two directions.

### Algorithm

1. Initialize `maxi = INT_MIN` to handle trees containing only negative values.
2. Perform a recursive DFS traversal.
3. For every node:
   - Recursively calculate the maximum path sum contribution from its left child.
   - Recursively calculate the maximum path sum contribution from its right child.
   - Ignore negative contributions using `max(0, contribution)`.
4. Calculate the maximum path passing through the current node:

   `left + right + curr->val`

5. Update the global maximum `maxi`.
6. Return the maximum single-branch contribution to the parent:

   `curr->val + max(left, right)`

7. Return `maxi` after completing the traversal.

## Example Walkthrough

**Input:**

```text
       -10
       /  \
      9    20
          /  \
         15   7
```

At node `20`:

- Left contribution = 15
- Right contribution = 7
- Maximum path through node = 15 + 20 + 7 = 42
- Contribution returned to parent = 20 + max(15, 7) = 35

The global maximum becomes `42`.

**Output:** `42`

## Complexity Analysis

| Complexity | Value | Explanation |
|---|---|---|
| Time | O(N) | Every node is visited exactly once. |
| Space | O(H) | Recursive call stack, where H is the tree height. |

- Balanced tree: O(log N) auxiliary space.
- Skewed tree: O(N) auxiliary space.

## Key Concepts Learned

- Postorder DFS: Process children before the current node.
- Tree DP: Calculate information from subtrees and reuse it at the parent.
- Global maximum: Track an answer that can be updated at any node.
- Path branching: A path can use both children at its highest point, but only one branch can be returned to the parent.
- Negative contributions: Ignore them when extending a path, but never ignore the current node itself.

## Important Takeaway

**Why do we update `maxi` using `left + right + curr->val`, but return only `curr->val + max(left, right)`?**

Because the path passing through the current node can extend in both directions. However, if we return both branches to the parent, we would create a branching structure rather than a valid single path.

This distinction is the core trick behind Binary Tree Maximum Path Sum.