## Prerequisites

Before attempting this problem, you should be comfortable with:

- **2D Grid Graph Traversal (BFS/DFS)** - Counting connected components of open cells in a matrix
- **Union-Find (Disjoint Set Union)** - Merging connected components and detecting cycles efficiently
- **Planar Graph Geometry** - Understanding how diagonal lines partition unit squares and how closed cycles create regions

---

## 1. Grid Upscaling (3x3) + Breadth First Search

### Intuition

Diagonal slashes cut through the interior of each cell, making standard 4-directional traversal on the original `n x n` grid impossible. By expanding each cell into a `3 x 3` block of subcells, we can draw `'/'` as three blocked cells along the anti-diagonal and `'\\'` as three blocked cells along the main diagonal. A `3 x 3` scale (rather than `2 x 2`) guarantees that narrow diagonal channels remain 4-directionally connected while slashes cleanly block opposite sides. Once upscaled, counting regions becomes counting connected components of open cells with BFS.

### Algorithm

1. Create a `3n x 3n` boolean matrix `blocked` initialized to `false`.
2. For each cell `(r, c)` in `grid`:
    - If `grid[r][c] == '/'`, mark `(3r, 3c + 2)`, `(3r + 1, 3c + 1)`, and `(3r + 2, 3c)` as blocked.
    - If `grid[r][c] == '\\'`, mark `(3r, 3c)`, `(3r + 1, 3c + 1)`, and `(3r + 2, 3c + 2)` as blocked.
3. Iterate through every cell `(r, c)` in the `3n x 3n` grid:
    - If `blocked[r][c]` is `false`, increment `regions` and run BFS from `(r, c)` to mark all 4-directionally reachable open cells as `true`.
4. Return `regions`.

::tabs-start

```python
class Solution:
    def regionsBySlashes(self, grid: List[str]) -> int:
        n = len(grid)
        size = 3 * n
        blocked = [[False] * size for _ in range(size)]

        for r in range(n):
            for c in range(n):
                if grid[r][c] == '/':
                    blocked[3 * r][3 * c + 2] = True
                    blocked[3 * r + 1][3 * c + 1] = True
                    blocked[3 * r + 2][3 * c] = True
                elif grid[r][c] == '\\':
                    blocked[3 * r][3 * c] = True
                    blocked[3 * r + 1][3 * c + 1] = True
                    blocked[3 * r + 2][3 * c + 2] = True

        directions = [(1, 0), (-1, 0), (0, 1), (0, -1)]
        regions = 0

        for r in range(size):
            for c in range(size):
                if blocked[r][c]:
                    continue
                regions += 1
                blocked[r][c] = True
                queue = deque([(r, c)])
                while queue:
                    cr, cc = queue.popleft()
                    for dr, dc in directions:
                        nr, nc = cr + dr, cc + dc
                        if 0 <= nr < size and 0 <= nc < size and not blocked[nr][nc]:
                            blocked[nr][nc] = True
                            queue.append((nr, nc))

        return regions
```

```java
public class Solution {
    public int regionsBySlashes(String[] grid) {
        int n = grid.length;
        int size = 3 * n;
        boolean[][] blocked = new boolean[size][size];

        for (int r = 0; r < n; r++) {
            for (int c = 0; c < n; c++) {
                char ch = grid[r].charAt(c);
                if (ch == '/') {
                    blocked[3 * r][3 * c + 2] = true;
                    blocked[3 * r + 1][3 * c + 1] = true;
                    blocked[3 * r + 2][3 * c] = true;
                } else if (ch == '\\') {
                    blocked[3 * r][3 * c] = true;
                    blocked[3 * r + 1][3 * c + 1] = true;
                    blocked[3 * r + 2][3 * c + 2] = true;
                }
            }
        }

        int[][] dirs = {{1, 0}, {-1, 0}, {0, 1}, {0, -1}};
        int regions = 0;

        for (int r = 0; r < size; r++) {
            for (int c = 0; c < size; c++) {
                if (blocked[r][c]) continue;
                regions++;
                blocked[r][c] = true;
                Queue<int[]> queue = new ArrayDeque<>();
                queue.offer(new int[]{r, c});
                while (!queue.isEmpty()) {
                    int[] curr = queue.poll();
                    for (int[] d : dirs) {
                        int nr = curr[0] + d[0], nc = curr[1] + d[1];
                        if (nr >= 0 && nr < size && nc >= 0 && nc < size && !blocked[nr][nc]) {
                            blocked[nr][nc] = true;
                            queue.offer(new int[]{nr, nc});
                        }
                    }
                }
            }
        }

        return regions;
    }
}
```

```cpp
class Solution {
public:
    int regionsBySlashes(vector<string>& grid) {
        int n = grid.size();
        int size = 3 * n;
        vector<vector<bool>> blocked(size, vector<bool>(size, false));

        for (int r = 0; r < n; r++) {
            for (int c = 0; c < n; c++) {
                if (grid[r][c] == '/') {
                    blocked[3 * r][3 * c + 2] = true;
                    blocked[3 * r + 1][3 * c + 1] = true;
                    blocked[3 * r + 2][3 * c] = true;
                } else if (grid[r][c] == '\\') {
                    blocked[3 * r][3 * c] = true;
                    blocked[3 * r + 1][3 * c + 1] = true;
                    blocked[3 * r + 2][3 * c + 2] = true;
                }
            }
        }

        int dirs[4][2] = {{1, 0}, {-1, 0}, {0, 1}, {0, -1}};
        int regions = 0;

        for (int r = 0; r < size; r++) {
            for (int c = 0; c < size; c++) {
                if (blocked[r][c]) continue;
                regions++;
                blocked[r][c] = true;
                queue<pair<int, int>> q;
                q.push({r, c});
                while (!q.empty()) {
                    auto [cr, cc] = q.front();
                    q.pop();
                    for (auto& d : dirs) {
                        int nr = cr + d[0], nc = cc + d[1];
                        if (nr >= 0 && nr < size && nc >= 0 && nc < size && !blocked[nr][nc]) {
                            blocked[nr][nc] = true;
                            q.push({nr, nc});
                        }
                    }
                }
            }
        }

        return regions;
    }
};
```

```javascript
class Solution {
    /**
     * @param {string[]} grid
     * @return {number}
     */
    regionsBySlashes(grid) {
        const n = grid.length;
        const size = 3 * n;
        const blocked = Array.from({ length: size }, () =>
            new Array(size).fill(false)
        );

        for (let r = 0; r < n; r++) {
            for (let c = 0; c < n; c++) {
                if (grid[r][c] === '/') {
                    blocked[3 * r][3 * c + 2] = true;
                    blocked[3 * r + 1][3 * c + 1] = true;
                    blocked[3 * r + 2][3 * c] = true;
                } else if (grid[r][c] === '\\') {
                    blocked[3 * r][3 * c] = true;
                    blocked[3 * r + 1][3 * c + 1] = true;
                    blocked[3 * r + 2][3 * c + 2] = true;
                }
            }
        }

        const dirs = [
            [1, 0],
            [-1, 0],
            [0, 1],
            [0, -1],
        ];
        let regions = 0;

        for (let r = 0; r < size; r++) {
            for (let c = 0; c < size; c++) {
                if (blocked[r][c]) continue;
                regions++;
                blocked[r][c] = true;
                const queue = [[r, c]];
                let head = 0;
                while (head < queue.length) {
                    const [cr, cc] = queue[head++];
                    for (const [dr, dc] of dirs) {
                        const nr = cr + dr;
                        const nc = cc + dc;
                        if (
                            nr >= 0 &&
                            nr < size &&
                            nc >= 0 &&
                            nc < size &&
                            !blocked[nr][nc]
                        ) {
                            blocked[nr][nc] = true;
                            queue.push([nr, nc]);
                        }
                    }
                }
            }
        }

        return regions;
    }
}
```

```csharp
public class Solution {
    public int RegionsBySlashes(string[] grid) {
        int n = grid.Length;
        int size = 3 * n;
        var blocked = new bool[size, size];

        for (int r = 0; r < n; r++) {
            for (int c = 0; c < n; c++) {
                char ch = grid[r][c];
                if (ch == '/') {
                    blocked[3 * r, 3 * c + 2] = true;
                    blocked[3 * r + 1, 3 * c + 1] = true;
                    blocked[3 * r + 2, 3 * c] = true;
                } else if (ch == '\\') {
                    blocked[3 * r, 3 * c] = true;
                    blocked[3 * r + 1, 3 * c + 1] = true;
                    blocked[3 * r + 2, 3 * c + 2] = true;
                }
            }
        }

        int[][] dirs = {
            new[] { 1, 0 }, new[] { -1, 0 }, new[] { 0, 1 }, new[] { 0, -1 }
        };
        int regions = 0;

        for (int r = 0; r < size; r++) {
            for (int c = 0; c < size; c++) {
                if (blocked[r, c]) continue;
                regions++;
                blocked[r, c] = true;
                var queue = new Queue<(int, int)>();
                queue.Enqueue((r, c));
                while (queue.Count > 0) {
                    var (cr, cc) = queue.Dequeue();
                    foreach (var d in dirs) {
                        int nr = cr + d[0], nc = cc + d[1];
                        if (nr >= 0 && nr < size && nc >= 0 && nc < size && !blocked[nr, nc]) {
                            blocked[nr, nc] = true;
                            queue.Enqueue((nr, nc));
                        }
                    }
                }
            }
        }

        return regions;
    }
}
```

```go
func regionsBySlashes(grid []string) int {
    n := len(grid)
    size := 3 * n
    blocked := make([][]bool, size)
    for i := range blocked {
        blocked[i] = make([]bool, size)
    }

    for r := 0; r < n; r++ {
        for c := 0; c < n; c++ {
            if grid[r][c] == '/' {
                blocked[3*r][3*c+2] = true
                blocked[3*r+1][3*c+1] = true
                blocked[3*r+2][3*c] = true
            } else if grid[r][c] == '\\' {
                blocked[3*r][3*c] = true
                blocked[3*r+1][3*c+1] = true
                blocked[3*r+2][3*c+2] = true
            }
        }
    }

    dirs := [4][2]int{{1, 0}, {-1, 0}, {0, 1}, {0, -1}}
    regions := 0

    for r := 0; r < size; r++ {
        for c := 0; c < size; c++ {
            if blocked[r][c] {
                continue
            }
            regions++
            blocked[r][c] = true
            queue := [][2]int{{r, c}}
            for head := 0; head < len(queue); head++ {
                cr, cc := queue[head][0], queue[head][1]
                for _, d := range dirs {
                    nr, nc := cr+d[0], cc+d[1]
                    if nr >= 0 && nr < size && nc >= 0 && nc < size && !blocked[nr][nc] {
                        blocked[nr][nc] = true
                        queue = append(queue, [2]int{nr, nc})
                    }
                }
            }
        }
    }

    return regions
}
```

```kotlin
class Solution {
    fun regionsBySlashes(grid: Array<String>): Int {
        val n = grid.size
        val size = 3 * n
        val blocked = Array(size) { BooleanArray(size) }

        for (r in 0 until n) {
            for (c in 0 until n) {
                when (grid[r][c]) {
                    '/' -> {
                        blocked[3 * r][3 * c + 2] = true
                        blocked[3 * r + 1][3 * c + 1] = true
                        blocked[3 * r + 2][3 * c] = true
                    }
                    '\\' -> {
                        blocked[3 * r][3 * c] = true
                        blocked[3 * r + 1][3 * c + 1] = true
                        blocked[3 * r + 2][3 * c + 2] = true
                    }
                }
            }
        }

        val dirs = arrayOf(
            intArrayOf(1, 0), intArrayOf(-1, 0), intArrayOf(0, 1), intArrayOf(0, -1)
        )
        var regions = 0

        for (r in 0 until size) {
            for (c in 0 until size) {
                if (blocked[r][c]) continue
                regions++
                blocked[r][c] = true
                val queue = ArrayDeque<IntArray>()
                queue.addLast(intArrayOf(r, c))
                while (queue.isNotEmpty()) {
                    val (cr, cc) = queue.removeFirst()
                    for (d in dirs) {
                        val nr = cr + d[0]
                        val nc = cc + d[1]
                        if (nr in 0 until size && nc in 0 until size && !blocked[nr][nc]) {
                            blocked[nr][nc] = true
                            queue.addLast(intArrayOf(nr, nc))
                        }
                    }
                }
            }
        }

        return regions
    }
}
```

```swift
class Solution {
    func regionsBySlashes(_ grid: [String]) -> Int {
        let n = grid.count
        let size = 3 * n
        var blocked = Array(repeating: Array(repeating: false, count: size), count: size)

        for r in 0..<n {
            let row = Array(grid[r])
            for c in 0..<n {
                if row[c] == "/" {
                    blocked[3 * r][3 * c + 2] = true
                    blocked[3 * r + 1][3 * c + 1] = true
                    blocked[3 * r + 2][3 * c] = true
                } else if row[c] == "\\" {
                    blocked[3 * r][3 * c] = true
                    blocked[3 * r + 1][3 * c + 1] = true
                    blocked[3 * r + 2][3 * c + 2] = true
                }
            }
        }

        let dirs = [(1, 0), (-1, 0), (0, 1), (0, -1)]
        var regions = 0

        for r in 0..<size {
            for c in 0..<size {
                if blocked[r][c] { continue }
                regions += 1
                blocked[r][c] = true
                var queue = [(r, c)]
                var head = 0
                while head < queue.count {
                    let (cr, cc) = queue[head]
                    head += 1
                    for (dr, dc) in dirs {
                        let nr = cr + dr
                        let nc = cc + dc
                        if nr >= 0 && nr < size && nc >= 0 && nc < size && !blocked[nr][nc] {
                            blocked[nr][nc] = true
                            queue.append((nr, nc))
                        }
                    }
                }
            }
        }

        return regions
    }
}
```

```rust
use std::collections::VecDeque;

impl Solution {
    pub fn regions_by_slashes(grid: Vec<String>) -> i32 {
        let n = grid.len();
        let size = 3 * n;
        let mut blocked = vec![vec![false; size]; size];

        for r in 0..n {
            let row = grid[r].as_bytes();
            for c in 0..n {
                if row[c] == b'/' {
                    blocked[3 * r][3 * c + 2] = true;
                    blocked[3 * r + 1][3 * c + 1] = true;
                    blocked[3 * r + 2][3 * c] = true;
                } else if row[c] == b'\\' {
                    blocked[3 * r][3 * c] = true;
                    blocked[3 * r + 1][3 * c + 1] = true;
                    blocked[3 * r + 2][3 * c + 2] = true;
                }
            }
        }

        let dirs = [(1, 0), (-1, 0), (0, 1), (0, -1)];
        let mut regions = 0;

        for r in 0..size {
            for c in 0..size {
                if blocked[r][c] {
                    continue;
                }
                regions += 1;
                blocked[r][c] = true;
                let mut queue = VecDeque::new();
                queue.push_back((r, c));
                while let Some((cr, cc)) = queue.pop_front() {
                    for (dr, dc) in dirs {
                        let nr = cr as i32 + dr;
                        let nc = cc as i32 + dc;
                        if nr >= 0 && nr < size as i32 && nc >= 0 && nc < size as i32 {
                            let (nru, ncu) = (nr as usize, nc as usize);
                            if !blocked[nru][ncu] {
                                blocked[nru][ncu] = true;
                                queue.push_back((nru, ncu));
                            }
                        }
                    }
                }
            }
        }

        regions
    }
}
```

```typescript
class Solution {
    /**
     * @param {string[]} grid
     * @return {number}
     */
    regionsBySlashes(grid: string[]): number {
        const n = grid.length;
        const size = 3 * n;
        const blocked: boolean[][] = Array.from({ length: size }, () =>
            new Array(size).fill(false)
        );

        for (let r = 0; r < n; r++) {
            for (let c = 0; c < n; c++) {
                if (grid[r][c] === '/') {
                    blocked[3 * r][3 * c + 2] = true;
                    blocked[3 * r + 1][3 * c + 1] = true;
                    blocked[3 * r + 2][3 * c] = true;
                } else if (grid[r][c] === '\\') {
                    blocked[3 * r][3 * c] = true;
                    blocked[3 * r + 1][3 * c + 1] = true;
                    blocked[3 * r + 2][3 * c + 2] = true;
                }
            }
        }

        const dirs: [number, number][] = [
            [1, 0],
            [-1, 0],
            [0, 1],
            [0, -1],
        ];
        let regions = 0;

        for (let r = 0; r < size; r++) {
            for (let c = 0; c < size; c++) {
                if (blocked[r][c]) continue;
                regions++;
                blocked[r][c] = true;
                const queue: [number, number][] = [[r, c]];
                let head = 0;
                while (head < queue.length) {
                    const [cr, cc] = queue[head++];
                    for (const [dr, dc] of dirs) {
                        const nr = cr + dr;
                        const nc = cc + dc;
                        if (
                            nr >= 0 &&
                            nr < size &&
                            nc >= 0 &&
                            nc < size &&
                            !blocked[nr][nc]
                        ) {
                            blocked[nr][nc] = true;
                            queue.push([nr, nc]);
                        }
                    }
                }
            }
        }

        return regions;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n^2)$
- Space complexity: $O(n^2)$

> Where $n$ is the length of `grid` (the upscaled matrix has $9n^2$ cells).

---

## 2. Union-Find (4 Triangles per Cell)

### Intuition

Every unit square can be split along both diagonals into 4 triangles: top (`0`), right (`1`), bottom (`2`), and left (`3`). Inside each cell, the character determines which triangles connect: `'/'` joins top-left and right-bottom, `'\\'` joins top-right and bottom-left, and `' '` joins all four. Across shared cell boundaries, the bottom triangle of `(r, c)` always connects to the top triangle of `(r + 1, c)`, and the right triangle of `(r, c)` always connects to the left triangle of `(r, c + 1)`. Using Union-Find, the remaining number of disjoint sets equals the number of regions.

### Algorithm

1. Initialize a Union-Find structure with `4 * n * n` nodes and `components = 4 * n * n`.
2. For each cell `(r, c)` with base index `base = 4 * (r * n + c)`:
    - If `grid[r][c] == '/'`, union `(base + 0, base + 3)` and `(base + 1, base + 2)`.
    - If `grid[r][c] == '\\'`, union `(base + 0, base + 1)` and `(base + 2, base + 3)`.
    - If `grid[r][c] == ' '`, union `(base + 0, base + 1)`, `(base + 1, base + 2)`, and `(base + 2, base + 3)`.
    - If `r + 1 < n`, union `base + 2` (bottom) with `4 * ((r + 1) * n + c) + 0` (top of cell below).
    - If `c + 1 < n`, union `base + 1` (right) with `4 * (r * n + c + 1) + 3` (left of cell to the right).
3. Decrement `components` whenever a union merges two previously separate roots, then return `components`.

::tabs-start

```python
class Solution:
    def regionsBySlashes(self, grid: List[str]) -> int:
        n = len(grid)
        total = 4 * n * n
        parent = list(range(total))
        size = [1] * total
        components = total

        def find(x):
            while parent[x] != x:
                parent[x] = parent[parent[x]]
                x = parent[x]
            return x

        def union(x, y):
            nonlocal components
            px, py = find(x), find(y)
            if px == py:
                return
            if size[px] < size[py]:
                px, py = py, px
            parent[py] = px
            size[px] += size[py]
            components -= 1

        for r in range(n):
            for c in range(n):
                base = 4 * (r * n + c)
                ch = grid[r][c]
                if ch == '/':
                    union(base, base + 3)
                    union(base + 1, base + 2)
                elif ch == '\\':
                    union(base, base + 1)
                    union(base + 2, base + 3)
                else:
                    union(base, base + 1)
                    union(base + 1, base + 2)
                    union(base + 2, base + 3)

                if r + 1 < n:
                    union(base + 2, 4 * ((r + 1) * n + c))
                if c + 1 < n:
                    union(base + 1, 4 * (r * n + c + 1) + 3)

        return components
```

```java
public class Solution {
    private class DSU {
        int[] parent;
        int[] size;
        int components;

        DSU(int n) {
            parent = new int[n];
            size = new int[n];
            components = n;
            for (int i = 0; i < n; i++) {
                parent[i] = i;
                size[i] = 1;
            }
        }

        int find(int x) {
            while (parent[x] != x) {
                parent[x] = parent[parent[x]];
                x = parent[x];
            }
            return x;
        }

        void union(int x, int y) {
            int px = find(x), py = find(y);
            if (px == py) return;
            if (size[px] < size[py]) {
                int tmp = px;
                px = py;
                py = tmp;
            }
            parent[py] = px;
            size[px] += size[py];
            components--;
        }
    }

    public int regionsBySlashes(String[] grid) {
        int n = grid.length;
        DSU dsu = new DSU(4 * n * n);

        for (int r = 0; r < n; r++) {
            for (int c = 0; c < n; c++) {
                int base = 4 * (r * n + c);
                char ch = grid[r].charAt(c);
                if (ch == '/') {
                    dsu.union(base, base + 3);
                    dsu.union(base + 1, base + 2);
                } else if (ch == '\\') {
                    dsu.union(base, base + 1);
                    dsu.union(base + 2, base + 3);
                } else {
                    dsu.union(base, base + 1);
                    dsu.union(base + 1, base + 2);
                    dsu.union(base + 2, base + 3);
                }

                if (r + 1 < n) {
                    dsu.union(base + 2, 4 * ((r + 1) * n + c));
                }
                if (c + 1 < n) {
                    dsu.union(base + 1, 4 * (r * n + c + 1) + 3);
                }
            }
        }

        return dsu.components;
    }
}
```

```cpp
class Solution {
    struct DSU {
        vector<int> parent, size;
        int components;

        DSU(int n) : parent(n), size(n, 1), components(n) {
            iota(parent.begin(), parent.end(), 0);
        }

        int find(int x) {
            while (parent[x] != x) {
                parent[x] = parent[parent[x]];
                x = parent[x];
            }
            return x;
        }

        void unite(int x, int y) {
            int px = find(x), py = find(y);
            if (px == py) return;
            if (size[px] < size[py]) swap(px, py);
            parent[py] = px;
            size[px] += size[py];
            components--;
        }
    };

public:
    int regionsBySlashes(vector<string>& grid) {
        int n = grid.size();
        DSU dsu(4 * n * n);

        for (int r = 0; r < n; r++) {
            for (int c = 0; c < n; c++) {
                int base = 4 * (r * n + c);
                char ch = grid[r][c];
                if (ch == '/') {
                    dsu.unite(base, base + 3);
                    dsu.unite(base + 1, base + 2);
                } else if (ch == '\\') {
                    dsu.unite(base, base + 1);
                    dsu.unite(base + 2, base + 3);
                } else {
                    dsu.unite(base, base + 1);
                    dsu.unite(base + 1, base + 2);
                    dsu.unite(base + 2, base + 3);
                }

                if (r + 1 < n) {
                    dsu.unite(base + 2, 4 * ((r + 1) * n + c));
                }
                if (c + 1 < n) {
                    dsu.unite(base + 1, 4 * (r * n + c + 1) + 3);
                }
            }
        }

        return dsu.components;
    }
};
```

```javascript
class Solution {
    /**
     * @param {string[]} grid
     * @return {number}
     */
    regionsBySlashes(grid) {
        const n = grid.length;
        const total = 4 * n * n;
        const parent = Array.from({ length: total }, (_, i) => i);
        const size = new Array(total).fill(1);
        let components = total;

        const find = (x) => {
            while (parent[x] !== x) {
                parent[x] = parent[parent[x]];
                x = parent[x];
            }
            return x;
        };

        const union = (x, y) => {
            let px = find(x);
            let py = find(y);
            if (px === py) return;
            if (size[px] < size[py]) {
                [px, py] = [py, px];
            }
            parent[py] = px;
            size[px] += size[py];
            components--;
        };

        for (let r = 0; r < n; r++) {
            for (let c = 0; c < n; c++) {
                const base = 4 * (r * n + c);
                const ch = grid[r][c];
                if (ch === '/') {
                    union(base, base + 3);
                    union(base + 1, base + 2);
                } else if (ch === '\\') {
                    union(base, base + 1);
                    union(base + 2, base + 3);
                } else {
                    union(base, base + 1);
                    union(base + 1, base + 2);
                    union(base + 2, base + 3);
                }

                if (r + 1 < n) {
                    union(base + 2, 4 * ((r + 1) * n + c));
                }
                if (c + 1 < n) {
                    union(base + 1, 4 * (r * n + c + 1) + 3);
                }
            }
        }

        return components;
    }
}
```

```csharp
public class Solution {
    private class DSU {
        private int[] parent;
        private int[] size;
        public int Components;

        public DSU(int n) {
            parent = new int[n];
            size = new int[n];
            Components = n;
            for (int i = 0; i < n; i++) {
                parent[i] = i;
                size[i] = 1;
            }
        }

        public int Find(int x) {
            while (parent[x] != x) {
                parent[x] = parent[parent[x]];
                x = parent[x];
            }
            return x;
        }

        public void Union(int x, int y) {
            int px = Find(x), py = Find(y);
            if (px == py) return;
            if (size[px] < size[py]) {
                (px, py) = (py, px);
            }
            parent[py] = px;
            size[px] += size[py];
            Components--;
        }
    }

    public int RegionsBySlashes(string[] grid) {
        int n = grid.Length;
        var dsu = new DSU(4 * n * n);

        for (int r = 0; r < n; r++) {
            for (int c = 0; c < n; c++) {
                int baseIdx = 4 * (r * n + c);
                char ch = grid[r][c];
                if (ch == '/') {
                    dsu.Union(baseIdx, baseIdx + 3);
                    dsu.Union(baseIdx + 1, baseIdx + 2);
                } else if (ch == '\\') {
                    dsu.Union(baseIdx, baseIdx + 1);
                    dsu.Union(baseIdx + 2, baseIdx + 3);
                } else {
                    dsu.Union(baseIdx, baseIdx + 1);
                    dsu.Union(baseIdx + 1, baseIdx + 2);
                    dsu.Union(baseIdx + 2, baseIdx + 3);
                }

                if (r + 1 < n) {
                    dsu.Union(baseIdx + 2, 4 * ((r + 1) * n + c));
                }
                if (c + 1 < n) {
                    dsu.Union(baseIdx + 1, 4 * (r * n + c + 1) + 3);
                }
            }
        }

        return dsu.Components;
    }
}
```

```go
func regionsBySlashes(grid []string) int {
    n := len(grid)
    total := 4 * n * n
    parent := make([]int, total)
    size := make([]int, total)
    for i := 0; i < total; i++ {
        parent[i] = i
        size[i] = 1
    }
    components := total

    find := func(x int) int {
        for parent[x] != x {
            parent[x] = parent[parent[x]]
            x = parent[x]
        }
        return x
    }

    union := func(x, y int) {
        px, py := find(x), find(y)
        if px == py {
            return
        }
        if size[px] < size[py] {
            px, py = py, px
        }
        parent[py] = px
        size[px] += size[py]
        components--
    }

    for r := 0; r < n; r++ {
        for c := 0; c < n; c++ {
            base := 4 * (r*n + c)
            ch := grid[r][c]
            if ch == '/' {
                union(base, base+3)
                union(base+1, base+2)
            } else if ch == '\\' {
                union(base, base+1)
                union(base+2, base+3)
            } else {
                union(base, base+1)
                union(base+1, base+2)
                union(base+2, base+3)
            }

            if r+1 < n {
                union(base+2, 4*((r+1)*n+c))
            }
            if c+1 < n {
                union(base+1, 4*(r*n+c+1)+3)
            }
        }
    }

    return components
}
```

```kotlin
class Solution {
    fun regionsBySlashes(grid: Array<String>): Int {
        val n = grid.size
        val total = 4 * n * n
        val parent = IntArray(total) { it }
        val size = IntArray(total) { 1 }
        var components = total

        fun find(x: Int): Int {
            var cur = x
            while (parent[cur] != cur) {
                parent[cur] = parent[parent[cur]]
                cur = parent[cur]
            }
            return cur
        }

        fun union(x: Int, y: Int) {
            var px = find(x)
            var py = find(y)
            if (px == py) return
            if (size[px] < size[py]) {
                val tmp = px
                px = py
                py = tmp
            }
            parent[py] = px
            size[px] += size[py]
            components--
        }

        for (r in 0 until n) {
            for (c in 0 until n) {
                val base = 4 * (r * n + c)
                when (grid[r][c]) {
                    '/' -> {
                        union(base, base + 3)
                        union(base + 1, base + 2)
                    }
                    '\\' -> {
                        union(base, base + 1)
                        union(base + 2, base + 3)
                    }
                    else -> {
                        union(base, base + 1)
                        union(base + 1, base + 2)
                        union(base + 2, base + 3)
                    }
                }

                if (r + 1 < n) {
                    union(base + 2, 4 * ((r + 1) * n + c))
                }
                if (c + 1 < n) {
                    union(base + 1, 4 * (r * n + c + 1) + 3)
                }
            }
        }

        return components
    }
}
```

```swift
class Solution {
    func regionsBySlashes(_ grid: [String]) -> Int {
        let n = grid.count
        let total = 4 * n * n
        var parent = Array(0..<total)
        var size = Array(repeating: 1, count: total)
        var components = total

        func find(_ x: Int) -> Int {
            var cur = x
            while parent[cur] != cur {
                parent[cur] = parent[parent[cur]]
                cur = parent[cur]
            }
            return cur
        }

        func union(_ x: Int, _ y: Int) {
            var px = find(x)
            var py = find(y)
            if px == py { return }
            if size[px] < size[py] {
                swap(&px, &py)
            }
            parent[py] = px
            size[px] += size[py]
            components -= 1
        }

        for r in 0..<n {
            let row = Array(grid[r])
            for c in 0..<n {
                let base = 4 * (r * n + c)
                let ch = row[c]
                if ch == "/" {
                    union(base, base + 3)
                    union(base + 1, base + 2)
                } else if ch == "\\" {
                    union(base, base + 1)
                    union(base + 2, base + 3)
                } else {
                    union(base, base + 1)
                    union(base + 1, base + 2)
                    union(base + 2, base + 3)
                }

                if r + 1 < n {
                    union(base + 2, 4 * ((r + 1) * n + c))
                }
                if c + 1 < n {
                    union(base + 1, 4 * (r * n + c + 1) + 3)
                }
            }
        }

        return components
    }
}
```

```rust
impl Solution {
    pub fn regions_by_slashes(grid: Vec<String>) -> i32 {
        let n = grid.len();
        let total = 4 * n * n;
        let mut parent: Vec<usize> = (0..total).collect();
        let mut size = vec![1; total];
        let mut components = total as i32;

        fn find(parent: &mut Vec<usize>, mut x: usize) -> usize {
            while parent[x] != x {
                parent[x] = parent[parent[x]];
                x = parent[x];
            }
            x
        }

        fn union(
            parent: &mut Vec<usize>,
            size: &mut Vec<usize>,
            components: &mut i32,
            x: usize,
            y: usize,
        ) {
            let mut px = find(parent, x);
            let mut py = find(parent, y);
            if px == py {
                return;
            }
            if size[px] < size[py] {
                std::mem::swap(&mut px, &mut py);
            }
            parent[py] = px;
            size[px] += size[py];
            *components -= 1;
        }

        for r in 0..n {
            let row = grid[r].as_bytes();
            for c in 0..n {
                let base = 4 * (r * n + c);
                let ch = row[c];
                if ch == b'/' {
                    union(&mut parent, &mut size, &mut components, base, base + 3);
                    union(&mut parent, &mut size, &mut components, base + 1, base + 2);
                } else if ch == b'\\' {
                    union(&mut parent, &mut size, &mut components, base, base + 1);
                    union(&mut parent, &mut size, &mut components, base + 2, base + 3);
                } else {
                    union(&mut parent, &mut size, &mut components, base, base + 1);
                    union(&mut parent, &mut size, &mut components, base + 1, base + 2);
                    union(&mut parent, &mut size, &mut components, base + 2, base + 3);
                }

                if r + 1 < n {
                    union(
                        &mut parent,
                        &mut size,
                        &mut components,
                        base + 2,
                        4 * ((r + 1) * n + c),
                    );
                }
                if c + 1 < n {
                    union(
                        &mut parent,
                        &mut size,
                        &mut components,
                        base + 1,
                        4 * (r * n + c + 1) + 3,
                    );
                }
            }
        }

        components
    }
}
```

```typescript
class Solution {
    /**
     * @param {string[]} grid
     * @return {number}
     */
    regionsBySlashes(grid: string[]): number {
        const n = grid.length;
        const total = 4 * n * n;
        const parent: number[] = Array.from({ length: total }, (_, i) => i);
        const size: number[] = new Array(total).fill(1);
        let components = total;

        const find = (x: number): number => {
            while (parent[x] !== x) {
                parent[x] = parent[parent[x]];
                x = parent[x];
            }
            return x;
        };

        const union = (x: number, y: number): void => {
            let px = find(x);
            let py = find(y);
            if (px === py) return;
            if (size[px] < size[py]) {
                [px, py] = [py, px];
            }
            parent[py] = px;
            size[px] += size[py];
            components--;
        };

        for (let r = 0; r < n; r++) {
            for (let c = 0; c < n; c++) {
                const base = 4 * (r * n + c);
                const ch = grid[r][c];
                if (ch === '/') {
                    union(base, base + 3);
                    union(base + 1, base + 2);
                } else if (ch === '\\') {
                    union(base, base + 1);
                    union(base + 2, base + 3);
                } else {
                    union(base, base + 1);
                    union(base + 1, base + 2);
                    union(base + 2, base + 3);
                }

                if (r + 1 < n) {
                    union(base + 2, 4 * ((r + 1) * n + c));
                }
                if (c + 1 < n) {
                    union(base + 1, 4 * (r * n + c + 1) + 3);
                }
            }
        }

        return components;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n^2 \cdot \alpha(n^2))$
- Space complexity: $O(n^2)$

> Where $n$ is the length of `grid` and $\alpha$ is the inverse Ackermann function.

---

## 3. Union-Find on Grid Vertices (Cycle Counting)

### Intuition

Consider the `(n + 1) x (n + 1)` lattice points forming the corners of all unit squares. The outer perimeter already forms a single closed loop enclosing `1` initial region, so we connect all border lattice points into one set. Each slash draws a non-crossing planar edge between two corners of its square: `'/'` joins `(r, c + 1)` to `(r + 1, c)`, and `'\\'` joins `(r, c)` to `(r + 1, c + 1)`. Whenever a slash connects two corners that are already in the same connected component, it closes a cycle and splits an existing region into two, incrementing the region count by `1`.

### Algorithm

1. Let `points = n + 1` and initialize a Union-Find structure of size `points * points`.
2. Union every boundary lattice point (`r == 0`, `r == n`, `c == 0`, or `c == n`) with point `0`, and set `regions = 1`.
3. For each cell `(r, c)` in `grid`:
    - If `grid[r][c] == '/'`, connect `r * points + (c + 1)` and `(r + 1) * points + c`.
    - If `grid[r][c] == '\\'`, connect `r * points + c` and `(r + 1) * points + (c + 1)`.
    - Whenever the two endpoints already share the same root, increment `regions`.
4. Return `regions`.

::tabs-start

```python
class Solution:
    def regionsBySlashes(self, grid: List[str]) -> int:
        n = len(grid)
        points = n + 1
        total = points * points
        parent = list(range(total))
        size = [1] * total

        def find(x):
            while parent[x] != x:
                parent[x] = parent[parent[x]]
                x = parent[x]
            return x

        def union(x, y):
            px, py = find(x), find(y)
            if px == py:
                return False
            if size[px] < size[py]:
                px, py = py, px
            parent[py] = px
            size[px] += size[py]
            return True

        for r in range(points):
            for c in range(points):
                if r == 0 or r == n or c == 0 or c == n:
                    union(0, r * points + c)

        regions = 1
        for r in range(n):
            for c in range(n):
                if grid[r][c] == '/':
                    p1 = r * points + (c + 1)
                    p2 = (r + 1) * points + c
                    if not union(p1, p2):
                        regions += 1
                elif grid[r][c] == '\\':
                    p1 = r * points + c
                    p2 = (r + 1) * points + (c + 1)
                    if not union(p1, p2):
                        regions += 1

        return regions
```

```java
public class Solution {
    private class DSU {
        int[] parent;
        int[] size;

        DSU(int n) {
            parent = new int[n];
            size = new int[n];
            for (int i = 0; i < n; i++) {
                parent[i] = i;
                size[i] = 1;
            }
        }

        int find(int x) {
            while (parent[x] != x) {
                parent[x] = parent[parent[x]];
                x = parent[x];
            }
            return x;
        }

        boolean union(int x, int y) {
            int px = find(x), py = find(y);
            if (px == py) return false;
            if (size[px] < size[py]) {
                int tmp = px;
                px = py;
                py = tmp;
            }
            parent[py] = px;
            size[px] += size[py];
            return true;
        }
    }

    public int regionsBySlashes(String[] grid) {
        int n = grid.length;
        int points = n + 1;
        DSU dsu = new DSU(points * points);

        for (int r = 0; r < points; r++) {
            for (int c = 0; c < points; c++) {
                if (r == 0 || r == n || c == 0 || c == n) {
                    dsu.union(0, r * points + c);
                }
            }
        }

        int regions = 1;
        for (int r = 0; r < n; r++) {
            for (int c = 0; c < n; c++) {
                char ch = grid[r].charAt(c);
                if (ch == '/') {
                    int p1 = r * points + (c + 1);
                    int p2 = (r + 1) * points + c;
                    if (!dsu.union(p1, p2)) regions++;
                } else if (ch == '\\') {
                    int p1 = r * points + c;
                    int p2 = (r + 1) * points + (c + 1);
                    if (!dsu.union(p1, p2)) regions++;
                }
            }
        }

        return regions;
    }
}
```

```cpp
class Solution {
    struct DSU {
        vector<int> parent, size;

        DSU(int n) : parent(n), size(n, 1) {
            iota(parent.begin(), parent.end(), 0);
        }

        int find(int x) {
            while (parent[x] != x) {
                parent[x] = parent[parent[x]];
                x = parent[x];
            }
            return x;
        }

        bool unite(int x, int y) {
            int px = find(x), py = find(y);
            if (px == py) return false;
            if (size[px] < size[py]) swap(px, py);
            parent[py] = px;
            size[px] += size[py];
            return true;
        }
    };

public:
    int regionsBySlashes(vector<string>& grid) {
        int n = grid.size();
        int points = n + 1;
        DSU dsu(points * points);

        for (int r = 0; r < points; r++) {
            for (int c = 0; c < points; c++) {
                if (r == 0 || r == n || c == 0 || c == n) {
                    dsu.unite(0, r * points + c);
                }
            }
        }

        int regions = 1;
        for (int r = 0; r < n; r++) {
            for (int c = 0; c < n; c++) {
                if (grid[r][c] == '/') {
                    int p1 = r * points + (c + 1);
                    int p2 = (r + 1) * points + c;
                    if (!dsu.unite(p1, p2)) regions++;
                } else if (grid[r][c] == '\\') {
                    int p1 = r * points + c;
                    int p2 = (r + 1) * points + (c + 1);
                    if (!dsu.unite(p1, p2)) regions++;
                }
            }
        }

        return regions;
    }
};
```

```javascript
class Solution {
    /**
     * @param {string[]} grid
     * @return {number}
     */
    regionsBySlashes(grid) {
        const n = grid.length;
        const points = n + 1;
        const total = points * points;
        const parent = Array.from({ length: total }, (_, i) => i);
        const size = new Array(total).fill(1);

        const find = (x) => {
            while (parent[x] !== x) {
                parent[x] = parent[parent[x]];
                x = parent[x];
            }
            return x;
        };

        const union = (x, y) => {
            let px = find(x);
            let py = find(y);
            if (px === py) return false;
            if (size[px] < size[py]) {
                [px, py] = [py, px];
            }
            parent[py] = px;
            size[px] += size[py];
            return true;
        };

        for (let r = 0; r < points; r++) {
            for (let c = 0; c < points; c++) {
                if (r === 0 || r === n || c === 0 || c === n) {
                    union(0, r * points + c);
                }
            }
        }

        let regions = 1;
        for (let r = 0; r < n; r++) {
            for (let c = 0; c < n; c++) {
                if (grid[r][c] === '/') {
                    const p1 = r * points + (c + 1);
                    const p2 = (r + 1) * points + c;
                    if (!union(p1, p2)) regions++;
                } else if (grid[r][c] === '\\') {
                    const p1 = r * points + c;
                    const p2 = (r + 1) * points + (c + 1);
                    if (!union(p1, p2)) regions++;
                }
            }
        }

        return regions;
    }
}
```

```csharp
public class Solution {
    private class DSU {
        private int[] parent;
        private int[] size;

        public DSU(int n) {
            parent = new int[n];
            size = new int[n];
            for (int i = 0; i < n; i++) {
                parent[i] = i;
                size[i] = 1;
            }
        }

        public int Find(int x) {
            while (parent[x] != x) {
                parent[x] = parent[parent[x]];
                x = parent[x];
            }
            return x;
        }

        public bool Union(int x, int y) {
            int px = Find(x), py = Find(y);
            if (px == py) return false;
            if (size[px] < size[py]) {
                (px, py) = (py, px);
            }
            parent[py] = px;
            size[px] += size[py];
            return true;
        }
    }

    public int RegionsBySlashes(string[] grid) {
        int n = grid.Length;
        int points = n + 1;
        var dsu = new DSU(points * points);

        for (int r = 0; r < points; r++) {
            for (int c = 0; c < points; c++) {
                if (r == 0 || r == n || c == 0 || c == n) {
                    dsu.Union(0, r * points + c);
                }
            }
        }

        int regions = 1;
        for (int r = 0; r < n; r++) {
            for (int c = 0; c < n; c++) {
                char ch = grid[r][c];
                if (ch == '/') {
                    int p1 = r * points + (c + 1);
                    int p2 = (r + 1) * points + c;
                    if (!dsu.Union(p1, p2)) regions++;
                } else if (ch == '\\') {
                    int p1 = r * points + c;
                    int p2 = (r + 1) * points + (c + 1);
                    if (!dsu.Union(p1, p2)) regions++;
                }
            }
        }

        return regions;
    }
}
```

```go
func regionsBySlashes(grid []string) int {
    n := len(grid)
    points := n + 1
    total := points * points
    parent := make([]int, total)
    size := make([]int, total)
    for i := 0; i < total; i++ {
        parent[i] = i
        size[i] = 1
    }

    find := func(x int) int {
        for parent[x] != x {
            parent[x] = parent[parent[x]]
            x = parent[x]
        }
        return x
    }

    union := func(x, y int) bool {
        px, py := find(x), find(y)
        if px == py {
            return false
        }
        if size[px] < size[py] {
            px, py = py, px
        }
        parent[py] = px
        size[px] += size[py]
        return true
    }

    for r := 0; r < points; r++ {
        for c := 0; c < points; c++ {
            if r == 0 || r == n || c == 0 || c == n {
                union(0, r*points+c)
            }
        }
    }

    regions := 1
    for r := 0; r < n; r++ {
        for c := 0; c < n; c++ {
            if grid[r][c] == '/' {
                p1 := r*points + (c + 1)
                p2 := (r+1)*points + c
                if !union(p1, p2) {
                    regions++
                }
            } else if grid[r][c] == '\\' {
                p1 := r*points + c
                p2 := (r+1)*points + (c + 1)
                if !union(p1, p2) {
                    regions++
                }
            }
        }
    }

    return regions
}
```

```kotlin
class Solution {
    fun regionsBySlashes(grid: Array<String>): Int {
        val n = grid.size
        val points = n + 1
        val total = points * points
        val parent = IntArray(total) { it }
        val size = IntArray(total) { 1 }

        fun find(x: Int): Int {
            var cur = x
            while (parent[cur] != cur) {
                parent[cur] = parent[parent[cur]]
                cur = parent[cur]
            }
            return cur
        }

        fun union(x: Int, y: Int): Boolean {
            var px = find(x)
            var py = find(y)
            if (px == py) return false
            if (size[px] < size[py]) {
                val tmp = px
                px = py
                py = tmp
            }
            parent[py] = px
            size[px] += size[py]
            return true
        }

        for (r in 0 until points) {
            for (c in 0 until points) {
                if (r == 0 || r == n || c == 0 || c == n) {
                    union(0, r * points + c)
                }
            }
        }

        var regions = 1
        for (r in 0 until n) {
            for (c in 0 until n) {
                if (grid[r][c] == '/') {
                    val p1 = r * points + (c + 1)
                    val p2 = (r + 1) * points + c
                    if (!union(p1, p2)) regions++
                } else if (grid[r][c] == '\\') {
                    val p1 = r * points + c
                    val p2 = (r + 1) * points + (c + 1)
                    if (!union(p1, p2)) regions++
                }
            }
        }

        return regions
    }
}
```

```swift
class Solution {
    func regionsBySlashes(_ grid: [String]) -> Int {
        let n = grid.count
        let points = n + 1
        let total = points * points
        var parent = Array(0..<total)
        var size = Array(repeating: 1, count: total)

        func find(_ x: Int) -> Int {
            var cur = x
            while parent[cur] != cur {
                parent[cur] = parent[parent[cur]]
                cur = parent[cur]
            }
            return cur
        }

        @discardableResult
        func union(_ x: Int, _ y: Int) -> Bool {
            var px = find(x)
            var py = find(y)
            if px == py { return false }
            if size[px] < size[py] {
                swap(&px, &py)
            }
            parent[py] = px
            size[px] += size[py]
            return true
        }

        for r in 0..<points {
            for c in 0..<points {
                if r == 0 || r == n || c == 0 || c == n {
                    union(0, r * points + c)
                }
            }
        }

        var regions = 1
        for r in 0..<n {
            let row = Array(grid[r])
            for c in 0..<n {
                if row[c] == "/" {
                    let p1 = r * points + (c + 1)
                    let p2 = (r + 1) * points + c
                    if !union(p1, p2) { regions += 1 }
                } else if row[c] == "\\" {
                    let p1 = r * points + c
                    let p2 = (r + 1) * points + (c + 1)
                    if !union(p1, p2) { regions += 1 }
                }
            }
        }

        return regions
    }
}
```

```rust
impl Solution {
    pub fn regions_by_slashes(grid: Vec<String>) -> i32 {
        let n = grid.len();
        let points = n + 1;
        let total = points * points;
        let mut parent: Vec<usize> = (0..total).collect();
        let mut size = vec![1; total];

        fn find(parent: &mut Vec<usize>, mut x: usize) -> usize {
            while parent[x] != x {
                parent[x] = parent[parent[x]];
                x = parent[x];
            }
            x
        }

        fn union(parent: &mut Vec<usize>, size: &mut Vec<usize>, x: usize, y: usize) -> bool {
            let mut px = find(parent, x);
            let mut py = find(parent, y);
            if px == py {
                return false;
            }
            if size[px] < size[py] {
                std::mem::swap(&mut px, &mut py);
            }
            parent[py] = px;
            size[px] += size[py];
            true
        }

        for r in 0..points {
            for c in 0..points {
                if r == 0 || r == n || c == 0 || c == n {
                    union(&mut parent, &mut size, 0, r * points + c);
                }
            }
        }

        let mut regions = 1;
        for r in 0..n {
            let row = grid[r].as_bytes();
            for c in 0..n {
                if row[c] == b'/' {
                    let p1 = r * points + (c + 1);
                    let p2 = (r + 1) * points + c;
                    if !union(&mut parent, &mut size, p1, p2) {
                        regions += 1;
                    }
                } else if row[c] == b'\\' {
                    let p1 = r * points + c;
                    let p2 = (r + 1) * points + (c + 1);
                    if !union(&mut parent, &mut size, p1, p2) {
                        regions += 1;
                    }
                }
            }
        }

        regions
    }
}
```

```typescript
class Solution {
    /**
     * @param {string[]} grid
     * @return {number}
     */
    regionsBySlashes(grid: string[]): number {
        const n = grid.length;
        const points = n + 1;
        const total = points * points;
        const parent: number[] = Array.from({ length: total }, (_, i) => i);
        const size: number[] = new Array(total).fill(1);

        const find = (x: number): number => {
            while (parent[x] !== x) {
                parent[x] = parent[parent[x]];
                x = parent[x];
            }
            return x;
        };

        const union = (x: number, y: number): boolean => {
            let px = find(x);
            let py = find(y);
            if (px === py) return false;
            if (size[px] < size[py]) {
                [px, py] = [py, px];
            }
            parent[py] = px;
            size[px] += size[py];
            return true;
        };

        for (let r = 0; r < points; r++) {
            for (let c = 0; c < points; c++) {
                if (r === 0 || r === n || c === 0 || c === n) {
                    union(0, r * points + c);
                }
            }
        }

        let regions = 1;
        for (let r = 0; r < n; r++) {
            for (let c = 0; c < n; c++) {
                if (grid[r][c] === '/') {
                    const p1 = r * points + (c + 1);
                    const p2 = (r + 1) * points + c;
                    if (!union(p1, p2)) regions++;
                } else if (grid[r][c] === '\\') {
                    const p1 = r * points + c;
                    const p2 = (r + 1) * points + (c + 1);
                    if (!union(p1, p2)) regions++;
                }
            }
        }

        return regions;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n^2 \cdot \alpha(n^2))$
- Space complexity: $O(n^2)$

> Where $n$ is the length of `grid` and $\alpha$ is the inverse Ackermann function. This approach uses only $(n + 1)^2$ nodes instead of $4n^2$ or $9n^2$.

---

## Common Pitfalls

### Upscaling by 2x2 Instead of 3x3

If each cell is expanded to `2 x 2`, diagonal corridors between slashes lose 4-directional connectivity. For example, in `["/\\", "\\/"]`, the enclosed center diamond disappears completely because all adjacent subcells are blocked, causing the algorithm to undercount regions.

### Mixing Up Backslash Escaping

In string literals, a single backslash character is written as `'\\'` (or `"\\"`). Checking against `'/'` and forgetting to escape `'\\'` causes syntax errors or mismatched character comparisons.

### Using Recursive DFS on a 3n x 3n Grid

When `n = 30`, the upscaled grid has `8100` cells. An open snake-like region can create a recursion depth of several thousand calls, exceeding Python's default recursion limit of `1000`. Use BFS or an explicit stack for iterative DFS instead.
