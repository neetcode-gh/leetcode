## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Manhattan Distance** - Understanding how 2D taxicab distance decomposes independently into 1D row and column distances
- **Median Property** - Knowing that the median minimizes the sum of absolute deviations $\sum |x_i - x|$ on a 1D line
- **Two Pointers** - Pairing outer elements of a sorted sequence to compute total distance to the median without explicitly indexing it

---

## 1. Sorting + Median

### Intuition

Because Manhattan distance is $|r_1 - r_2| + |c_1 - c_2|$, the horizontal and vertical components are completely independent. Minimizing the total 2D travel distance is therefore equivalent to solving two separate 1D problems: choosing the best row $r^*$ and the best column $c^*$.

On a 1D line, the point that minimizes $\sum |p_i - x|$ is the **median** of the coordinates. Moving away from the median by 1 unit moves farther from at least half the friends while getting closer to at most half, which can never decrease the total distance. Scanning the grid row by row collects `rows` already in sorted order, so we only need to sort `cols` to find both medians.

### Algorithm

1. Scan `grid` row by row and record the `row` and `col` of every cell equal to `1` into `rows` and `cols`.
2. Sort `cols` in ascending order (`rows` is already sorted from row-major traversal).
3. Take the medians `rowMedian = rows[rows.length / 2]` and `colMedian = cols[cols.length / 2]`.
4. Sum `|r - rowMedian|` over `rows` and `|c - colMedian|` over `cols`, then return the total.

::tabs-start

```python
class Solution:
    def minTotalDistance(self, grid: List[List[int]]) -> int:
        rows, cols = [], []
        for r in range(len(grid)):
            for c in range(len(grid[0])):
                if grid[r][c] == 1:
                    rows.append(r)
                    cols.append(c)

        cols.sort()
        row_median = rows[len(rows) // 2]
        col_median = cols[len(cols) // 2]

        return (
            sum(abs(r - row_median) for r in rows)
            + sum(abs(c - col_median) for c in cols)
        )
```

```java
public class Solution {
    public int minTotalDistance(int[][] grid) {
        List<Integer> rows = new ArrayList<>();
        List<Integer> cols = new ArrayList<>();
        for (int r = 0; r < grid.length; r++) {
            for (int c = 0; c < grid[0].length; c++) {
                if (grid[r][c] == 1) {
                    rows.add(r);
                    cols.add(c);
                }
            }
        }

        Collections.sort(cols);
        int rowMedian = rows.get(rows.size() / 2);
        int colMedian = cols.get(cols.size() / 2);

        int distance = 0;
        for (int r : rows) {
            distance += Math.abs(r - rowMedian);
        }
        for (int c : cols) {
            distance += Math.abs(c - colMedian);
        }
        return distance;
    }
}
```

```cpp
class Solution {
public:
    int minTotalDistance(vector<vector<int>>& grid) {
        vector<int> rows, cols;
        for (int r = 0; r < (int)grid.size(); r++) {
            for (int c = 0; c < (int)grid[0].size(); c++) {
                if (grid[r][c] == 1) {
                    rows.push_back(r);
                    cols.push_back(c);
                }
            }
        }

        sort(cols.begin(), cols.end());
        int rowMedian = rows[rows.size() / 2];
        int colMedian = cols[cols.size() / 2];

        int distance = 0;
        for (int r : rows) {
            distance += abs(r - rowMedian);
        }
        for (int c : cols) {
            distance += abs(c - colMedian);
        }
        return distance;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[][]} grid
     * @return {number}
     */
    minTotalDistance(grid) {
        const rows = [];
        const cols = [];
        for (let r = 0; r < grid.length; r++) {
            for (let c = 0; c < grid[0].length; c++) {
                if (grid[r][c] === 1) {
                    rows.push(r);
                    cols.push(c);
                }
            }
        }

        cols.sort((a, b) => a - b);
        const rowMedian = rows[Math.floor(rows.length / 2)];
        const colMedian = cols[Math.floor(cols.length / 2)];

        let distance = 0;
        for (const r of rows) {
            distance += Math.abs(r - rowMedian);
        }
        for (const c of cols) {
            distance += Math.abs(c - colMedian);
        }
        return distance;
    }
}
```

```csharp
public class Solution {
    public int MinTotalDistance(int[][] grid) {
        var rows = new List<int>();
        var cols = new List<int>();
        for (int r = 0; r < grid.Length; r++) {
            for (int c = 0; c < grid[0].Length; c++) {
                if (grid[r][c] == 1) {
                    rows.Add(r);
                    cols.Add(c);
                }
            }
        }

        cols.Sort();
        int rowMedian = rows[rows.Count / 2];
        int colMedian = cols[cols.Count / 2];

        int distance = 0;
        foreach (int r in rows) {
            distance += Math.Abs(r - rowMedian);
        }
        foreach (int c in cols) {
            distance += Math.Abs(c - colMedian);
        }
        return distance;
    }
}
```

```go
func minTotalDistance(grid [][]int) int {
    var rows, cols []int
    for r := 0; r < len(grid); r++ {
        for c := 0; c < len(grid[0]); c++ {
            if grid[r][c] == 1 {
                rows = append(rows, r)
                cols = append(cols, c)
            }
        }
    }

    sort.Ints(cols)
    rowMedian := rows[len(rows)/2]
    colMedian := cols[len(cols)/2]

    distance := 0
    for _, r := range rows {
        if r > rowMedian {
            distance += r - rowMedian
        } else {
            distance += rowMedian - r
        }
    }
    for _, c := range cols {
        if c > colMedian {
            distance += c - colMedian
        } else {
            distance += colMedian - c
        }
    }
    return distance
}
```

```kotlin
class Solution {
    fun minTotalDistance(grid: Array<IntArray>): Int {
        val rows = mutableListOf<Int>()
        val cols = mutableListOf<Int>()
        for (r in grid.indices) {
            for (c in grid[0].indices) {
                if (grid[r][c] == 1) {
                    rows.add(r)
                    cols.add(c)
                }
            }
        }

        cols.sort()
        val rowMedian = rows[rows.size / 2]
        val colMedian = cols[cols.size / 2]

        var distance = 0
        for (r in rows) {
            distance += abs(r - rowMedian)
        }
        for (c in cols) {
            distance += abs(c - colMedian)
        }
        return distance
    }
}
```

```swift
class Solution {
    func minTotalDistance(_ grid: [[Int]]) -> Int {
        var rows: [Int] = []
        var cols: [Int] = []
        for r in 0..<grid.count {
            for c in 0..<grid[0].count {
                if grid[r][c] == 1 {
                    rows.append(r)
                    cols.append(c)
                }
            }
        }

        cols.sort()
        let rowMedian = rows[rows.count / 2]
        let colMedian = cols[cols.count / 2]

        var distance = 0
        for r in rows {
            distance += abs(r - rowMedian)
        }
        for c in cols {
            distance += abs(c - colMedian)
        }
        return distance
    }
}
```

```rust
impl Solution {
    pub fn min_total_distance(grid: Vec<Vec<i32>>) -> i32 {
        let mut rows = Vec::new();
        let mut cols = Vec::new();
        for r in 0..grid.len() {
            for c in 0..grid[0].len() {
                if grid[r][c] == 1 {
                    rows.push(r as i32);
                    cols.push(c as i32);
                }
            }
        }

        cols.sort_unstable();
        let row_median = rows[rows.len() / 2];
        let col_median = cols[cols.len() / 2];

        let row_dist: i32 = rows.iter().map(|&r| (r - row_median).abs()).sum();
        let col_dist: i32 = cols.iter().map(|&c| (c - col_median).abs()).sum();
        row_dist + col_dist
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[][]} grid
     * @return {number}
     */
    minTotalDistance(grid: number[][]): number {
        const rows: number[] = [];
        const cols: number[] = [];
        for (let r = 0; r < grid.length; r++) {
            for (let c = 0; c < grid[0].length; c++) {
                if (grid[r][c] === 1) {
                    rows.push(r);
                    cols.push(c);
                }
            }
        }

        cols.sort((a, b) => a - b);
        const rowMedian = rows[Math.floor(rows.length / 2)];
        const colMedian = cols[Math.floor(cols.length / 2)];

        let distance = 0;
        for (const r of rows) {
            distance += Math.abs(r - rowMedian);
        }
        for (const c of cols) {
            distance += Math.abs(c - colMedian);
        }
        return distance;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(m \cdot n + k \log k)$
- Space complexity: $O(k)$

> Where $m$ and $n$ are the dimensions of `grid`, and $k \le m \cdot n$ is the number of friends (`1`s) in the grid. In the worst case where every cell contains a friend, time complexity is $O(m \cdot n \log(m \cdot n))$ and space complexity is $O(m \cdot n)$.

---

## 2. Collect in Sorted Order + Two Pointers

### Intuition

We can eliminate the $O(k \log k)$ sort completely by scanning the grid twice: once row-by-row to collect `rows` in sorted order, and once column-by-column to collect `cols` in sorted order.

Once a 1D list `points` is sorted, we do not even need to compute the median explicitly. For any meeting point $x$ lying between `points[i]` and `points[j]`, the combined distance of the pair is $(x - \text{points}[i]) + (\text{points}[j] - x) = \text{points}[j] - \text{points}[i]$. Pairing points from the outside inward with two pointers directly gives the minimum 1D travel distance.

### Algorithm

1. Traverse `grid` in row-major order and append `r` to `rows` whenever `grid[r][c] == 1`.
2. Traverse `grid` in column-major order and append `c` to `cols` whenever `grid[r][c] == 1`.
3. Define `minDistance1D(points)`:
   - Initialize `i = 0`, `j = points.length - 1`, and `distance = 0`.
   - While `i < j`, add `points[j] - points[i]` to `distance`, increment `i`, and decrement `j`.
4. Return `minDistance1D(rows) + minDistance1D(cols)`.

::tabs-start

```python
class Solution:
    def minTotalDistance(self, grid: List[List[int]]) -> int:
        rows = [
            r
            for r in range(len(grid))
            for c in range(len(grid[0]))
            if grid[r][c] == 1
        ]
        cols = [
            c
            for c in range(len(grid[0]))
            for r in range(len(grid))
            if grid[r][c] == 1
        ]
        return self.minDistance1D(rows) + self.minDistance1D(cols)

    def minDistance1D(self, points: List[int]) -> int:
        distance = 0
        i, j = 0, len(points) - 1
        while i < j:
            distance += points[j] - points[i]
            i += 1
            j -= 1
        return distance
```

```java
public class Solution {
    public int minTotalDistance(int[][] grid) {
        List<Integer> rows = new ArrayList<>();
        List<Integer> cols = new ArrayList<>();
        for (int r = 0; r < grid.length; r++) {
            for (int c = 0; c < grid[0].length; c++) {
                if (grid[r][c] == 1) {
                    rows.add(r);
                }
            }
        }
        for (int c = 0; c < grid[0].length; c++) {
            for (int r = 0; r < grid.length; r++) {
                if (grid[r][c] == 1) {
                    cols.add(c);
                }
            }
        }
        return minDistance1D(rows) + minDistance1D(cols);
    }

    private int minDistance1D(List<Integer> points) {
        int distance = 0;
        int i = 0, j = points.size() - 1;
        while (i < j) {
            distance += points.get(j) - points.get(i);
            i++;
            j--;
        }
        return distance;
    }
}
```

```cpp
class Solution {
    int minDistance1D(const vector<int>& points) {
        int distance = 0;
        int i = 0, j = (int)points.size() - 1;
        while (i < j) {
            distance += points[j] - points[i];
            i++;
            j--;
        }
        return distance;
    }

public:
    int minTotalDistance(vector<vector<int>>& grid) {
        vector<int> rows, cols;
        int m = grid.size(), n = grid[0].size();
        for (int r = 0; r < m; r++) {
            for (int c = 0; c < n; c++) {
                if (grid[r][c] == 1) {
                    rows.push_back(r);
                }
            }
        }
        for (int c = 0; c < n; c++) {
            for (int r = 0; r < m; r++) {
                if (grid[r][c] == 1) {
                    cols.push_back(c);
                }
            }
        }
        return minDistance1D(rows) + minDistance1D(cols);
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[][]} grid
     * @return {number}
     */
    minTotalDistance(grid) {
        const m = grid.length;
        const n = grid[0].length;
        const rows = [];
        const cols = [];

        for (let r = 0; r < m; r++) {
            for (let c = 0; c < n; c++) {
                if (grid[r][c] === 1) {
                    rows.push(r);
                }
            }
        }
        for (let c = 0; c < n; c++) {
            for (let r = 0; r < m; r++) {
                if (grid[r][c] === 1) {
                    cols.push(c);
                }
            }
        }

        const minDistance1D = (points) => {
            let distance = 0;
            let i = 0;
            let j = points.length - 1;
            while (i < j) {
                distance += points[j] - points[i];
                i++;
                j--;
            }
            return distance;
        };

        return minDistance1D(rows) + minDistance1D(cols);
    }
}
```

```csharp
public class Solution {
    public int MinTotalDistance(int[][] grid) {
        int m = grid.Length, n = grid[0].Length;
        var rows = new List<int>();
        var cols = new List<int>();

        for (int r = 0; r < m; r++) {
            for (int c = 0; c < n; c++) {
                if (grid[r][c] == 1) {
                    rows.Add(r);
                }
            }
        }
        for (int c = 0; c < n; c++) {
            for (int r = 0; r < m; r++) {
                if (grid[r][c] == 1) {
                    cols.Add(c);
                }
            }
        }

        return MinDistance1D(rows) + MinDistance1D(cols);
    }

    private int MinDistance1D(List<int> points) {
        int distance = 0;
        int i = 0, j = points.Count - 1;
        while (i < j) {
            distance += points[j] - points[i];
            i++;
            j--;
        }
        return distance;
    }
}
```

```go
func minTotalDistance(grid [][]int) int {
    m, n := len(grid), len(grid[0])
    var rows, cols []int

    for r := 0; r < m; r++ {
        for c := 0; c < n; c++ {
            if grid[r][c] == 1 {
                rows = append(rows, r)
            }
        }
    }
    for c := 0; c < n; c++ {
        for r := 0; r < m; r++ {
            if grid[r][c] == 1 {
                cols = append(cols, c)
            }
        }
    }

    minDistance1D := func(points []int) int {
        distance := 0
        i, j := 0, len(points)-1
        for i < j {
            distance += points[j] - points[i]
            i++
            j--
        }
        return distance
    }

    return minDistance1D(rows) + minDistance1D(cols)
}
```

```kotlin
class Solution {
    fun minTotalDistance(grid: Array<IntArray>): Int {
        val m = grid.size
        val n = grid[0].size
        val rows = mutableListOf<Int>()
        val cols = mutableListOf<Int>()

        for (r in 0 until m) {
            for (c in 0 until n) {
                if (grid[r][c] == 1) {
                    rows.add(r)
                }
            }
        }
        for (c in 0 until n) {
            for (r in 0 until m) {
                if (grid[r][c] == 1) {
                    cols.add(c)
                }
            }
        }

        return minDistance1D(rows) + minDistance1D(cols)
    }

    private fun minDistance1D(points: List<Int>): Int {
        var distance = 0
        var i = 0
        var j = points.size - 1
        while (i < j) {
            distance += points[j] - points[i]
            i++
            j--
        }
        return distance
    }
}
```

```swift
class Solution {
    func minTotalDistance(_ grid: [[Int]]) -> Int {
        let m = grid.count
        let n = grid[0].count
        var rows: [Int] = []
        var cols: [Int] = []

        for r in 0..<m {
            for c in 0..<n {
                if grid[r][c] == 1 {
                    rows.append(r)
                }
            }
        }
        for c in 0..<n {
            for r in 0..<m {
                if grid[r][c] == 1 {
                    cols.append(c)
                }
            }
        }

        return minDistance1D(rows) + minDistance1D(cols)
    }

    private func minDistance1D(_ points: [Int]) -> Int {
        var distance = 0
        var i = 0
        var j = points.count - 1
        while i < j {
            distance += points[j] - points[i]
            i += 1
            j -= 1
        }
        return distance
    }
}
```

```rust
impl Solution {
    pub fn min_total_distance(grid: Vec<Vec<i32>>) -> i32 {
        let m = grid.len();
        let n = grid[0].len();
        let mut rows = Vec::new();
        let mut cols = Vec::new();

        for r in 0..m {
            for c in 0..n {
                if grid[r][c] == 1 {
                    rows.push(r as i32);
                }
            }
        }
        for c in 0..n {
            for r in 0..m {
                if grid[r][c] == 1 {
                    cols.push(c as i32);
                }
            }
        }

        Self::min_distance_1d(&rows) + Self::min_distance_1d(&cols)
    }

    fn min_distance_1d(points: &[i32]) -> i32 {
        let mut distance = 0;
        let mut i = 0;
        let mut j = points.len() - 1;
        while i < j {
            distance += points[j] - points[i];
            i += 1;
            j -= 1;
        }
        distance
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[][]} grid
     * @return {number}
     */
    minTotalDistance(grid: number[][]): number {
        const m = grid.length;
        const n = grid[0].length;
        const rows: number[] = [];
        const cols: number[] = [];

        for (let r = 0; r < m; r++) {
            for (let c = 0; c < n; c++) {
                if (grid[r][c] === 1) {
                    rows.push(r);
                }
            }
        }
        for (let c = 0; c < n; c++) {
            for (let r = 0; r < m; r++) {
                if (grid[r][c] === 1) {
                    cols.push(c);
                }
            }
        }

        const minDistance1D = (points: number[]): number => {
            let distance = 0;
            let i = 0;
            let j = points.length - 1;
            while (i < j) {
                distance += points[j] - points[i];
                i++;
                j--;
            }
            return distance;
        };

        return minDistance1D(rows) + minDistance1D(cols);
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(m \cdot n)$
- Space complexity: $O(k)$

> Where $m$ and $n$ are the dimensions of `grid`, and $k \le m \cdot n$ is the number of friends in the grid.

---

## 3. Row & Column Frequency Counts (Space Optimized)

### Intuition

Instead of storing up to $m \cdot n$ individual coordinates, we can count how many friends are in each row (`rowCount` of size $m$) and each column (`colCount` of size $n$) in a single pass.

Consider every unit gap between index $i$ and index $i + 1$ along a 1D axis. Suppose `leftCount` friends lie at indices $\le i$, and `rightCount = total - leftCount` friends lie at indices $\ge i + 1$. When everyone walks to the median, whichever side has fewer friends crosses that gap—so the gap contributes exactly $\min(\text{leftCount}, \text{rightCount})$ to the total distance. Summing this over every adjacent pair of rows and every adjacent pair of columns yields the exact optimal distance using only $O(m + n)$ extra space.

### Algorithm

1. Allocate arrays `rowCount` of length $m$ and `colCount` of length $n$, and initialize `total = 0`.
2. Scan `grid` once: whenever `grid[r][c] == 1`, increment `rowCount[r]`, `colCount[c]`, and `total`.
3. Define `minDistanceFromCounts(counts, total)`:
   - Maintain `leftCount = 0` and `distance = 0`.
   - For each index `i` from `0` to `counts.length - 2`:
     - Add `counts[i]` to `leftCount`.
     - Add `min(leftCount, total - leftCount)` to `distance`.
4. Return `minDistanceFromCounts(rowCount, total) + minDistanceFromCounts(colCount, total)`.

::tabs-start

```python
class Solution:
    def minTotalDistance(self, grid: List[List[int]]) -> int:
        m, n = len(grid), len(grid[0])
        row_count = [0] * m
        col_count = [0] * n
        total = 0

        for r in range(m):
            for c in range(n):
                if grid[r][c] == 1:
                    row_count[r] += 1
                    col_count[c] += 1
                    total += 1

        def min_distance(counts: List[int]) -> int:
            left = 0
            distance = 0
            for i in range(len(counts) - 1):
                left += counts[i]
                distance += min(left, total - left)
            return distance

        return min_distance(row_count) + min_distance(col_count)
```

```java
public class Solution {
    public int minTotalDistance(int[][] grid) {
        int m = grid.length, n = grid[0].length;
        int[] rowCount = new int[m];
        int[] colCount = new int[n];
        int total = 0;

        for (int r = 0; r < m; r++) {
            for (int c = 0; c < n; c++) {
                if (grid[r][c] == 1) {
                    rowCount[r]++;
                    colCount[c]++;
                    total++;
                }
            }
        }

        return minDistance(rowCount, total) + minDistance(colCount, total);
    }

    private int minDistance(int[] counts, int total) {
        int left = 0, distance = 0;
        for (int i = 0; i < counts.length - 1; i++) {
            left += counts[i];
            distance += Math.min(left, total - left);
        }
        return distance;
    }
}
```

```cpp
class Solution {
    int minDistance(const vector<int>& counts, int total) {
        int left = 0, distance = 0;
        for (int i = 0; i + 1 < (int)counts.size(); i++) {
            left += counts[i];
            distance += min(left, total - left);
        }
        return distance;
    }

public:
    int minTotalDistance(vector<vector<int>>& grid) {
        int m = grid.size(), n = grid[0].size();
        vector<int> rowCount(m, 0), colCount(n, 0);
        int total = 0;

        for (int r = 0; r < m; r++) {
            for (int c = 0; c < n; c++) {
                if (grid[r][c] == 1) {
                    rowCount[r]++;
                    colCount[c]++;
                    total++;
                }
            }
        }

        return minDistance(rowCount, total) + minDistance(colCount, total);
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[][]} grid
     * @return {number}
     */
    minTotalDistance(grid) {
        const m = grid.length;
        const n = grid[0].length;
        const rowCount = new Array(m).fill(0);
        const colCount = new Array(n).fill(0);
        let total = 0;

        for (let r = 0; r < m; r++) {
            for (let c = 0; c < n; c++) {
                if (grid[r][c] === 1) {
                    rowCount[r]++;
                    colCount[c]++;
                    total++;
                }
            }
        }

        const minDistance = (counts) => {
            let left = 0;
            let distance = 0;
            for (let i = 0; i < counts.length - 1; i++) {
                left += counts[i];
                distance += Math.min(left, total - left);
            }
            return distance;
        };

        return minDistance(rowCount) + minDistance(colCount);
    }
}
```

```csharp
public class Solution {
    public int MinTotalDistance(int[][] grid) {
        int m = grid.Length, n = grid[0].Length;
        int[] rowCount = new int[m];
        int[] colCount = new int[n];
        int total = 0;

        for (int r = 0; r < m; r++) {
            for (int c = 0; c < n; c++) {
                if (grid[r][c] == 1) {
                    rowCount[r]++;
                    colCount[c]++;
                    total++;
                }
            }
        }

        return MinDistance(rowCount, total) + MinDistance(colCount, total);
    }

    private int MinDistance(int[] counts, int total) {
        int left = 0, distance = 0;
        for (int i = 0; i < counts.Length - 1; i++) {
            left += counts[i];
            distance += Math.Min(left, total - left);
        }
        return distance;
    }
}
```

```go
func minTotalDistance(grid [][]int) int {
    m, n := len(grid), len(grid[0])
    rowCount := make([]int, m)
    colCount := make([]int, n)
    total := 0

    for r := 0; r < m; r++ {
        for c := 0; c < n; c++ {
            if grid[r][c] == 1 {
                rowCount[r]++
                colCount[c]++
                total++
            }
        }
    }

    minDistance := func(counts []int) int {
        left, distance := 0, 0
        for i := 0; i < len(counts)-1; i++ {
            left += counts[i]
            right := total - left
            if left < right {
                distance += left
            } else {
                distance += right
            }
        }
        return distance
    }

    return minDistance(rowCount) + minDistance(colCount)
}
```

```kotlin
class Solution {
    fun minTotalDistance(grid: Array<IntArray>): Int {
        val m = grid.size
        val n = grid[0].size
        val rowCount = IntArray(m)
        val colCount = IntArray(n)
        var total = 0

        for (r in 0 until m) {
            for (c in 0 until n) {
                if (grid[r][c] == 1) {
                    rowCount[r]++
                    colCount[c]++
                    total++
                }
            }
        }

        return minDistance(rowCount, total) + minDistance(colCount, total)
    }

    private fun minDistance(counts: IntArray, total: Int): Int {
        var left = 0
        var distance = 0
        for (i in 0 until counts.size - 1) {
            left += counts[i]
            distance += minOf(left, total - left)
        }
        return distance
    }
}
```

```swift
class Solution {
    func minTotalDistance(_ grid: [[Int]]) -> Int {
        let m = grid.count
        let n = grid[0].count
        var rowCount = Array(repeating: 0, count: m)
        var colCount = Array(repeating: 0, count: n)
        var total = 0

        for r in 0..<m {
            for c in 0..<n {
                if grid[r][c] == 1 {
                    rowCount[r] += 1
                    colCount[c] += 1
                    total += 1
                }
            }
        }

        return minDistance(rowCount, total) + minDistance(colCount, total)
    }

    private func minDistance(_ counts: [Int], _ total: Int) -> Int {
        var left = 0
        var distance = 0
        if counts.count > 1 {
            for i in 0..<(counts.count - 1) {
                left += counts[i]
                distance += min(left, total - left)
            }
        }
        return distance
    }
}
```

```rust
impl Solution {
    pub fn min_total_distance(grid: Vec<Vec<i32>>) -> i32 {
        let m = grid.len();
        let n = grid[0].len();
        let mut row_count = vec![0; m];
        let mut col_count = vec![0; n];
        let mut total = 0;

        for r in 0..m {
            for c in 0..n {
                if grid[r][c] == 1 {
                    row_count[r] += 1;
                    col_count[c] += 1;
                    total += 1;
                }
            }
        }

        Self::min_distance(&row_count, total) + Self::min_distance(&col_count, total)
    }

    fn min_distance(counts: &[i32], total: i32) -> i32 {
        let mut left = 0;
        let mut distance = 0;
        for i in 0..counts.len().saturating_sub(1) {
            left += counts[i];
            distance += left.min(total - left);
        }
        distance
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[][]} grid
     * @return {number}
     */
    minTotalDistance(grid: number[][]): number {
        const m = grid.length;
        const n = grid[0].length;
        const rowCount: number[] = new Array(m).fill(0);
        const colCount: number[] = new Array(n).fill(0);
        let total = 0;

        for (let r = 0; r < m; r++) {
            for (let c = 0; c < n; c++) {
                if (grid[r][c] === 1) {
                    rowCount[r]++;
                    colCount[c]++;
                    total++;
                }
            }
        }

        const minDistance = (counts: number[]): number => {
            let left = 0;
            let distance = 0;
            for (let i = 0; i < counts.length - 1; i++) {
                left += counts[i];
                distance += Math.min(left, total - left);
            }
            return distance;
        };

        return minDistance(rowCount) + minDistance(colCount);
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(m \cdot n)$
- Space complexity: $O(m + n)$

> Where $m$ and $n$ are the number of rows and columns in `grid`.

---

## Common Pitfalls

### Using the Mean Instead of the Median

The arithmetic mean minimizes the sum of *squared* Euclidean distances, not Manhattan distances. For skewed inputs such as `[0, 0, 0, 10]`, the mean rounds to `2` or `3` with total distance `14`, whereas the median is `0` with total distance `10`. Always use the median for Manhattan distance.

### Assuming Columns Are Sorted After Row-Major Traversal

Scanning `grid` row by row guarantees that `rows` is sorted, but `cols` is collected in arbitrary order (e.g., `(0, 4)` appears before `(2, 2)`). Applying two pointers or median indexing to `cols` without either sorting `cols` or collecting it via a separate column-major pass will produce wrong results.

### Restricting the Meeting Point to Empty Cells or Friend Cells

The problem allows friends to meet at *any* grid cell, including a cell that already contains a friend or an empty cell. You should never skip cells containing `1` or restrict the search to friend locations only.
