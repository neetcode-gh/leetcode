## Prerequisites

Before attempting this problem, you should be comfortable with:

- **2D Arrays (Matrices)** - Iterating over rows and columns of a binary grid
- **Combinatorics** - Counting pairs from $k$ elements using $\binom{k}{2} = \frac{k(k - 1)}{2}$
- **Hash Maps / 2D Counting Arrays** - Tracking frequencies of column pairs across rows
- **Square-Root Decomposition (Heavy-Light Split)** - Balancing two complementary strategies by splitting rows at a $\sqrt{N}$ threshold

---

## 1. Row-Pair Counting

### Intuition

An axis-aligned rectangle is uniquely determined by two distinct rows `r1` and `r2` and two distinct columns `c1` and `c2` such that all four corner cells equal `1`. If we fix a pair of rows `(r1, r2)` and find that they share `count` columns where both rows contain a `1`, then any choice of two of those columns forms a valid corner rectangle.

That gives $\binom{\text{count}}{2} = \frac{\text{count} \cdot (\text{count} - 1)}{2}$ rectangles for the pair `(r1, r2)`. To avoid scanning all $n$ columns when rows are sparse, we first record the column indices of `1`s in each row and only check columns where `r2` has a `1` against `grid[r1]`.

### Algorithm

1. For each row `r` in `grid`, collect the list `ones[r]` of column indices where `grid[r][c] == 1`.
2. Iterate over every pair of rows `(r1, r2)` with `r1 < r2`:
    - Skip any row that has fewer than two `1`s, since it cannot form two corners.
    - Count how many columns `c` in `ones[r2]` also satisfy `grid[r1][c] == 1`.
    - Add `count * (count - 1) / 2` to the total result.
3. Return the accumulated count.

::tabs-start

```python
class Solution:
    def countCornerRectangles(self, grid: List[List[int]]) -> int:
        m, n = len(grid), len(grid[0])
        ones = [[c for c in range(n) if grid[r][c] == 1] for r in range(m)]
        res = 0

        for r1 in range(m):
            if len(ones[r1]) < 2:
                continue
            row1 = grid[r1]
            for r2 in range(r1 + 1, m):
                if len(ones[r2]) < 2:
                    continue
                count = 0
                for c in ones[r2]:
                    if row1[c] == 1:
                        count += 1
                res += count * (count - 1) // 2

        return res
```

```java
public class Solution {
    public int countCornerRectangles(int[][] grid) {
        int m = grid.length, n = grid[0].length;
        List<List<Integer>> ones = new ArrayList<>();
        for (int r = 0; r < m; r++) {
            List<Integer> cols = new ArrayList<>();
            for (int c = 0; c < n; c++) {
                if (grid[r][c] == 1) {
                    cols.add(c);
                }
            }
            ones.add(cols);
        }

        int res = 0;
        for (int r1 = 0; r1 < m; r1++) {
            if (ones.get(r1).size() < 2) continue;
            int[] row1 = grid[r1];
            for (int r2 = r1 + 1; r2 < m; r2++) {
                List<Integer> cols2 = ones.get(r2);
                if (cols2.size() < 2) continue;
                int count = 0;
                for (int c : cols2) {
                    if (row1[c] == 1) {
                        count++;
                    }
                }
                res += count * (count - 1) / 2;
            }
        }
        return res;
    }
}
```

```cpp
class Solution {
public:
    int countCornerRectangles(vector<vector<int>>& grid) {
        int m = grid.size(), n = grid[0].size();
        vector<vector<int>> ones(m);
        for (int r = 0; r < m; r++) {
            for (int c = 0; c < n; c++) {
                if (grid[r][c] == 1) {
                    ones[r].push_back(c);
                }
            }
        }

        int res = 0;
        for (int r1 = 0; r1 < m; r1++) {
            if (ones[r1].size() < 2) continue;
            const auto& row1 = grid[r1];
            for (int r2 = r1 + 1; r2 < m; r2++) {
                if (ones[r2].size() < 2) continue;
                int count = 0;
                for (int c : ones[r2]) {
                    if (row1[c] == 1) {
                        count++;
                    }
                }
                res += count * (count - 1) / 2;
            }
        }
        return res;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[][]} grid
     * @return {number}
     */
    countCornerRectangles(grid) {
        const m = grid.length;
        const n = grid[0].length;
        const ones = Array.from({ length: m }, () => []);

        for (let r = 0; r < m; r++) {
            for (let c = 0; c < n; c++) {
                if (grid[r][c] === 1) {
                    ones[r].push(c);
                }
            }
        }

        let res = 0;
        for (let r1 = 0; r1 < m; r1++) {
            if (ones[r1].length < 2) continue;
            const row1 = grid[r1];
            for (let r2 = r1 + 1; r2 < m; r2++) {
                const cols2 = ones[r2];
                if (cols2.length < 2) continue;
                let count = 0;
                for (const c of cols2) {
                    if (row1[c] === 1) {
                        count++;
                    }
                }
                res += (count * (count - 1)) / 2;
            }
        }
        return res;
    }
}
```

```csharp
public class Solution {
    public int CountCornerRectangles(int[][] grid) {
        int m = grid.Length, n = grid[0].Length;
        var ones = new List<int>[m];
        for (int r = 0; r < m; r++) {
            ones[r] = new List<int>();
            for (int c = 0; c < n; c++) {
                if (grid[r][c] == 1) {
                    ones[r].Add(c);
                }
            }
        }

        int res = 0;
        for (int r1 = 0; r1 < m; r1++) {
            if (ones[r1].Count < 2) continue;
            int[] row1 = grid[r1];
            for (int r2 = r1 + 1; r2 < m; r2++) {
                if (ones[r2].Count < 2) continue;
                int count = 0;
                foreach (int c in ones[r2]) {
                    if (row1[c] == 1) {
                        count++;
                    }
                }
                res += count * (count - 1) / 2;
            }
        }
        return res;
    }
}
```

```go
func countCornerRectangles(grid [][]int) int {
    m, n := len(grid), len(grid[0])
    ones := make([][]int, m)
    for r := 0; r < m; r++ {
        for c := 0; c < n; c++ {
            if grid[r][c] == 1 {
                ones[r] = append(ones[r], c)
            }
        }
    }

    res := 0
    for r1 := 0; r1 < m; r1++ {
        if len(ones[r1]) < 2 {
            continue
        }
        row1 := grid[r1]
        for r2 := r1 + 1; r2 < m; r2++ {
            if len(ones[r2]) < 2 {
                continue
            }
            count := 0
            for _, c := range ones[r2] {
                if row1[c] == 1 {
                    count++
                }
            }
            res += count * (count - 1) / 2
        }
    }
    return res
}
```

```kotlin
class Solution {
    fun countCornerRectangles(grid: Array<IntArray>): Int {
        val m = grid.size
        val n = grid[0].size
        val ones = Array(m) { mutableListOf<Int>() }
        for (r in 0 until m) {
            for (c in 0 until n) {
                if (grid[r][c] == 1) {
                    ones[r].add(c)
                }
            }
        }

        var res = 0
        for (r1 in 0 until m) {
            if (ones[r1].size < 2) continue
            val row1 = grid[r1]
            for (r2 in r1 + 1 until m) {
                if (ones[r2].size < 2) continue
                var count = 0
                for (c in ones[r2]) {
                    if (row1[c] == 1) {
                        count++
                    }
                }
                res += count * (count - 1) / 2
            }
        }
        return res
    }
}
```

```swift
class Solution {
    func countCornerRectangles(_ grid: [[Int]]) -> Int {
        let m = grid.count
        let n = grid[0].count
        var ones = Array(repeating: [Int](), count: m)
        for r in 0..<m {
            for c in 0..<n where grid[r][c] == 1 {
                ones[r].append(c)
            }
        }

        var res = 0
        for r1 in 0..<m {
            if ones[r1].count < 2 { continue }
            let row1 = grid[r1]
            for r2 in (r1 + 1)..<m {
                if ones[r2].count < 2 { continue }
                var count = 0
                for c in ones[r2] where row1[c] == 1 {
                    count += 1
                }
                res += count * (count - 1) / 2
            }
        }
        return res
    }
}
```

```rust
impl Solution {
    pub fn count_corner_rectangles(grid: Vec<Vec<i32>>) -> i32 {
        let m = grid.len();
        let n = grid[0].len();
        let mut ones: Vec<Vec<usize>> = Vec::with_capacity(m);
        for r in 0..m {
            let mut cols = Vec::new();
            for c in 0..n {
                if grid[r][c] == 1 {
                    cols.push(c);
                }
            }
            ones.push(cols);
        }

        let mut res = 0;
        for r1 in 0..m {
            if ones[r1].len() < 2 {
                continue;
            }
            for r2 in (r1 + 1)..m {
                if ones[r2].len() < 2 {
                    continue;
                }
                let mut count = 0;
                for &c in &ones[r2] {
                    if grid[r1][c] == 1 {
                        count += 1;
                    }
                }
                res += count * (count - 1) / 2;
            }
        }
        res
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[][]} grid
     * @return {number}
     */
    countCornerRectangles(grid: number[][]): number {
        const m = grid.length;
        const n = grid[0].length;
        const ones: number[][] = Array.from({ length: m }, () => []);

        for (let r = 0; r < m; r++) {
            for (let c = 0; c < n; c++) {
                if (grid[r][c] === 1) {
                    ones[r].push(c);
                }
            }
        }

        let res = 0;
        for (let r1 = 0; r1 < m; r1++) {
            if (ones[r1].length < 2) continue;
            const row1 = grid[r1];
            for (let r2 = r1 + 1; r2 < m; r2++) {
                const cols2 = ones[r2];
                if (cols2.length < 2) continue;
                let count = 0;
                for (const c of cols2) {
                    if (row1[c] === 1) {
                        count++;
                    }
                }
                res += (count * (count - 1)) / 2;
            }
        }
        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(m \cdot n + m \cdot N)$
- Space complexity: $O(m + N)$

> Where $m$ is the number of rows, $n$ is the number of columns, and $N$ is the total number of `1`s in `grid`. In the worst case where the grid is dense ($N = O(m \cdot n)$), the time complexity is $O(m^2 \cdot n)$.

---

## 2. Column-Pair Counting

### Intuition

Instead of fixing pairs of rows and scanning columns, we can process the grid row by row and track pairs of columns `(c1, c2)` that have `1`s in the same row.

Whenever the current row has `1`s at columns `c1` and `c2` (`c1 < c2`), every previous row that also had `1`s at `(c1, c2)` completes a new corner rectangle with the current row. Maintaining a `seen` table of size $n \times n$ lets us add `seen[c1][c2]` to our answer and then increment `seen[c1][c2]` in $O(1)$ time.

### Algorithm

1. Allocate a 2D array (or flattened array of length $n^2$) `seen` initialized to `0`, where `seen[c1][c2]` records how many previous rows had `1`s at both columns `c1` and `c2`.
2. For each row in `grid`:
    - Collect the indices of columns containing `1` (or loop directly over pairs `c1 < c2` where `row[c1] == 1` and `row[c2] == 1`).
    - For every pair `(c1, c2)` with `c1 < c2`, add `seen[c1][c2]` to `res` and increment `seen[c1][c2]`.
3. Return `res`.

::tabs-start

```python
class Solution:
    def countCornerRectangles(self, grid: List[List[int]]) -> int:
        n = len(grid[0])
        seen = [0] * (n * n)
        res = 0

        for row in grid:
            ones = [c for c in range(n) if row[c] == 1]
            for i in range(len(ones)):
                base = ones[i] * n
                for j in range(i + 1, len(ones)):
                    idx = base + ones[j]
                    res += seen[idx]
                    seen[idx] += 1

        return res
```

```java
public class Solution {
    public int countCornerRectangles(int[][] grid) {
        int n = grid[0].length;
        int[][] seen = new int[n][n];
        int res = 0;

        for (int[] row : grid) {
            for (int c1 = 0; c1 < n; c1++) {
                if (row[c1] == 1) {
                    for (int c2 = c1 + 1; c2 < n; c2++) {
                        if (row[c2] == 1) {
                            res += seen[c1][c2];
                            seen[c1][c2]++;
                        }
                    }
                }
            }
        }
        return res;
    }
}
```

```cpp
class Solution {
public:
    int countCornerRectangles(vector<vector<int>>& grid) {
        int n = grid[0].size();
        vector<vector<int>> seen(n, vector<int>(n, 0));
        int res = 0;

        for (const auto& row : grid) {
            for (int c1 = 0; c1 < n; c1++) {
                if (row[c1] == 1) {
                    for (int c2 = c1 + 1; c2 < n; c2++) {
                        if (row[c2] == 1) {
                            res += seen[c1][c2];
                            seen[c1][c2]++;
                        }
                    }
                }
            }
        }
        return res;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[][]} grid
     * @return {number}
     */
    countCornerRectangles(grid) {
        const n = grid[0].length;
        const seen = new Int32Array(n * n);
        let res = 0;

        for (const row of grid) {
            for (let c1 = 0; c1 < n; c1++) {
                if (row[c1] === 1) {
                    const base = c1 * n;
                    for (let c2 = c1 + 1; c2 < n; c2++) {
                        if (row[c2] === 1) {
                            res += seen[base + c2];
                            seen[base + c2]++;
                        }
                    }
                }
            }
        }
        return res;
    }
}
```

```csharp
public class Solution {
    public int CountCornerRectangles(int[][] grid) {
        int n = grid[0].Length;
        int[,] seen = new int[n, n];
        int res = 0;

        foreach (int[] row in grid) {
            for (int c1 = 0; c1 < n; c1++) {
                if (row[c1] == 1) {
                    for (int c2 = c1 + 1; c2 < n; c2++) {
                        if (row[c2] == 1) {
                            res += seen[c1, c2];
                            seen[c1, c2]++;
                        }
                    }
                }
            }
        }
        return res;
    }
}
```

```go
func countCornerRectangles(grid [][]int) int {
    n := len(grid[0])
    seen := make([]int, n*n)
    res := 0

    for _, row := range grid {
        for c1 := 0; c1 < n; c1++ {
            if row[c1] == 1 {
                base := c1 * n
                for c2 := c1 + 1; c2 < n; c2++ {
                    if row[c2] == 1 {
                        res += seen[base+c2]
                        seen[base+c2]++
                    }
                }
            }
        }
    }
    return res
}
```

```kotlin
class Solution {
    fun countCornerRectangles(grid: Array<IntArray>): Int {
        val n = grid[0].size
        val seen = Array(n) { IntArray(n) }
        var res = 0

        for (row in grid) {
            for (c1 in 0 until n) {
                if (row[c1] == 1) {
                    for (c2 in c1 + 1 until n) {
                        if (row[c2] == 1) {
                            res += seen[c1][c2]
                            seen[c1][c2]++
                        }
                    }
                }
            }
        }
        return res
    }
}
```

```swift
class Solution {
    func countCornerRectangles(_ grid: [[Int]]) -> Int {
        let n = grid[0].count
        var seen = Array(repeating: 0, count: n * n)
        var res = 0

        for row in grid {
            for c1 in 0..<n where row[c1] == 1 {
                let base = c1 * n
                for c2 in (c1 + 1)..<n where row[c2] == 1 {
                    res += seen[base + c2]
                    seen[base + c2] += 1
                }
            }
        }
        return res
    }
}
```

```rust
impl Solution {
    pub fn count_corner_rectangles(grid: Vec<Vec<i32>>) -> i32 {
        let n = grid[0].len();
        let mut seen = vec![0; n * n];
        let mut res = 0;

        for row in &grid {
            for c1 in 0..n {
                if row[c1] == 1 {
                    let base = c1 * n;
                    for c2 in (c1 + 1)..n {
                        if row[c2] == 1 {
                            res += seen[base + c2];
                            seen[base + c2] += 1;
                        }
                    }
                }
            }
        }
        res
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[][]} grid
     * @return {number}
     */
    countCornerRectangles(grid: number[][]): number {
        const n = grid[0].length;
        const seen = new Int32Array(n * n);
        let res = 0;

        for (const row of grid) {
            for (let c1 = 0; c1 < n; c1++) {
                if (row[c1] === 1) {
                    const base = c1 * n;
                    for (let c2 = c1 + 1; c2 < n; c2++) {
                        if (row[c2] === 1) {
                            res += seen[base + c2];
                            seen[base + c2]++;
                        }
                    }
                }
            }
        }
        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(m \cdot n + \sum_{r=0}^{m-1} k_r^2)$
- Space complexity: $O(n^2)$

> Where $m$ is the number of rows, $n$ is the number of columns, and $k_r$ is the number of `1`s in row $r$. In the worst case, this is $O(m \cdot n^2)$ (and $O(N \cdot n)$ given $N$ total `1`s).

---

## 3. Heavy and Light Rows (Square-Root Decomposition)

### Intuition

Notice the trade-off between the first two approaches:
- **Row-pair counting** is fast when there are few rows to test, costing $O(N)$ per chosen row.
- **Column-pair counting** is fast when each row has few `1`s, costing $O(k_r^2)$ for a row with $k_r$ ones.

Let $N$ be the total number of `1`s in rows that have at least two `1`s, and set a threshold $T = \lfloor\sqrt{N}\rfloor$. Classify a row as **heavy** if it has at least $T$ ones, and **light** otherwise. There can be at most $N / T \approx \sqrt{N}$ heavy rows, so comparing every heavy row against all later heavy rows and all light rows takes $O(N\sqrt{N})$ total time. Meanwhile, for the light rows, each has $k_r < \sqrt{N}$ ones, so enumerating column pairs across all light rows takes $\sum k_r^2 \le \sqrt{N} \sum k_r = O(N\sqrt{N})$ total time. Combining both gives a guaranteed $O(m \cdot n + N\sqrt{N})$ bound regardless of how the `1`s are distributed.

### Algorithm

1. Scan `grid` to collect `ones` for every row containing at least two `1`s, and sum their sizes into `totalOnes`. If `totalOnes == 0`, return `0`.
2. Compute the integer square root `threshold` of `totalOnes` (with `threshold >= 1`) and split the collected rows into `heavy` (`len(cols) >= threshold`) and `light` (`len(cols) < threshold`).
3. For each heavy row `i`:
    - Compare it with every heavy row `j > i` and with every light row by counting how many columns in the other row also have `1` in `grid[r1]`. Add `count * (count - 1) / 2` to `res`.
4. Count rectangles formed by two light rows using column-pair counting with a `seen` array of size $n^2$ over `light` only.
5. Return `res`.

::tabs-start

```python
class Solution:
    def countCornerRectangles(self, grid: List[List[int]]) -> int:
        m, n = len(grid), len(grid[0])
        rows = []
        total_ones = 0
        for r in range(m):
            cols = [c for c in range(n) if grid[r][c] == 1]
            if len(cols) >= 2:
                rows.append((r, cols))
                total_ones += len(cols)

        if total_ones == 0:
            return 0

        threshold = max(1, int(total_ones ** 0.5))
        heavy = []
        light = []
        for r, cols in rows:
            if len(cols) >= threshold:
                heavy.append((r, cols))
            else:
                light.append((r, cols))

        res = 0
        for i in range(len(heavy)):
            row1 = grid[heavy[i][0]]
            for j in range(i + 1, len(heavy)):
                count = 0
                for c in heavy[j][1]:
                    if row1[c] == 1:
                        count += 1
                res += count * (count - 1) // 2
            for _, cols in light:
                count = 0
                for c in cols:
                    if row1[c] == 1:
                        count += 1
                res += count * (count - 1) // 2

        seen = [0] * (n * n)
        for _, cols in light:
            for i in range(len(cols)):
                base = cols[i] * n
                for j in range(i + 1, len(cols)):
                    idx = base + cols[j]
                    res += seen[idx]
                    seen[idx] += 1

        return res
```

```java
public class Solution {
    public int countCornerRectangles(int[][] grid) {
        int m = grid.length, n = grid[0].length;
        List<Integer> rowIds = new ArrayList<>();
        List<int[]> rowCols = new ArrayList<>();
        int totalOnes = 0;

        for (int r = 0; r < m; r++) {
            int cnt = 0;
            for (int c = 0; c < n; c++) {
                if (grid[r][c] == 1) cnt++;
            }
            if (cnt >= 2) {
                int[] cols = new int[cnt];
                int idx = 0;
                for (int c = 0; c < n; c++) {
                    if (grid[r][c] == 1) cols[idx++] = c;
                }
                rowIds.add(r);
                rowCols.add(cols);
                totalOnes += cnt;
            }
        }

        if (totalOnes == 0) return 0;

        int threshold = Math.max(1, (int) Math.sqrt(totalOnes));
        List<Integer> heavyIdx = new ArrayList<>();
        List<Integer> lightIdx = new ArrayList<>();
        for (int i = 0; i < rowIds.size(); i++) {
            if (rowCols.get(i).length >= threshold) {
                heavyIdx.add(i);
            } else {
                lightIdx.add(i);
            }
        }

        int res = 0;
        for (int i = 0; i < heavyIdx.size(); i++) {
            int[] row1 = grid[rowIds.get(heavyIdx.get(i))];
            for (int j = i + 1; j < heavyIdx.size(); j++) {
                int count = 0;
                for (int c : rowCols.get(heavyIdx.get(j))) {
                    if (row1[c] == 1) count++;
                }
                res += count * (count - 1) / 2;
            }
            for (int li : lightIdx) {
                int count = 0;
                for (int c : rowCols.get(li)) {
                    if (row1[c] == 1) count++;
                }
                res += count * (count - 1) / 2;
            }
        }

        int[] seen = new int[n * n];
        for (int li : lightIdx) {
            int[] cols = rowCols.get(li);
            for (int i = 0; i < cols.length; i++) {
                int base = cols[i] * n;
                for (int j = i + 1; j < cols.length; j++) {
                    int key = base + cols[j];
                    res += seen[key];
                    seen[key]++;
                }
            }
        }
        return res;
    }
}
```

```cpp
class Solution {
public:
    int countCornerRectangles(vector<vector<int>>& grid) {
        int m = grid.size(), n = grid[0].size();
        vector<int> rowIds;
        vector<vector<int>> rowCols;
        int totalOnes = 0;

        for (int r = 0; r < m; r++) {
            vector<int> cols;
            for (int c = 0; c < n; c++) {
                if (grid[r][c] == 1) cols.push_back(c);
            }
            if (cols.size() >= 2) {
                rowIds.push_back(r);
                totalOnes += cols.size();
                rowCols.push_back(move(cols));
            }
        }

        if (totalOnes == 0) return 0;

        int threshold = max(1, (int)sqrt(totalOnes));
        vector<int> heavyIdx, lightIdx;
        for (int i = 0; i < (int)rowIds.size(); i++) {
            if ((int)rowCols[i].size() >= threshold) {
                heavyIdx.push_back(i);
            } else {
                lightIdx.push_back(i);
            }
        }

        int res = 0;
        for (int i = 0; i < (int)heavyIdx.size(); i++) {
            const auto& row1 = grid[rowIds[heavyIdx[i]]];
            for (int j = i + 1; j < (int)heavyIdx.size(); j++) {
                int count = 0;
                for (int c : rowCols[heavyIdx[j]]) {
                    if (row1[c] == 1) count++;
                }
                res += count * (count - 1) / 2;
            }
            for (int li : lightIdx) {
                int count = 0;
                for (int c : rowCols[li]) {
                    if (row1[c] == 1) count++;
                }
                res += count * (count - 1) / 2;
            }
        }

        vector<int> seen(n * n, 0);
        for (int li : lightIdx) {
            const auto& cols = rowCols[li];
            for (int i = 0; i < (int)cols.size(); i++) {
                int base = cols[i] * n;
                for (int j = i + 1; j < (int)cols.size(); j++) {
                    int key = base + cols[j];
                    res += seen[key];
                    seen[key]++;
                }
            }
        }
        return res;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[][]} grid
     * @return {number}
     */
    countCornerRectangles(grid) {
        const m = grid.length;
        const n = grid[0].length;
        const rows = [];
        let totalOnes = 0;

        for (let r = 0; r < m; r++) {
            const cols = [];
            for (let c = 0; c < n; c++) {
                if (grid[r][c] === 1) cols.push(c);
            }
            if (cols.length >= 2) {
                rows.push([r, cols]);
                totalOnes += cols.length;
            }
        }

        if (totalOnes === 0) return 0;

        const threshold = Math.max(1, Math.floor(Math.sqrt(totalOnes)));
        const heavy = [];
        const light = [];
        for (const item of rows) {
            if (item[1].length >= threshold) {
                heavy.push(item);
            } else {
                light.push(item);
            }
        }

        let res = 0;
        for (let i = 0; i < heavy.length; i++) {
            const row1 = grid[heavy[i][0]];
            for (let j = i + 1; j < heavy.length; j++) {
                let count = 0;
                for (const c of heavy[j][1]) {
                    if (row1[c] === 1) count++;
                }
                res += (count * (count - 1)) / 2;
            }
            for (const [, cols] of light) {
                let count = 0;
                for (const c of cols) {
                    if (row1[c] === 1) count++;
                }
                res += (count * (count - 1)) / 2;
            }
        }

        const seen = new Int32Array(n * n);
        for (const [, cols] of light) {
            for (let i = 0; i < cols.length; i++) {
                const base = cols[i] * n;
                for (let j = i + 1; j < cols.length; j++) {
                    const key = base + cols[j];
                    res += seen[key];
                    seen[key]++;
                }
            }
        }
        return res;
    }
}
```

```csharp
public class Solution {
    public int CountCornerRectangles(int[][] grid) {
        int m = grid.Length, n = grid[0].Length;
        var rowIds = new List<int>();
        var rowCols = new List<int[]>();
        int totalOnes = 0;

        for (int r = 0; r < m; r++) {
            var cols = new List<int>();
            for (int c = 0; c < n; c++) {
                if (grid[r][c] == 1) cols.Add(c);
            }
            if (cols.Count >= 2) {
                rowIds.Add(r);
                rowCols.Add(cols.ToArray());
                totalOnes += cols.Count;
            }
        }

        if (totalOnes == 0) return 0;

        int threshold = Math.Max(1, (int)Math.Sqrt(totalOnes));
        var heavyIdx = new List<int>();
        var lightIdx = new List<int>();
        for (int i = 0; i < rowIds.Count; i++) {
            if (rowCols[i].Length >= threshold) {
                heavyIdx.Add(i);
            } else {
                lightIdx.Add(i);
            }
        }

        int res = 0;
        for (int i = 0; i < heavyIdx.Count; i++) {
            int[] row1 = grid[rowIds[heavyIdx[i]]];
            for (int j = i + 1; j < heavyIdx.Count; j++) {
                int count = 0;
                foreach (int c in rowCols[heavyIdx[j]]) {
                    if (row1[c] == 1) count++;
                }
                res += count * (count - 1) / 2;
            }
            foreach (int li in lightIdx) {
                int count = 0;
                foreach (int c in rowCols[li]) {
                    if (row1[c] == 1) count++;
                }
                res += count * (count - 1) / 2;
            }
        }

        int[] seen = new int[n * n];
        foreach (int li in lightIdx) {
            int[] cols = rowCols[li];
            for (int i = 0; i < cols.Length; i++) {
                int baseIdx = cols[i] * n;
                for (int j = i + 1; j < cols.Length; j++) {
                    int key = baseIdx + cols[j];
                    res += seen[key];
                    seen[key]++;
                }
            }
        }
        return res;
    }
}
```

```go
func countCornerRectangles(grid [][]int) int {
    m, n := len(grid), len(grid[0])
    var rowIds []int
    var rowCols [][]int
    totalOnes := 0

    for r := 0; r < m; r++ {
        var cols []int
        for c := 0; c < n; c++ {
            if grid[r][c] == 1 {
                cols = append(cols, c)
            }
        }
        if len(cols) >= 2 {
            rowIds = append(rowIds, r)
            rowCols = append(rowCols, cols)
            totalOnes += len(cols)
        }
    }

    if totalOnes == 0 {
        return 0
    }

    threshold := 1
    for (threshold+1)*(threshold+1) <= totalOnes {
        threshold++
    }

    var heavyIdx, lightIdx []int
    for i := range rowIds {
        if len(rowCols[i]) >= threshold {
            heavyIdx = append(heavyIdx, i)
        } else {
            lightIdx = append(lightIdx, i)
        }
    }

    res := 0
    for i := 0; i < len(heavyIdx); i++ {
        row1 := grid[rowIds[heavyIdx[i]]]
        for j := i + 1; j < len(heavyIdx); j++ {
            count := 0
            for _, c := range rowCols[heavyIdx[j]] {
                if row1[c] == 1 {
                    count++
                }
            }
            res += count * (count - 1) / 2
        }
        for _, li := range lightIdx {
            count := 0
            for _, c := range rowCols[li] {
                if row1[c] == 1 {
                    count++
                }
            }
            res += count * (count - 1) / 2
        }
    }

    seen := make([]int, n*n)
    for _, li := range lightIdx {
        cols := rowCols[li]
        for i := 0; i < len(cols); i++ {
            base := cols[i] * n
            for j := i + 1; j < len(cols); j++ {
                key := base + cols[j]
                res += seen[key]
                seen[key]++
            }
        }
    }
    return res
}
```

```kotlin
class Solution {
    fun countCornerRectangles(grid: Array<IntArray>): Int {
        val m = grid.size
        val n = grid[0].size
        val rowIds = mutableListOf<Int>()
        val rowCols = mutableListOf<IntArray>()
        var totalOnes = 0

        for (r in 0 until m) {
            val cols = mutableListOf<Int>()
            for (c in 0 until n) {
                if (grid[r][c] == 1) cols.add(c)
            }
            if (cols.size >= 2) {
                rowIds.add(r)
                rowCols.add(cols.toIntArray())
                totalOnes += cols.size
            }
        }

        if (totalOnes == 0) return 0

        var threshold = 1
        while ((threshold + 1) * (threshold + 1) <= totalOnes) {
            threshold++
        }

        val heavyIdx = mutableListOf<Int>()
        val lightIdx = mutableListOf<Int>()
        for (i in rowIds.indices) {
            if (rowCols[i].size >= threshold) {
                heavyIdx.add(i)
            } else {
                lightIdx.add(i)
            }
        }

        var res = 0
        for (i in heavyIdx.indices) {
            val row1 = grid[rowIds[heavyIdx[i]]]
            for (j in i + 1 until heavyIdx.size) {
                var count = 0
                for (c in rowCols[heavyIdx[j]]) {
                    if (row1[c] == 1) count++
                }
                res += count * (count - 1) / 2
            }
            for (li in lightIdx) {
                var count = 0
                for (c in rowCols[li]) {
                    if (row1[c] == 1) count++
                }
                res += count * (count - 1) / 2
            }
        }

        val seen = IntArray(n * n)
        for (li in lightIdx) {
            val cols = rowCols[li]
            for (i in cols.indices) {
                val base = cols[i] * n
                for (j in i + 1 until cols.size) {
                    val key = base + cols[j]
                    res += seen[key]
                    seen[key]++
                }
            }
        }
        return res
    }
}
```

```swift
class Solution {
    func countCornerRectangles(_ grid: [[Int]]) -> Int {
        let m = grid.count
        let n = grid[0].count
        var rowIds = [Int]()
        var rowCols = [[Int]]()
        var totalOnes = 0

        for r in 0..<m {
            var cols = [Int]()
            for c in 0..<n where grid[r][c] == 1 {
                cols.append(c)
            }
            if cols.count >= 2 {
                rowIds.append(r)
                rowCols.append(cols)
                totalOnes += cols.count
            }
        }

        if totalOnes == 0 { return 0 }

        var threshold = 1
        while (threshold + 1) * (threshold + 1) <= totalOnes {
            threshold += 1
        }

        var heavyIdx = [Int]()
        var lightIdx = [Int]()
        for i in 0..<rowIds.count {
            if rowCols[i].count >= threshold {
                heavyIdx.append(i)
            } else {
                lightIdx.append(i)
            }
        }

        var res = 0
        for i in 0..<heavyIdx.count {
            let row1 = grid[rowIds[heavyIdx[i]]]
            for j in (i + 1)..<heavyIdx.count {
                var count = 0
                for c in rowCols[heavyIdx[j]] where row1[c] == 1 {
                    count += 1
                }
                res += count * (count - 1) / 2
            }
            for li in lightIdx {
                var count = 0
                for c in rowCols[li] where row1[c] == 1 {
                    count += 1
                }
                res += count * (count - 1) / 2
            }
        }

        var seen = Array(repeating: 0, count: n * n)
        for li in lightIdx {
            let cols = rowCols[li]
            for i in 0..<cols.count {
                let base = cols[i] * n
                for j in (i + 1)..<cols.count {
                    let key = base + cols[j]
                    res += seen[key]
                    seen[key] += 1
                }
            }
        }
        return res
    }
}
```

```rust
impl Solution {
    pub fn count_corner_rectangles(grid: Vec<Vec<i32>>) -> i32 {
        let m = grid.len();
        let n = grid[0].len();
        let mut row_ids = Vec::new();
        let mut row_cols: Vec<Vec<usize>> = Vec::new();
        let mut total_ones = 0usize;

        for r in 0..m {
            let mut cols = Vec::new();
            for c in 0..n {
                if grid[r][c] == 1 {
                    cols.push(c);
                }
            }
            if cols.len() >= 2 {
                total_ones += cols.len();
                row_ids.push(r);
                row_cols.push(cols);
            }
        }

        if total_ones == 0 {
            return 0;
        }

        let mut threshold = 1usize;
        while (threshold + 1) * (threshold + 1) <= total_ones {
            threshold += 1;
        }

        let mut heavy_idx = Vec::new();
        let mut light_idx = Vec::new();
        for i in 0..row_ids.len() {
            if row_cols[i].len() >= threshold {
                heavy_idx.push(i);
            } else {
                light_idx.push(i);
            }
        }

        let mut res = 0i32;
        for i in 0..heavy_idx.len() {
            let row1 = &grid[row_ids[heavy_idx[i]]];
            for j in (i + 1)..heavy_idx.len() {
                let mut count = 0i32;
                for &c in &row_cols[heavy_idx[j]] {
                    if row1[c] == 1 {
                        count += 1;
                    }
                }
                res += count * (count - 1) / 2;
            }
            for &li in &light_idx {
                let mut count = 0i32;
                for &c in &row_cols[li] {
                    if row1[c] == 1 {
                        count += 1;
                    }
                }
                res += count * (count - 1) / 2;
            }
        }

        let mut seen = vec![0i32; n * n];
        for &li in &light_idx {
            let cols = &row_cols[li];
            for i in 0..cols.len() {
                let base = cols[i] * n;
                for j in (i + 1)..cols.len() {
                    let key = base + cols[j];
                    res += seen[key];
                    seen[key] += 1;
                }
            }
        }
        res
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[][]} grid
     * @return {number}
     */
    countCornerRectangles(grid: number[][]): number {
        const m = grid.length;
        const n = grid[0].length;
        const rows: [number, number[]][] = [];
        let totalOnes = 0;

        for (let r = 0; r < m; r++) {
            const cols: number[] = [];
            for (let c = 0; c < n; c++) {
                if (grid[r][c] === 1) cols.push(c);
            }
            if (cols.length >= 2) {
                rows.push([r, cols]);
                totalOnes += cols.length;
            }
        }

        if (totalOnes === 0) return 0;

        const threshold = Math.max(1, Math.floor(Math.sqrt(totalOnes)));
        const heavy: [number, number[]][] = [];
        const light: [number, number[]][] = [];
        for (const item of rows) {
            if (item[1].length >= threshold) {
                heavy.push(item);
            } else {
                light.push(item);
            }
        }

        let res = 0;
        for (let i = 0; i < heavy.length; i++) {
            const row1 = grid[heavy[i][0]];
            for (let j = i + 1; j < heavy.length; j++) {
                let count = 0;
                for (const c of heavy[j][1]) {
                    if (row1[c] === 1) count++;
                }
                res += (count * (count - 1)) / 2;
            }
            for (const [, cols] of light) {
                let count = 0;
                for (const c of cols) {
                    if (row1[c] === 1) count++;
                }
                res += (count * (count - 1)) / 2;
            }
        }

        const seen = new Int32Array(n * n);
        for (const [, cols] of light) {
            for (let i = 0; i < cols.length; i++) {
                const base = cols[i] * n;
                for (let j = i + 1; j < cols.length; j++) {
                    const key = base + cols[j];
                    res += seen[key];
                    seen[key]++;
                }
            }
        }
        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(m \cdot n + N \sqrt{N})$
- Space complexity: $O(n^2 + N)$

> Where $m$ is the number of rows, $n$ is the number of columns, and $N$ is the total number of `1`s in `grid`.

---

## Common Pitfalls

### Double-Counting Rectangles in Heavy-Light Splitting

When separating rows into heavy and light groups, it is easy to accidentally count `(heavy, light)` pairs twice (once during the heavy scan and once during column-pair counting) or count `(heavy, heavy)` pairs in both orders `(i, j)` and `(j, i)`. Ensure heavy rows only pair with later heavy rows (`j > i`) and light rows, while the column-pair table `seen` processes light rows exclusively.

### Incrementing Column-Pair Counts Before Adding to the Result

In column-pair counting, if you increment `seen[c1][c2]` before adding it to `res`, a single row with two `1`s will be mistakenly counted as forming a rectangle with itself. Always add the existing count `seen[c1][c2]` first, then increment it for future rows.

### Confusing Corner Rectangles with Filled Rectangles

Only the four corner cells `(r1, c1)`, `(r1, c2)`, `(r2, c1)`, and `(r2, c2)` need to equal `1`. Cells along the edges or inside the rectangle can be `0` or `1`, so you should not use histogram or maximal-rectangle techniques that require every interior cell to be `1`.
