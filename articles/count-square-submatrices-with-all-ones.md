## Prerequisites

Before attempting this problem, you should be comfortable with:

- **2D Dynamic Programming** - Computing grid cell states from adjacent top, left, and top-left neighbors
- **Memoization (Top-Down DP)** - Caching recursive subproblem results to avoid redundant computation
- **Space Optimization in DP** - Compressing a 2D DP table into a 1D rolling row with a diagonal variable

---

## 1. Dynamic Programming (Top-Down)

### Intuition

For any cell `(r, c)`, consider the largest all-ones square whose bottom-right corner is `(r, c)`. If its side length is `k`, then squares of every side length `1, 2, ..., k` also end at `(r, c)`—so the cell contributes exactly `k` valid squares to the total count. When `matrix[r][c] == 1`, a square of side length `k` can end at `(r, c)` if and only if squares of side length at least `k - 1` end at `(r - 1, c)`, `(r, c - 1)`, and `(r - 1, c - 1)`, giving the recurrence `dfs(r, c) = 1 + min(dfs(r - 1, c), dfs(r, c - 1), dfs(r - 1, c - 1))`. Memoizing each `(r, c)` ensures every cell is evaluated once.

### Algorithm

1. Let $m$ and $n$ be the dimensions of `matrix`. Create an `m x n` memoization table `memo` initialized to `-1`.
2. Define a recursive helper `dfs(r, c)`:
   - If `matrix[r][c] == 0`, return `0`.
   - If `memo[r][c] != -1`, return `memo[r][c]`.
   - If `r == 0` or `c == 0`, store and return `1`.
   - Otherwise, compute `memo[r][c] = 1 + min(dfs(r - 1, c), dfs(r, c - 1), dfs(r - 1, c - 1))` and return it.
3. Sum `dfs(r, c)` over all cells `(r, c)` in the matrix and return the total.

::tabs-start

```python
class Solution:
    def countSquares(self, matrix: List[List[int]]) -> int:
        m, n = len(matrix), len(matrix[0])
        memo = [[-1] * n for _ in range(m)]

        def dfs(r: int, c: int) -> int:
            if matrix[r][c] == 0:
                return 0
            if memo[r][c] != -1:
                return memo[r][c]
            if r == 0 or c == 0:
                memo[r][c] = 1
                return 1
            memo[r][c] = 1 + min(dfs(r - 1, c), dfs(r, c - 1), dfs(r - 1, c - 1))
            return memo[r][c]

        answer = 0
        for r in range(m):
            for c in range(n):
                answer += dfs(r, c)
        return answer
```

```java
class Solution {
    public int countSquares(int[][] matrix) {
        int m = matrix.length, n = matrix[0].length;
        int[][] memo = new int[m][n];
        for (int[] row : memo) {
            Arrays.fill(row, -1);
        }

        int answer = 0;
        for (int r = 0; r < m; r++) {
            for (int c = 0; c < n; c++) {
                answer += dfs(r, c, matrix, memo);
            }
        }
        return answer;
    }

    private int dfs(int r, int c, int[][] matrix, int[][] memo) {
        if (matrix[r][c] == 0) {
            return 0;
        }
        if (memo[r][c] != -1) {
            return memo[r][c];
        }
        if (r == 0 || c == 0) {
            return memo[r][c] = 1;
        }
        int up = dfs(r - 1, c, matrix, memo);
        int left = dfs(r, c - 1, matrix, memo);
        int diag = dfs(r - 1, c - 1, matrix, memo);
        return memo[r][c] = 1 + Math.min(up, Math.min(left, diag));
    }
}
```

```cpp
class Solution {
    int dfs(int r, int c, const vector<vector<int>>& matrix, vector<vector<int>>& memo) {
        if (matrix[r][c] == 0) {
            return 0;
        }
        if (memo[r][c] != -1) {
            return memo[r][c];
        }
        if (r == 0 || c == 0) {
            return memo[r][c] = 1;
        }
        int up = dfs(r - 1, c, matrix, memo);
        int left = dfs(r, c - 1, matrix, memo);
        int diag = dfs(r - 1, c - 1, matrix, memo);
        return memo[r][c] = 1 + min({up, left, diag});
    }

public:
    int countSquares(vector<vector<int>>& matrix) {
        int m = matrix.size(), n = matrix[0].size();
        vector<vector<int>> memo(m, vector<int>(n, -1));

        int answer = 0;
        for (int r = 0; r < m; r++) {
            for (int c = 0; c < n; c++) {
                answer += dfs(r, c, matrix, memo);
            }
        }
        return answer;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[][]} matrix
     * @return {number}
     */
    countSquares(matrix) {
        const m = matrix.length;
        const n = matrix[0].length;
        const memo = Array.from({ length: m }, () => Array(n).fill(-1));

        const dfs = (r, c) => {
            if (matrix[r][c] === 0) {
                return 0;
            }
            if (memo[r][c] !== -1) {
                return memo[r][c];
            }
            if (r === 0 || c === 0) {
                return (memo[r][c] = 1);
            }
            memo[r][c] =
                1 + Math.min(dfs(r - 1, c), dfs(r, c - 1), dfs(r - 1, c - 1));
            return memo[r][c];
        };

        let answer = 0;
        for (let r = 0; r < m; r++) {
            for (let c = 0; c < n; c++) {
                answer += dfs(r, c);
            }
        }
        return answer;
    }
}
```

```csharp
public class Solution {
    public int CountSquares(int[][] matrix) {
        int m = matrix.Length, n = matrix[0].Length;
        int[,] memo = new int[m, n];
        for (int r = 0; r < m; r++) {
            for (int c = 0; c < n; c++) {
                memo[r, c] = -1;
            }
        }

        int answer = 0;
        for (int r = 0; r < m; r++) {
            for (int c = 0; c < n; c++) {
                answer += Dfs(r, c, matrix, memo);
            }
        }
        return answer;
    }

    private int Dfs(int r, int c, int[][] matrix, int[,] memo) {
        if (matrix[r][c] == 0) {
            return 0;
        }
        if (memo[r, c] != -1) {
            return memo[r, c];
        }
        if (r == 0 || c == 0) {
            return memo[r, c] = 1;
        }
        int up = Dfs(r - 1, c, matrix, memo);
        int left = Dfs(r, c - 1, matrix, memo);
        int diag = Dfs(r - 1, c - 1, matrix, memo);
        return memo[r, c] = 1 + Math.Min(up, Math.Min(left, diag));
    }
}
```

```go
func countSquares(matrix [][]int) int {
    m, n := len(matrix), len(matrix[0])
    memo := make([][]int, m)
    for r := range memo {
        memo[r] = make([]int, n)
        for c := range memo[r] {
            memo[r][c] = -1
        }
    }

    var dfs func(r, c int) int
    dfs = func(r, c int) int {
        if matrix[r][c] == 0 {
            return 0
        }
        if memo[r][c] != -1 {
            return memo[r][c]
        }
        if r == 0 || c == 0 {
            memo[r][c] = 1
            return 1
        }
        best := dfs(r-1, c)
        if left := dfs(r, c-1); left < best {
            best = left
        }
        if diag := dfs(r-1, c-1); diag < best {
            best = diag
        }
        memo[r][c] = 1 + best
        return memo[r][c]
    }

    answer := 0
    for r := 0; r < m; r++ {
        for c := 0; c < n; c++ {
            answer += dfs(r, c)
        }
    }
    return answer
}
```

```kotlin
class Solution {
    fun countSquares(matrix: Array<IntArray>): Int {
        val m = matrix.size
        val n = matrix[0].size
        val memo = Array(m) { IntArray(n) { -1 } }

        fun dfs(r: Int, c: Int): Int {
            if (matrix[r][c] == 0) return 0
            if (memo[r][c] != -1) return memo[r][c]
            if (r == 0 || c == 0) {
                memo[r][c] = 1
                return 1
            }
            memo[r][c] = 1 + minOf(dfs(r - 1, c), dfs(r, c - 1), dfs(r - 1, c - 1))
            return memo[r][c]
        }

        var answer = 0
        for (r in 0 until m) {
            for (c in 0 until n) {
                answer += dfs(r, c)
            }
        }
        return answer
    }
}
```

```swift
class Solution {
    func countSquares(_ matrix: [[Int]]) -> Int {
        let m = matrix.count
        let n = matrix[0].count
        var memo = Array(repeating: Array(repeating: -1, count: n), count: m)

        func dfs(_ r: Int, _ c: Int) -> Int {
            if matrix[r][c] == 0 { return 0 }
            if memo[r][c] != -1 { return memo[r][c] }
            if r == 0 || c == 0 {
                memo[r][c] = 1
                return 1
            }
            memo[r][c] = 1 + min(dfs(r - 1, c), min(dfs(r, c - 1), dfs(r - 1, c - 1)))
            return memo[r][c]
        }

        var answer = 0
        for r in 0..<m {
            for c in 0..<n {
                answer += dfs(r, c)
            }
        }
        return answer
    }
}
```

```rust
impl Solution {
    pub fn count_squares(matrix: Vec<Vec<i32>>) -> i32 {
        fn dfs(r: usize, c: usize, matrix: &[Vec<i32>], memo: &mut [Vec<i32>]) -> i32 {
            if matrix[r][c] == 0 {
                return 0;
            }
            if memo[r][c] != -1 {
                return memo[r][c];
            }
            if r == 0 || c == 0 {
                memo[r][c] = 1;
                return 1;
            }
            let up = dfs(r - 1, c, matrix, memo);
            let left = dfs(r, c - 1, matrix, memo);
            let diag = dfs(r - 1, c - 1, matrix, memo);
            memo[r][c] = 1 + up.min(left).min(diag);
            memo[r][c]
        }

        let m = matrix.len();
        let n = matrix[0].len();
        let mut memo = vec![vec![-1; n]; m];
        let mut answer = 0;

        for r in 0..m {
            for c in 0..n {
                answer += dfs(r, c, &matrix, &mut memo);
            }
        }
        answer
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[][]} matrix
     * @return {number}
     */
    countSquares(matrix: number[][]): number {
        const m = matrix.length;
        const n = matrix[0].length;
        const memo: number[][] = Array.from({ length: m }, () =>
            Array(n).fill(-1),
        );

        const dfs = (r: number, c: number): number => {
            if (matrix[r][c] === 0) {
                return 0;
            }
            if (memo[r][c] !== -1) {
                return memo[r][c];
            }
            if (r === 0 || c === 0) {
                return (memo[r][c] = 1);
            }
            memo[r][c] =
                1 + Math.min(dfs(r - 1, c), dfs(r, c - 1), dfs(r - 1, c - 1));
            return memo[r][c];
        };

        let answer = 0;
        for (let r = 0; r < m; r++) {
            for (let c = 0; c < n; c++) {
                answer += dfs(r, c);
            }
        }
        return answer;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(m \cdot n)$
- Space complexity: $O(m \cdot n)$

> Where $m$ is the number of rows and $n$ is the number of columns in `matrix`.

---

## 2. Dynamic Programming (Bottom-Up 2D)

### Intuition

We can convert the top-down recurrence into an iterative bottom-up pass by filling a 2D table `dp` row by row from top to bottom and left to right. Adding an extra zero-padded row and column (`(m + 1) x (n + 1)`) eliminates boundary checks for `r == 0` and `c == 0`, so every `1` cell uniformly applies `dp[r][c] = 1 + min(dp[r - 1][c], dp[r][c - 1], dp[r - 1][c - 1])` and adds `dp[r][c]` to the running total.

### Algorithm

1. Create a 2D array `dp` of size `(m + 1) x (n + 1)` initialized to `0`, and set `answer = 0`.
2. For `r` from `1` to `m` and `c` from `1` to `n`:
   - If `matrix[r - 1][c - 1] == 1`:
     - Set `dp[r][c] = 1 + min(dp[r - 1][c], dp[r][c - 1], dp[r - 1][c - 1])`.
     - Add `dp[r][c]` to `answer`.
3. Return `answer`.

::tabs-start

```python
class Solution:
    def countSquares(self, matrix: List[List[int]]) -> int:
        m, n = len(matrix), len(matrix[0])
        dp = [[0] * (n + 1) for _ in range(m + 1)]
        answer = 0

        for r in range(1, m + 1):
            for c in range(1, n + 1):
                if matrix[r - 1][c - 1] == 1:
                    dp[r][c] = 1 + min(dp[r - 1][c], dp[r][c - 1], dp[r - 1][c - 1])
                    answer += dp[r][c]

        return answer
```

```java
class Solution {
    public int countSquares(int[][] matrix) {
        int m = matrix.length, n = matrix[0].length;
        int[][] dp = new int[m + 1][n + 1];
        int answer = 0;

        for (int r = 1; r <= m; r++) {
            for (int c = 1; c <= n; c++) {
                if (matrix[r - 1][c - 1] == 1) {
                    dp[r][c] = 1 + Math.min(dp[r - 1][c], Math.min(dp[r][c - 1], dp[r - 1][c - 1]));
                    answer += dp[r][c];
                }
            }
        }

        return answer;
    }
}
```

```cpp
class Solution {
public:
    int countSquares(vector<vector<int>>& matrix) {
        int m = matrix.size(), n = matrix[0].size();
        vector<vector<int>> dp(m + 1, vector<int>(n + 1, 0));
        int answer = 0;

        for (int r = 1; r <= m; r++) {
            for (int c = 1; c <= n; c++) {
                if (matrix[r - 1][c - 1] == 1) {
                    dp[r][c] = 1 + min({dp[r - 1][c], dp[r][c - 1], dp[r - 1][c - 1]});
                    answer += dp[r][c];
                }
            }
        }

        return answer;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[][]} matrix
     * @return {number}
     */
    countSquares(matrix) {
        const m = matrix.length;
        const n = matrix[0].length;
        const dp = Array.from({ length: m + 1 }, () => Array(n + 1).fill(0));
        let answer = 0;

        for (let r = 1; r <= m; r++) {
            for (let c = 1; c <= n; c++) {
                if (matrix[r - 1][c - 1] === 1) {
                    dp[r][c] =
                        1 + Math.min(dp[r - 1][c], dp[r][c - 1], dp[r - 1][c - 1]);
                    answer += dp[r][c];
                }
            }
        }

        return answer;
    }
}
```

```csharp
public class Solution {
    public int CountSquares(int[][] matrix) {
        int m = matrix.Length, n = matrix[0].Length;
        int[,] dp = new int[m + 1, n + 1];
        int answer = 0;

        for (int r = 1; r <= m; r++) {
            for (int c = 1; c <= n; c++) {
                if (matrix[r - 1][c - 1] == 1) {
                    dp[r, c] = 1 + Math.Min(dp[r - 1, c], Math.Min(dp[r, c - 1], dp[r - 1, c - 1]));
                    answer += dp[r, c];
                }
            }
        }

        return answer;
    }
}
```

```go
func countSquares(matrix [][]int) int {
    m, n := len(matrix), len(matrix[0])
    dp := make([][]int, m+1)
    for r := range dp {
        dp[r] = make([]int, n+1)
    }
    answer := 0

    for r := 1; r <= m; r++ {
        for c := 1; c <= n; c++ {
            if matrix[r-1][c-1] == 1 {
                best := dp[r-1][c]
                if dp[r][c-1] < best {
                    best = dp[r][c-1]
                }
                if dp[r-1][c-1] < best {
                    best = dp[r-1][c-1]
                }
                dp[r][c] = 1 + best
                answer += dp[r][c]
            }
        }
    }

    return answer
}
```

```kotlin
class Solution {
    fun countSquares(matrix: Array<IntArray>): Int {
        val m = matrix.size
        val n = matrix[0].size
        val dp = Array(m + 1) { IntArray(n + 1) }
        var answer = 0

        for (r in 1..m) {
            for (c in 1..n) {
                if (matrix[r - 1][c - 1] == 1) {
                    dp[r][c] = 1 + minOf(dp[r - 1][c], dp[r][c - 1], dp[r - 1][c - 1])
                    answer += dp[r][c]
                }
            }
        }

        return answer
    }
}
```

```swift
class Solution {
    func countSquares(_ matrix: [[Int]]) -> Int {
        let m = matrix.count
        let n = matrix[0].count
        var dp = Array(repeating: Array(repeating: 0, count: n + 1), count: m + 1)
        var answer = 0

        for r in 1...m {
            for c in 1...n {
                if matrix[r - 1][c - 1] == 1 {
                    dp[r][c] = 1 + min(dp[r - 1][c], min(dp[r][c - 1], dp[r - 1][c - 1]))
                    answer += dp[r][c]
                }
            }
        }

        return answer
    }
}
```

```rust
impl Solution {
    pub fn count_squares(matrix: Vec<Vec<i32>>) -> i32 {
        let m = matrix.len();
        let n = matrix[0].len();
        let mut dp = vec![vec![0; n + 1]; m + 1];
        let mut answer = 0;

        for r in 1..=m {
            for c in 1..=n {
                if matrix[r - 1][c - 1] == 1 {
                    dp[r][c] = 1 + dp[r - 1][c].min(dp[r][c - 1]).min(dp[r - 1][c - 1]);
                    answer += dp[r][c];
                }
            }
        }

        answer
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[][]} matrix
     * @return {number}
     */
    countSquares(matrix: number[][]): number {
        const m = matrix.length;
        const n = matrix[0].length;
        const dp: number[][] = Array.from({ length: m + 1 }, () =>
            Array(n + 1).fill(0),
        );
        let answer = 0;

        for (let r = 1; r <= m; r++) {
            for (let c = 1; c <= n; c++) {
                if (matrix[r - 1][c - 1] === 1) {
                    dp[r][c] =
                        1 + Math.min(dp[r - 1][c], dp[r][c - 1], dp[r - 1][c - 1]);
                    answer += dp[r][c];
                }
            }
        }

        return answer;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(m \cdot n)$
- Space complexity: $O(m \cdot n)$

> Where $m$ is the number of rows and $n$ is the number of columns in `matrix`.

---

## 3. Dynamic Programming (Space Optimized)

### Intuition

Because computing `dp[r][c]` only requires the cell directly above (`dp[r - 1][c]`), the cell to the left (`dp[r][c - 1]`), and the upper-left diagonal (`dp[r - 1][c - 1]`), we only need a single 1D array `dp` of length `n + 1` plus one extra scalar variable `diagonal`. Before overwriting `dp[j]` (which still holds the value from the previous row), we save it in `above`, update `dp[j]`, and then assign `diagonal = above` for the next column `j + 1`.

### Algorithm

1. Initialize a 1D array `dp` of size `n + 1` with `0`, and set `answer = 0`.
2. For each row in `matrix`:
   - Initialize `diagonal = 0`.
   - For `j` from `1` to `n`:
     - Save `above = dp[j]`.
     - If `row[j - 1] == 1`, set `dp[j] = 1 + min(above, dp[j - 1], diagonal)`; otherwise set `dp[j] = 0`.
     - Add `dp[j]` to `answer`.
     - Update `diagonal = above`.
3. Return `answer`.

::tabs-start

```python
class Solution:
    def countSquares(self, matrix: List[List[int]]) -> int:
        dp = [0] * (len(matrix[0]) + 1)
        answer = 0

        for row in matrix:
            diagonal = 0
            for j, value in enumerate(row, 1):
                above = dp[j]
                dp[j] = 1 + min(above, dp[j - 1], diagonal) if value else 0
                answer += dp[j]
                diagonal = above

        return answer
```

```java
class Solution {
    public int countSquares(int[][] matrix) {
        int[] dp = new int[matrix[0].length + 1];
        int answer = 0;

        for (int[] row : matrix) {
            int diagonal = 0;
            for (int j = 1; j <= row.length; j++) {
                int above = dp[j];
                dp[j] = row[j - 1] == 1 ? 1 + Math.min(above, Math.min(dp[j - 1], diagonal)) : 0;
                answer += dp[j];
                diagonal = above;
            }
        }

        return answer;
    }
}
```

```cpp
class Solution {
public:
    int countSquares(vector<vector<int>>& matrix) {
        vector<int> dp(matrix[0].size() + 1, 0);
        int answer = 0;

        for (const auto& row : matrix) {
            int diagonal = 0;
            for (int j = 1; j <= (int)row.size(); j++) {
                int above = dp[j];
                dp[j] = row[j - 1] ? 1 + min({above, dp[j - 1], diagonal}) : 0;
                answer += dp[j];
                diagonal = above;
            }
        }

        return answer;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[][]} matrix
     * @return {number}
     */
    countSquares(matrix) {
        const dp = Array(matrix[0].length + 1).fill(0);
        let answer = 0;

        for (const row of matrix) {
            let diagonal = 0;
            for (let j = 1; j <= row.length; j++) {
                const above = dp[j];
                dp[j] = row[j - 1]
                    ? 1 + Math.min(above, dp[j - 1], diagonal)
                    : 0;
                answer += dp[j];
                diagonal = above;
            }
        }

        return answer;
    }
}
```

```csharp
public class Solution {
    public int CountSquares(int[][] matrix) {
        int[] dp = new int[matrix[0].Length + 1];
        int answer = 0;

        foreach (int[] row in matrix) {
            int diagonal = 0;
            for (int j = 1; j <= row.Length; j++) {
                int above = dp[j];
                dp[j] = row[j - 1] == 1 ? 1 + Math.Min(above, Math.Min(dp[j - 1], diagonal)) : 0;
                answer += dp[j];
                diagonal = above;
            }
        }

        return answer;
    }
}
```

```go
func countSquares(matrix [][]int) int {
    dp := make([]int, len(matrix[0])+1)
    answer := 0

    for _, row := range matrix {
        diagonal := 0
        for j := 1; j <= len(row); j++ {
            above := dp[j]
            if row[j-1] == 1 {
                best := above
                if dp[j-1] < best {
                    best = dp[j-1]
                }
                if diagonal < best {
                    best = diagonal
                }
                dp[j] = 1 + best
            } else {
                dp[j] = 0
            }
            answer += dp[j]
            diagonal = above
        }
    }

    return answer
}
```

```kotlin
class Solution {
    fun countSquares(matrix: Array<IntArray>): Int {
        val dp = IntArray(matrix[0].size + 1)
        var answer = 0

        for (row in matrix) {
            var diagonal = 0
            for (j in 1..row.size) {
                val above = dp[j]
                dp[j] = if (row[j - 1] == 1) 1 + minOf(above, dp[j - 1], diagonal) else 0
                answer += dp[j]
                diagonal = above
            }
        }

        return answer
    }
}
```

```swift
class Solution {
    func countSquares(_ matrix: [[Int]]) -> Int {
        var dp = Array(repeating: 0, count: matrix[0].count + 1)
        var answer = 0

        for row in matrix {
            var diagonal = 0
            for j in 1...row.count {
                let above = dp[j]
                dp[j] = row[j - 1] == 1 ? 1 + min(above, min(dp[j - 1], diagonal)) : 0
                answer += dp[j]
                diagonal = above
            }
        }

        return answer
    }
}
```

```rust
impl Solution {
    pub fn count_squares(matrix: Vec<Vec<i32>>) -> i32 {
        let mut dp = vec![0; matrix[0].len() + 1];
        let mut answer = 0;

        for row in matrix {
            let mut diagonal = 0;
            for j in 1..=row.len() {
                let above = dp[j];
                dp[j] = if row[j - 1] == 1 {
                    1 + above.min(dp[j - 1]).min(diagonal)
                } else {
                    0
                };
                answer += dp[j];
                diagonal = above;
            }
        }

        answer
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[][]} matrix
     * @return {number}
     */
    countSquares(matrix: number[][]): number {
        const dp: number[] = Array(matrix[0].length + 1).fill(0);
        let answer = 0;

        for (const row of matrix) {
            let diagonal = 0;
            for (let j = 1; j <= row.length; j++) {
                const above = dp[j];
                dp[j] = row[j - 1]
                    ? 1 + Math.min(above, dp[j - 1], diagonal)
                    : 0;
                answer += dp[j];
                diagonal = above;
            }
        }

        return answer;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(m \cdot n)$
- Space complexity: $O(n)$

> Where $m$ is the number of rows and $n$ is the number of columns in `matrix`.

---

## Common Pitfalls

### Forgetting to Reset `dp[j]` to `0` on Zero Cells in 1D DP

In the 1D space-optimized solution, `dp[j]` retains the value from the row above until overwritten. If you skip updating `dp[j]` when `row[j - 1] == 0`, stale nonzero values from the previous row leak into subsequent cells and inflate the square count.

### Updating `diagonal` After Losing the Previous `dp[j]`

The variable `diagonal` must store the previous row's `dp[j]` **before** `dp[j]` is overwritten for the current row. Saving `above = dp[j]` first and assigning `diagonal = above` at the end of the loop preserves the exact upper-left neighbor for column `j + 1`.

### Returning the Maximum Square Side Instead of the Sum

Unlike *Maximal Square*, which asks for the largest single square's area, this problem asks for the **total count** of all all-ones squares. Taking `max` instead of accumulating `answer += dp[r][c]` only finds the largest side length and undercounts the result.
