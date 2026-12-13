## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Interval Dynamic Programming** - Solving subproblems defined over contiguous subarray ranges `[l, r]`
- **Memoization & Tabulation** - Converting top-down recursive DP into bottom-up iterative DP
- **Palindrome Properties** - Recognizing that wrapping any palindrome with two equal endpoints produces a larger palindrome

---

## 1. Dynamic Programming (Top-Down)

### Intuition

Deleting a contiguous palindrome causes its left and right neighbors to become adjacent, which means two matching elements `arr[l]` and `arr[r]` can eventually be removed together even if other elements initially lie between them. This makes the problem a natural fit for **interval DP**, where `dfs(l, r)` is the minimum number of moves needed to clear the subarray `arr[l .. r]`.

If `arr[l] == arr[r]`, consider the optimal sequence of moves that clears the inner range `arr[l + 1 .. r - 1]`. Just before the final palindrome of that inner range is deleted, `arr[l]` and `arr[r]` sit directly beside it, so they can be absorbed into that same final deletion at **zero extra cost** (giving `dfs(l + 1, r - 1)` moves, or `1` move when `r == l + 1`). Otherwise—or even when `arr[l] == arr[r]`—an optimal solution might split `arr[l .. r]` into two independently cleared ranges `arr[l .. k]` and `arr[k + 1 .. r]`, costing `dfs(l, k) + dfs(k + 1, r)`. Taking the minimum over all options yields the optimal answer.

### Algorithm

1. Allocate a memoization table `memo[n][n]` initialized to `0`.
2. Define `dfs(l, r)`:
   - If `l > r`, return `0`.
   - If `l == r`, return `1`.
   - If `memo[l][r] != 0`, return `memo[l][r]`.
   - Initialize `res = r - l + 1`.
   - If `arr[l] == arr[r]`:
     - Update `res = min(res, 1)` if `l + 1 == r`, otherwise `res = min(res, dfs(l + 1, r - 1))`.
   - For every split point `k` from `l` to `r - 1`:
     - Update `res = min(res, dfs(l, k) + dfs(k + 1, r))`.
   - Store and return `memo[l][r] = res`.
3. Return `dfs(0, n - 1)`.

::tabs-start

```python
class Solution:
    def minimumMoves(self, arr: List[int]) -> int:
        n = len(arr)
        memo = [[0] * n for _ in range(n)]

        def dfs(l: int, r: int) -> int:
            if l > r:
                return 0
            if l == r:
                return 1
            if memo[l][r] != 0:
                return memo[l][r]

            res = r - l + 1
            if arr[l] == arr[r]:
                res = 1 if l + 1 == r else dfs(l + 1, r - 1)

            for k in range(l, r):
                res = min(res, dfs(l, k) + dfs(k + 1, r))

            memo[l][r] = res
            return res

        return dfs(0, n - 1)
```

```java
class Solution {
    private int[] arr;
    private int[][] memo;

    public int minimumMoves(int[] arr) {
        int n = arr.length;
        this.arr = arr;
        this.memo = new int[n][n];
        return dfs(0, n - 1);
    }

    private int dfs(int l, int r) {
        if (l > r) {
            return 0;
        }
        if (l == r) {
            return 1;
        }
        if (memo[l][r] != 0) {
            return memo[l][r];
        }

        int res = r - l + 1;
        if (arr[l] == arr[r]) {
            res = (l + 1 == r) ? 1 : dfs(l + 1, r - 1);
        }

        for (int k = l; k < r; k++) {
            res = Math.min(res, dfs(l, k) + dfs(k + 1, r));
        }

        return memo[l][r] = res;
    }
}
```

```cpp
class Solution {
public:
    int minimumMoves(vector<int>& arr) {
        int n = arr.size();
        vector<vector<int>> memo(n, vector<int>(n, 0));

        function<int(int, int)> dfs = [&](int l, int r) -> int {
            if (l > r) {
                return 0;
            }
            if (l == r) {
                return 1;
            }
            if (memo[l][r] != 0) {
                return memo[l][r];
            }

            int res = r - l + 1;
            if (arr[l] == arr[r]) {
                res = (l + 1 == r) ? 1 : dfs(l + 1, r - 1);
            }

            for (int k = l; k < r; k++) {
                res = min(res, dfs(l, k) + dfs(k + 1, r));
            }

            return memo[l][r] = res;
        };

        return dfs(0, n - 1);
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[]} arr
     * @return {number}
     */
    minimumMoves(arr) {
        const n = arr.length;
        const memo = Array.from({ length: n }, () => Array(n).fill(0));

        const dfs = (l, r) => {
            if (l > r) {
                return 0;
            }
            if (l === r) {
                return 1;
            }
            if (memo[l][r] !== 0) {
                return memo[l][r];
            }

            let res = r - l + 1;
            if (arr[l] === arr[r]) {
                res = l + 1 === r ? 1 : dfs(l + 1, r - 1);
            }

            for (let k = l; k < r; k++) {
                res = Math.min(res, dfs(l, k) + dfs(k + 1, r));
            }

            memo[l][r] = res;
            return res;
        };

        return dfs(0, n - 1);
    }
}
```

```csharp
public class Solution {
    public int MinimumMoves(int[] arr) {
        int n = arr.Length;
        var memo = new int[n, n];

        int Dfs(int l, int r) {
            if (l > r) {
                return 0;
            }
            if (l == r) {
                return 1;
            }
            if (memo[l, r] != 0) {
                return memo[l, r];
            }

            int res = r - l + 1;
            if (arr[l] == arr[r]) {
                res = (l + 1 == r) ? 1 : Dfs(l + 1, r - 1);
            }

            for (int k = l; k < r; k++) {
                res = Math.Min(res, Dfs(l, k) + Dfs(k + 1, r));
            }

            return memo[l, r] = res;
        }

        return Dfs(0, n - 1);
    }
}
```

```go
func minimumMoves(arr []int) int {
    n := len(arr)
    memo := make([][]int, n)
    for i := range memo {
        memo[i] = make([]int, n)
    }

    var dfs func(l, r int) int
    dfs = func(l, r int) int {
        if l > r {
            return 0
        }
        if l == r {
            return 1
        }
        if memo[l][r] != 0 {
            return memo[l][r]
        }

        res := r - l + 1
        if arr[l] == arr[r] {
            if l+1 == r {
                res = 1
            } else {
                res = dfs(l+1, r-1)
            }
        }

        for k := l; k < r; k++ {
            if cand := dfs(l, k) + dfs(k+1, r); cand < res {
                res = cand
            }
        }

        memo[l][r] = res
        return res
    }

    return dfs(0, n-1)
}
```

```kotlin
class Solution {
    fun minimumMoves(arr: IntArray): Int {
        val n = arr.size
        val memo = Array(n) { IntArray(n) }

        fun dfs(l: Int, r: Int): Int {
            if (l > r) {
                return 0
            }
            if (l == r) {
                return 1
            }
            if (memo[l][r] != 0) {
                return memo[l][r]
            }

            var res = r - l + 1
            if (arr[l] == arr[r]) {
                res = if (l + 1 == r) 1 else dfs(l + 1, r - 1)
            }

            for (k in l until r) {
                res = minOf(res, dfs(l, k) + dfs(k + 1, r))
            }

            memo[l][r] = res
            return res
        }

        return dfs(0, n - 1)
    }
}
```

```swift
class Solution {
    func minimumMoves(_ arr: [Int]) -> Int {
        let n = arr.count
        var memo = Array(repeating: Array(repeating: 0, count: n), count: n)

        func dfs(_ l: Int, _ r: Int) -> Int {
            if l > r {
                return 0
            }
            if l == r {
                return 1
            }
            if memo[l][r] != 0 {
                return memo[l][r]
            }

            var res = r - l + 1
            if arr[l] == arr[r] {
                res = (l + 1 == r) ? 1 : dfs(l + 1, r - 1)
            }

            for k in l..<r {
                res = min(res, dfs(l, k) + dfs(k + 1, r))
            }

            memo[l][r] = res
            return res
        }

        return dfs(0, n - 1)
    }
}
```

```rust
impl Solution {
    pub fn minimum_moves(arr: Vec<i32>) -> i32 {
        let n = arr.len();
        let mut memo = vec![vec![0i32; n]; n];

        fn dfs(l: usize, r: usize, arr: &[i32], memo: &mut [Vec<i32>]) -> i32 {
            if l > r {
                return 0;
            }
            if l == r {
                return 1;
            }
            if memo[l][r] != 0 {
                return memo[l][r];
            }

            let mut res = (r - l + 1) as i32;
            if arr[l] == arr[r] {
                res = if l + 1 == r {
                    1
                } else {
                    dfs(l + 1, r - 1, arr, memo)
                };
            }

            for k in l..r {
                res = res.min(dfs(l, k, arr, memo) + dfs(k + 1, r, arr, memo));
            }

            memo[l][r] = res;
            res
        }

        dfs(0, n - 1, &arr, &mut memo)
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[]} arr
     * @return {number}
     */
    minimumMoves(arr: number[]): number {
        const n = arr.length;
        const memo: number[][] = Array.from({ length: n }, () =>
            Array(n).fill(0),
        );

        const dfs = (l: number, r: number): number => {
            if (l > r) {
                return 0;
            }
            if (l === r) {
                return 1;
            }
            if (memo[l][r] !== 0) {
                return memo[l][r];
            }

            let res = r - l + 1;
            if (arr[l] === arr[r]) {
                res = l + 1 === r ? 1 : dfs(l + 1, r - 1);
            }

            for (let k = l; k < r; k++) {
                res = Math.min(res, dfs(l, k) + dfs(k + 1, r));
            }

            memo[l][r] = res;
            return res;
        };

        return dfs(0, n - 1);
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n^3)$
- Space complexity: $O(n^2)$

> Where $n$ is the length of `arr`. There are $O(n^2)$ subarray states `(l, r)`, and each state checks up to $O(n)$ split points.

---

## 2. Dynamic Programming (Bottom-Up)

### Intuition

We can compute the exact same recurrence iteratively without recursion overhead. Because `dp[i][j]` depends on `dp[i + 1][j - 1]`, `dp[i][k]` (with `k < j`), and `dp[k + 1][j]` (with `k + 1 > i`), iterating `i` downward from `n - 1` to `0` and `j` upward from `i + 1` to `n - 1` guarantees that every smaller subproblem is already computed before `dp[i][j]`.

### Algorithm

1. Create an `n x n` table `dp`.
2. Loop `i` from `n - 1` down to `0`:
   - Set `dp[i][i] = 1`.
   - Loop `j` from `i + 1` to `n - 1`:
     - If `arr[i] == arr[j]`, set `dp[i][j] = 1` when `j == i + 1`, otherwise `dp[i + 1][j - 1]`.
     - Else set `dp[i][j] = j - i + 1`.
     - For each split point `k` from `i` to `j - 1`:
       - Set `dp[i][j] = min(dp[i][j], dp[i][k] + dp[k + 1][j])`.
3. Return `dp[0][n - 1]`.

::tabs-start

```python
class Solution:
    def minimumMoves(self, arr: List[int]) -> int:
        n = len(arr)
        dp = [[0] * n for _ in range(n)]

        for i in range(n - 1, -1, -1):
            dp[i][i] = 1
            for j in range(i + 1, n):
                if arr[i] == arr[j]:
                    dp[i][j] = 1 if j == i + 1 else dp[i + 1][j - 1]
                else:
                    dp[i][j] = j - i + 1

                for k in range(i, j):
                    dp[i][j] = min(dp[i][j], dp[i][k] + dp[k + 1][j])

        return dp[0][n - 1]
```

```java
class Solution {
    public int minimumMoves(int[] arr) {
        int n = arr.length;
        int[][] dp = new int[n][n];

        for (int i = n - 1; i >= 0; i--) {
            dp[i][i] = 1;
            for (int j = i + 1; j < n; j++) {
                if (arr[i] == arr[j]) {
                    dp[i][j] = (j == i + 1) ? 1 : dp[i + 1][j - 1];
                } else {
                    dp[i][j] = j - i + 1;
                }

                for (int k = i; k < j; k++) {
                    dp[i][j] = Math.min(dp[i][j], dp[i][k] + dp[k + 1][j]);
                }
            }
        }

        return dp[0][n - 1];
    }
}
```

```cpp
class Solution {
public:
    int minimumMoves(vector<int>& arr) {
        int n = arr.size();
        vector<vector<int>> dp(n, vector<int>(n, 0));

        for (int i = n - 1; i >= 0; i--) {
            dp[i][i] = 1;
            for (int j = i + 1; j < n; j++) {
                if (arr[i] == arr[j]) {
                    dp[i][j] = (j == i + 1) ? 1 : dp[i + 1][j - 1];
                } else {
                    dp[i][j] = j - i + 1;
                }

                for (int k = i; k < j; k++) {
                    dp[i][j] = min(dp[i][j], dp[i][k] + dp[k + 1][j]);
                }
            }
        }

        return dp[0][n - 1];
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[]} arr
     * @return {number}
     */
    minimumMoves(arr) {
        const n = arr.length;
        const dp = Array.from({ length: n }, () => Array(n).fill(0));

        for (let i = n - 1; i >= 0; i--) {
            dp[i][i] = 1;
            for (let j = i + 1; j < n; j++) {
                if (arr[i] === arr[j]) {
                    dp[i][j] = j === i + 1 ? 1 : dp[i + 1][j - 1];
                } else {
                    dp[i][j] = j - i + 1;
                }

                for (let k = i; k < j; k++) {
                    dp[i][j] = Math.min(dp[i][j], dp[i][k] + dp[k + 1][j]);
                }
            }
        }

        return dp[0][n - 1];
    }
}
```

```csharp
public class Solution {
    public int MinimumMoves(int[] arr) {
        int n = arr.Length;
        int[,] dp = new int[n, n];

        for (int i = n - 1; i >= 0; i--) {
            dp[i, i] = 1;
            for (int j = i + 1; j < n; j++) {
                if (arr[i] == arr[j]) {
                    dp[i, j] = (j == i + 1) ? 1 : dp[i + 1, j - 1];
                } else {
                    dp[i, j] = j - i + 1;
                }

                for (int k = i; k < j; k++) {
                    dp[i, j] = Math.Min(dp[i, j], dp[i, k] + dp[k + 1, j]);
                }
            }
        }

        return dp[0, n - 1];
    }
}
```

```go
func minimumMoves(arr []int) int {
    n := len(arr)
    dp := make([][]int, n)
    for i := range dp {
        dp[i] = make([]int, n)
    }

    for i := n - 1; i >= 0; i-- {
        dp[i][i] = 1
        for j := i + 1; j < n; j++ {
            if arr[i] == arr[j] {
                if j == i+1 {
                    dp[i][j] = 1
                } else {
                    dp[i][j] = dp[i+1][j-1]
                }
            } else {
                dp[i][j] = j - i + 1
            }

            for k := i; k < j; k++ {
                if cand := dp[i][k] + dp[k+1][j]; cand < dp[i][j] {
                    dp[i][j] = cand
                }
            }
        }
    }

    return dp[0][n-1]
}
```

```kotlin
class Solution {
    fun minimumMoves(arr: IntArray): Int {
        val n = arr.size
        val dp = Array(n) { IntArray(n) }

        for (i in n - 1 downTo 0) {
            dp[i][i] = 1
            for (j in i + 1 until n) {
                dp[i][j] = if (arr[i] == arr[j]) {
                    if (j == i + 1) 1 else dp[i + 1][j - 1]
                } else {
                    j - i + 1
                }

                for (k in i until j) {
                    dp[i][j] = minOf(dp[i][j], dp[i][k] + dp[k + 1][j])
                }
            }
        }

        return dp[0][n - 1]
    }
}
```

```swift
class Solution {
    func minimumMoves(_ arr: [Int]) -> Int {
        let n = arr.count
        var dp = Array(repeating: Array(repeating: 0, count: n), count: n)

        for i in stride(from: n - 1, through: 0, by: -1) {
            dp[i][i] = 1
            for j in (i + 1)..<n {
                if arr[i] == arr[j] {
                    dp[i][j] = (j == i + 1) ? 1 : dp[i + 1][j - 1]
                } else {
                    dp[i][j] = j - i + 1
                }

                for k in i..<j {
                    dp[i][j] = min(dp[i][j], dp[i][k] + dp[k + 1][j])
                }
            }
        }

        return dp[0][n - 1]
    }
}
```

```rust
impl Solution {
    pub fn minimum_moves(arr: Vec<i32>) -> i32 {
        let n = arr.len();
        let mut dp = vec![vec![0i32; n]; n];

        for i in (0..n).rev() {
            dp[i][i] = 1;
            for j in i + 1..n {
                dp[i][j] = if arr[i] == arr[j] {
                    if j == i + 1 {
                        1
                    } else {
                        dp[i + 1][j - 1]
                    }
                } else {
                    (j - i + 1) as i32
                };

                for k in i..j {
                    dp[i][j] = dp[i][j].min(dp[i][k] + dp[k + 1][j]);
                }
            }
        }

        dp[0][n - 1]
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[]} arr
     * @return {number}
     */
    minimumMoves(arr: number[]): number {
        const n = arr.length;
        const dp: number[][] = Array.from({ length: n }, () =>
            Array(n).fill(0),
        );

        for (let i = n - 1; i >= 0; i--) {
            dp[i][i] = 1;
            for (let j = i + 1; j < n; j++) {
                if (arr[i] === arr[j]) {
                    dp[i][j] = j === i + 1 ? 1 : dp[i + 1][j - 1];
                } else {
                    dp[i][j] = j - i + 1;
                }

                for (let k = i; k < j; k++) {
                    dp[i][j] = Math.min(dp[i][j], dp[i][k] + dp[k + 1][j]);
                }
            }
        }

        return dp[0][n - 1];
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n^3)$
- Space complexity: $O(n^2)$

> Where $n$ is the length of `arr`.

---

## 3. Dynamic Programming (Bottom-Up with Endpoint Matching)

### Intuition

Instead of testing every split point `k`, focus on what happens to the leftmost element `arr[i]` of the range `[i .. j]`. In any optimal sequence of moves, let `k` be the rightmost index in `[i .. j]` that is deleted in the **same** palindrome move as `arr[i]`:

- If `k == i`, `arr[i]` is removed alone: `1 + dp[i + 1][j]`.
- If `k == i + 1` (requiring `arr[i] == arr[i + 1]`), `arr[i]` and `arr[i + 1]` form a length-2 palindrome: `1 + dp[i + 2][j]`.
- If `k >= i + 2` (requiring `arr[i] == arr[k]`), nothing inside `(i, k)` can merge with anything after `k`, so `[i, k]` and `[k + 1, j]` are independent. Since `arr[i]` and `arr[k]` piggyback on the last move of `[i + 1, k - 1]`, the total cost is `dp[i + 1][k - 1] + dp[k + 1][j]`.

We only perform DP lookups when `arr[k] == arr[i]`. Although the worst-case time complexity remains $O(n^3)$ (for example, when all elements are equal), skipping non-matching indices cuts the inner loop work dramatically on typical inputs.

### Algorithm

1. Create an `(n + 1) x (n + 1)` table `dp` initialized to `0`, so empty ranges (`l > r`) naturally evaluate to `0`.
2. Loop `i` from `n - 1` down to `0`:
   - Set `dp[i][i] = 1`.
   - Loop `j` from `i + 1` to `n - 1`:
     - Start with `best = 1 + dp[i + 1][j]`.
     - If `arr[i] == arr[i + 1]`, update `best = min(best, 1 + dp[i + 2][j])`.
     - For `k` from `i + 2` to `j`:
       - If `arr[i] == arr[k]`, update `best = min(best, dp[i + 1][k - 1] + dp[k + 1][j])`.
     - Store `dp[i][j] = best`.
3. Return `dp[0][n - 1]`.

::tabs-start

```python
class Solution:
    def minimumMoves(self, arr: List[int]) -> int:
        n = len(arr)
        dp = [[0] * (n + 1) for _ in range(n + 1)]

        for i in range(n - 1, -1, -1):
            dp[i][i] = 1
            for j in range(i + 1, n):
                best = 1 + dp[i + 1][j]
                if arr[i] == arr[i + 1]:
                    best = min(best, 1 + dp[i + 2][j])
                for k in range(i + 2, j + 1):
                    if arr[i] == arr[k]:
                        best = min(best, dp[i + 1][k - 1] + dp[k + 1][j])
                dp[i][j] = best

        return dp[0][n - 1]
```

```java
class Solution {
    public int minimumMoves(int[] arr) {
        int n = arr.length;
        int[][] dp = new int[n + 1][n + 1];

        for (int i = n - 1; i >= 0; i--) {
            dp[i][i] = 1;
            for (int j = i + 1; j < n; j++) {
                int best = 1 + dp[i + 1][j];
                if (arr[i] == arr[i + 1]) {
                    best = Math.min(best, 1 + dp[i + 2][j]);
                }
                for (int k = i + 2; k <= j; k++) {
                    if (arr[i] == arr[k]) {
                        best = Math.min(best, dp[i + 1][k - 1] + dp[k + 1][j]);
                    }
                }
                dp[i][j] = best;
            }
        }

        return dp[0][n - 1];
    }
}
```

```cpp
class Solution {
public:
    int minimumMoves(vector<int>& arr) {
        int n = arr.size();
        vector<vector<int>> dp(n + 1, vector<int>(n + 1, 0));

        for (int i = n - 1; i >= 0; i--) {
            dp[i][i] = 1;
            for (int j = i + 1; j < n; j++) {
                int best = 1 + dp[i + 1][j];
                if (arr[i] == arr[i + 1]) {
                    best = min(best, 1 + dp[i + 2][j]);
                }
                for (int k = i + 2; k <= j; k++) {
                    if (arr[i] == arr[k]) {
                        best = min(best, dp[i + 1][k - 1] + dp[k + 1][j]);
                    }
                }
                dp[i][j] = best;
            }
        }

        return dp[0][n - 1];
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[]} arr
     * @return {number}
     */
    minimumMoves(arr) {
        const n = arr.length;
        const dp = Array.from({ length: n + 1 }, () => Array(n + 1).fill(0));

        for (let i = n - 1; i >= 0; i--) {
            dp[i][i] = 1;
            for (let j = i + 1; j < n; j++) {
                let best = 1 + dp[i + 1][j];
                if (arr[i] === arr[i + 1]) {
                    best = Math.min(best, 1 + dp[i + 2][j]);
                }
                for (let k = i + 2; k <= j; k++) {
                    if (arr[i] === arr[k]) {
                        best = Math.min(best, dp[i + 1][k - 1] + dp[k + 1][j]);
                    }
                }
                dp[i][j] = best;
            }
        }

        return dp[0][n - 1];
    }
}
```

```csharp
public class Solution {
    public int MinimumMoves(int[] arr) {
        int n = arr.Length;
        int[,] dp = new int[n + 1, n + 1];

        for (int i = n - 1; i >= 0; i--) {
            dp[i, i] = 1;
            for (int j = i + 1; j < n; j++) {
                int best = 1 + dp[i + 1, j];
                if (arr[i] == arr[i + 1]) {
                    best = Math.Min(best, 1 + dp[i + 2, j]);
                }
                for (int k = i + 2; k <= j; k++) {
                    if (arr[i] == arr[k]) {
                        best = Math.Min(best, dp[i + 1, k - 1] + dp[k + 1, j]);
                    }
                }
                dp[i, j] = best;
            }
        }

        return dp[0, n - 1];
    }
}
```

```go
func minimumMoves(arr []int) int {
    n := len(arr)
    dp := make([][]int, n+1)
    for i := range dp {
        dp[i] = make([]int, n+1)
    }

    for i := n - 1; i >= 0; i-- {
        dp[i][i] = 1
        for j := i + 1; j < n; j++ {
            best := 1 + dp[i+1][j]
            if arr[i] == arr[i+1] && 1+dp[i+2][j] < best {
                best = 1 + dp[i+2][j]
            }
            for k := i + 2; k <= j; k++ {
                if arr[i] == arr[k] {
                    if cand := dp[i+1][k-1] + dp[k+1][j]; cand < best {
                        best = cand
                    }
                }
            }
            dp[i][j] = best
        }
    }

    return dp[0][n-1]
}
```

```kotlin
class Solution {
    fun minimumMoves(arr: IntArray): Int {
        val n = arr.size
        val dp = Array(n + 1) { IntArray(n + 1) }

        for (i in n - 1 downTo 0) {
            dp[i][i] = 1
            for (j in i + 1 until n) {
                var best = 1 + dp[i + 1][j]
                if (arr[i] == arr[i + 1]) {
                    best = minOf(best, 1 + dp[i + 2][j])
                }
                for (k in i + 2..j) {
                    if (arr[i] == arr[k]) {
                        best = minOf(best, dp[i + 1][k - 1] + dp[k + 1][j])
                    }
                }
                dp[i][j] = best
            }
        }

        return dp[0][n - 1]
    }
}
```

```swift
class Solution {
    func minimumMoves(_ arr: [Int]) -> Int {
        let n = arr.count
        var dp = Array(repeating: Array(repeating: 0, count: n + 1), count: n + 1)

        for i in stride(from: n - 1, through: 0, by: -1) {
            dp[i][i] = 1
            for j in (i + 1)..<n {
                var best = 1 + dp[i + 1][j]
                if arr[i] == arr[i + 1] {
                    best = min(best, 1 + dp[i + 2][j])
                }
                if i + 2 <= j {
                    for k in (i + 2)...j {
                        if arr[i] == arr[k] {
                            best = min(best, dp[i + 1][k - 1] + dp[k + 1][j])
                        }
                    }
                }
                dp[i][j] = best
            }
        }

        return dp[0][n - 1]
    }
}
```

```rust
impl Solution {
    pub fn minimum_moves(arr: Vec<i32>) -> i32 {
        let n = arr.len();
        let mut dp = vec![vec![0i32; n + 1]; n + 1];

        for i in (0..n).rev() {
            dp[i][i] = 1;
            for j in i + 1..n {
                let mut best = 1 + dp[i + 1][j];
                if arr[i] == arr[i + 1] {
                    best = best.min(1 + dp[i + 2][j]);
                }
                for k in i + 2..=j {
                    if arr[i] == arr[k] {
                        best = best.min(dp[i + 1][k - 1] + dp[k + 1][j]);
                    }
                }
                dp[i][j] = best;
            }
        }

        dp[0][n - 1]
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[]} arr
     * @return {number}
     */
    minimumMoves(arr: number[]): number {
        const n = arr.length;
        const dp: number[][] = Array.from({ length: n + 1 }, () =>
            Array(n + 1).fill(0),
        );

        for (let i = n - 1; i >= 0; i--) {
            dp[i][i] = 1;
            for (let j = i + 1; j < n; j++) {
                let best = 1 + dp[i + 1][j];
                if (arr[i] === arr[i + 1]) {
                    best = Math.min(best, 1 + dp[i + 2][j]);
                }
                for (let k = i + 2; k <= j; k++) {
                    if (arr[i] === arr[k]) {
                        best = Math.min(best, dp[i + 1][k - 1] + dp[k + 1][j]);
                    }
                }
                dp[i][j] = best;
            }
        }

        return dp[0][n - 1];
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n^3)$
- Space complexity: $O(n^2)$

> Where $n$ is the length of `arr`. Skipping indices where `arr[k] != arr[i]` significantly reduces the constant factor on inputs with varied values.

---

## Common Pitfalls

### Skipping Split Points When `arr[i] == arr[j]`

Even when `arr[i] == arr[j]`, pairing the two endpoints is not always optimal. For example, in `[1, 4, 1, 1, 2, 3, 2, 1]`, pairing the outer `1`s requires clearing `[4, 1, 1, 2, 3, 2]` in `3` moves, whereas splitting into `[1, 4, 1]` and `[1, 2, 3, 2, 1]` takes only `1 + 1 = 2` moves. Always consider splitting in addition to matching the endpoints.

### Returning `0` Instead of `1` for Adjacent Equal Elements

When `arr[i] == arr[j]` and `j == i + 1`, the inner range `[i + 1, j - 1]` is empty and `dp[i + 1][j - 1]` is `0`, so blindly setting `dp[i][j] = dp[i + 1][j - 1]` would claim zero moves for `[4, 4]`. Adjacent equal elements still require `1` move to delete.

### Iterating `i` Forward in Bottom-Up DP

Because `dp[i][j]` reads `dp[i + 1][j - 1]` and `dp[k + 1][j]`, filling `i` from `0` to `n - 1` reads uncomputed states. Always fill `i` downward from `n - 1` to `0` (or iterate in increasing order of subarray length).
