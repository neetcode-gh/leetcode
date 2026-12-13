## Prerequisites

Before attempting this problem, you should be comfortable with:

- **2D Matrix Traversal** - Iterating over rows and columns of a character grid and tracking bounding coordinates
- **Depth-First Search (DFS)** - Exploring a 4-connected component in a grid using an explicit stack
- **Binary Search** - Finding the first or last index where a monotonic predicate changes value

---

## 1. Linear Scan

### Intuition

The smallest axis-aligned rectangle enclosing all black pixels is determined by four extreme coordinates: the topmost row (`top`), bottommost row (`bottom`), leftmost column (`left`), and rightmost column (`right`) that contain a `'1'`. Even without using the connectivity guarantee or the starting coordinate `(x, y)`, scanning every cell in the matrix and updating these four bounds whenever a `'1'` is encountered gives the exact bounding box.

### Algorithm

1. Initialize `top = bottom = x` and `left = right = y` (since `(x, y)` is guaranteed to be a black pixel).
2. Iterate over every row `r` from `0` to `m - 1` and every column `c` from `0` to `n - 1`.
3. Whenever `image[r][c] == '1'`, update `top = min(top, r)`, `bottom = max(bottom, r)`, `left = min(left, c)`, and `right = max(right, c)`.
4. Return `(bottom - top + 1) * (right - left + 1)`.

::tabs-start

```python
class Solution:
    def minArea(self, image: List[List[str]], x: int, y: int) -> int:
        m, n = len(image), len(image[0])
        top = bottom = x
        left = right = y

        for r in range(m):
            for c in range(n):
                if image[r][c] == '1':
                    top = min(top, r)
                    bottom = max(bottom, r)
                    left = min(left, c)
                    right = max(right, c)

        return (bottom - top + 1) * (right - left + 1)
```

```java
class Solution {
    public int minArea(char[][] image, int x, int y) {
        int m = image.length, n = image[0].length;
        int top = x, bottom = x, left = y, right = y;

        for (int r = 0; r < m; r++) {
            for (int c = 0; c < n; c++) {
                if (image[r][c] == '1') {
                    top = Math.min(top, r);
                    bottom = Math.max(bottom, r);
                    left = Math.min(left, c);
                    right = Math.max(right, c);
                }
            }
        }

        return (bottom - top + 1) * (right - left + 1);
    }
}
```

```cpp
class Solution {
public:
    int minArea(vector<vector<char>>& image, int x, int y) {
        int m = image.size(), n = image[0].size();
        int top = x, bottom = x, left = y, right = y;

        for (int r = 0; r < m; r++) {
            for (int c = 0; c < n; c++) {
                if (image[r][c] == '1') {
                    top = min(top, r);
                    bottom = max(bottom, r);
                    left = min(left, c);
                    right = max(right, c);
                }
            }
        }

        return (bottom - top + 1) * (right - left + 1);
    }
};
```

```javascript
class Solution {
    /**
     * @param {string[][]} image
     * @param {number} x
     * @param {number} y
     * @return {number}
     */
    minArea(image, x, y) {
        const m = image.length;
        const n = image[0].length;
        let top = x,
            bottom = x,
            left = y,
            right = y;

        for (let r = 0; r < m; r++) {
            for (let c = 0; c < n; c++) {
                if (image[r][c] === '1') {
                    top = Math.min(top, r);
                    bottom = Math.max(bottom, r);
                    left = Math.min(left, c);
                    right = Math.max(right, c);
                }
            }
        }

        return (bottom - top + 1) * (right - left + 1);
    }
}
```

```csharp
public class Solution {
    public int MinArea(char[][] image, int x, int y) {
        int m = image.Length, n = image[0].Length;
        int top = x, bottom = x, left = y, right = y;

        for (int r = 0; r < m; r++) {
            for (int c = 0; c < n; c++) {
                if (image[r][c] == '1') {
                    top = Math.Min(top, r);
                    bottom = Math.Max(bottom, r);
                    left = Math.Min(left, c);
                    right = Math.Max(right, c);
                }
            }
        }

        return (bottom - top + 1) * (right - left + 1);
    }
}
```

```go
func minArea(image [][]byte, x int, y int) int {
    m, n := len(image), len(image[0])
    top, bottom, left, right := x, x, y, y

    for r := 0; r < m; r++ {
        for c := 0; c < n; c++ {
            if image[r][c] == '1' {
                if r < top {
                    top = r
                }
                if r > bottom {
                    bottom = r
                }
                if c < left {
                    left = c
                }
                if c > right {
                    right = c
                }
            }
        }
    }

    return (bottom - top + 1) * (right - left + 1)
}
```

```kotlin
class Solution {
    fun minArea(image: Array<CharArray>, x: Int, y: Int): Int {
        val m = image.size
        val n = image[0].size
        var top = x
        var bottom = x
        var left = y
        var right = y

        for (r in 0 until m) {
            for (c in 0 until n) {
                if (image[r][c] == '1') {
                    top = minOf(top, r)
                    bottom = maxOf(bottom, r)
                    left = minOf(left, c)
                    right = maxOf(right, c)
                }
            }
        }

        return (bottom - top + 1) * (right - left + 1)
    }
}
```

```swift
class Solution {
    func minArea(_ image: [[Character]], _ x: Int, _ y: Int) -> Int {
        let m = image.count
        let n = image[0].count
        var top = x, bottom = x, left = y, right = y

        for r in 0..<m {
            for c in 0..<n {
                if image[r][c] == "1" {
                    top = min(top, r)
                    bottom = max(bottom, r)
                    left = min(left, c)
                    right = max(right, c)
                }
            }
        }

        return (bottom - top + 1) * (right - left + 1)
    }
}
```

```rust
impl Solution {
    pub fn min_area(image: Vec<Vec<char>>, x: i32, y: i32) -> i32 {
        let (m, n) = (image.len(), image[0].len());
        let (mut top, mut bottom) = (x as usize, x as usize);
        let (mut left, mut right) = (y as usize, y as usize);

        for r in 0..m {
            for c in 0..n {
                if image[r][c] == '1' {
                    top = top.min(r);
                    bottom = bottom.max(r);
                    left = left.min(c);
                    right = right.max(c);
                }
            }
        }

        ((bottom - top + 1) * (right - left + 1)) as i32
    }
}
```

```typescript
class Solution {
    /**
     * @param {string[][]} image
     * @param {number} x
     * @param {number} y
     * @return {number}
     */
    minArea(image: string[][], x: number, y: number): number {
        const m = image.length;
        const n = image[0].length;
        let top = x,
            bottom = x,
            left = y,
            right = y;

        for (let r = 0; r < m; r++) {
            for (let c = 0; c < n; c++) {
                if (image[r][c] === '1') {
                    top = Math.min(top, r);
                    bottom = Math.max(bottom, r);
                    left = Math.min(left, c);
                    right = Math.max(right, c);
                }
            }
        }

        return (bottom - top + 1) * (right - left + 1);
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(m \cdot n)$
- Space complexity: $O(1)$

> Where $m$ is the number of rows and $n$ is the number of columns in `image`.

---

## 2. Iterative Depth-First Search

### Intuition

All black pixels form a single 4-connected component containing `(x, y)`. Instead of inspecting white pixels far away from the region, we can start a traversal at `(x, y)` and visit only the connected black pixels. Using an explicit stack avoids recursion depth limits on long snake-shaped components, and a `visited` matrix leaves the input `image` unmodified.

### Algorithm

1. Create an `m x n` boolean `visited` grid, mark `(x, y)` as visited, and push `(x, y)` onto a stack.
2. Initialize `top = bottom = x` and `left = right = y`.
3. While the stack is not empty:
   - Pop `(r, c)` and update `top`, `bottom`, `left`, and `right`.
   - For each of the four orthogonal neighbors `(nr, nc)` that is within bounds, unvisited, and equal to `'1'`, mark it visited and push it onto the stack.
4. Return `(bottom - top + 1) * (right - left + 1)`.

::tabs-start

```python
class Solution:
    def minArea(self, image: List[List[str]], x: int, y: int) -> int:
        m, n = len(image), len(image[0])
        visited = [[False] * n for _ in range(m)]
        visited[x][y] = True
        stack = [(x, y)]
        top = bottom = x
        left = right = y
        directions = [(1, 0), (-1, 0), (0, 1), (0, -1)]

        while stack:
            r, c = stack.pop()
            top = min(top, r)
            bottom = max(bottom, r)
            left = min(left, c)
            right = max(right, c)

            for dr, dc in directions:
                nr, nc = r + dr, c + dc
                if 0 <= nr < m and 0 <= nc < n and not visited[nr][nc] and image[nr][nc] == '1':
                    visited[nr][nc] = True
                    stack.append((nr, nc))

        return (bottom - top + 1) * (right - left + 1)
```

```java
class Solution {
    public int minArea(char[][] image, int x, int y) {
        int m = image.length, n = image[0].length;
        boolean[][] visited = new boolean[m][n];
        visited[x][y] = true;
        Deque<int[]> stack = new ArrayDeque<>();
        stack.push(new int[] {x, y});
        int top = x, bottom = x, left = y, right = y;
        int[][] dirs = {{1, 0}, {-1, 0}, {0, 1}, {0, -1}};

        while (!stack.isEmpty()) {
            int[] cell = stack.pop();
            int r = cell[0], c = cell[1];
            top = Math.min(top, r);
            bottom = Math.max(bottom, r);
            left = Math.min(left, c);
            right = Math.max(right, c);

            for (int[] d : dirs) {
                int nr = r + d[0], nc = c + d[1];
                if (nr >= 0 && nr < m && nc >= 0 && nc < n
                    && !visited[nr][nc] && image[nr][nc] == '1') {
                    visited[nr][nc] = true;
                    stack.push(new int[] {nr, nc});
                }
            }
        }

        return (bottom - top + 1) * (right - left + 1);
    }
}
```

```cpp
class Solution {
public:
    int minArea(vector<vector<char>>& image, int x, int y) {
        int m = image.size(), n = image[0].size();
        vector<vector<bool>> visited(m, vector<bool>(n, false));
        visited[x][y] = true;
        vector<pair<int, int>> stack = {{x, y}};
        int top = x, bottom = x, left = y, right = y;
        int dirs[4][2] = {{1, 0}, {-1, 0}, {0, 1}, {0, -1}};

        while (!stack.empty()) {
            auto [r, c] = stack.back();
            stack.pop_back();
            top = min(top, r);
            bottom = max(bottom, r);
            left = min(left, c);
            right = max(right, c);

            for (auto& d : dirs) {
                int nr = r + d[0], nc = c + d[1];
                if (nr >= 0 && nr < m && nc >= 0 && nc < n
                    && !visited[nr][nc] && image[nr][nc] == '1') {
                    visited[nr][nc] = true;
                    stack.push_back({nr, nc});
                }
            }
        }

        return (bottom - top + 1) * (right - left + 1);
    }
};
```

```javascript
class Solution {
    /**
     * @param {string[][]} image
     * @param {number} x
     * @param {number} y
     * @return {number}
     */
    minArea(image, x, y) {
        const m = image.length;
        const n = image[0].length;
        const visited = Array.from({ length: m }, () => Array(n).fill(false));
        visited[x][y] = true;
        const stack = [[x, y]];
        let top = x,
            bottom = x,
            left = y,
            right = y;
        const dirs = [
            [1, 0],
            [-1, 0],
            [0, 1],
            [0, -1],
        ];

        while (stack.length > 0) {
            const [r, c] = stack.pop();
            top = Math.min(top, r);
            bottom = Math.max(bottom, r);
            left = Math.min(left, c);
            right = Math.max(right, c);

            for (const [dr, dc] of dirs) {
                const nr = r + dr;
                const nc = c + dc;
                if (
                    nr >= 0 &&
                    nr < m &&
                    nc >= 0 &&
                    nc < n &&
                    !visited[nr][nc] &&
                    image[nr][nc] === '1'
                ) {
                    visited[nr][nc] = true;
                    stack.push([nr, nc]);
                }
            }
        }

        return (bottom - top + 1) * (right - left + 1);
    }
}
```

```csharp
public class Solution {
    public int MinArea(char[][] image, int x, int y) {
        int m = image.Length, n = image[0].Length;
        bool[,] visited = new bool[m, n];
        visited[x, y] = true;
        var stack = new Stack<(int, int)>();
        stack.Push((x, y));
        int top = x, bottom = x, left = y, right = y;
        int[][] dirs = { new[] { 1, 0 }, new[] { -1, 0 }, new[] { 0, 1 }, new[] { 0, -1 } };

        while (stack.Count > 0) {
            var (r, c) = stack.Pop();
            top = Math.Min(top, r);
            bottom = Math.Max(bottom, r);
            left = Math.Min(left, c);
            right = Math.Max(right, c);

            foreach (var d in dirs) {
                int nr = r + d[0], nc = c + d[1];
                if (nr >= 0 && nr < m && nc >= 0 && nc < n
                    && !visited[nr, nc] && image[nr][nc] == '1') {
                    visited[nr, nc] = true;
                    stack.Push((nr, nc));
                }
            }
        }

        return (bottom - top + 1) * (right - left + 1);
    }
}
```

```go
func minArea(image [][]byte, x int, y int) int {
    m, n := len(image), len(image[0])
    visited := make([][]bool, m)
    for i := range visited {
        visited[i] = make([]bool, n)
    }
    visited[x][y] = true
    stack := [][2]int{{x, y}}
    top, bottom, left, right := x, x, y, y
    dirs := [4][2]int{{1, 0}, {-1, 0}, {0, 1}, {0, -1}}

    for len(stack) > 0 {
        cell := stack[len(stack)-1]
        stack = stack[:len(stack)-1]
        r, c := cell[0], cell[1]
        if r < top {
            top = r
        }
        if r > bottom {
            bottom = r
        }
        if c < left {
            left = c
        }
        if c > right {
            right = c
        }

        for _, d := range dirs {
            nr, nc := r+d[0], c+d[1]
            if nr >= 0 && nr < m && nc >= 0 && nc < n && !visited[nr][nc] && image[nr][nc] == '1' {
                visited[nr][nc] = true
                stack = append(stack, [2]int{nr, nc})
            }
        }
    }

    return (bottom - top + 1) * (right - left + 1)
}
```

```kotlin
class Solution {
    fun minArea(image: Array<CharArray>, x: Int, y: Int): Int {
        val m = image.size
        val n = image[0].size
        val visited = Array(m) { BooleanArray(n) }
        visited[x][y] = true
        val stack = mutableListOf(x to y)
        var top = x
        var bottom = x
        var left = y
        var right = y
        val dirs = arrayOf(1 to 0, -1 to 0, 0 to 1, 0 to -1)

        while (stack.isNotEmpty()) {
            val (r, c) = stack.removeAt(stack.lastIndex)
            top = minOf(top, r)
            bottom = maxOf(bottom, r)
            left = minOf(left, c)
            right = maxOf(right, c)

            for ((dr, dc) in dirs) {
                val nr = r + dr
                val nc = c + dc
                if (nr in 0 until m && nc in 0 until n && !visited[nr][nc] && image[nr][nc] == '1') {
                    visited[nr][nc] = true
                    stack.add(nr to nc)
                }
            }
        }

        return (bottom - top + 1) * (right - left + 1)
    }
}
```

```swift
class Solution {
    func minArea(_ image: [[Character]], _ x: Int, _ y: Int) -> Int {
        let m = image.count
        let n = image[0].count
        var visited = Array(repeating: Array(repeating: false, count: n), count: m)
        visited[x][y] = true
        var stack = [(x, y)]
        var top = x, bottom = x, left = y, right = y
        let dirs = [(1, 0), (-1, 0), (0, 1), (0, -1)]

        while !stack.isEmpty {
            let (r, c) = stack.removeLast()
            top = min(top, r)
            bottom = max(bottom, r)
            left = min(left, c)
            right = max(right, c)

            for (dr, dc) in dirs {
                let nr = r + dr
                let nc = c + dc
                if nr >= 0 && nr < m && nc >= 0 && nc < n && !visited[nr][nc] && image[nr][nc] == "1" {
                    visited[nr][nc] = true
                    stack.append((nr, nc))
                }
            }
        }

        return (bottom - top + 1) * (right - left + 1)
    }
}
```

```rust
impl Solution {
    pub fn min_area(image: Vec<Vec<char>>, x: i32, y: i32) -> i32 {
        let (m, n) = (image.len(), image[0].len());
        let mut visited = vec![vec![false; n]; m];
        let (sx, sy) = (x as usize, y as usize);
        visited[sx][sy] = true;
        let mut stack = vec![(sx, sy)];
        let (mut top, mut bottom) = (sx, sx);
        let (mut left, mut right) = (sy, sy);
        let dirs: [(isize, isize); 4] = [(1, 0), (-1, 0), (0, 1), (0, -1)];

        while let Some((r, c)) = stack.pop() {
            top = top.min(r);
            bottom = bottom.max(r);
            left = left.min(c);
            right = right.max(c);

            for (dr, dc) in dirs {
                let nr = r as isize + dr;
                let nc = c as isize + dc;
                if nr >= 0 && nr < m as isize && nc >= 0 && nc < n as isize {
                    let (ur, uc) = (nr as usize, nc as usize);
                    if !visited[ur][uc] && image[ur][uc] == '1' {
                        visited[ur][uc] = true;
                        stack.push((ur, uc));
                    }
                }
            }
        }

        ((bottom - top + 1) * (right - left + 1)) as i32
    }
}
```

```typescript
class Solution {
    /**
     * @param {string[][]} image
     * @param {number} x
     * @param {number} y
     * @return {number}
     */
    minArea(image: string[][], x: number, y: number): number {
        const m = image.length;
        const n = image[0].length;
        const visited: boolean[][] = Array.from({ length: m }, () =>
            Array(n).fill(false),
        );
        visited[x][y] = true;
        const stack: [number, number][] = [[x, y]];
        let top = x,
            bottom = x,
            left = y,
            right = y;
        const dirs: [number, number][] = [
            [1, 0],
            [-1, 0],
            [0, 1],
            [0, -1],
        ];

        while (stack.length > 0) {
            const [r, c] = stack.pop()!;
            top = Math.min(top, r);
            bottom = Math.max(bottom, r);
            left = Math.min(left, c);
            right = Math.max(right, c);

            for (const [dr, dc] of dirs) {
                const nr = r + dr;
                const nc = c + dc;
                if (
                    nr >= 0 &&
                    nr < m &&
                    nc >= 0 &&
                    nc < n &&
                    !visited[nr][nc] &&
                    image[nr][nc] === '1'
                ) {
                    visited[nr][nc] = true;
                    stack.push([nr, nc]);
                }
            }
        }

        return (bottom - top + 1) * (right - left + 1);
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(m \cdot n)$
- Space complexity: $O(m \cdot n)$

> Where $m$ is the number of rows and $n$ is the number of columns in `image`. Although only the connected black pixels and their immediate neighbors are explored, in the worst case nearly all $m \cdot n$ cells are black.

---

## 3. Binary Search

### Intuition

Because all black pixels form a single connected component, projecting the component onto the vertical axis yields a single contiguous interval of rows containing at least one `'1'`, and row `x` lies inside it. Likewise, projecting onto the horizontal axis yields a single contiguous interval of columns containing `'1'`, and column `y` lies inside it.

This monotonicity lets us binary search each of the four boundaries independently without scanning the entire matrix:
- In rows `[0, x]`, the predicate "row has a `'1'`" transitions from `false` to `true` at `top`.
- In rows `[x, m]`, the predicate transitions from `true` to `false` at `bottom` (the first all-zero row below `x`, or `m`).
- In columns `[0, y]`, "column has a `'1'`" transitions from `false` to `true` at `left`.
- In columns `[y, n]`, it transitions from `true` to `false` at `right` (the first all-zero column to the right of `y`, or `n`).

### Algorithm

1. Define a helper `boundary(lo, hi, isRow, wantBlack)` that performs binary search on `[lo, hi)`:
   - Compute `mid = lo + (hi - lo) // 2`.
   - Scan row `mid` (if `isRow`) or column `mid` (otherwise) to check whether any cell equals `'1'`.
   - If `hasBlack == wantBlack`, shrink the right half (`hi = mid`); otherwise move `lo = mid + 1`.
   - Return `lo`.
2. Compute:
   - `top = boundary(0, x, true, true)`
   - `bottom = boundary(x, m, true, false)`
   - `left = boundary(0, y, false, true)`
   - `right = boundary(y, n, false, false)`
3. Return `(bottom - top) * (right - left)`.

::tabs-start

```python
class Solution:
    def minArea(self, image: List[List[str]], x: int, y: int) -> int:
        m, n = len(image), len(image[0])

        def boundary(lo: int, hi: int, is_row: bool, want_black: bool) -> int:
            while lo < hi:
                mid = lo + (hi - lo) // 2
                if is_row:
                    has_black = any(image[mid][c] == '1' for c in range(n))
                else:
                    has_black = any(image[r][mid] == '1' for r in range(m))

                if has_black == want_black:
                    hi = mid
                else:
                    lo = mid + 1
            return lo

        top = boundary(0, x, True, True)
        bottom = boundary(x, m, True, False)
        left = boundary(0, y, False, True)
        right = boundary(y, n, False, False)

        return (bottom - top) * (right - left)
```

```java
class Solution {
    private int boundary(char[][] image, int lo, int hi, boolean isRow, boolean wantBlack) {
        int limit = isRow ? image[0].length : image.length;
        while (lo < hi) {
            int mid = lo + (hi - lo) / 2;
            boolean hasBlack = false;
            for (int k = 0; k < limit; k++) {
                if ((isRow ? image[mid][k] : image[k][mid]) == '1') {
                    hasBlack = true;
                    break;
                }
            }
            if (hasBlack == wantBlack) {
                hi = mid;
            } else {
                lo = mid + 1;
            }
        }
        return lo;
    }

    public int minArea(char[][] image, int x, int y) {
        int m = image.length, n = image[0].length;
        int top = boundary(image, 0, x, true, true);
        int bottom = boundary(image, x, m, true, false);
        int left = boundary(image, 0, y, false, true);
        int right = boundary(image, y, n, false, false);
        return (bottom - top) * (right - left);
    }
}
```

```cpp
class Solution {
public:
    int minArea(vector<vector<char>>& image, int x, int y) {
        int m = image.size(), n = image[0].size();

        auto boundary = [&](int lo, int hi, bool isRow, bool wantBlack) {
            int limit = isRow ? n : m;
            while (lo < hi) {
                int mid = lo + (hi - lo) / 2;
                bool hasBlack = false;
                for (int k = 0; k < limit; k++) {
                    if ((isRow ? image[mid][k] : image[k][mid]) == '1') {
                        hasBlack = true;
                        break;
                    }
                }
                if (hasBlack == wantBlack) {
                    hi = mid;
                } else {
                    lo = mid + 1;
                }
            }
            return lo;
        };

        int top = boundary(0, x, true, true);
        int bottom = boundary(x, m, true, false);
        int left = boundary(0, y, false, true);
        int right = boundary(y, n, false, false);

        return (bottom - top) * (right - left);
    }
};
```

```javascript
class Solution {
    /**
     * @param {string[][]} image
     * @param {number} x
     * @param {number} y
     * @return {number}
     */
    minArea(image, x, y) {
        const m = image.length;
        const n = image[0].length;

        const boundary = (lo, hi, isRow, wantBlack) => {
            const limit = isRow ? n : m;
            while (lo < hi) {
                const mid = lo + Math.floor((hi - lo) / 2);
                let hasBlack = false;
                for (let k = 0; k < limit; k++) {
                    if ((isRow ? image[mid][k] : image[k][mid]) === '1') {
                        hasBlack = true;
                        break;
                    }
                }
                if (hasBlack === wantBlack) {
                    hi = mid;
                } else {
                    lo = mid + 1;
                }
            }
            return lo;
        };

        const top = boundary(0, x, true, true);
        const bottom = boundary(x, m, true, false);
        const left = boundary(0, y, false, true);
        const right = boundary(y, n, false, false);

        return (bottom - top) * (right - left);
    }
}
```

```csharp
public class Solution {
    public int MinArea(char[][] image, int x, int y) {
        int m = image.Length, n = image[0].Length;

        int Boundary(int lo, int hi, bool isRow, bool wantBlack) {
            int limit = isRow ? n : m;
            while (lo < hi) {
                int mid = lo + (hi - lo) / 2;
                bool hasBlack = false;
                for (int k = 0; k < limit; k++) {
                    if ((isRow ? image[mid][k] : image[k][mid]) == '1') {
                        hasBlack = true;
                        break;
                    }
                }
                if (hasBlack == wantBlack) {
                    hi = mid;
                } else {
                    lo = mid + 1;
                }
            }
            return lo;
        }

        int top = Boundary(0, x, true, true);
        int bottom = Boundary(x, m, true, false);
        int left = Boundary(0, y, false, true);
        int right = Boundary(y, n, false, false);

        return (bottom - top) * (right - left);
    }
}
```

```go
func minArea(image [][]byte, x int, y int) int {
    m, n := len(image), len(image[0])

    boundary := func(lo, hi int, isRow, wantBlack bool) int {
        limit := m
        if isRow {
            limit = n
        }
        for lo < hi {
            mid := lo + (hi-lo)/2
            hasBlack := false
            for k := 0; k < limit; k++ {
                var cell byte
                if isRow {
                    cell = image[mid][k]
                } else {
                    cell = image[k][mid]
                }
                if cell == '1' {
                    hasBlack = true
                    break
                }
            }
            if hasBlack == wantBlack {
                hi = mid
            } else {
                lo = mid + 1
            }
        }
        return lo
    }

    top := boundary(0, x, true, true)
    bottom := boundary(x, m, true, false)
    left := boundary(0, y, false, true)
    right := boundary(y, n, false, false)

    return (bottom - top) * (right - left)
}
```

```kotlin
class Solution {
    fun minArea(image: Array<CharArray>, x: Int, y: Int): Int {
        val m = image.size
        val n = image[0].size

        fun boundary(start: Int, end: Int, isRow: Boolean, wantBlack: Boolean): Int {
            var lo = start
            var hi = end
            val limit = if (isRow) n else m
            while (lo < hi) {
                val mid = lo + (hi - lo) / 2
                var hasBlack = false
                for (k in 0 until limit) {
                    if ((if (isRow) image[mid][k] else image[k][mid]) == '1') {
                        hasBlack = true
                        break
                    }
                }
                if (hasBlack == wantBlack) {
                    hi = mid
                } else {
                    lo = mid + 1
                }
            }
            return lo
        }

        val top = boundary(0, x, true, true)
        val bottom = boundary(x, m, true, false)
        val left = boundary(0, y, false, true)
        val right = boundary(y, n, false, false)

        return (bottom - top) * (right - left)
    }
}
```

```swift
class Solution {
    func minArea(_ image: [[Character]], _ x: Int, _ y: Int) -> Int {
        let m = image.count
        let n = image[0].count

        func boundary(_ start: Int, _ end: Int, _ isRow: Bool, _ wantBlack: Bool) -> Int {
            var lo = start
            var hi = end
            let limit = isRow ? n : m
            while lo < hi {
                let mid = lo + (hi - lo) / 2
                var hasBlack = false
                for k in 0..<limit {
                    if (isRow ? image[mid][k] : image[k][mid]) == "1" {
                        hasBlack = true
                        break
                    }
                }
                if hasBlack == wantBlack {
                    hi = mid
                } else {
                    lo = mid + 1
                }
            }
            return lo
        }

        let top = boundary(0, x, true, true)
        let bottom = boundary(x, m, true, false)
        let left = boundary(0, y, false, true)
        let right = boundary(y, n, false, false)

        return (bottom - top) * (right - left)
    }
}
```

```rust
impl Solution {
    pub fn min_area(image: Vec<Vec<char>>, x: i32, y: i32) -> i32 {
        let (m, n) = (image.len(), image[0].len());

        let boundary = |mut lo: usize, mut hi: usize, is_row: bool, want_black: bool| {
            let limit = if is_row { n } else { m };
            while lo < hi {
                let mid = lo + (hi - lo) / 2;
                let has_black = (0..limit).any(|k| {
                    if is_row {
                        image[mid][k] == '1'
                    } else {
                        image[k][mid] == '1'
                    }
                });
                if has_black == want_black {
                    hi = mid;
                } else {
                    lo = mid + 1;
                }
            }
            lo
        };

        let top = boundary(0, x as usize, true, true);
        let bottom = boundary(x as usize, m, true, false);
        let left = boundary(0, y as usize, false, true);
        let right = boundary(y as usize, n, false, false);

        ((bottom - top) * (right - left)) as i32
    }
}
```

```typescript
class Solution {
    /**
     * @param {string[][]} image
     * @param {number} x
     * @param {number} y
     * @return {number}
     */
    minArea(image: string[][], x: number, y: number): number {
        const m = image.length;
        const n = image[0].length;

        const boundary = (
            lo: number,
            hi: number,
            isRow: boolean,
            wantBlack: boolean,
        ): number => {
            const limit = isRow ? n : m;
            while (lo < hi) {
                const mid = lo + Math.floor((hi - lo) / 2);
                let hasBlack = false;
                for (let k = 0; k < limit; k++) {
                    if ((isRow ? image[mid][k] : image[k][mid]) === '1') {
                        hasBlack = true;
                        break;
                    }
                }
                if (hasBlack === wantBlack) {
                    hi = mid;
                } else {
                    lo = mid + 1;
                }
            }
            return lo;
        };

        const top = boundary(0, x, true, true);
        const bottom = boundary(x, m, true, false);
        const left = boundary(0, y, false, true);
        const right = boundary(y, n, false, false);

        return (bottom - top) * (right - left);
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(m \log n + n \log m)$
- Space complexity: $O(1)$

> Where $m$ is the number of rows and $n$ is the number of columns in `image`. Finding `top` and `bottom` runs $O(\log m)$ row scans of length $n$, and finding `left` and `right` runs $O(\log n)$ column scans of length $m$.

---

## Common Pitfalls

### Off-by-One Errors in Exclusive vs. Inclusive Bounds

In the binary search approach, `top` and `left` are inclusive indices (the first row/column with a `'1'`), whereas `bottom` and `right` are exclusive indices (the first row/column after `x`/`y` without a `'1'`, up to `m` or `n`). Adding `+ 1` to `(bottom - top)` or initializing `hi = m - 1` instead of `hi = m` causes wrong areas whenever black pixels touch the last row or last column.

### Swapping Row and Column Dimensions When Scanning

When checking whether a row contains a black pixel, you must iterate across all `n` columns (`image[mid][k]` for `0 <= k < n`), whereas checking a column iterates across all `m` rows (`image[k][mid]` for `0 <= k < m`). Mixing up `m` and `n` causes out-of-bounds errors on non-square matrices.

### Stack Overflow from Recursive DFS on Large Grids

A `100 x 100` matrix can hold a single winding component of over `5,000` black pixels, which exceeds the default recursion limit in languages like Python. Prefer iterative traversal with an explicit stack, or use the binary search approach which requires $O(1)$ space.
