## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Greedy Algorithms** - Assigning the maximum valid value to each cell while preserving global invariants
- **2D Arrays / Matrices** - Initializing and traversing $m \times n$ grids
- **Two Pointers** - Advancing row and column indices as soon as their remaining target sums reach zero

---

## 1. Greedy (Nested Loops)

### Intuition

At any cell `(r, c)`, the largest nonnegative value we can safely place without exceeding row `r`'s remaining budget or column `c`'s remaining budget is `min(remainingRow, remainingCol)`. Placing this greedy value keeps every remaining row and column sum nonnegative, reduces the total remaining row sum and total remaining column sum by the exact same amount (preserving $\sum \text{rowSum} = \sum \text{colSum}$), and drives at least one of row `r` or column `c` to `0`.

By induction on the remaining nonzero rows and columns, repeating this choice for every cell in the matrix always constructs a valid answer. Tracking `currRowSum` and `currColSum` in separate arrays keeps the input arrays unmodified.

### Algorithm

1. Initialize an $m \times n$ matrix `res` filled with `0`, along with tracking arrays `currRowSum` of size `m` and `currColSum` of size `n`.
2. Iterate `r` from `0` to `m - 1` and `c` from `0` to `n - 1`:
    - Compute `val = min(rowSum[r] - currRowSum[r], colSum[c] - currColSum[c])`.
    - Set `res[r][c] = val`.
    - Add `val` to both `currRowSum[r]` and `currColSum[c]`.
3. Return `res`.

::tabs-start

```python
class Solution:
    def restoreMatrix(self, rowSum: List[int], colSum: List[int]) -> List[List[int]]:
        m, n = len(rowSum), len(colSum)
        curr_row = [0] * m
        curr_col = [0] * n
        res = [[0] * n for _ in range(m)]

        for r in range(m):
            for c in range(n):
                val = min(rowSum[r] - curr_row[r], colSum[c] - curr_col[c])
                res[r][c] = val
                curr_row[r] += val
                curr_col[c] += val

        return res
```

```java
public class Solution {
    public int[][] restoreMatrix(int[] rowSum, int[] colSum) {
        int m = rowSum.length;
        int n = colSum.length;
        int[] currRow = new int[m];
        int[] currCol = new int[n];
        int[][] res = new int[m][n];

        for (int r = 0; r < m; r++) {
            for (int c = 0; c < n; c++) {
                int val = Math.min(rowSum[r] - currRow[r], colSum[c] - currCol[c]);
                res[r][c] = val;
                currRow[r] += val;
                currCol[c] += val;
            }
        }

        return res;
    }
}
```

```cpp
class Solution {
public:
    vector<vector<int>> restoreMatrix(vector<int>& rowSum, vector<int>& colSum) {
        int m = rowSum.size();
        int n = colSum.size();
        vector<int> currRow(m, 0);
        vector<int> currCol(n, 0);
        vector<vector<int>> res(m, vector<int>(n, 0));

        for (int r = 0; r < m; r++) {
            for (int c = 0; c < n; c++) {
                int val = min(rowSum[r] - currRow[r], colSum[c] - currCol[c]);
                res[r][c] = val;
                currRow[r] += val;
                currCol[c] += val;
            }
        }

        return res;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[]} rowSum
     * @param {number[]} colSum
     * @return {number[][]}
     */
    restoreMatrix(rowSum, colSum) {
        const m = rowSum.length;
        const n = colSum.length;
        const currRow = new Array(m).fill(0);
        const currCol = new Array(n).fill(0);
        const res = Array.from({ length: m }, () => new Array(n).fill(0));

        for (let r = 0; r < m; r++) {
            for (let c = 0; c < n; c++) {
                const val = Math.min(rowSum[r] - currRow[r], colSum[c] - currCol[c]);
                res[r][c] = val;
                currRow[r] += val;
                currCol[c] += val;
            }
        }

        return res;
    }
}
```

```csharp
public class Solution {
    public int[][] RestoreMatrix(int[] rowSum, int[] colSum) {
        int m = rowSum.Length;
        int n = colSum.Length;
        int[] currRow = new int[m];
        int[] currCol = new int[n];
        int[][] res = new int[m][];

        for (int r = 0; r < m; r++) {
            res[r] = new int[n];
            for (int c = 0; c < n; c++) {
                int val = Math.Min(rowSum[r] - currRow[r], colSum[c] - currCol[c]);
                res[r][c] = val;
                currRow[r] += val;
                currCol[c] += val;
            }
        }

        return res;
    }
}
```

```go
func restoreMatrix(rowSum []int, colSum []int) [][]int {
    m, n := len(rowSum), len(colSum)
    currRow := make([]int, m)
    currCol := make([]int, n)
    res := make([][]int, m)

    for r := 0; r < m; r++ {
        res[r] = make([]int, n)
        for c := 0; c < n; c++ {
            val := rowSum[r] - currRow[r]
            if colSum[c]-currCol[c] < val {
                val = colSum[c] - currCol[c]
            }
            res[r][c] = val
            currRow[r] += val
            currCol[c] += val
        }
    }

    return res
}
```

```kotlin
class Solution {
    fun restoreMatrix(rowSum: IntArray, colSum: IntArray): Array<IntArray> {
        val m = rowSum.size
        val n = colSum.size
        val currRow = IntArray(m)
        val currCol = IntArray(n)
        val res = Array(m) { IntArray(n) }

        for (r in 0 until m) {
            for (c in 0 until n) {
                val value = minOf(rowSum[r] - currRow[r], colSum[c] - currCol[c])
                res[r][c] = value
                currRow[r] += value
                currCol[c] += value
            }
        }

        return res
    }
}
```

```swift
class Solution {
    func restoreMatrix(_ rowSum: [Int], _ colSum: [Int]) -> [[Int]] {
        let m = rowSum.count
        let n = colSum.count
        var currRow = [Int](repeating: 0, count: m)
        var currCol = [Int](repeating: 0, count: n)
        var res = Array(repeating: Array(repeating: 0, count: n), count: m)

        for r in 0..<m {
            for c in 0..<n {
                let val = min(rowSum[r] - currRow[r], colSum[c] - currCol[c])
                res[r][c] = val
                currRow[r] += val
                currCol[c] += val
            }
        }

        return res
    }
}
```

```rust
impl Solution {
    pub fn restore_matrix(row_sum: Vec<i32>, col_sum: Vec<i32>) -> Vec<Vec<i32>> {
        let m = row_sum.len();
        let n = col_sum.len();
        let mut curr_row = vec![0; m];
        let mut curr_col = vec![0; n];
        let mut res = vec![vec![0; n]; m];

        for r in 0..m {
            for c in 0..n {
                let val = (row_sum[r] - curr_row[r]).min(col_sum[c] - curr_col[c]);
                res[r][c] = val;
                curr_row[r] += val;
                curr_col[c] += val;
            }
        }

        res
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[]} rowSum
     * @param {number[]} colSum
     * @return {number[][]}
     */
    restoreMatrix(rowSum: number[], colSum: number[]): number[][] {
        const m = rowSum.length;
        const n = colSum.length;
        const currRow: number[] = new Array(m).fill(0);
        const currCol: number[] = new Array(n).fill(0);
        const res: number[][] = Array.from({ length: m }, () => new Array(n).fill(0));

        for (let r = 0; r < m; r++) {
            for (let c = 0; c < n; c++) {
                const val = Math.min(rowSum[r] - currRow[r], colSum[c] - currCol[c]);
                res[r][c] = val;
                currRow[r] += val;
                currCol[c] += val;
            }
        }

        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(m \cdot n)$
- Space complexity:
    - $O(m + n)$ extra space for the running row and column sums.
    - $O(m \cdot n)$ space for the output matrix.

> Where $m$ is the length of `rowSum` and $n$ is the length of `colSum`.

---

## 2. Greedy (Column-by-Column Shifting)

### Intuition

Another way to enforce both row and column sums without modifying `rowSum` or `colSum` is to satisfy all row sums immediately and then fix columns one by one from left to right. Start by placing each `rowSum[r]` entirely in column `0` (`res[r][0] = rowSum[r]`). Every row already sums to its exact target, and column `0` holds the entire total sum $\sum \text{rowSum} = \sum \text{colSum} \ge \text{colSum}[0]$.

Sweeping each column `c` from `0` to `n - 2`, the column currently holds at least `colSum[c]`, so we push any `excess = curColSum - colSum[c]` rightward into column `c + 1` row by row. Moving values horizontally within the same row preserves every row sum, and once column `n - 2` is balanced, the last column automatically holds exactly `colSum[n - 1]`.

### Algorithm

1. Initialize an $m \times n$ matrix `res` with `res[r][0] = rowSum[r]` for all `r` and `0` elsewhere.
2. For each column `c` from `0` to `n - 2`:
    - Compute the 64-bit sum `curColSum` of all entries in column `c`.
    - Let `excess = curColSum - colSum[c]`.
    - For `r` from `0` to `m - 1`:
        - If `excess == 0`, break.
        - Let `shift = min(res[r][c], excess)`.
        - Subtract `shift` from `res[r][c]`, add `shift` to `res[r][c + 1]`, and subtract `shift` from `excess`.
3. Return `res`.

::tabs-start

```python
class Solution:
    def restoreMatrix(self, rowSum: List[int], colSum: List[int]) -> List[List[int]]:
        m, n = len(rowSum), len(colSum)
        res = [[0] * n for _ in range(m)]
        for r in range(m):
            res[r][0] = rowSum[r]

        for c in range(n - 1):
            cur_col_sum = sum(res[r][c] for r in range(m))
            excess = cur_col_sum - colSum[c]
            for r in range(m):
                if excess == 0:
                    break
                shift = min(res[r][c], excess)
                res[r][c] -= shift
                res[r][c + 1] += shift
                excess -= shift

        return res
```

```java
public class Solution {
    public int[][] restoreMatrix(int[] rowSum, int[] colSum) {
        int m = rowSum.length;
        int n = colSum.length;
        int[][] res = new int[m][n];
        for (int r = 0; r < m; r++) {
            res[r][0] = rowSum[r];
        }

        for (int c = 0; c < n - 1; c++) {
            long curColSum = 0;
            for (int r = 0; r < m; r++) {
                curColSum += res[r][c];
            }
            long excess = curColSum - colSum[c];
            for (int r = 0; r < m && excess > 0; r++) {
                int shift = (int) Math.min(res[r][c], excess);
                res[r][c] -= shift;
                res[r][c + 1] += shift;
                excess -= shift;
            }
        }

        return res;
    }
}
```

```cpp
class Solution {
public:
    vector<vector<int>> restoreMatrix(vector<int>& rowSum, vector<int>& colSum) {
        int m = rowSum.size();
        int n = colSum.size();
        vector<vector<int>> res(m, vector<int>(n, 0));
        for (int r = 0; r < m; r++) {
            res[r][0] = rowSum[r];
        }

        for (int c = 0; c < n - 1; c++) {
            long long curColSum = 0;
            for (int r = 0; r < m; r++) {
                curColSum += res[r][c];
            }
            long long excess = curColSum - colSum[c];
            for (int r = 0; r < m && excess > 0; r++) {
                int shift = min(static_cast<long long>(res[r][c]), excess);
                res[r][c] -= shift;
                res[r][c + 1] += shift;
                excess -= shift;
            }
        }

        return res;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[]} rowSum
     * @param {number[]} colSum
     * @return {number[][]}
     */
    restoreMatrix(rowSum, colSum) {
        const m = rowSum.length;
        const n = colSum.length;
        const res = Array.from({ length: m }, () => new Array(n).fill(0));
        for (let r = 0; r < m; r++) {
            res[r][0] = rowSum[r];
        }

        for (let c = 0; c < n - 1; c++) {
            let curColSum = 0;
            for (let r = 0; r < m; r++) {
                curColSum += res[r][c];
            }
            let excess = curColSum - colSum[c];
            for (let r = 0; r < m && excess > 0; r++) {
                const shift = Math.min(res[r][c], excess);
                res[r][c] -= shift;
                res[r][c + 1] += shift;
                excess -= shift;
            }
        }

        return res;
    }
}
```

```csharp
public class Solution {
    public int[][] RestoreMatrix(int[] rowSum, int[] colSum) {
        int m = rowSum.Length;
        int n = colSum.Length;
        int[][] res = new int[m][];
        for (int r = 0; r < m; r++) {
            res[r] = new int[n];
            res[r][0] = rowSum[r];
        }

        for (int c = 0; c < n - 1; c++) {
            long curColSum = 0;
            for (int r = 0; r < m; r++) {
                curColSum += res[r][c];
            }
            long excess = curColSum - colSum[c];
            for (int r = 0; r < m && excess > 0; r++) {
                int shift = (int)Math.Min(res[r][c], excess);
                res[r][c] -= shift;
                res[r][c + 1] += shift;
                excess -= shift;
            }
        }

        return res;
    }
}
```

```go
func restoreMatrix(rowSum []int, colSum []int) [][]int {
    m, n := len(rowSum), len(colSum)
    res := make([][]int, m)
    for r := 0; r < m; r++ {
        res[r] = make([]int, n)
        res[r][0] = rowSum[r]
    }

    for c := 0; c < n-1; c++ {
        var curColSum int64
        for r := 0; r < m; r++ {
            curColSum += int64(res[r][c])
        }
        excess := curColSum - int64(colSum[c])
        for r := 0; r < m && excess > 0; r++ {
            shift := int64(res[r][c])
            if excess < shift {
                shift = excess
            }
            res[r][c] -= int(shift)
            res[r][c+1] += int(shift)
            excess -= shift
        }
    }

    return res
}
```

```kotlin
class Solution {
    fun restoreMatrix(rowSum: IntArray, colSum: IntArray): Array<IntArray> {
        val m = rowSum.size
        val n = colSum.size
        val res = Array(m) { IntArray(n) }
        for (r in 0 until m) {
            res[r][0] = rowSum[r]
        }

        for (c in 0 until n - 1) {
            var curColSum = 0L
            for (r in 0 until m) {
                curColSum += res[r][c]
            }
            var excess = curColSum - colSum[c]
            for (r in 0 until m) {
                if (excess == 0L) break
                val shift = minOf(res[r][c].toLong(), excess).toInt()
                res[r][c] -= shift
                res[r][c + 1] += shift
                excess -= shift
            }
        }

        return res
    }
}
```

```swift
class Solution {
    func restoreMatrix(_ rowSum: [Int], _ colSum: [Int]) -> [[Int]] {
        let m = rowSum.count
        let n = colSum.count
        var res = Array(repeating: Array(repeating: 0, count: n), count: m)
        for r in 0..<m {
            res[r][0] = rowSum[r]
        }

        for c in 0..<(n - 1) {
            var curColSum: Int64 = 0
            for r in 0..<m {
                curColSum += Int64(res[r][c])
            }
            var excess = curColSum - Int64(colSum[c])
            for r in 0..<m {
                if excess == 0 {
                    break
                }
                let shift = Int(min(Int64(res[r][c]), excess))
                res[r][c] -= shift
                res[r][c + 1] += shift
                excess -= Int64(shift)
            }
        }

        return res
    }
}
```

```rust
impl Solution {
    pub fn restore_matrix(row_sum: Vec<i32>, col_sum: Vec<i32>) -> Vec<Vec<i32>> {
        let m = row_sum.len();
        let n = col_sum.len();
        let mut res = vec![vec![0; n]; m];
        for r in 0..m {
            res[r][0] = row_sum[r];
        }

        for c in 0..n.saturating_sub(1) {
            let mut cur_col_sum: i64 = 0;
            for r in 0..m {
                cur_col_sum += res[r][c] as i64;
            }
            let mut excess = cur_col_sum - col_sum[c] as i64;
            for r in 0..m {
                if excess == 0 {
                    break;
                }
                let shift = (res[r][c] as i64).min(excess) as i32;
                res[r][c] -= shift;
                res[r][c + 1] += shift;
                excess -= shift as i64;
            }
        }

        res
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[]} rowSum
     * @param {number[]} colSum
     * @return {number[][]}
     */
    restoreMatrix(rowSum: number[], colSum: number[]): number[][] {
        const m = rowSum.length;
        const n = colSum.length;
        const res: number[][] = Array.from({ length: m }, () => new Array(n).fill(0));
        for (let r = 0; r < m; r++) {
            res[r][0] = rowSum[r];
        }

        for (let c = 0; c < n - 1; c++) {
            let curColSum = 0;
            for (let r = 0; r < m; r++) {
                curColSum += res[r][c];
            }
            let excess = curColSum - colSum[c];
            for (let r = 0; r < m && excess > 0; r++) {
                const shift = Math.min(res[r][c], excess);
                res[r][c] -= shift;
                res[r][c + 1] += shift;
                excess -= shift;
            }
        }

        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(m \cdot n)$
- Space complexity:
    - $O(1)$ extra space.
    - $O(m \cdot n)$ space for the output matrix.

> Where $m$ is the length of `rowSum` and $n$ is the length of `colSum`.

---

## 3. Greedy (Two Pointers)

### Intuition

In the first approach, setting `res[r][c] = min(rowSum[r], colSum[c])` immediately exhausts at least one of `rowSum[r]` or `colSum[c]`. Once a row's remaining sum becomes `0`, every remaining cell in that row must be `0`; likewise, once a column's remaining sum becomes `0`, every remaining cell in that column must be `0`.

Instead of iterating over all $m \cdot n$ cells to place zeros, we can keep two pointers `r = 0` and `c = 0`, assign `min(rowSum[r], colSum[c])` to `res[r][c]`, and immediately advance `r` whenever `rowSum[r] == 0` and `c` whenever `colSum[c] == 0`. Every step advances at least one pointer, so the greedy loop performs at most $m + n$ iterations.

### Algorithm

1. Allocate an $m \times n$ matrix `res` initialized to `0`.
2. Set pointers `r = 0` and `c = 0`.
3. While `r < m` and `c < n`:
    - Compute `val = min(rowSum[r], colSum[c])`.
    - Set `res[r][c] = val`.
    - Subtract `val` from both `rowSum[r]` and `colSum[c]`.
    - If `rowSum[r] == 0`, increment `r`.
    - If `colSum[c] == 0`, increment `c`.
4. Return `res`.

::tabs-start

```python
class Solution:
    def restoreMatrix(self, rowSum: List[int], colSum: List[int]) -> List[List[int]]:
        m, n = len(rowSum), len(colSum)
        res = [[0] * n for _ in range(m)]
        r = c = 0

        while r < m and c < n:
            val = min(rowSum[r], colSum[c])
            res[r][c] = val
            rowSum[r] -= val
            colSum[c] -= val
            if rowSum[r] == 0:
                r += 1
            if colSum[c] == 0:
                c += 1

        return res
```

```java
public class Solution {
    public int[][] restoreMatrix(int[] rowSum, int[] colSum) {
        int m = rowSum.length;
        int n = colSum.length;
        int[][] res = new int[m][n];
        int r = 0, c = 0;

        while (r < m && c < n) {
            int val = Math.min(rowSum[r], colSum[c]);
            res[r][c] = val;
            rowSum[r] -= val;
            colSum[c] -= val;
            if (rowSum[r] == 0) {
                r++;
            }
            if (colSum[c] == 0) {
                c++;
            }
        }

        return res;
    }
}
```

```cpp
class Solution {
public:
    vector<vector<int>> restoreMatrix(vector<int>& rowSum, vector<int>& colSum) {
        int m = rowSum.size();
        int n = colSum.size();
        vector<vector<int>> res(m, vector<int>(n, 0));
        int r = 0, c = 0;

        while (r < m && c < n) {
            int val = min(rowSum[r], colSum[c]);
            res[r][c] = val;
            rowSum[r] -= val;
            colSum[c] -= val;
            if (rowSum[r] == 0) {
                r++;
            }
            if (colSum[c] == 0) {
                c++;
            }
        }

        return res;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[]} rowSum
     * @param {number[]} colSum
     * @return {number[][]}
     */
    restoreMatrix(rowSum, colSum) {
        const m = rowSum.length;
        const n = colSum.length;
        const res = Array.from({ length: m }, () => new Array(n).fill(0));
        let r = 0;
        let c = 0;

        while (r < m && c < n) {
            const val = Math.min(rowSum[r], colSum[c]);
            res[r][c] = val;
            rowSum[r] -= val;
            colSum[c] -= val;
            if (rowSum[r] === 0) {
                r++;
            }
            if (colSum[c] === 0) {
                c++;
            }
        }

        return res;
    }
}
```

```csharp
public class Solution {
    public int[][] RestoreMatrix(int[] rowSum, int[] colSum) {
        int m = rowSum.Length;
        int n = colSum.Length;
        int[][] res = new int[m][];
        for (int i = 0; i < m; i++) {
            res[i] = new int[n];
        }

        int r = 0, c = 0;
        while (r < m && c < n) {
            int val = Math.Min(rowSum[r], colSum[c]);
            res[r][c] = val;
            rowSum[r] -= val;
            colSum[c] -= val;
            if (rowSum[r] == 0) {
                r++;
            }
            if (colSum[c] == 0) {
                c++;
            }
        }

        return res;
    }
}
```

```go
func restoreMatrix(rowSum []int, colSum []int) [][]int {
    m, n := len(rowSum), len(colSum)
    res := make([][]int, m)
    for i := 0; i < m; i++ {
        res[i] = make([]int, n)
    }

    r, c := 0, 0
    for r < m && c < n {
        val := rowSum[r]
        if colSum[c] < val {
            val = colSum[c]
        }
        res[r][c] = val
        rowSum[r] -= val
        colSum[c] -= val
        if rowSum[r] == 0 {
            r++
        }
        if colSum[c] == 0 {
            c++
        }
    }

    return res
}
```

```kotlin
class Solution {
    fun restoreMatrix(rowSum: IntArray, colSum: IntArray): Array<IntArray> {
        val m = rowSum.size
        val n = colSum.size
        val res = Array(m) { IntArray(n) }
        var r = 0
        var c = 0

        while (r < m && c < n) {
            val value = minOf(rowSum[r], colSum[c])
            res[r][c] = value
            rowSum[r] -= value
            colSum[c] -= value
            if (rowSum[r] == 0) {
                r++
            }
            if (colSum[c] == 0) {
                c++
            }
        }

        return res
    }
}
```

```swift
class Solution {
    func restoreMatrix(_ rowSum: [Int], _ colSum: [Int]) -> [[Int]] {
        var rows = rowSum
        var cols = colSum
        let m = rows.count
        let n = cols.count
        var res = Array(repeating: Array(repeating: 0, count: n), count: m)
        var r = 0
        var c = 0

        while r < m && c < n {
            let val = min(rows[r], cols[c])
            res[r][c] = val
            rows[r] -= val
            cols[c] -= val
            if rows[r] == 0 {
                r += 1
            }
            if cols[c] == 0 {
                c += 1
            }
        }

        return res
    }
}
```

```rust
impl Solution {
    pub fn restore_matrix(mut row_sum: Vec<i32>, mut col_sum: Vec<i32>) -> Vec<Vec<i32>> {
        let m = row_sum.len();
        let n = col_sum.len();
        let mut res = vec![vec![0; n]; m];
        let (mut r, mut c) = (0, 0);

        while r < m && c < n {
            let val = row_sum[r].min(col_sum[c]);
            res[r][c] = val;
            row_sum[r] -= val;
            col_sum[c] -= val;
            if row_sum[r] == 0 {
                r += 1;
            }
            if col_sum[c] == 0 {
                c += 1;
            }
        }

        res
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[]} rowSum
     * @param {number[]} colSum
     * @return {number[][]}
     */
    restoreMatrix(rowSum: number[], colSum: number[]): number[][] {
        const m = rowSum.length;
        const n = colSum.length;
        const res: number[][] = Array.from({ length: m }, () => new Array(n).fill(0));
        let r = 0;
        let c = 0;

        while (r < m && c < n) {
            const val = Math.min(rowSum[r], colSum[c]);
            res[r][c] = val;
            rowSum[r] -= val;
            colSum[c] -= val;
            if (rowSum[r] === 0) {
                r++;
            }
            if (colSum[c] === 0) {
                c++;
            }
        }

        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(m \cdot n)$ to allocate and zero-initialize the output matrix, with only $O(m + n)$ greedy updates
- Space complexity:
    - $O(1)$ extra space (or $O(m + n)$ in languages that copy immutable parameters such as Swift).
    - $O(m \cdot n)$ space for the output matrix.

> Where $m$ is the length of `rowSum` and $n$ is the length of `colSum`.

---

## Common Pitfalls

### 32-Bit Integer Overflow When Summing a Column

In the column-by-column shifting approach, each `rowSum[r]` can be up to $10^8$ across $m = 500$ rows, so `curColSum` can reach $5 \times 10^{10}$, which overflows a signed 32-bit integer. Always accumulate `curColSum` and `excess` in a 64-bit integer type (`long`, `long long`, `int64`, or `i64`).

### Advancing Only One Pointer When Both Sums Hit Zero Together

In the two-pointer approach, using `if / else if` instead of two independent `if` statements still works, but advancing both `r` and `c` when `rowSum[r] == 0` and `colSum[c] == 0` avoids unnecessary zero-value iterations and cleanly handles rows or columns whose target sum is `0`.
