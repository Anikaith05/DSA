# The Celebrity Problem

A C++ optimal solution to **The Celebrity Problem** using the **Two-Pointer Approach**.

---

## 📋 Problem Statement

Suppose you are at a party with $n$ people (labeled from $0$ to $n - 1$), and among them, there may exist one celebrity. The definition of a celebrity is that **all the other $n - 1$ people know the celebrity, but the celebrity does not know any of them**.

You are given an $n \times n$ binary matrix `mat` where:
* `mat[i][j] == 1` means person $i$ knows person $j$.
* `mat[i][j] == 0` means person $i$ does **not** know person $j$.

Your task is to find the index of the celebrity if one exists; otherwise, return `-1`.

---

## 💡 Intuition & Approach

A brute-force approach checks every person against every other person, taking $O(n^2)$ time. However, we can eliminate non-celebrities in $O(1)$ time per comparison using a **Two-Pointer** strategy:

### Step 1: Candidate Elimination
Initialize two pointers: `top = 0` and `bottom = n - 1`. While `top < bottom`, compare `top` and `bottom`:
1. **If `mat[top][bottom] == 1`:** `top` knows `bottom`. Since a celebrity cannot know anyone, `top` cannot be the celebrity. Increment `top` (`top++`).
2. **Else if `mat[bottom][top] == 1`:** `bottom` knows `top`. Thus, `bottom` cannot be the celebrity. Decrement `bottom` (`bottom--`).
3. **Else (`mat[top][bottom] == 0` and `mat[bottom][top] == 0`):** Neither knows the other. Since every person must know the celebrity, **neither** `top` nor `bottom` can be the celebrity. Eliminate both (`top++`, `bottom--`).

### Step 2: Candidate Verification
* After the loop ends, if `top != bottom` (which happens if both pointers crossed each other in the `else` block), no candidate remains, so return `-1`.
* Otherwise, `top` (which equals `bottom`) is our **only potential candidate**.
* We verify this candidate by iterating through all $i \in [0, n-1]$ (skipping `i == top`):
  * Ensure everyone knows the candidate: `mat[i][top] == 1`
  * Ensure the candidate knows no one: `mat[top][i] == 0`
* If any check fails, return `-1`. Otherwise, return `top`.

## 🔍 Dry Run Example

Consider a $3 \times 3$ matrix:
```text
mat = [
  [0, 1, 0],  // Person 0 knows Person 1
  [0, 0, 0],  // Person 1 knows nobody
  [0, 1, 0]   // Person 2 knows Person 1
]
```

1. **Initialization:** `top = 0`, `bottom = 2`
2. **Iteration 1 (`top = 0, bottom = 2`):**
   * `mat[0][2] == 0` and `mat[2][0] == 0` (Person 0 and Person 2 don't know each other).
   * Both are eliminated: `top` becomes `1`, `bottom` becomes `1`.
3. **Loop Terminates:** `top == bottom == 1`. Candidate is **Person 1**.
4. **Verification for Person 1:**
   * `i = 0`: `mat[0][1] == 1` (0 knows 1) and `mat[1][0] == 0` (1 doesn't know 0) $\rightarrow$ **Valid**
   * `i = 2`: `mat[2][1] == 1` (2 knows 1) and `mat[1][2] == 0` (1 doesn't know 2) $\rightarrow$ **Valid**
5. **Result:** Returns `1`.

---

## ⏱️ Complexity Analysis

* **Time Complexity:** $\mathcal{O}(n)$
  * The `while` loop runs at most $n$ times, eliminating at least one candidate per iteration.
  * The verification `for` loop runs $n$ times.
  * Total time: $\mathcal{O}(n) + \mathcal{O}(n) = \mathcal{O}(n)$.
* **Space Complexity:** $\mathcal{O}(1)$
  * Only a constant amount of extra space is used for pointer variables (`top`, `bottom`, `n`, `i`).