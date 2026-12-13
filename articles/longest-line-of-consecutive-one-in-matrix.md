## Prerequisites

Before attempting this problem, you should be comfortable with:

- **2D Grid Traversal** - Navigating matrix cells using directional offsets while checking bounds
- **Multi-State Dynamic Programming** - Tracking separate DP states per cell for multiple independent directions
- **Space Optimization in DP** - Reducing a 3D DP table to a rolling 1D row

---

## 1. Dynamic Programming (3D)

### Intuition

At any cell `(r, c)` containing `1`, a consecutive line ending at `(r, c)` can arrive from four independent directions: left (horizontal), above (vertical), upper-left (main diagonal), or upper-right (anti-diagonal). Because lines cannot turn, the length in each direction extends only the same direction's count from its immediate predecessor. Storing all four directional lengths in a 3D table `dp[r][c][0..3]` lets us compute every cell in $O(1)$ time as we scan top-to-bottom, left-to-right.

### Algorithm

1. Let $m$ and $n$ be the matrix dimensions. Create a 3D array `dp` of size `m x n x 4` initialized to `0`, and set `answer = 0`.
2. Iterate `r` from `0` to `m - 1` and `c` from `0` to `n - 1`:
   - If `mat[r][c] == 1`:
     - Horizontal (`0`): `dp[r][c][0] = (c > 0 ? dp[r][c - 1][0] : 0) + 1`
     - Vertical (`1`): `dp[r][c][1] = (r > 0 ? dp[r - 1][c][1] : 0) + 1`
     - Diagonal (`2`): `dp[r][c][2] = (r > 0 && c > 0 ? dp[r - 1][c - 1][2] : 0) + 1`
     - Anti-diagonal (`3`): `dp[r][c][3] = (r > 0 && c + 1 < n ? dp[r - 1][c + 1][3] : 0) + 1`
     - Update `answer` with the maximum of all four values.
3. Return `answer`.

::tabs-start

```python
class Solution:
    def longestLine(self, mat: List[List[int]]) -> int:
        m, n = len(mat), len(mat[0])
        dp = [[[0] * 4 for _ in range(n)] for _ in range(m)]
        answer = 0

        for r in range(m):
            for c in range(n):
                if mat[r][c] == 1:
                    dp[r][c][0] = (dp[r][c - 1][0] if c > 0 else 0) + 1
                    dp[r][c][1] = (dp[r - 1][c][1] if r > 0 else 0) + 1
                    dp[r][c][2] = (dp[r - 1][c - 1][2] if r > 0 and c > 0 else 0) + 1
                    dp[r][c][3] = (dp[r - 1][c + 1][3] if r > 0 and c + 1 < n else 0) + 1
                    answer = max(answer, dp[r][c][0], dp[r][c][1], dp[r][c][2], dp[r][c][3])

        return answer
```

```java
class Solution {
    public int longestLine(int[][] mat) {
        int m = mat.length, n = mat[0].length;
        int[][][] dp = new int[m][n][4];
        int answer = 0;

        for (int r = 0; r < m; r++) {
            for (int c = 0; c < n; c++) {
                if (mat[r][c] == 1) {
                    dp[r][c][0] = (c > 0 ? dp[r][c - 1][0] : 0) + 1;
                    dp[r][c][1] = (r > 0 ? dp[r - 1][c][1] : 0) + 1;
                    dp[r][c][2] = (r > 0 && c > 0 ? dp[r - 1][c - 1][2] : 0) + 1;
                    dp[r][c][3] = (r > 0 && c + 1 < n ? dp[r - 1][c + 1][3] : 0) + 1;
                    for (int d = 0; d < 4; d++) {
                        answer = Math.max(answer, dp[r][c][d]);
                    }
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
    int longestLine(vector<vector<int>>& mat) {
        int m = mat.size(), n = mat[0].size();
        vector<vector<array<int, 4>>> dp(m, vector<array<int, 4>>(n, {0, 0, 0, 0}));
        int answer = 0;

        for (int r = 0; r < m; r++) {
            for (int c = 0; c < n; c++) {
                if (mat[r][c] == 1) {
                    dp[r][c][0] = (c > 0 ? dp[r][c - 1][0] : 0) + 1;
                    dp[r][c][1] = (r > 0 ? dp[r - 1][c][1] : 0) + 1;
                    dp[r][c][2] = (r > 0 && c > 0 ? dp[r - 1][c - 1][2] : 0) + 1;
                    dp[r][c][3] = (r > 0 && c + 1 < n ? dp[r - 1][c + 1][3] : 0) + 1;
                    for (int d = 0; d < 4; d++) {
                        answer = max(answer, dp[r][c][d]);
                    }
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
     * @param {number[][]} mat
     * @return {number}
     */
    longestLine(mat) {
        const m = mat.length;
        const n = mat[0].length;
        const dp = Array.from({ length: m }, () =>
            Array.from({ length: n }, () => [0, 0, 0, 0]),
        );
        let answer = 0;

        for (let r = 0; r < m; r++) {
            for (let c = 0; c < n; c++) {
                if (mat[r][c] === 1) {
                    dp[r][c][0] = (c > 0 ? dp[r][c - 1][0] : 0) + 1;
                    dp[r][c][1] = (r > 0 ? dp[r - 1][c][1] : 0) + 1;
                    dp[r][c][2] = (r > 0 && c > 0 ? dp[r - 1][c - 1][2] : 0) + 1;
                    dp[r][c][3] = (r > 0 && c + 1 < n ? dp[r - 1][c + 1][3] : 0) + 1;
                    answer = Math.max(
                        answer,
                        dp[r][c][0],
                        dp[r][c][1],
                        dp[r][c][2],
                        dp[r][c][3],
                    );
                }
            }
        }

        return answer;
    }
}
```

```csharp
public class Solution {
    public int LongestLine(int[][] mat) {
        int m = mat.Length, n = mat[0].Length;
        int[,,] dp = new int[m, n, 4];
        int answer = 0;

        for (int r = 0; r < m; r++) {
            for (int c = 0; c < n; c++) {
                if (mat[r][c] == 1) {
                    dp[r, c, 0] = (c > 0 ? dp[r, c - 1, 0] : 0) + 1;
                    dp[r, c, 1] = (r > 0 ? dp[r - 1, c, 1] : 0) + 1;
                    dp[r, c, 2] = (r > 0 && c > 0 ? dp[r - 1, c - 1, 2] : 0) + 1;
                    dp[r, c, 3] = (r > 0 && c + 1 < n ? dp[r - 1, c + 1, 3] : 0) + 1;
                    for (int d = 0; d < 4; d++) {
                        answer = Math.Max(answer, dp[r, c, d]);
                    }
                }
            }
        }

        return answer;
    }
}
```

```go
func longestLine(mat [][]int) int {
    m, n := len(mat), len(mat[0])
    dp := make([][][4]int, m)
    for r := range dp {
        dp[r] = make([][4]int, n)
    }
    answer := 0

    for r := 0; r < m; r++ {
        for c := 0; c < n; c++ {
            if mat[r][c] == 1 {
                dp[r][c][0] = 1
                dp[r][c][1] = 1
                dp[r][c][2] = 1
                dp[r][c][3] = 1
                if c > 0 {
                    dp[r][c][0] += dp[r][c-1][0]
                }
                if r > 0 {
                    dp[r][c][1] += dp[r-1][c][1]
                }
                if r > 0 && c > 0 {
                    dp[r][c][2] += dp[r-1][c-1][2]
                }
                if r > 0 && c+1 < n {
                    dp[r][c][3] += dp[r-1][c+1][3]
                }
                for d := 0; d < 4; d++ {
                    if dp[r][c][d] > answer {
                        answer = dp[r][c][d]
                    }
                }
            }
        }
    }

    return answer
}
```

```kotlin
class Solution {
    fun longestLine(mat: Array<IntArray>): Int {
        val m = mat.size
        val n = mat[0].size
        val dp = Array(m) { Array(n) { IntArray(4) } }
        var answer = 0

        for (r in 0 until m) {
            for (c in 0 until n) {
                if (mat[r][c] == 1) {
                    dp[r][c][0] = (if (c > 0) dp[r][c - 1][0] else 0) + 1
                    dp[r][c][1] = (if (r > 0) dp[r - 1][c][1] else 0) + 1
                    dp[r][c][2] = (if (r > 0 && c > 0) dp[r - 1][c - 1][2] else 0) + 1
                    dp[r][c][3] = (if (r > 0 && c + 1 < n) dp[r - 1][c + 1][3] else 0) + 1
                    for (d in 0 until 4) {
                        answer = maxOf(answer, dp[r][c][d])
                    }
                }
            }
        }

        return answer
    }
}
```

```swift
class Solution {
    func longestLine(_ mat: [[Int]]) -> Int {
        let m = mat.count
        let n = mat[0].count
        var dp = Array(repeating: Array(repeating: [0, 0, 0, 0], count: n), count: m)
        var answer = 0

        for r in 0..<m {
            for c in 0..<n {
                if mat[r][c] == 1 {
                    dp[r][c][0] = (c > 0 ? dp[r][c - 1][0] : 0) + 1
                    dp[r][c][1] = (r > 0 ? dp[r - 1][c][1] : 0) + 1
                    dp[r][c][2] = (r > 0 && c > 0 ? dp[r - 1][c - 1][2] : 0) + 1
                    dp[r][c][3] = (r > 0 && c + 1 < n ? dp[r - 1][c + 1][3] : 0) + 1
                    for d in 0..<4 {
                        answer = max(answer, dp[r][c][d])
                    }
                }
            }
        }

        return answer
    }
}
```

```rust
impl Solution {
    pub fn longest_line(mat: Vec<Vec<i32>>) -> i32 {
        let m = mat.len();
        let n = mat[0].len();
        let mut dp = vec![vec![[0i32; 4]; n]; m];
        let mut answer = 0;

        for r in 0..m {
            for c in 0..n {
                if mat[r][c] == 1 {
                    dp[r][c][0] = if c > 0 { dp[r][c - 1][0] } else { 0 } + 1;
                    dp[r][c][1] = if r > 0 { dp[r - 1][c][1] } else { 0 } + 1;
                    dp[r][c][2] = if r > 0 && c > 0 { dp[r - 1][c - 1][2] } else { 0 } + 1;
                    dp[r][c][3] = if r > 0 && c + 1 < n { dp[r - 1][c + 1][3] } else { 0 } + 1;
                    for d in 0..4 {
                        answer = answer.max(dp[r][c][d]);
                    }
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
     * @param {number[][]} mat
     * @return {number}
     */
    longestLine(mat: number[][]): number {
        const m = mat.length;
        const n = mat[0].length;
        const dp: number[][][] = Array.from({ length: m }, () =>
            Array.from({ length: n }, () => [0, 0, 0, 0]),
        );
        let answer = 0;

        for (let r = 0; r < m; r++) {
            for (let c = 0; c < n; c++) {
                if (mat[r][c] === 1) {
                    dp[r][c][0] = (c > 0 ? dp[r][c - 1][0] : 0) + 1;
                    dp[r][c][1] = (r > 0 ? dp[r - 1][c][1] : 0) + 1;
                    dp[r][c][2] = (r > 0 && c > 0 ? dp[r - 1][c - 1][2] : 0) + 1;
                    dp[r][c][3] = (r > 0 && c + 1 < n ? dp[r - 1][c + 1][3] : 0) + 1;
                    answer = Math.max(
                        answer,
                        dp[r][c][0],
                        dp[r][c][1],
                        dp[r][c][2],
                        dp[r][c][3],
                    );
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

> Where $m$ is the number of rows and $n$ is the number of columns in `mat`.

---

## 2. Dynamic Programming (Space Optimized)

### Intuition

Every transition for row `r` only reads from row `r - 1` (vertical, diagonal, anti-diagonal) and the immediately preceding column `c - 1` of the current row (horizontal). Instead of storing all `m` rows, we keep only two rows of size `n x 4`: `prev` for row `r - 1` and `curr` for row `r`, swapping them after finishing each row. This reduces the auxiliary space from $O(m \cdot n)$ to $O(n)$.

### Algorithm

1. Initialize `prev` as an array of size `n x 4` filled with `0`, and set `answer = 0`.
2. For each row `r` from `0` to `m - 1`:
   - Create `curr` of size `n x 4` filled with `0`.
   - For each column `c` from `0` to `n - 1`:
     - If `mat[r][c] == 1`:
       - `curr[c][0] = (c > 0 ? curr[c - 1][0] : 0) + 1`
       - `curr[c][1] = prev[c][1] + 1`
       - `curr[c][2] = (c > 0 ? prev[c - 1][2] : 0) + 1`
       - `curr[c][3] = (c + 1 < n ? prev[c + 1][3] : 0) + 1`
       - Update `answer` with the maximum of `curr[c][0..3]`.
   - Set `prev = curr`.
3. Return `answer`.

::tabs-start

```python
class Solution:
    def longestLine(self, mat: List[List[int]]) -> int:
        m, n = len(mat), len(mat[0])
        prev = [[0] * 4 for _ in range(n)]
        answer = 0

        for r in range(m):
            curr = [[0] * 4 for _ in range(n)]
            for c in range(n):
                if mat[r][c] == 1:
                    curr[c][0] = (curr[c - 1][0] if c > 0 else 0) + 1
                    curr[c][1] = prev[c][1] + 1
                    curr[c][2] = (prev[c - 1][2] if c > 0 else 0) + 1
                    curr[c][3] = (prev[c + 1][3] if c + 1 < n else 0) + 1
                    answer = max(answer, curr[c][0], curr[c][1], curr[c][2], curr[c][3])
            prev = curr

        return answer
```

```java
class Solution {
    public int longestLine(int[][] mat) {
        int m = mat.length, n = mat[0].length;
        int[][] prev = new int[n][4];
        int answer = 0;

        for (int r = 0; r < m; r++) {
            int[][] curr = new int[n][4];
            for (int c = 0; c < n; c++) {
                if (mat[r][c] == 1) {
                    curr[c][0] = (c > 0 ? curr[c - 1][0] : 0) + 1;
                    curr[c][1] = prev[c][1] + 1;
                    curr[c][2] = (c > 0 ? prev[c - 1][2] : 0) + 1;
                    curr[c][3] = (c + 1 < n ? prev[c + 1][3] : 0) + 1;
                    for (int d = 0; d < 4; d++) {
                        answer = Math.max(answer, curr[c][d]);
                    }
                }
            }
            prev = curr;
        }

        return answer;
    }
}
```

```cpp
class Solution {
public:
    int longestLine(vector<vector<int>>& mat) {
        int m = mat.size(), n = mat[0].size();
        vector<array<int, 4>> prev(n, {0, 0, 0, 0});
        int answer = 0;

        for (int r = 0; r < m; r++) {
            vector<array<int, 4>> curr(n, {0, 0, 0, 0});
            for (int c = 0; c < n; c++) {
                if (mat[r][c] == 1) {
                    curr[c][0] = (c > 0 ? curr[c - 1][0] : 0) + 1;
                    curr[c][1] = prev[c][1] + 1;
                    curr[c][2] = (c > 0 ? prev[c - 1][2] : 0) + 1;
                    curr[c][3] = (c + 1 < n ? prev[c + 1][3] : 0) + 1;
                    for (int d = 0; d < 4; d++) {
                        answer = max(answer, curr[c][d]);
                    }
                }
            }
            prev = move(curr);
        }

        return answer;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[][]} mat
     * @return {number}
     */
    longestLine(mat) {
        const m = mat.length;
        const n = mat[0].length;
        let prev = Array.from({ length: n }, () => [0, 0, 0, 0]);
        let answer = 0;

        for (let r = 0; r < m; r++) {
            const curr = Array.from({ length: n }, () => [0, 0, 0, 0]);
            for (let c = 0; c < n; c++) {
                if (mat[r][c] === 1) {
                    curr[c][0] = (c > 0 ? curr[c - 1][0] : 0) + 1;
                    curr[c][1] = prev[c][1] + 1;
                    curr[c][2] = (c > 0 ? prev[c - 1][2] : 0) + 1;
                    curr[c][3] = (c + 1 < n ? prev[c + 1][3] : 0) + 1;
                    answer = Math.max(
                        answer,
                        curr[c][0],
                        curr[c][1],
                        curr[c][2],
                        curr[c][3],
                    );
                }
            }
            prev = curr;
        }

        return answer;
    }
}
```

```csharp
public class Solution {
    public int LongestLine(int[][] mat) {
        int m = mat.Length, n = mat[0].Length;
        int[,] prev = new int[n, 4];
        int answer = 0;

        for (int r = 0; r < m; r++) {
            int[,] curr = new int[n, 4];
            for (int c = 0; c < n; c++) {
                if (mat[r][c] == 1) {
                    curr[c, 0] = (c > 0 ? curr[c - 1, 0] : 0) + 1;
                    curr[c, 1] = prev[c, 1] + 1;
                    curr[c, 2] = (c > 0 ? prev[c - 1, 2] : 0) + 1;
                    curr[c, 3] = (c + 1 < n ? prev[c + 1, 3] : 0) + 1;
                    for (int d = 0; d < 4; d++) {
                        answer = Math.Max(answer, curr[c, d]);
                    }
                }
            }
            prev = curr;
        }

        return answer;
    }
}
```

```go
func longestLine(mat [][]int) int {
    m, n := len(mat), len(mat[0])
    prev := make([][4]int, n)
    answer := 0

    for r := 0; r < m; r++ {
        curr := make([][4]int, n)
        for c := 0; c < n; c++ {
            if mat[r][c] == 1 {
                curr[c][0] = 1
                if c > 0 {
                    curr[c][0] += curr[c-1][0]
                }
                curr[c][1] = prev[c][1] + 1
                curr[c][2] = 1
                if c > 0 {
                    curr[c][2] += prev[c-1][2]
                }
                curr[c][3] = 1
                if c+1 < n {
                    curr[c][3] += prev[c+1][3]
                }
                for d := 0; d < 4; d++ {
                    if curr[c][d] > answer {
                        answer = curr[c][d]
                    }
                }
            }
        }
        prev = curr
    }

    return answer
}
```

```kotlin
class Solution {
    fun longestLine(mat: Array<IntArray>): Int {
        val m = mat.size
        val n = mat[0].size
        var prev = Array(n) { IntArray(4) }
        var answer = 0

        for (r in 0 until m) {
            val curr = Array(n) { IntArray(4) }
            for (c in 0 until n) {
                if (mat[r][c] == 1) {
                    curr[c][0] = (if (c > 0) curr[c - 1][0] else 0) + 1
                    curr[c][1] = prev[c][1] + 1
                    curr[c][2] = (if (c > 0) prev[c - 1][2] else 0) + 1
                    curr[c][3] = (if (c + 1 < n) prev[c + 1][3] else 0) + 1
                    for (d in 0 until 4) {
                        answer = maxOf(answer, curr[c][d])
                    }
                }
            }
            prev = curr
        }

        return answer
    }
}
```

```swift
class Solution {
    func longestLine(_ mat: [[Int]]) -> Int {
        let m = mat.count
        let n = mat[0].count
        var prev = Array(repeating: [0, 0, 0, 0], count: n)
        var answer = 0

        for r in 0..<m {
            var curr = Array(repeating: [0, 0, 0, 0], count: n)
            for c in 0..<n {
                if mat[r][c] == 1 {
                    curr[c][0] = (c > 0 ? curr[c - 1][0] : 0) + 1
                    curr[c][1] = prev[c][1] + 1
                    curr[c][2] = (c > 0 ? prev[c - 1][2] : 0) + 1
                    curr[c][3] = (c + 1 < n ? prev[c + 1][3] : 0) + 1
                    for d in 0..<4 {
                        answer = max(answer, curr[c][d])
                    }
                }
            }
            prev = curr
        }

        return answer
    }
}
```

```rust
impl Solution {
    pub fn longest_line(mat: Vec<Vec<i32>>) -> i32 {
        let m = mat.len();
        let n = mat[0].len();
        let mut prev = vec![[0i32; 4]; n];
        let mut answer = 0;

        for r in 0..m {
            let mut curr = vec![[0i32; 4]; n];
            for c in 0..n {
                if mat[r][c] == 1 {
                    curr[c][0] = if c > 0 { curr[c - 1][0] } else { 0 } + 1;
                    curr[c][1] = prev[c][1] + 1;
                    curr[c][2] = if c > 0 { prev[c - 1][2] } else { 0 } + 1;
                    curr[c][3] = if c + 1 < n { prev[c + 1][3] } else { 0 } + 1;
                    for d in 0..4 {
                        answer = answer.max(curr[c][d]);
                    }
                }
            }
            prev = curr;
        }

        answer
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[][]} mat
     * @return {number}
     */
    longestLine(mat: number[][]): number {
        const m = mat.length;
        const n = mat[0].length;
        let prev: number[][] = Array.from({ length: n }, () => [0, 0, 0, 0]);
        let answer = 0;

        for (let r = 0; r < m; r++) {
            const curr: number[][] = Array.from({ length: n }, () => [0, 0, 0, 0]);
            for (let c = 0; c < n; c++) {
                if (mat[r][c] === 1) {
                    curr[c][0] = (c > 0 ? curr[c - 1][0] : 0) + 1;
                    curr[c][1] = prev[c][1] + 1;
                    curr[c][2] = (c > 0 ? prev[c - 1][2] : 0) + 1;
                    curr[c][3] = (c + 1 < n ? prev[c + 1][3] : 0) + 1;
                    answer = Math.max(
                        answer,
                        curr[c][0],
                        curr[c][1],
                        curr[c][2],
                        curr[c][3],
                    );
                }
            }
            prev = curr;
        }

        return answer;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(m \cdot n)$
- Space complexity: $O(n)$

> Where $m$ is the number of rows and $n$ is the number of columns in `mat`.

---

## 3. Directional Line-Start Traversal

### Intuition

We can eliminate auxiliary memory altogether by tracing each maximal line of `1`s only from its starting cell. For a given direction `(dr, dc)`, a cell `(r, c)` with `mat[r][c] == 1` is the start of a maximal line if and only if its predecessor `(r - dr, c - dc)` is out of bounds or equals `0`. Walking forward from each start visits every `1` cell at most once per direction, giving linear time and constant extra space.

### Algorithm

1. Define the four step directions: `(0, 1)` (horizontal), `(1, 0)` (vertical), `(1, 1)` (diagonal), and `(1, -1)` (anti-diagonal). Initialize `answer = 0`.
2. For each direction `(dr, dc)`:
   - For every cell `(r, c)` in the matrix:
     - If `mat[r][c] == 0`, continue.
     - Compute the predecessor `(pr, pc) = (r - dr, c - dc)`. If `(pr, pc)` is in bounds and `mat[pr][pc] == 1`, continue because `(r, c)` is not the start of a line.
     - Walk `(x, y)` forward by `(dr, dc)` while in bounds and `mat[x][y] == 1`, counting `length`.
     - Update `answer = max(answer, length)`.
3. Return `answer`.

::tabs-start

```python
class Solution:
    def longestLine(self, mat: List[List[int]]) -> int:
        m, n = len(mat), len(mat[0])
        answer = 0

        for dr, dc in [(0, 1), (1, 0), (1, 1), (1, -1)]:
            for r in range(m):
                for c in range(n):
                    if mat[r][c] == 0:
                        continue
                    pr, pc = r - dr, c - dc
                    if 0 <= pr < m and 0 <= pc < n and mat[pr][pc] == 1:
                        continue
                    x, y, length = r, c, 0
                    while 0 <= x < m and 0 <= y < n and mat[x][y] == 1:
                        length += 1
                        x += dr
                        y += dc
                    answer = max(answer, length)

        return answer
```

```java
class Solution {
    public int longestLine(int[][] mat) {
        int m = mat.length, n = mat[0].length, answer = 0;
        int[][] directions = {{0, 1}, {1, 0}, {1, 1}, {1, -1}};

        for (int[] dir : directions) {
            int dr = dir[0], dc = dir[1];
            for (int r = 0; r < m; r++) {
                for (int c = 0; c < n; c++) {
                    if (mat[r][c] == 0) {
                        continue;
                    }
                    int pr = r - dr, pc = c - dc;
                    if (pr >= 0 && pr < m && pc >= 0 && pc < n && mat[pr][pc] == 1) {
                        continue;
                    }
                    int x = r, y = c, length = 0;
                    while (x >= 0 && x < m && y >= 0 && y < n && mat[x][y] == 1) {
                        length++;
                        x += dr;
                        y += dc;
                    }
                    answer = Math.max(answer, length);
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
    int longestLine(vector<vector<int>>& mat) {
        int m = mat.size(), n = mat[0].size(), answer = 0;
        int directions[4][2] = {{0, 1}, {1, 0}, {1, 1}, {1, -1}};

        for (auto& dir : directions) {
            int dr = dir[0], dc = dir[1];
            for (int r = 0; r < m; r++) {
                for (int c = 0; c < n; c++) {
                    if (mat[r][c] == 0) {
                        continue;
                    }
                    int pr = r - dr, pc = c - dc;
                    if (pr >= 0 && pr < m && pc >= 0 && pc < n && mat[pr][pc] == 1) {
                        continue;
                    }
                    int x = r, y = c, length = 0;
                    while (x >= 0 && x < m && y >= 0 && y < n && mat[x][y] == 1) {
                        length++;
                        x += dr;
                        y += dc;
                    }
                    answer = max(answer, length);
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
     * @param {number[][]} mat
     * @return {number}
     */
    longestLine(mat) {
        const m = mat.length;
        const n = mat[0].length;
        let answer = 0;
        const directions = [
            [0, 1],
            [1, 0],
            [1, 1],
            [1, -1],
        ];

        for (const [dr, dc] of directions) {
            for (let r = 0; r < m; r++) {
                for (let c = 0; c < n; c++) {
                    if (mat[r][c] === 0) {
                        continue;
                    }
                    const pr = r - dr;
                    const pc = c - dc;
                    if (pr >= 0 && pr < m && pc >= 0 && pc < n && mat[pr][pc] === 1) {
                        continue;
                    }
                    let x = r;
                    let y = c;
                    let length = 0;
                    while (x >= 0 && x < m && y >= 0 && y < n && mat[x][y] === 1) {
                        length++;
                        x += dr;
                        y += dc;
                    }
                    answer = Math.max(answer, length);
                }
            }
        }

        return answer;
    }
}
```

```csharp
public class Solution {
    public int LongestLine(int[][] mat) {
        int m = mat.Length, n = mat[0].Length, answer = 0;
        int[][] directions = {
            new int[] { 0, 1 },
            new int[] { 1, 0 },
            new int[] { 1, 1 },
            new int[] { 1, -1 }
        };

        foreach (int[] dir in directions) {
            int dr = dir[0], dc = dir[1];
            for (int r = 0; r < m; r++) {
                for (int c = 0; c < n; c++) {
                    if (mat[r][c] == 0) {
                        continue;
                    }
                    int pr = r - dr, pc = c - dc;
                    if (pr >= 0 && pr < m && pc >= 0 && pc < n && mat[pr][pc] == 1) {
                        continue;
                    }
                    int x = r, y = c, length = 0;
                    while (x >= 0 && x < m && y >= 0 && y < n && mat[x][y] == 1) {
                        length++;
                        x += dr;
                        y += dc;
                    }
                    answer = Math.Max(answer, length);
                }
            }
        }

        return answer;
    }
}
```

```go
func longestLine(mat [][]int) int {
    m, n, answer := len(mat), len(mat[0]), 0
    directions := [][2]int{{0, 1}, {1, 0}, {1, 1}, {1, -1}}

    for _, dir := range directions {
        dr, dc := dir[0], dir[1]
        for r := 0; r < m; r++ {
            for c := 0; c < n; c++ {
                if mat[r][c] == 0 {
                    continue
                }
                pr, pc := r-dr, c-dc
                if pr >= 0 && pr < m && pc >= 0 && pc < n && mat[pr][pc] == 1 {
                    continue
                }
                x, y, length := r, c, 0
                for x >= 0 && x < m && y >= 0 && y < n && mat[x][y] == 1 {
                    length++
                    x += dr
                    y += dc
                }
                if length > answer {
                    answer = length
                }
            }
        }
    }

    return answer
}
```

```kotlin
class Solution {
    fun longestLine(mat: Array<IntArray>): Int {
        val m = mat.size
        val n = mat[0].size
        var answer = 0
        val directions = arrayOf(
            intArrayOf(0, 1),
            intArrayOf(1, 0),
            intArrayOf(1, 1),
            intArrayOf(1, -1)
        )

        for (dir in directions) {
            val dr = dir[0]
            val dc = dir[1]
            for (r in 0 until m) {
                for (c in 0 until n) {
                    if (mat[r][c] == 0) continue
                    val pr = r - dr
                    val pc = c - dc
                    if (pr in 0 until m && pc in 0 until n && mat[pr][pc] == 1) continue
                    var x = r
                    var y = c
                    var length = 0
                    while (x in 0 until m && y in 0 until n && mat[x][y] == 1) {
                        length++
                        x += dr
                        y += dc
                    }
                    answer = maxOf(answer, length)
                }
            }
        }

        return answer
    }
}
```

```swift
class Solution {
    func longestLine(_ mat: [[Int]]) -> Int {
        let m = mat.count
        let n = mat[0].count
        var answer = 0

        for (dr, dc) in [(0, 1), (1, 0), (1, 1), (1, -1)] {
            for r in 0..<m {
                for c in 0..<n {
                    if mat[r][c] == 0 { continue }
                    let pr = r - dr
                    let pc = c - dc
                    if pr >= 0 && pr < m && pc >= 0 && pc < n && mat[pr][pc] == 1 { continue }
                    var x = r
                    var y = c
                    var length = 0
                    while x >= 0 && x < m && y >= 0 && y < n && mat[x][y] == 1 {
                        length += 1
                        x += dr
                        y += dc
                    }
                    answer = max(answer, length)
                }
            }
        }

        return answer
    }
}
```

```rust
impl Solution {
    pub fn longest_line(mat: Vec<Vec<i32>>) -> i32 {
        let m = mat.len() as i32;
        let n = mat[0].len() as i32;
        let mut answer = 0;

        for (dr, dc) in [(0, 1), (1, 0), (1, 1), (1, -1)] {
            for r in 0..m {
                for c in 0..n {
                    if mat[r as usize][c as usize] == 0 {
                        continue;
                    }
                    let (pr, pc) = (r - dr, c - dc);
                    if pr >= 0 && pr < m && pc >= 0 && pc < n && mat[pr as usize][pc as usize] == 1
                    {
                        continue;
                    }
                    let (mut x, mut y, mut length) = (r, c, 0);
                    while x >= 0 && x < m && y >= 0 && y < n && mat[x as usize][y as usize] == 1 {
                        length += 1;
                        x += dr;
                        y += dc;
                    }
                    answer = answer.max(length);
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
     * @param {number[][]} mat
     * @return {number}
     */
    longestLine(mat: number[][]): number {
        const m = mat.length;
        const n = mat[0].length;
        let answer = 0;
        const directions: [number, number][] = [
            [0, 1],
            [1, 0],
            [1, 1],
            [1, -1],
        ];

        for (const [dr, dc] of directions) {
            for (let r = 0; r < m; r++) {
                for (let c = 0; c < n; c++) {
                    if (mat[r][c] === 0) {
                        continue;
                    }
                    const pr = r - dr;
                    const pc = c - dc;
                    if (pr >= 0 && pr < m && pc >= 0 && pc < n && mat[pr][pc] === 1) {
                        continue;
                    }
                    let x = r;
                    let y = c;
                    let length = 0;
                    while (x >= 0 && x < m && y >= 0 && y < n && mat[x][y] === 1) {
                        length++;
                        x += dr;
                        y += dc;
                    }
                    answer = Math.max(answer, length);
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
- Space complexity: $O(1)$

> Where $m$ is the number of rows and $n$ is the number of columns in `mat`.

---

## Common Pitfalls

### Overwriting Diagonal States When Updating a Single Row In-Place

When compressing the 3D DP table into a single row `dp[n][4]`, updating `dp[c][2]` (main diagonal) in place while iterating left-to-right overwrites `dp[c - 1][2]` before column `c` reads it from the previous row. Either maintain separate `prev` and `curr` row buffers or save the previous diagonal value before overwriting it.

### Forgetting the Anti-Diagonal Direction

There are **four** valid line directions—horizontal, vertical, main diagonal (`(1, 1)`), and anti-diagonal (`(1, -1)`). Omitting the anti-diagonal or checking `c > 0` instead of `c + 1 < n` for its upper-right neighbor `(r - 1, c + 1)` causes incorrect answers or out-of-bounds errors.

### Using DFS/BFS Across Adjacent Ones

Treating the problem as finding the largest connected component of `1`s allows lines to bend or branch across rows and columns. Each line must stay strictly straight along a single direction, so directional state tracking or straight-line traversal is required.
