## Prerequisites

Before attempting this problem, you should be comfortable with:

- **2-D Arrays** - Indexing subgrids by their top-left corner and size
- **Prefix Sums** - Computing the sum of any row or column segment in constant time
- **Early Termination** - Trying the largest candidates first so the first success is the answer

---

## 1. Brute Force

### Intuition

A `k x k` subgrid is determined by its top-left corner `[r, c]` and its size `k`, and it fits only if `r + k <= m` and `c + k <= n`. For each such subgrid we can just add up every row, every column and both diagonals, then compare them all with the first row's sum.

The answer is the largest `k` for which some subgrid passes. Trying sizes from the largest possible, `min(m, n)`, downward means the first subgrid that passes gives the answer immediately. A single cell is always magic, so if nothing of size `2` or more works, the answer is `1`.

### Algorithm

1. Let `m` and `n` be the grid dimensions.
2. For `k` from `min(m, n)` down to `2`:
    - For each top-left corner `[r, c]` with `r + k <= m` and `c + k <= n`:
        - Let `target` be the sum of row `r` inside the subgrid.
        - Check that every row and every column of the subgrid sums to `target`.
        - Check that the main diagonal and the anti-diagonal also sum to `target`.
        - If all checks pass, return `k`.
3. Return `1`.

::tabs-start

```python
class Solution:
    def largestMagicSquare(self, grid: List[List[int]]) -> int:
        m, n = len(grid), len(grid[0])

        def is_magic(r, c, k):
            target = sum(grid[r][c:c + k])
            for i in range(k):
                if sum(grid[r + i][c:c + k]) != target:
                    return False
                if sum(grid[r + j][c + i] for j in range(k)) != target:
                    return False
            diagonal = sum(grid[r + i][c + i] for i in range(k))
            anti_diagonal = sum(grid[r + i][c + k - 1 - i] for i in range(k))
            return diagonal == target and anti_diagonal == target

        for k in range(min(m, n), 1, -1):
            for r in range(m - k + 1):
                for c in range(n - k + 1):
                    if is_magic(r, c, k):
                        return k

        return 1
```

```java
public class Solution {
    public int largestMagicSquare(int[][] grid) {
        int m = grid.length, n = grid[0].length;

        for (int k = Math.min(m, n); k >= 2; k--) {
            for (int r = 0; r + k <= m; r++) {
                for (int c = 0; c + k <= n; c++) {
                    if (isMagic(grid, r, c, k)) {
                        return k;
                    }
                }
            }
        }

        return 1;
    }

    private boolean isMagic(int[][] grid, int r, int c, int k) {
        int target = 0;
        for (int j = 0; j < k; j++) {
            target += grid[r][c + j];
        }

        for (int i = 0; i < k; i++) {
            int rowSum = 0, colSum = 0;
            for (int j = 0; j < k; j++) {
                rowSum += grid[r + i][c + j];
                colSum += grid[r + j][c + i];
            }
            if (rowSum != target || colSum != target) {
                return false;
            }
        }

        int diagonal = 0, antiDiagonal = 0;
        for (int i = 0; i < k; i++) {
            diagonal += grid[r + i][c + i];
            antiDiagonal += grid[r + i][c + k - 1 - i];
        }
        return diagonal == target && antiDiagonal == target;
    }
}
```

```cpp
class Solution {
public:
    int largestMagicSquare(vector<vector<int>>& grid) {
        int m = grid.size(), n = grid[0].size();

        for (int k = min(m, n); k >= 2; k--) {
            for (int r = 0; r + k <= m; r++) {
                for (int c = 0; c + k <= n; c++) {
                    if (isMagic(grid, r, c, k)) {
                        return k;
                    }
                }
            }
        }

        return 1;
    }

private:
    bool isMagic(vector<vector<int>>& grid, int r, int c, int k) {
        int target = 0;
        for (int j = 0; j < k; j++) {
            target += grid[r][c + j];
        }

        for (int i = 0; i < k; i++) {
            int rowSum = 0, colSum = 0;
            for (int j = 0; j < k; j++) {
                rowSum += grid[r + i][c + j];
                colSum += grid[r + j][c + i];
            }
            if (rowSum != target || colSum != target) {
                return false;
            }
        }

        int diagonal = 0, antiDiagonal = 0;
        for (int i = 0; i < k; i++) {
            diagonal += grid[r + i][c + i];
            antiDiagonal += grid[r + i][c + k - 1 - i];
        }
        return diagonal == target && antiDiagonal == target;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[][]} grid
     * @return {number}
     */
    largestMagicSquare(grid) {
        const m = grid.length,
            n = grid[0].length;

        for (let k = Math.min(m, n); k >= 2; k--) {
            for (let r = 0; r + k <= m; r++) {
                for (let c = 0; c + k <= n; c++) {
                    if (this.isMagic(grid, r, c, k)) {
                        return k;
                    }
                }
            }
        }

        return 1;
    }

    /**
     * @param {number[][]} grid
     * @param {number} r
     * @param {number} c
     * @param {number} k
     * @return {boolean}
     */
    isMagic(grid, r, c, k) {
        let target = 0;
        for (let j = 0; j < k; j++) {
            target += grid[r][c + j];
        }

        for (let i = 0; i < k; i++) {
            let rowSum = 0,
                colSum = 0;
            for (let j = 0; j < k; j++) {
                rowSum += grid[r + i][c + j];
                colSum += grid[r + j][c + i];
            }
            if (rowSum !== target || colSum !== target) {
                return false;
            }
        }

        let diagonal = 0,
            antiDiagonal = 0;
        for (let i = 0; i < k; i++) {
            diagonal += grid[r + i][c + i];
            antiDiagonal += grid[r + i][c + k - 1 - i];
        }
        return diagonal === target && antiDiagonal === target;
    }
}
```

```csharp
public class Solution {
    public int LargestMagicSquare(int[][] grid) {
        int m = grid.Length, n = grid[0].Length;

        for (int k = Math.Min(m, n); k >= 2; k--) {
            for (int r = 0; r + k <= m; r++) {
                for (int c = 0; c + k <= n; c++) {
                    if (IsMagic(grid, r, c, k)) {
                        return k;
                    }
                }
            }
        }

        return 1;
    }

    private bool IsMagic(int[][] grid, int r, int c, int k) {
        int target = 0;
        for (int j = 0; j < k; j++) {
            target += grid[r][c + j];
        }

        for (int i = 0; i < k; i++) {
            int rowSum = 0, colSum = 0;
            for (int j = 0; j < k; j++) {
                rowSum += grid[r + i][c + j];
                colSum += grid[r + j][c + i];
            }
            if (rowSum != target || colSum != target) {
                return false;
            }
        }

        int diagonal = 0, antiDiagonal = 0;
        for (int i = 0; i < k; i++) {
            diagonal += grid[r + i][c + i];
            antiDiagonal += grid[r + i][c + k - 1 - i];
        }
        return diagonal == target && antiDiagonal == target;
    }
}
```

```go
func largestMagicSquare(grid [][]int) int {
    m, n := len(grid), len(grid[0])

    for k := min(m, n); k >= 2; k-- {
        for r := 0; r+k <= m; r++ {
            for c := 0; c+k <= n; c++ {
                if isMagic(grid, r, c, k) {
                    return k
                }
            }
        }
    }

    return 1
}

func isMagic(grid [][]int, r, c, k int) bool {
    target := 0
    for j := 0; j < k; j++ {
        target += grid[r][c+j]
    }

    for i := 0; i < k; i++ {
        rowSum, colSum := 0, 0
        for j := 0; j < k; j++ {
            rowSum += grid[r+i][c+j]
            colSum += grid[r+j][c+i]
        }
        if rowSum != target || colSum != target {
            return false
        }
    }

    diagonal, antiDiagonal := 0, 0
    for i := 0; i < k; i++ {
        diagonal += grid[r+i][c+i]
        antiDiagonal += grid[r+i][c+k-1-i]
    }
    return diagonal == target && antiDiagonal == target
}
```

```kotlin
class Solution {
    fun largestMagicSquare(grid: Array<IntArray>): Int {
        val m = grid.size
        val n = grid[0].size

        for (k in minOf(m, n) downTo 2) {
            for (r in 0..m - k) {
                for (c in 0..n - k) {
                    if (isMagic(grid, r, c, k)) {
                        return k
                    }
                }
            }
        }

        return 1
    }

    private fun isMagic(grid: Array<IntArray>, r: Int, c: Int, k: Int): Boolean {
        var target = 0
        for (j in 0 until k) {
            target += grid[r][c + j]
        }

        for (i in 0 until k) {
            var rowSum = 0
            var colSum = 0
            for (j in 0 until k) {
                rowSum += grid[r + i][c + j]
                colSum += grid[r + j][c + i]
            }
            if (rowSum != target || colSum != target) {
                return false
            }
        }

        var diagonal = 0
        var antiDiagonal = 0
        for (i in 0 until k) {
            diagonal += grid[r + i][c + i]
            antiDiagonal += grid[r + i][c + k - 1 - i]
        }
        return diagonal == target && antiDiagonal == target
    }
}
```

```swift
class Solution {
    func largestMagicSquare(_ grid: [[Int]]) -> Int {
        let m = grid.count
        let n = grid[0].count

        var k = min(m, n)
        while k >= 2 {
            for r in 0...(m - k) {
                for c in 0...(n - k) {
                    if isMagic(grid, r, c, k) {
                        return k
                    }
                }
            }
            k -= 1
        }

        return 1
    }

    private func isMagic(_ grid: [[Int]], _ r: Int, _ c: Int, _ k: Int) -> Bool {
        var target = 0
        for j in 0..<k {
            target += grid[r][c + j]
        }

        for i in 0..<k {
            var rowSum = 0
            var colSum = 0
            for j in 0..<k {
                rowSum += grid[r + i][c + j]
                colSum += grid[r + j][c + i]
            }
            if rowSum != target || colSum != target {
                return false
            }
        }

        var diagonal = 0
        var antiDiagonal = 0
        for i in 0..<k {
            diagonal += grid[r + i][c + i]
            antiDiagonal += grid[r + i][c + k - 1 - i]
        }
        return diagonal == target && antiDiagonal == target
    }
}
```

```rust
impl Solution {
    pub fn largest_magic_square(grid: Vec<Vec<i32>>) -> i32 {
        let m = grid.len();
        let n = grid[0].len();

        for k in (2..=m.min(n)).rev() {
            for r in 0..=(m - k) {
                for c in 0..=(n - k) {
                    if Self::is_magic(&grid, r, c, k) {
                        return k as i32;
                    }
                }
            }
        }

        1
    }

    fn is_magic(grid: &Vec<Vec<i32>>, r: usize, c: usize, k: usize) -> bool {
        let target: i32 = (0..k).map(|j| grid[r][c + j]).sum();

        for i in 0..k {
            let mut row_sum = 0;
            let mut col_sum = 0;
            for j in 0..k {
                row_sum += grid[r + i][c + j];
                col_sum += grid[r + j][c + i];
            }
            if row_sum != target || col_sum != target {
                return false;
            }
        }

        let mut diagonal = 0;
        let mut anti_diagonal = 0;
        for i in 0..k {
            diagonal += grid[r + i][c + i];
            anti_diagonal += grid[r + i][c + k - 1 - i];
        }
        diagonal == target && anti_diagonal == target
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[][]} grid
     * @return {number}
     */
    largestMagicSquare(grid: number[][]): number {
        const m = grid.length,
            n = grid[0].length;

        for (let k = Math.min(m, n); k >= 2; k--) {
            for (let r = 0; r + k <= m; r++) {
                for (let c = 0; c + k <= n; c++) {
                    if (this.isMagic(grid, r, c, k)) {
                        return k;
                    }
                }
            }
        }

        return 1;
    }

    /**
     * @param {number[][]} grid
     * @param {number} r
     * @param {number} c
     * @param {number} k
     * @return {boolean}
     */
    isMagic(grid: number[][], r: number, c: number, k: number): boolean {
        let target = 0;
        for (let j = 0; j < k; j++) {
            target += grid[r][c + j];
        }

        for (let i = 0; i < k; i++) {
            let rowSum = 0,
                colSum = 0;
            for (let j = 0; j < k; j++) {
                rowSum += grid[r + i][c + j];
                colSum += grid[r + j][c + i];
            }
            if (rowSum !== target || colSum !== target) {
                return false;
            }
        }

        let diagonal = 0,
            antiDiagonal = 0;
        for (let i = 0; i < k; i++) {
            diagonal += grid[r + i][c + i];
            antiDiagonal += grid[r + i][c + k - 1 - i];
        }
        return diagonal === target && antiDiagonal === target;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(m \cdot n \cdot \min(m, n)^3)$
- Space complexity: $O(1)$

> Where $m$ is the number of rows and $n$ is the number of columns in `grid`.

---

## 2. Prefix Sums

### Intuition

The slow part of the brute force is re-adding the same cells for every row and column check. We can precompute prefix sums so any row segment or column segment sums in $O(1)$.

Let `row[i][j]` be the sum of `grid[i][0..j-1]` and `col[i][j]` the sum of `grid[0..i-1][j]`. Then the sum of the cells `c..c+k-1` in row `i` is `row[i][c + k] - row[i][c]`, and the sum of rows `r..r+k-1` in column `j` is `col[r + k][j] - col[r][j]`.

A subgrid check now costs $O(k)$ for the rows and columns, plus $O(k)$ to add the two diagonals directly. As before, we try sizes from the largest down and return at the first success, falling back to `1`.

For `grid = [[2,7,6,1],[9,5,1,3],[4,3,8,2]]`, size `3` at the top-left corner has every row, column and diagonal summing to `15`, so the answer is `3`.

### Algorithm

1. Build `row` of shape `m x (n + 1)` and `col` of shape `(m + 1) x n` holding prefix sums along rows and columns.
2. For `k` from `min(m, n)` down to `2`, and each top-left corner `[r, c]` that fits:
    - Let `target = row[r][c + k] - row[r][c]`.
    - For each `i` in `0..k-1`, require `row[r + i][c + k] - row[r + i][c] == target` and `col[r + k][c + i] - col[r][c + i] == target`.
    - Sum the main diagonal and the anti-diagonal and require both to equal `target`.
    - If every check passes, return `k`.
3. Return `1`.

::tabs-start

```python
class Solution:
    def largestMagicSquare(self, grid: List[List[int]]) -> int:
        m, n = len(grid), len(grid[0])
        row = [[0] * (n + 1) for _ in range(m)]
        col = [[0] * n for _ in range(m + 1)]
        for i in range(m):
            for j in range(n):
                row[i][j + 1] = row[i][j] + grid[i][j]
                col[i + 1][j] = col[i][j] + grid[i][j]

        def is_magic(r, c, k):
            target = row[r][c + k] - row[r][c]
            for i in range(k):
                if row[r + i][c + k] - row[r + i][c] != target:
                    return False
                if col[r + k][c + i] - col[r][c + i] != target:
                    return False
            diagonal = sum(grid[r + i][c + i] for i in range(k))
            anti_diagonal = sum(grid[r + i][c + k - 1 - i] for i in range(k))
            return diagonal == target and anti_diagonal == target

        for k in range(min(m, n), 1, -1):
            for r in range(m - k + 1):
                for c in range(n - k + 1):
                    if is_magic(r, c, k):
                        return k

        return 1
```

```java
public class Solution {
    private int[][] grid, row, col;

    public int largestMagicSquare(int[][] grid) {
        this.grid = grid;
        int m = grid.length, n = grid[0].length;
        row = new int[m][n + 1];
        col = new int[m + 1][n];
        for (int i = 0; i < m; i++) {
            for (int j = 0; j < n; j++) {
                row[i][j + 1] = row[i][j] + grid[i][j];
                col[i + 1][j] = col[i][j] + grid[i][j];
            }
        }

        for (int k = Math.min(m, n); k >= 2; k--) {
            for (int r = 0; r + k <= m; r++) {
                for (int c = 0; c + k <= n; c++) {
                    if (isMagic(r, c, k)) {
                        return k;
                    }
                }
            }
        }

        return 1;
    }

    private boolean isMagic(int r, int c, int k) {
        int target = row[r][c + k] - row[r][c];
        for (int i = 0; i < k; i++) {
            if (row[r + i][c + k] - row[r + i][c] != target) return false;
            if (col[r + k][c + i] - col[r][c + i] != target) return false;
        }

        int diagonal = 0, antiDiagonal = 0;
        for (int i = 0; i < k; i++) {
            diagonal += grid[r + i][c + i];
            antiDiagonal += grid[r + i][c + k - 1 - i];
        }
        return diagonal == target && antiDiagonal == target;
    }
}
```

```cpp
class Solution {
    vector<vector<int>> row, col;

public:
    int largestMagicSquare(vector<vector<int>>& grid) {
        int m = grid.size(), n = grid[0].size();
        row.assign(m, vector<int>(n + 1, 0));
        col.assign(m + 1, vector<int>(n, 0));
        for (int i = 0; i < m; i++) {
            for (int j = 0; j < n; j++) {
                row[i][j + 1] = row[i][j] + grid[i][j];
                col[i + 1][j] = col[i][j] + grid[i][j];
            }
        }

        for (int k = min(m, n); k >= 2; k--) {
            for (int r = 0; r + k <= m; r++) {
                for (int c = 0; c + k <= n; c++) {
                    if (isMagic(grid, r, c, k)) {
                        return k;
                    }
                }
            }
        }

        return 1;
    }

private:
    bool isMagic(vector<vector<int>>& grid, int r, int c, int k) {
        int target = row[r][c + k] - row[r][c];
        for (int i = 0; i < k; i++) {
            if (row[r + i][c + k] - row[r + i][c] != target) return false;
            if (col[r + k][c + i] - col[r][c + i] != target) return false;
        }

        int diagonal = 0, antiDiagonal = 0;
        for (int i = 0; i < k; i++) {
            diagonal += grid[r + i][c + i];
            antiDiagonal += grid[r + i][c + k - 1 - i];
        }
        return diagonal == target && antiDiagonal == target;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[][]} grid
     * @return {number}
     */
    largestMagicSquare(grid) {
        const m = grid.length,
            n = grid[0].length;
        const row = Array.from({ length: m }, () => new Array(n + 1).fill(0));
        const col = Array.from({ length: m + 1 }, () => new Array(n).fill(0));
        for (let i = 0; i < m; i++) {
            for (let j = 0; j < n; j++) {
                row[i][j + 1] = row[i][j] + grid[i][j];
                col[i + 1][j] = col[i][j] + grid[i][j];
            }
        }

        const isMagic = (r, c, k) => {
            const target = row[r][c + k] - row[r][c];
            for (let i = 0; i < k; i++) {
                if (row[r + i][c + k] - row[r + i][c] !== target) return false;
                if (col[r + k][c + i] - col[r][c + i] !== target) return false;
            }

            let diagonal = 0,
                antiDiagonal = 0;
            for (let i = 0; i < k; i++) {
                diagonal += grid[r + i][c + i];
                antiDiagonal += grid[r + i][c + k - 1 - i];
            }
            return diagonal === target && antiDiagonal === target;
        };

        for (let k = Math.min(m, n); k >= 2; k--) {
            for (let r = 0; r + k <= m; r++) {
                for (let c = 0; c + k <= n; c++) {
                    if (isMagic(r, c, k)) {
                        return k;
                    }
                }
            }
        }

        return 1;
    }
}
```

```csharp
public class Solution {
    private int[][] grid, row, col;

    public int LargestMagicSquare(int[][] grid) {
        this.grid = grid;
        int m = grid.Length, n = grid[0].Length;
        row = new int[m][];
        col = new int[m + 1][];
        for (int i = 0; i < m; i++) {
            row[i] = new int[n + 1];
        }
        for (int i = 0; i <= m; i++) {
            col[i] = new int[n];
        }
        for (int i = 0; i < m; i++) {
            for (int j = 0; j < n; j++) {
                row[i][j + 1] = row[i][j] + grid[i][j];
                col[i + 1][j] = col[i][j] + grid[i][j];
            }
        }

        for (int k = Math.Min(m, n); k >= 2; k--) {
            for (int r = 0; r + k <= m; r++) {
                for (int c = 0; c + k <= n; c++) {
                    if (IsMagic(r, c, k)) {
                        return k;
                    }
                }
            }
        }

        return 1;
    }

    private bool IsMagic(int r, int c, int k) {
        int target = row[r][c + k] - row[r][c];
        for (int i = 0; i < k; i++) {
            if (row[r + i][c + k] - row[r + i][c] != target) return false;
            if (col[r + k][c + i] - col[r][c + i] != target) return false;
        }

        int diagonal = 0, antiDiagonal = 0;
        for (int i = 0; i < k; i++) {
            diagonal += grid[r + i][c + i];
            antiDiagonal += grid[r + i][c + k - 1 - i];
        }
        return diagonal == target && antiDiagonal == target;
    }
}
```

```go
func largestMagicSquare(grid [][]int) int {
    m, n := len(grid), len(grid[0])
    row := make([][]int, m)
    for i := range row {
        row[i] = make([]int, n+1)
    }
    col := make([][]int, m+1)
    for i := range col {
        col[i] = make([]int, n)
    }
    for i := 0; i < m; i++ {
        for j := 0; j < n; j++ {
            row[i][j+1] = row[i][j] + grid[i][j]
            col[i+1][j] = col[i][j] + grid[i][j]
        }
    }

    isMagic := func(r, c, k int) bool {
        target := row[r][c+k] - row[r][c]
        for i := 0; i < k; i++ {
            if row[r+i][c+k]-row[r+i][c] != target {
                return false
            }
            if col[r+k][c+i]-col[r][c+i] != target {
                return false
            }
        }

        diagonal, antiDiagonal := 0, 0
        for i := 0; i < k; i++ {
            diagonal += grid[r+i][c+i]
            antiDiagonal += grid[r+i][c+k-1-i]
        }
        return diagonal == target && antiDiagonal == target
    }

    for k := min(m, n); k >= 2; k-- {
        for r := 0; r+k <= m; r++ {
            for c := 0; c+k <= n; c++ {
                if isMagic(r, c, k) {
                    return k
                }
            }
        }
    }

    return 1
}
```

```kotlin
class Solution {
    fun largestMagicSquare(grid: Array<IntArray>): Int {
        val m = grid.size
        val n = grid[0].size
        val row = Array(m) { IntArray(n + 1) }
        val col = Array(m + 1) { IntArray(n) }
        for (i in 0 until m) {
            for (j in 0 until n) {
                row[i][j + 1] = row[i][j] + grid[i][j]
                col[i + 1][j] = col[i][j] + grid[i][j]
            }
        }

        fun isMagic(r: Int, c: Int, k: Int): Boolean {
            val target = row[r][c + k] - row[r][c]
            for (i in 0 until k) {
                if (row[r + i][c + k] - row[r + i][c] != target) return false
                if (col[r + k][c + i] - col[r][c + i] != target) return false
            }

            var diagonal = 0
            var antiDiagonal = 0
            for (i in 0 until k) {
                diagonal += grid[r + i][c + i]
                antiDiagonal += grid[r + i][c + k - 1 - i]
            }
            return diagonal == target && antiDiagonal == target
        }

        for (k in minOf(m, n) downTo 2) {
            for (r in 0..m - k) {
                for (c in 0..n - k) {
                    if (isMagic(r, c, k)) {
                        return k
                    }
                }
            }
        }

        return 1
    }
}
```

```swift
class Solution {
    func largestMagicSquare(_ grid: [[Int]]) -> Int {
        let m = grid.count
        let n = grid[0].count
        var row = [[Int]](repeating: [Int](repeating: 0, count: n + 1), count: m)
        var col = [[Int]](repeating: [Int](repeating: 0, count: n), count: m + 1)
        for i in 0..<m {
            for j in 0..<n {
                row[i][j + 1] = row[i][j] + grid[i][j]
                col[i + 1][j] = col[i][j] + grid[i][j]
            }
        }

        func isMagic(_ r: Int, _ c: Int, _ k: Int) -> Bool {
            let target = row[r][c + k] - row[r][c]
            for i in 0..<k {
                if row[r + i][c + k] - row[r + i][c] != target { return false }
                if col[r + k][c + i] - col[r][c + i] != target { return false }
            }

            var diagonal = 0
            var antiDiagonal = 0
            for i in 0..<k {
                diagonal += grid[r + i][c + i]
                antiDiagonal += grid[r + i][c + k - 1 - i]
            }
            return diagonal == target && antiDiagonal == target
        }

        var k = min(m, n)
        while k >= 2 {
            for r in 0...(m - k) {
                for c in 0...(n - k) {
                    if isMagic(r, c, k) {
                        return k
                    }
                }
            }
            k -= 1
        }

        return 1
    }
}
```

```rust
impl Solution {
    pub fn largest_magic_square(grid: Vec<Vec<i32>>) -> i32 {
        let m = grid.len();
        let n = grid[0].len();
        let mut row = vec![vec![0i32; n + 1]; m];
        let mut col = vec![vec![0i32; n]; m + 1];
        for i in 0..m {
            for j in 0..n {
                row[i][j + 1] = row[i][j] + grid[i][j];
                col[i + 1][j] = col[i][j] + grid[i][j];
            }
        }

        let is_magic = |r: usize, c: usize, k: usize| -> bool {
            let target = row[r][c + k] - row[r][c];
            for i in 0..k {
                if row[r + i][c + k] - row[r + i][c] != target {
                    return false;
                }
                if col[r + k][c + i] - col[r][c + i] != target {
                    return false;
                }
            }

            let mut diagonal = 0;
            let mut anti_diagonal = 0;
            for i in 0..k {
                diagonal += grid[r + i][c + i];
                anti_diagonal += grid[r + i][c + k - 1 - i];
            }
            diagonal == target && anti_diagonal == target
        };

        for k in (2..=m.min(n)).rev() {
            for r in 0..=(m - k) {
                for c in 0..=(n - k) {
                    if is_magic(r, c, k) {
                        return k as i32;
                    }
                }
            }
        }

        1
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[][]} grid
     * @return {number}
     */
    largestMagicSquare(grid: number[][]): number {
        const m = grid.length,
            n = grid[0].length;
        const row: number[][] = Array.from({ length: m }, () =>
            new Array(n + 1).fill(0),
        );
        const col: number[][] = Array.from({ length: m + 1 }, () =>
            new Array(n).fill(0),
        );
        for (let i = 0; i < m; i++) {
            for (let j = 0; j < n; j++) {
                row[i][j + 1] = row[i][j] + grid[i][j];
                col[i + 1][j] = col[i][j] + grid[i][j];
            }
        }

        const isMagic = (r: number, c: number, k: number): boolean => {
            const target = row[r][c + k] - row[r][c];
            for (let i = 0; i < k; i++) {
                if (row[r + i][c + k] - row[r + i][c] !== target) return false;
                if (col[r + k][c + i] - col[r][c + i] !== target) return false;
            }

            let diagonal = 0,
                antiDiagonal = 0;
            for (let i = 0; i < k; i++) {
                diagonal += grid[r + i][c + i];
                antiDiagonal += grid[r + i][c + k - 1 - i];
            }
            return diagonal === target && antiDiagonal === target;
        };

        for (let k = Math.min(m, n); k >= 2; k--) {
            for (let r = 0; r + k <= m; r++) {
                for (let c = 0; c + k <= n; c++) {
                    if (isMagic(r, c, k)) {
                        return k;
                    }
                }
            }
        }

        return 1;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(m \cdot n \cdot \min(m, n)^2)$
- Space complexity: $O(m \cdot n)$

> Where $m$ is the number of rows and $n$ is the number of columns in `grid`.

---

## Common Pitfalls

### Forgetting That Size 1 Is Always Magic

Every single cell is a magic square of size `1`, so the answer is never `0`. If the search loop only covers sizes `2` and up, you must still return `1` when nothing larger works, as in `grid = [[1,2],[3,4]]`.

### Skipping a Diagonal

Rows and columns can all match while a diagonal does not. For `grid = [[1,2,3],[3,1,2],[2,3,1]]`, every row and column adds to `6` and the anti-diagonal `3 + 1 + 2` does too, but the main diagonal is `1 + 1 + 1 = 3`, so the grid is not magic and the answer is `1`. Always compare **both** diagonals to the target.

### Mixing Up Prefix Sum Offsets

With prefix arrays, `row[i][j]` is the sum of the first `j` cells, so a segment `c..c+k-1` is `row[i][c + k] - row[i][c]`, not `row[i][c + k - 1] - row[i][c]`. An off-by-one here silently drops the last cell of every row or column segment and accepts or rejects the wrong squares.
