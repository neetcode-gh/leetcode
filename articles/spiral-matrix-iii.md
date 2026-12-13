## Prerequisites

Before attempting this problem, you should be comfortable with:

- **2D Grid Coordinates** - Representing positions as `(row, col)` pairs and checking bounds against grid dimensions
- **Direction Vectors** - Cycling through `(dr, dc)` offsets to simulate clockwise turns (east, south, west, north)
- **Simulation** - Stepping through a deterministic geometric pattern and recording valid states

---

## 1. Simulation

### Intuition

The spiral follows a repeating pattern of turns: east, south, west, north, then back to east. Notice how the segment length grows: we walk `1` step east and `1` step south, then `2` steps west and `2` steps north, then `3` steps east and `3` steps south, and so on. The segment length increases by `1` after every two turns.

Even when the walk steps outside the grid, the spiral pattern itself never changes—we simply skip recording out-of-bounds coordinates and keep walking until we have collected all `rows * cols` cells inside the grid.

### Algorithm

1. Initialize the starting position `(r, c) = (rStart, cStart)`, direction vectors `dirs = [[0, 1], [1, 0], [0, -1], [-1, 0]]`, direction index `d = 0`, segment length `steps = 1`, and an empty result list `res`.
2. Repeat while `res` has fewer than `rows * cols` coordinates:
   - Repeat twice (once for each of the two turns sharing the current `steps` length):
     - Get `(dr, dc) = dirs[d]`.
     - Repeat `steps` times:
       - If `0 <= r < rows` and `0 <= c < cols`, append `[r, c]` to `res`.
       - Advance `r += dr` and `c += dc`.
     - Rotate clockwise: `d = (d + 1) % 4`.
   - Increment `steps` by `1`.
3. Return `res`.

::tabs-start

```python
class Solution:
    def spiralMatrixIII(
        self, rows: int, cols: int, rStart: int, cStart: int
    ) -> List[List[int]]:
        dirs = [(0, 1), (1, 0), (0, -1), (-1, 0)]
        res = []
        r, c = rStart, cStart
        steps = 1
        d = 0

        while len(res) < rows * cols:
            for _ in range(2):
                dr, dc = dirs[d]
                for _ in range(steps):
                    if 0 <= r < rows and 0 <= c < cols:
                        res.append([r, c])
                    r += dr
                    c += dc
                d = (d + 1) % 4
            steps += 1

        return res
```

```java
public class Solution {
    public int[][] spiralMatrixIII(int rows, int cols, int rStart, int cStart) {
        int[][] dirs = {{0, 1}, {1, 0}, {0, -1}, {-1, 0}};
        int total = rows * cols;
        int[][] res = new int[total][2];
        int r = rStart, c = cStart;
        int steps = 1, d = 0, idx = 0;

        while (idx < total) {
            for (int turn = 0; turn < 2; turn++) {
                int dr = dirs[d][0], dc = dirs[d][1];
                for (int s = 0; s < steps; s++) {
                    if (r >= 0 && r < rows && c >= 0 && c < cols) {
                        res[idx++] = new int[]{r, c};
                    }
                    r += dr;
                    c += dc;
                }
                d = (d + 1) % 4;
            }
            steps++;
        }

        return res;
    }
}
```

```cpp
class Solution {
public:
    vector<vector<int>> spiralMatrixIII(int rows, int cols, int rStart, int cStart) {
        int dirs[4][2] = {{0, 1}, {1, 0}, {0, -1}, {-1, 0}};
        int total = rows * cols;
        vector<vector<int>> res;
        res.reserve(total);
        int r = rStart, c = cStart;
        int steps = 1, d = 0;

        while ((int)res.size() < total) {
            for (int turn = 0; turn < 2; turn++) {
                int dr = dirs[d][0], dc = dirs[d][1];
                for (int s = 0; s < steps; s++) {
                    if (r >= 0 && r < rows && c >= 0 && c < cols) {
                        res.push_back({r, c});
                    }
                    r += dr;
                    c += dc;
                }
                d = (d + 1) % 4;
            }
            steps++;
        }

        return res;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number} rows
     * @param {number} cols
     * @param {number} rStart
     * @param {number} cStart
     * @return {number[][]}
     */
    spiralMatrixIII(rows, cols, rStart, cStart) {
        const dirs = [
            [0, 1],
            [1, 0],
            [0, -1],
            [-1, 0],
        ];
        const total = rows * cols;
        const res = [];
        let r = rStart,
            c = cStart;
        let steps = 1,
            d = 0;

        while (res.length < total) {
            for (let turn = 0; turn < 2; turn++) {
                const [dr, dc] = dirs[d];
                for (let s = 0; s < steps; s++) {
                    if (r >= 0 && r < rows && c >= 0 && c < cols) {
                        res.push([r, c]);
                    }
                    r += dr;
                    c += dc;
                }
                d = (d + 1) % 4;
            }
            steps++;
        }

        return res;
    }
}
```

```csharp
public class Solution {
    public int[][] SpiralMatrixIII(int rows, int cols, int rStart, int cStart) {
        int[][] dirs = {
            new[] { 0, 1 }, new[] { 1, 0 },
            new[] { 0, -1 }, new[] { -1, 0 }
        };
        int total = rows * cols;
        int[][] res = new int[total][];
        int r = rStart, c = cStart;
        int steps = 1, d = 0, idx = 0;

        while (idx < total) {
            for (int turn = 0; turn < 2; turn++) {
                int dr = dirs[d][0], dc = dirs[d][1];
                for (int s = 0; s < steps; s++) {
                    if (r >= 0 && r < rows && c >= 0 && c < cols) {
                        res[idx++] = new[] { r, c };
                    }
                    r += dr;
                    c += dc;
                }
                d = (d + 1) % 4;
            }
            steps++;
        }

        return res;
    }
}
```

```go
func spiralMatrixIII(rows int, cols int, rStart int, cStart int) [][]int {
    dirs := [4][2]int{{0, 1}, {1, 0}, {0, -1}, {-1, 0}}
    total := rows * cols
    res := make([][]int, 0, total)
    r, c := rStart, cStart
    steps, d := 1, 0

    for len(res) < total {
        for turn := 0; turn < 2; turn++ {
            dr, dc := dirs[d][0], dirs[d][1]
            for s := 0; s < steps; s++ {
                if r >= 0 && r < rows && c >= 0 && c < cols {
                    res = append(res, []int{r, c})
                }
                r += dr
                c += dc
            }
            d = (d + 1) % 4
        }
        steps++
    }

    return res
}
```

```kotlin
class Solution {
    fun spiralMatrixIII(rows: Int, cols: Int, rStart: Int, cStart: Int): Array<IntArray> {
        val dirs = arrayOf(
            intArrayOf(0, 1), intArrayOf(1, 0),
            intArrayOf(0, -1), intArrayOf(-1, 0)
        )
        val total = rows * cols
        val res = Array(total) { IntArray(2) }
        var r = rStart
        var c = cStart
        var steps = 1
        var d = 0
        var idx = 0

        while (idx < total) {
            repeat(2) {
                val dr = dirs[d][0]
                val dc = dirs[d][1]
                repeat(steps) {
                    if (r in 0 until rows && c in 0 until cols) {
                        res[idx++] = intArrayOf(r, c)
                    }
                    r += dr
                    c += dc
                }
                d = (d + 1) % 4
            }
            steps++
        }

        return res
    }
}
```

```swift
class Solution {
    func spiralMatrixIII(_ rows: Int, _ cols: Int, _ rStart: Int, _ cStart: Int) -> [[Int]] {
        let dirs = [(0, 1), (1, 0), (0, -1), (-1, 0)]
        let total = rows * cols
        var res: [[Int]] = []
        res.reserveCapacity(total)
        var r = rStart
        var c = cStart
        var steps = 1
        var d = 0

        while res.count < total {
            for _ in 0..<2 {
                let (dr, dc) = dirs[d]
                for _ in 0..<steps {
                    if r >= 0 && r < rows && c >= 0 && c < cols {
                        res.append([r, c])
                    }
                    r += dr
                    c += dc
                }
                d = (d + 1) % 4
            }
            steps += 1
        }

        return res
    }
}
```

```rust
impl Solution {
    pub fn spiral_matrix_iii(rows: i32, cols: i32, r_start: i32, c_start: i32) -> Vec<Vec<i32>> {
        let dirs = [(0, 1), (1, 0), (0, -1), (-1, 0)];
        let total = (rows * cols) as usize;
        let mut res = Vec::with_capacity(total);
        let (mut r, mut c) = (r_start, c_start);
        let (mut steps, mut d) = (1, 0usize);

        while res.len() < total {
            for _ in 0..2 {
                let (dr, dc) = dirs[d];
                for _ in 0..steps {
                    if r >= 0 && r < rows && c >= 0 && c < cols {
                        res.push(vec![r, c]);
                    }
                    r += dr;
                    c += dc;
                }
                d = (d + 1) % 4;
            }
            steps += 1;
        }

        res
    }
}
```

```typescript
class Solution {
    /**
     * @param {number} rows
     * @param {number} cols
     * @param {number} rStart
     * @param {number} cStart
     * @return {number[][]}
     */
    spiralMatrixIII(
        rows: number,
        cols: number,
        rStart: number,
        cStart: number,
    ): number[][] {
        const dirs = [
            [0, 1],
            [1, 0],
            [0, -1],
            [-1, 0],
        ];
        const total = rows * cols;
        const res: number[][] = [];
        let r = rStart,
            c = cStart;
        let steps = 1,
            d = 0;

        while (res.length < total) {
            for (let turn = 0; turn < 2; turn++) {
                const [dr, dc] = dirs[d];
                for (let s = 0; s < steps; s++) {
                    if (r >= 0 && r < rows && c >= 0 && c < cols) {
                        res.push([r, c]);
                    }
                    r += dr;
                    c += dc;
                }
                d = (d + 1) % 4;
            }
            steps++;
        }

        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O((\max(R, C))^2)$
- Space complexity: $O(1)$ extra space, $O(R \cdot C)$ for the output array.

> Where $R$ is `rows` and $C$ is `cols`. In the worst case (such as a $1 \times C$ grid starting at a corner), the spiral expands to a square of side length roughly $2 \cdot \max(R, C)$, visiting $O((\max(R, C))^2)$ coordinates including out-of-bounds positions.

---

## 2. Segment Clipping (Optimal)

### Intuition

On thin rectangles like `1 x 100`, step-by-step simulation spends almost all of its time stepping through empty space outside the grid. Notice that each straight segment of the spiral lies on a single row (east/west) or a single column (south/north).

Instead of iterating over out-of-bounds cells one by one, we can intersect each segment directly with the grid boundaries `[0, rows - 1]` and `[0, cols - 1]`. If a segment lies completely outside the grid, we skip it in $O(1)$ time and jump straight to the end of the segment.

### Algorithm

1. Record the starting cell `[rStart, cStart]` in `res`, and set `r = rStart`, `c = cStart`, `steps = 1`, `d = 0`.
2. While `res` has fewer than `rows * cols` coordinates:
   - Repeat twice for the two turns with segment length `steps`:
     - **East (`d == 0`)**: If `0 <= r < rows`, iterate `col` from `max(0, c + 1)` to `min(cols - 1, c + steps)` and record `[r, col]`. Set `c += steps`.
     - **South (`d == 1`)**: If `0 <= c < cols`, iterate `row` from `max(0, r + 1)` to `min(rows - 1, r + steps)` and record `[row, c]`. Set `r += steps`.
     - **West (`d == 2`)**: If `0 <= r < rows`, iterate `col` from `min(cols - 1, c - 1)` down to `max(0, c - steps)` and record `[r, col]`. Set `c -= steps`.
     - **North (`d == 3`)**: If `0 <= c < cols`, iterate `row` from `min(rows - 1, r - 1)` down to `max(0, r - steps)` and record `[row, c]`. Set `r -= steps`.
     - Advance `d = (d + 1) % 4`.
   - Increment `steps` by `1`.
3. Return `res`.

::tabs-start

```python
class Solution:
    def spiralMatrixIII(
        self, rows: int, cols: int, rStart: int, cStart: int
    ) -> List[List[int]]:
        total = rows * cols
        res = [[rStart, cStart]]
        r, c = rStart, cStart
        steps = 1
        d = 0

        while len(res) < total:
            for _ in range(2):
                if d == 0:  # East
                    if 0 <= r < rows:
                        for col in range(max(0, c + 1), min(cols, c + steps + 1)):
                            res.append([r, col])
                    c += steps
                elif d == 1:  # South
                    if 0 <= c < cols:
                        for row in range(max(0, r + 1), min(rows, r + steps + 1)):
                            res.append([row, c])
                    r += steps
                elif d == 2:  # West
                    if 0 <= r < rows:
                        for col in range(min(cols - 1, c - 1), max(-1, c - steps - 1), -1):
                            res.append([r, col])
                    c -= steps
                else:  # North
                    if 0 <= c < cols:
                        for row in range(min(rows - 1, r - 1), max(-1, r - steps - 1), -1):
                            res.append([row, c])
                    r -= steps
                d = (d + 1) % 4
            steps += 1

        return res
```

```java
public class Solution {
    public int[][] spiralMatrixIII(int rows, int cols, int rStart, int cStart) {
        int total = rows * cols;
        int[][] res = new int[total][2];
        int r = rStart, c = cStart;
        int steps = 1, d = 0, idx = 0;
        res[idx++] = new int[]{r, c};

        while (idx < total) {
            for (int turn = 0; turn < 2; turn++) {
                if (d == 0) { // East
                    if (r >= 0 && r < rows) {
                        int start = Math.max(0, c + 1);
                        int end = Math.min(cols - 1, c + steps);
                        for (int col = start; col <= end; col++) {
                            res[idx++] = new int[]{r, col};
                        }
                    }
                    c += steps;
                } else if (d == 1) { // South
                    if (c >= 0 && c < cols) {
                        int start = Math.max(0, r + 1);
                        int end = Math.min(rows - 1, r + steps);
                        for (int row = start; row <= end; row++) {
                            res[idx++] = new int[]{row, c};
                        }
                    }
                    r += steps;
                } else if (d == 2) { // West
                    if (r >= 0 && r < rows) {
                        int start = Math.min(cols - 1, c - 1);
                        int end = Math.max(0, c - steps);
                        for (int col = start; col >= end; col--) {
                            res[idx++] = new int[]{r, col};
                        }
                    }
                    c -= steps;
                } else { // North
                    if (c >= 0 && c < cols) {
                        int start = Math.min(rows - 1, r - 1);
                        int end = Math.max(0, r - steps);
                        for (int row = start; row >= end; row--) {
                            res[idx++] = new int[]{row, c};
                        }
                    }
                    r -= steps;
                }
                d = (d + 1) % 4;
            }
            steps++;
        }

        return res;
    }
}
```

```cpp
class Solution {
public:
    vector<vector<int>> spiralMatrixIII(int rows, int cols, int rStart, int cStart) {
        int total = rows * cols;
        vector<vector<int>> res;
        res.reserve(total);
        int r = rStart, c = cStart;
        int steps = 1, d = 0;
        res.push_back({r, c});

        while ((int)res.size() < total) {
            for (int turn = 0; turn < 2; turn++) {
                if (d == 0) { // East
                    if (r >= 0 && r < rows) {
                        int start = max(0, c + 1);
                        int end = min(cols - 1, c + steps);
                        for (int col = start; col <= end; col++) {
                            res.push_back({r, col});
                        }
                    }
                    c += steps;
                } else if (d == 1) { // South
                    if (c >= 0 && c < cols) {
                        int start = max(0, r + 1);
                        int end = min(rows - 1, r + steps);
                        for (int row = start; row <= end; row++) {
                            res.push_back({row, c});
                        }
                    }
                    r += steps;
                } else if (d == 2) { // West
                    if (r >= 0 && r < rows) {
                        int start = min(cols - 1, c - 1);
                        int end = max(0, c - steps);
                        for (int col = start; col >= end; col--) {
                            res.push_back({r, col});
                        }
                    }
                    c -= steps;
                } else { // North
                    if (c >= 0 && c < cols) {
                        int start = min(rows - 1, r - 1);
                        int end = max(0, r - steps);
                        for (int row = start; row >= end; row--) {
                            res.push_back({row, c});
                        }
                    }
                    r -= steps;
                }
                d = (d + 1) % 4;
            }
            steps++;
        }

        return res;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number} rows
     * @param {number} cols
     * @param {number} rStart
     * @param {number} cStart
     * @return {number[][]}
     */
    spiralMatrixIII(rows, cols, rStart, cStart) {
        const total = rows * cols;
        const res = [[rStart, cStart]];
        let r = rStart,
            c = cStart;
        let steps = 1,
            d = 0;

        while (res.length < total) {
            for (let turn = 0; turn < 2; turn++) {
                if (d === 0) {
                    if (r >= 0 && r < rows) {
                        const start = Math.max(0, c + 1);
                        const end = Math.min(cols - 1, c + steps);
                        for (let col = start; col <= end; col++) {
                            res.push([r, col]);
                        }
                    }
                    c += steps;
                } else if (d === 1) {
                    if (c >= 0 && c < cols) {
                        const start = Math.max(0, r + 1);
                        const end = Math.min(rows - 1, r + steps);
                        for (let row = start; row <= end; row++) {
                            res.push([row, c]);
                        }
                    }
                    r += steps;
                } else if (d === 2) {
                    if (r >= 0 && r < rows) {
                        const start = Math.min(cols - 1, c - 1);
                        const end = Math.max(0, c - steps);
                        for (let col = start; col >= end; col--) {
                            res.push([r, col]);
                        }
                    }
                    c -= steps;
                } else {
                    if (c >= 0 && c < cols) {
                        const start = Math.min(rows - 1, r - 1);
                        const end = Math.max(0, r - steps);
                        for (let row = start; row >= end; row--) {
                            res.push([row, c]);
                        }
                    }
                    r -= steps;
                }
                d = (d + 1) % 4;
            }
            steps++;
        }

        return res;
    }
}
```

```csharp
public class Solution {
    public int[][] SpiralMatrixIII(int rows, int cols, int rStart, int cStart) {
        int total = rows * cols;
        int[][] res = new int[total][];
        int r = rStart, c = cStart;
        int steps = 1, d = 0, idx = 0;
        res[idx++] = new[] { r, c };

        while (idx < total) {
            for (int turn = 0; turn < 2; turn++) {
                if (d == 0) { // East
                    if (r >= 0 && r < rows) {
                        int start = Math.Max(0, c + 1);
                        int end = Math.Min(cols - 1, c + steps);
                        for (int col = start; col <= end; col++) {
                            res[idx++] = new[] { r, col };
                        }
                    }
                    c += steps;
                } else if (d == 1) { // South
                    if (c >= 0 && c < cols) {
                        int start = Math.Max(0, r + 1);
                        int end = Math.Min(rows - 1, r + steps);
                        for (int row = start; row <= end; row++) {
                            res[idx++] = new[] { row, c };
                        }
                    }
                    r += steps;
                } else if (d == 2) { // West
                    if (r >= 0 && r < rows) {
                        int start = Math.Min(cols - 1, c - 1);
                        int end = Math.Max(0, c - steps);
                        for (int col = start; col >= end; col--) {
                            res[idx++] = new[] { r, col };
                        }
                    }
                    c -= steps;
                } else { // North
                    if (c >= 0 && c < cols) {
                        int start = Math.Min(rows - 1, r - 1);
                        int end = Math.Max(0, r - steps);
                        for (int row = start; row >= end; row--) {
                            res[idx++] = new[] { row, c };
                        }
                    }
                    r -= steps;
                }
                d = (d + 1) % 4;
            }
            steps++;
        }

        return res;
    }
}
```

```go
func spiralMatrixIII(rows int, cols int, rStart int, cStart int) [][]int {
    total := rows * cols
    res := make([][]int, 0, total)
    r, c := rStart, cStart
    steps, d := 1, 0
    res = append(res, []int{r, c})

    for len(res) < total {
        for turn := 0; turn < 2; turn++ {
            switch d {
            case 0: // East
                if r >= 0 && r < rows {
                    start := c + 1
                    if start < 0 {
                        start = 0
                    }
                    end := c + steps
                    if end > cols-1 {
                        end = cols - 1
                    }
                    for col := start; col <= end; col++ {
                        res = append(res, []int{r, col})
                    }
                }
                c += steps
            case 1: // South
                if c >= 0 && c < cols {
                    start := r + 1
                    if start < 0 {
                        start = 0
                    }
                    end := r + steps
                    if end > rows-1 {
                        end = rows - 1
                    }
                    for row := start; row <= end; row++ {
                        res = append(res, []int{row, c})
                    }
                }
                r += steps
            case 2: // West
                if r >= 0 && r < rows {
                    start := c - 1
                    if start > cols-1 {
                        start = cols - 1
                    }
                    end := c - steps
                    if end < 0 {
                        end = 0
                    }
                    for col := start; col >= end; col-- {
                        res = append(res, []int{r, col})
                    }
                }
                c -= steps
            default: // North
                if c >= 0 && c < cols {
                    start := r - 1
                    if start > rows-1 {
                        start = rows - 1
                    }
                    end := r - steps
                    if end < 0 {
                        end = 0
                    }
                    for row := start; row >= end; row-- {
                        res = append(res, []int{row, c})
                    }
                }
                r -= steps
            }
            d = (d + 1) % 4
        }
        steps++
    }

    return res
}
```

```kotlin
class Solution {
    fun spiralMatrixIII(rows: Int, cols: Int, rStart: Int, cStart: Int): Array<IntArray> {
        val total = rows * cols
        val res = Array(total) { IntArray(2) }
        var r = rStart
        var c = cStart
        var steps = 1
        var d = 0
        var idx = 0
        res[idx++] = intArrayOf(r, c)

        while (idx < total) {
            repeat(2) {
                when (d) {
                    0 -> { // East
                        if (r in 0 until rows) {
                            val start = maxOf(0, c + 1)
                            val end = minOf(cols - 1, c + steps)
                            for (col in start..end) {
                                res[idx++] = intArrayOf(r, col)
                            }
                        }
                        c += steps
                    }
                    1 -> { // South
                        if (c in 0 until cols) {
                            val start = maxOf(0, r + 1)
                            val end = minOf(rows - 1, r + steps)
                            for (row in start..end) {
                                res[idx++] = intArrayOf(row, c)
                            }
                        }
                        r += steps
                    }
                    2 -> { // West
                        if (r in 0 until rows) {
                            val start = minOf(cols - 1, c - 1)
                            val end = maxOf(0, c - steps)
                            for (col in start downTo end) {
                                res[idx++] = intArrayOf(r, col)
                            }
                        }
                        c -= steps
                    }
                    else -> { // North
                        if (c in 0 until cols) {
                            val start = minOf(rows - 1, r - 1)
                            val end = maxOf(0, r - steps)
                            for (row in start downTo end) {
                                res[idx++] = intArrayOf(row, c)
                            }
                        }
                        r -= steps
                    }
                }
                d = (d + 1) % 4
            }
            steps++
        }

        return res
    }
}
```

```swift
class Solution {
    func spiralMatrixIII(_ rows: Int, _ cols: Int, _ rStart: Int, _ cStart: Int) -> [[Int]] {
        let total = rows * cols
        var res: [[Int]] = []
        res.reserveCapacity(total)
        var r = rStart
        var c = cStart
        var steps = 1
        var d = 0
        res.append([r, c])

        while res.count < total {
            for _ in 0..<2 {
                if d == 0 { // East
                    if r >= 0 && r < rows {
                        let start = max(0, c + 1)
                        let end = min(cols - 1, c + steps)
                        if start <= end {
                            for col in start...end {
                                res.append([r, col])
                            }
                        }
                    }
                    c += steps
                } else if d == 1 { // South
                    if c >= 0 && c < cols {
                        let start = max(0, r + 1)
                        let end = min(rows - 1, r + steps)
                        if start <= end {
                            for row in start...end {
                                res.append([row, c])
                            }
                        }
                    }
                    r += steps
                } else if d == 2 { // West
                    if r >= 0 && r < rows {
                        let start = min(cols - 1, c - 1)
                        let end = max(0, c - steps)
                        if end <= start {
                            for col in stride(from: start, through: end, by: -1) {
                                res.append([r, col])
                            }
                        }
                    }
                    c -= steps
                } else { // North
                    if c >= 0 && c < cols {
                        let start = min(rows - 1, r - 1)
                        let end = max(0, r - steps)
                        if end <= start {
                            for row in stride(from: start, through: end, by: -1) {
                                res.append([row, c])
                            }
                        }
                    }
                    r -= steps
                }
                d = (d + 1) % 4
            }
            steps += 1
        }

        return res
    }
}
```

```rust
impl Solution {
    pub fn spiral_matrix_iii(rows: i32, cols: i32, r_start: i32, c_start: i32) -> Vec<Vec<i32>> {
        let total = (rows * cols) as usize;
        let mut res = Vec::with_capacity(total);
        let (mut r, mut c) = (r_start, c_start);
        let (mut steps, mut d) = (1, 0);
        res.push(vec![r, c]);

        while res.len() < total {
            for _ in 0..2 {
                match d {
                    0 => { // East
                        if r >= 0 && r < rows {
                            let start = 0.max(c + 1);
                            let end = (cols - 1).min(c + steps);
                            for col in start..=end {
                                res.push(vec![r, col]);
                            }
                        }
                        c += steps;
                    }
                    1 => { // South
                        if c >= 0 && c < cols {
                            let start = 0.max(r + 1);
                            let end = (rows - 1).min(r + steps);
                            for row in start..=end {
                                res.push(vec![row, c]);
                            }
                        }
                        r += steps;
                    }
                    2 => { // West
                        if r >= 0 && r < rows {
                            let start = (cols - 1).min(c - 1);
                            let end = 0.max(c - steps);
                            for col in (end..=start).rev() {
                                res.push(vec![r, col]);
                            }
                        }
                        c -= steps;
                    }
                    _ => { // North
                        if c >= 0 && c < cols {
                            let start = (rows - 1).min(r - 1);
                            let end = 0.max(r - steps);
                            for row in (end..=start).rev() {
                                res.push(vec![row, c]);
                            }
                        }
                        r -= steps;
                    }
                }
                d = (d + 1) % 4;
            }
            steps += 1;
        }

        res
    }
}
```

```typescript
class Solution {
    /**
     * @param {number} rows
     * @param {number} cols
     * @param {number} rStart
     * @param {number} cStart
     * @return {number[][]}
     */
    spiralMatrixIII(
        rows: number,
        cols: number,
        rStart: number,
        cStart: number,
    ): number[][] {
        const total = rows * cols;
        const res: number[][] = [[rStart, cStart]];
        let r = rStart,
            c = cStart;
        let steps = 1,
            d = 0;

        while (res.length < total) {
            for (let turn = 0; turn < 2; turn++) {
                if (d === 0) {
                    if (r >= 0 && r < rows) {
                        const start = Math.max(0, c + 1);
                        const end = Math.min(cols - 1, c + steps);
                        for (let col = start; col <= end; col++) {
                            res.push([r, col]);
                        }
                    }
                    c += steps;
                } else if (d === 1) {
                    if (c >= 0 && c < cols) {
                        const start = Math.max(0, r + 1);
                        const end = Math.min(rows - 1, r + steps);
                        for (let row = start; row <= end; row++) {
                            res.push([row, c]);
                        }
                    }
                    r += steps;
                } else if (d === 2) {
                    if (r >= 0 && r < rows) {
                        const start = Math.min(cols - 1, c - 1);
                        const end = Math.max(0, c - steps);
                        for (let col = start; col >= end; col--) {
                            res.push([r, col]);
                        }
                    }
                    c -= steps;
                } else {
                    if (c >= 0 && c < cols) {
                        const start = Math.min(rows - 1, r - 1);
                        const end = Math.max(0, r - steps);
                        for (let row = start; row >= end; row--) {
                            res.push([row, c]);
                        }
                    }
                    r -= steps;
                }
                d = (d + 1) % 4;
            }
            steps++;
        }

        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(R \cdot C)$
- Space complexity: $O(1)$ extra space, $O(R \cdot C)$ for the output array.

> Where $R$ is `rows` and $C$ is `cols`. Each of the $O(\max(R, C))$ spiral segments spends $O(1)$ time clipping plus $O(1)$ per in-bounds cell appended, for $O(R \cdot C + \max(R, C)) = O(R \cdot C)$ total time.

---

## Common Pitfalls

### Increasing Step Length Every Turn Instead of Every Two Turns

In a clockwise spiral starting from a single point, segment lengths follow the sequence `1, 1, 2, 2, 3, 3, 4, 4, ...`. Incrementing `steps` after every single turn breaks the spiral geometry and causes cells to be skipped or visited out of order.

### Stopping the Spiral Upon Leaving the Grid

Unlike Spiral Matrix I and II, leaving the matrix boundaries does not mean you should turn or stop. The spiral continues smoothly outside the grid and re-enters on later segments; you only filter out-of-bounds positions when appending to the result.

### Double-Counting or Missing the Starting Cell

When switching between checking bounds before moving versus after moving, it is easy to either forget `[rStart, cStart]` or record it twice. Either check bounds before advancing `(r, c)` on each step, or explicitly insert `[rStart, cStart]` once before the loop and check bounds only after advancing.
