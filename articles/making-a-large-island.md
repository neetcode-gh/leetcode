## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Grid Graph Traversal (DFS / BFS)** - Exploring 4-directionally connected components in a 2D matrix
- **Connected Component Labeling** - Assigning unique IDs to islands and storing precomputed component sizes
- **Disjoint Set Union (Union-Find)** - Merging connected components efficiently with path compression and union by size

---

## 1. Component Labeling (Iterative DFS)

### Intuition

Trying to flip every `0` cell and recomputing the resulting island area from scratch takes $O(n^4)$ time, which is far too slow for $n = 500$. Notice that flipping a single water cell `(r, c)` only connects the islands immediately adjacent to `(r, c)` in the four cardinal directions.

If we first traverse the grid once to label each island with a unique ID (`2, 3, 4, ...`) and record its area, then evaluating any `0` cell takes $O(1)$ time: we simply look at its four neighbors, collect their **distinct** island IDs (so we never double-count an island that touches the cell on multiple sides), and sum their areas plus `1` for the flipped cell itself. Using an **iterative** DFS stack instead of recursion prevents stack overflow on large $500 \times 500$ islands.

### Algorithm

1. Initialize an `areas` array with `[0, 0]` so island IDs start at `2` and water cells (`0`) map to area `0`. Initialize `res = 0`.
2. Scan every cell `(r, c)` in `grid`:
   - If `grid[r][c] == 1`, assign a new `label = areas.length`, mark `grid[r][c] = label`, and run an iterative DFS using an explicit stack to label all connected `1` cells and count `area`.
   - Append `area` to `areas` and update `res = max(res, area)`.
3. Scan the grid a second time. For every cell `(r, c)` with `grid[r][c] == 0`:
   - Inspect its four valid neighbors and store their labels in a set `seen` to avoid counting the same island twice.
   - Sum `areas[label]` for each unique label in `seen`, add `1` for the flipped cell, and update `res`.
4. Return `res`.

::tabs-start

```python
class Solution:
    def largestIsland(self, grid: List[List[int]]) -> int:
        n = len(grid)
        areas = [0, 0]
        res = 0

        for r in range(n):
            for c in range(n):
                if grid[r][c] != 1:
                    continue
                label = len(areas)
                grid[r][c] = label
                stack = [(r, c)]
                area = 0
                while stack:
                    x, y = stack.pop()
                    area += 1
                    for nx, ny in ((x - 1, y), (x + 1, y), (x, y - 1), (x, y + 1)):
                        if 0 <= nx < n and 0 <= ny < n and grid[nx][ny] == 1:
                            grid[nx][ny] = label
                            stack.append((nx, ny))
                areas.append(area)
                res = max(res, area)

        for r in range(n):
            for c in range(n):
                if grid[r][c] == 0:
                    seen = set()
                    area = 1
                    for nr, nc in ((r - 1, c), (r + 1, c), (r, c - 1), (r, c + 1)):
                        if 0 <= nr < n and 0 <= nc < n:
                            label = grid[nr][nc]
                            if label not in seen:
                                seen.add(label)
                                area += areas[label]
                    res = max(res, area)

        return res
```

```java
class Solution {
    public int largestIsland(int[][] grid) {
        int n = grid.length;
        List<Integer> areas = new ArrayList<>();
        areas.add(0);
        areas.add(0);
        int[] dr = {-1, 1, 0, 0};
        int[] dc = {0, 0, -1, 1};
        int res = 0;

        for (int r = 0; r < n; r++) {
            for (int c = 0; c < n; c++) {
                if (grid[r][c] != 1) {
                    continue;
                }
                int label = areas.size();
                grid[r][c] = label;
                Deque<Integer> stack = new ArrayDeque<>();
                stack.push(r * n + c);
                int area = 0;

                while (!stack.isEmpty()) {
                    int pos = stack.pop();
                    int x = pos / n, y = pos % n;
                    area++;
                    for (int d = 0; d < 4; d++) {
                        int nx = x + dr[d], ny = y + dc[d];
                        if (nx >= 0 && nx < n && ny >= 0 && ny < n && grid[nx][ny] == 1) {
                            grid[nx][ny] = label;
                            stack.push(nx * n + ny);
                        }
                    }
                }
                areas.add(area);
                res = Math.max(res, area);
            }
        }

        for (int r = 0; r < n; r++) {
            for (int c = 0; c < n; c++) {
                if (grid[r][c] == 0) {
                    Set<Integer> seen = new HashSet<>();
                    int area = 1;
                    for (int d = 0; d < 4; d++) {
                        int nr = r + dr[d], nc = c + dc[d];
                        if (nr >= 0 && nr < n && nc >= 0 && nc < n) {
                            int label = grid[nr][nc];
                            if (seen.add(label)) {
                                area += areas.get(label);
                            }
                        }
                    }
                    res = Math.max(res, area);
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
    int largestIsland(vector<vector<int>>& grid) {
        int n = grid.size();
        vector<int> areas = {0, 0};
        int dr[4] = {-1, 1, 0, 0};
        int dc[4] = {0, 0, -1, 1};
        int res = 0;

        for (int r = 0; r < n; r++) {
            for (int c = 0; c < n; c++) {
                if (grid[r][c] != 1) {
                    continue;
                }
                int label = areas.size();
                grid[r][c] = label;
                vector<int> st = {r * n + c};
                int area = 0;

                while (!st.empty()) {
                    int pos = st.back();
                    st.pop_back();
                    int x = pos / n, y = pos % n;
                    area++;
                    for (int d = 0; d < 4; d++) {
                        int nx = x + dr[d], ny = y + dc[d];
                        if (nx >= 0 && nx < n && ny >= 0 && ny < n && grid[nx][ny] == 1) {
                            grid[nx][ny] = label;
                            st.push_back(nx * n + ny);
                        }
                    }
                }
                areas.push_back(area);
                res = max(res, area);
            }
        }

        for (int r = 0; r < n; r++) {
            for (int c = 0; c < n; c++) {
                if (grid[r][c] == 0) {
                    unordered_set<int> seen;
                    int area = 1;
                    for (int d = 0; d < 4; d++) {
                        int nr = r + dr[d], nc = c + dc[d];
                        if (nr >= 0 && nr < n && nc >= 0 && nc < n) {
                            int label = grid[nr][nc];
                            if (seen.insert(label).second) {
                                area += areas[label];
                            }
                        }
                    }
                    res = max(res, area);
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
    largestIsland(grid) {
        const n = grid.length;
        const areas = [0, 0];
        const dr = [-1, 1, 0, 0];
        const dc = [0, 0, -1, 1];
        let res = 0;

        for (let r = 0; r < n; r++) {
            for (let c = 0; c < n; c++) {
                if (grid[r][c] !== 1) continue;
                const label = areas.length;
                grid[r][c] = label;
                const stack = [r * n + c];
                let area = 0;

                while (stack.length > 0) {
                    const pos = stack.pop();
                    const x = Math.floor(pos / n);
                    const y = pos % n;
                    area++;
                    for (let d = 0; d < 4; d++) {
                        const nx = x + dr[d];
                        const ny = y + dc[d];
                        if (nx >= 0 && nx < n && ny >= 0 && ny < n && grid[nx][ny] === 1) {
                            grid[nx][ny] = label;
                            stack.push(nx * n + ny);
                        }
                    }
                }
                areas.push(area);
                res = Math.max(res, area);
            }
        }

        for (let r = 0; r < n; r++) {
            for (let c = 0; c < n; c++) {
                if (grid[r][c] === 0) {
                    const seen = new Set();
                    let area = 1;
                    for (let d = 0; d < 4; d++) {
                        const nr = r + dr[d];
                        const nc = c + dc[d];
                        if (nr >= 0 && nr < n && nc >= 0 && nc < n) {
                            const label = grid[nr][nc];
                            if (!seen.has(label)) {
                                seen.add(label);
                                area += areas[label];
                            }
                        }
                    }
                    res = Math.max(res, area);
                }
            }
        }

        return res;
    }
}
```

```csharp
public class Solution {
    public int LargestIsland(int[][] grid) {
        int n = grid.Length;
        List<int> areas = new List<int> { 0, 0 };
        int[] dr = { -1, 1, 0, 0 };
        int[] dc = { 0, 0, -1, 1 };
        int res = 0;

        for (int r = 0; r < n; r++) {
            for (int c = 0; c < n; c++) {
                if (grid[r][c] != 1) {
                    continue;
                }
                int label = areas.Count;
                grid[r][c] = label;
                Stack<int> stack = new Stack<int>();
                stack.Push(r * n + c);
                int area = 0;

                while (stack.Count > 0) {
                    int pos = stack.Pop();
                    int x = pos / n, y = pos % n;
                    area++;
                    for (int d = 0; d < 4; d++) {
                        int nx = x + dr[d], ny = y + dc[d];
                        if (nx >= 0 && nx < n && ny >= 0 && ny < n && grid[nx][ny] == 1) {
                            grid[nx][ny] = label;
                            stack.Push(nx * n + ny);
                        }
                    }
                }
                areas.Add(area);
                res = Math.Max(res, area);
            }
        }

        for (int r = 0; r < n; r++) {
            for (int c = 0; c < n; c++) {
                if (grid[r][c] == 0) {
                    HashSet<int> seen = new HashSet<int>();
                    int area = 1;
                    for (int d = 0; d < 4; d++) {
                        int nr = r + dr[d], nc = c + dc[d];
                        if (nr >= 0 && nr < n && nc >= 0 && nc < n) {
                            int label = grid[nr][nc];
                            if (seen.Add(label)) {
                                area += areas[label];
                            }
                        }
                    }
                    res = Math.Max(res, area);
                }
            }
        }

        return res;
    }
}
```

```go
func largestIsland(grid [][]int) int {
    n := len(grid)
    areas := []int{0, 0}
    dr := []int{-1, 1, 0, 0}
    dc := []int{0, 0, -1, 1}
    res := 0

    for r := 0; r < n; r++ {
        for c := 0; c < n; c++ {
            if grid[r][c] != 1 {
                continue
            }
            label := len(areas)
            grid[r][c] = label
            stack := []int{r*n + c}
            area := 0

            for len(stack) > 0 {
                pos := stack[len(stack)-1]
                stack = stack[:len(stack)-1]
                x, y := pos/n, pos%n
                area++
                for d := 0; d < 4; d++ {
                    nx, ny := x+dr[d], y+dc[d]
                    if nx >= 0 && nx < n && ny >= 0 && ny < n && grid[nx][ny] == 1 {
                        grid[nx][ny] = label
                        stack = append(stack, nx*n+ny)
                    }
                }
            }
            areas = append(areas, area)
            if area > res {
                res = area
            }
        }
    }

    for r := 0; r < n; r++ {
        for c := 0; c < n; c++ {
            if grid[r][c] == 0 {
                seen := make(map[int]bool)
                area := 1
                for d := 0; d < 4; d++ {
                    nr, nc := r+dr[d], c+dc[d]
                    if nr >= 0 && nr < n && nc >= 0 && nc < n {
                        label := grid[nr][nc]
                        if !seen[label] {
                            seen[label] = true
                            area += areas[label]
                        }
                    }
                }
                if area > res {
                    res = area
                }
            }
        }
    }

    return res
}
```

```kotlin
class Solution {
    fun largestIsland(grid: Array<IntArray>): Int {
        val n = grid.size
        val areas = ArrayList<Int>()
        areas.add(0)
        areas.add(0)
        val dr = intArrayOf(-1, 1, 0, 0)
        val dc = intArrayOf(0, 0, -1, 1)
        var res = 0

        for (r in 0 until n) {
            for (c in 0 until n) {
                if (grid[r][c] != 1) continue
                val label = areas.size
                grid[r][c] = label
                val stack = ArrayDeque<Int>()
                stack.addLast(r * n + c)
                var area = 0

                while (stack.isNotEmpty()) {
                    val pos = stack.removeLast()
                    val x = pos / n
                    val y = pos % n
                    area++
                    for (d in 0..3) {
                        val nx = x + dr[d]
                        val ny = y + dc[d]
                        if (nx in 0 until n && ny in 0 until n && grid[nx][ny] == 1) {
                            grid[nx][ny] = label
                            stack.addLast(nx * n + ny)
                        }
                    }
                }
                areas.add(area)
                res = maxOf(res, area)
            }
        }

        for (r in 0 until n) {
            for (c in 0 until n) {
                if (grid[r][c] == 0) {
                    val seen = HashSet<Int>()
                    var area = 1
                    for (d in 0..3) {
                        val nr = r + dr[d]
                        val nc = c + dc[d]
                        if (nr in 0 until n && nc in 0 until n) {
                            val label = grid[nr][nc]
                            if (seen.add(label)) {
                                area += areas[label]
                            }
                        }
                    }
                    res = maxOf(res, area)
                }
            }
        }

        return res
    }
}
```

```swift
class Solution {
    func largestIsland(_ grid: [[Int]]) -> Int {
        var grid = grid
        let n = grid.count
        var areas = [0, 0]
        let dr = [-1, 1, 0, 0]
        let dc = [0, 0, -1, 1]
        var res = 0

        for r in 0..<n {
            for c in 0..<n {
                if grid[r][c] != 1 { continue }
                let label = areas.count
                grid[r][c] = label
                var stack = [r * n + c]
                var area = 0

                while let pos = stack.popLast() {
                    let x = pos / n
                    let y = pos % n
                    area += 1
                    for d in 0..<4 {
                        let nx = x + dr[d]
                        let ny = y + dc[d]
                        if nx >= 0 && nx < n && ny >= 0 && ny < n && grid[nx][ny] == 1 {
                            grid[nx][ny] = label
                            stack.append(nx * n + ny)
                        }
                    }
                }
                areas.append(area)
                res = max(res, area)
            }
        }

        for r in 0..<n {
            for c in 0..<n {
                if grid[r][c] == 0 {
                    var seen = Set<Int>()
                    var area = 1
                    for d in 0..<4 {
                        let nr = r + dr[d]
                        let nc = c + dc[d]
                        if nr >= 0 && nr < n && nc >= 0 && nc < n {
                            let label = grid[nr][nc]
                            if seen.insert(label).inserted {
                                area += areas[label]
                            }
                        }
                    }
                    res = max(res, area)
                }
            }
        }

        return res
    }
}
```

```rust
impl Solution {
    pub fn largest_island(grid: Vec<Vec<i32>>) -> i32 {
        let mut grid = grid;
        let n = grid.len();
        let dirs = [(-1i32, 0i32), (1, 0), (0, -1), (0, 1)];
        let mut areas = vec![0i32, 0];
        let mut res = 0i32;

        for r in 0..n {
            for c in 0..n {
                if grid[r][c] != 1 {
                    continue;
                }
                let label = areas.len() as i32;
                grid[r][c] = label;
                let mut stack = vec![(r, c)];
                let mut area = 0;

                while let Some((x, y)) = stack.pop() {
                    area += 1;
                    for (dr, dc) in dirs {
                        let nx = x as i32 + dr;
                        let ny = y as i32 + dc;
                        if nx >= 0 && nx < n as i32 && ny >= 0 && ny < n as i32 {
                            let (ux, uy) = (nx as usize, ny as usize);
                            if grid[ux][uy] == 1 {
                                grid[ux][uy] = label;
                                stack.push((ux, uy));
                            }
                        }
                    }
                }
                areas.push(area);
                res = res.max(area);
            }
        }

        for r in 0..n {
            for c in 0..n {
                if grid[r][c] == 0 {
                    let mut seen = std::collections::HashSet::new();
                    let mut area = 1;
                    for (dr, dc) in dirs {
                        let nr = r as i32 + dr;
                        let nc = c as i32 + dc;
                        if nr >= 0 && nr < n as i32 && nc >= 0 && nc < n as i32 {
                            let label = grid[nr as usize][nc as usize];
                            if seen.insert(label) {
                                area += areas[label as usize];
                            }
                        }
                    }
                    res = res.max(area);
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
    largestIsland(grid: number[][]): number {
        const n = grid.length;
        const areas: number[] = [0, 0];
        const dr = [-1, 1, 0, 0];
        const dc = [0, 0, -1, 1];
        let res = 0;

        for (let r = 0; r < n; r++) {
            for (let c = 0; c < n; c++) {
                if (grid[r][c] !== 1) continue;
                const label = areas.length;
                grid[r][c] = label;
                const stack: number[] = [r * n + c];
                let area = 0;

                while (stack.length > 0) {
                    const pos = stack.pop()!;
                    const x = Math.floor(pos / n);
                    const y = pos % n;
                    area++;
                    for (let d = 0; d < 4; d++) {
                        const nx = x + dr[d];
                        const ny = y + dc[d];
                        if (nx >= 0 && nx < n && ny >= 0 && ny < n && grid[nx][ny] === 1) {
                            grid[nx][ny] = label;
                            stack.push(nx * n + ny);
                        }
                    }
                }
                areas.push(area);
                res = Math.max(res, area);
            }
        }

        for (let r = 0; r < n; r++) {
            for (let c = 0; c < n; c++) {
                if (grid[r][c] === 0) {
                    const seen = new Set<number>();
                    let area = 1;
                    for (let d = 0; d < 4; d++) {
                        const nr = r + dr[d];
                        const nc = c + dc[d];
                        if (nr >= 0 && nr < n && nc >= 0 && nc < n) {
                            const label = grid[nr][nc];
                            if (!seen.has(label)) {
                                seen.add(label);
                                area += areas[label];
                            }
                        }
                    }
                    res = Math.max(res, area);
                }
            }
        }

        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n^2)$
- Space complexity: $O(n^2)$

> Where $n$ is the side length of the square `grid`.

---

## 2. Disjoint Set Union (Union-Find)

### Intuition

Instead of mutating `grid` to assign island labels, we can treat every land cell `(r, c)` as a node `r * n + c` in a Disjoint Set Union (DSU) structure that tracks component sizes. By unioning every land cell with its right and bottom land neighbors, each connected island is grouped under a single root whose `size[root]` equals the island's area.

Once all islands are built, we iterate over every water cell `(r, c)`. For each of its four land neighbors, we look up its root via `find`, deduplicate the roots so no island is counted twice, and add `1` plus the sum of those distinct component sizes.

### Algorithm

1. Initialize DSU arrays `parent` (with `parent[i] = i`) and `size` (all `1`) of length `n * n`. Use iterative path halving in `find` and union by size in `union`.
2. Initialize `res = 0`. Scan every cell `(r, c)` in `grid`:
   - If `grid[r][c] == 1`, update `res = max(res, 1)`, and union `(r, c)` with `(r + 1, c)` and `(r, c + 1)` whenever those neighbors are in bounds and equal to `1`, updating `res` with the merged component size.
3. Scan every cell `(r, c)` where `grid[r][c] == 0`:
   - Collect the distinct roots of all in-bounds adjacent `1` cells using a set `seen`.
   - Compute `area = 1 + sum(size[root] for root in seen)` and update `res = max(res, area)`.
4. Return `res`.

::tabs-start

```python
class Solution:
    def largestIsland(self, grid: List[List[int]]) -> int:
        n = len(grid)
        parent = list(range(n * n))
        size = [1] * (n * n)

        def find(x: int) -> int:
            while parent[x] != x:
                parent[x] = parent[parent[x]]
                x = parent[x]
            return x

        def union(a: int, b: int) -> int:
            ra, rb = find(a), find(b)
            if ra == rb:
                return size[ra]
            if size[ra] > size[rb]:
                ra, rb = rb, ra
            parent[ra] = rb
            size[rb] += size[ra]
            return size[rb]

        res = 0
        for r in range(n):
            for c in range(n):
                if grid[r][c] == 1:
                    res = max(res, 1)
                    idx = r * n + c
                    if r + 1 < n and grid[r + 1][c] == 1:
                        res = max(res, union(idx, idx + n))
                    if c + 1 < n and grid[r][c + 1] == 1:
                        res = max(res, union(idx, idx + 1))

        for r in range(n):
            for c in range(n):
                if grid[r][c] == 0:
                    seen = set()
                    area = 1
                    for nr, nc in ((r - 1, c), (r + 1, c), (r, c - 1), (r, c + 1)):
                        if 0 <= nr < n and 0 <= nc < n and grid[nr][nc] == 1:
                            root = find(nr * n + nc)
                            if root not in seen:
                                seen.add(root)
                                area += size[root]
                    res = max(res, area)

        return res
```

```java
class Solution {
    private int find(int[] parent, int x) {
        while (parent[x] != x) {
            parent[x] = parent[parent[x]];
            x = parent[x];
        }
        return x;
    }

    private int union(int[] parent, int[] size, int a, int b) {
        int ra = find(parent, a);
        int rb = find(parent, b);
        if (ra == rb) {
            return size[ra];
        }
        if (size[ra] > size[rb]) {
            int tmp = ra;
            ra = rb;
            rb = tmp;
        }
        parent[ra] = rb;
        size[rb] += size[ra];
        return size[rb];
    }

    public int largestIsland(int[][] grid) {
        int n = grid.length;
        int total = n * n;
        int[] parent = new int[total];
        int[] size = new int[total];
        for (int i = 0; i < total; i++) {
            parent[i] = i;
            size[i] = 1;
        }

        int res = 0;
        for (int r = 0; r < n; r++) {
            for (int c = 0; c < n; c++) {
                if (grid[r][c] == 1) {
                    res = Math.max(res, 1);
                    int idx = r * n + c;
                    if (r + 1 < n && grid[r + 1][c] == 1) {
                        res = Math.max(res, union(parent, size, idx, idx + n));
                    }
                    if (c + 1 < n && grid[r][c + 1] == 1) {
                        res = Math.max(res, union(parent, size, idx, idx + 1));
                    }
                }
            }
        }

        int[] dr = {-1, 1, 0, 0};
        int[] dc = {0, 0, -1, 1};
        for (int r = 0; r < n; r++) {
            for (int c = 0; c < n; c++) {
                if (grid[r][c] == 0) {
                    Set<Integer> seen = new HashSet<>();
                    int area = 1;
                    for (int d = 0; d < 4; d++) {
                        int nr = r + dr[d], nc = c + dc[d];
                        if (nr >= 0 && nr < n && nc >= 0 && nc < n && grid[nr][nc] == 1) {
                            int root = find(parent, nr * n + nc);
                            if (seen.add(root)) {
                                area += size[root];
                            }
                        }
                    }
                    res = Math.max(res, area);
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
    int largestIsland(vector<vector<int>>& grid) {
        int n = grid.size();
        int total = n * n;
        vector<int> parent(total), sz(total, 1);
        iota(parent.begin(), parent.end(), 0);

        auto find = [&](int x) {
            while (parent[x] != x) {
                parent[x] = parent[parent[x]];
                x = parent[x];
            }
            return x;
        };

        auto unite = [&](int a, int b) {
            int ra = find(a), rb = find(b);
            if (ra == rb) return sz[ra];
            if (sz[ra] > sz[rb]) swap(ra, rb);
            parent[ra] = rb;
            sz[rb] += sz[ra];
            return sz[rb];
        };

        int res = 0;
        for (int r = 0; r < n; r++) {
            for (int c = 0; c < n; c++) {
                if (grid[r][c] == 1) {
                    res = max(res, 1);
                    int idx = r * n + c;
                    if (r + 1 < n && grid[r + 1][c] == 1) {
                        res = max(res, unite(idx, idx + n));
                    }
                    if (c + 1 < n && grid[r][c + 1] == 1) {
                        res = max(res, unite(idx, idx + 1));
                    }
                }
            }
        }

        int dr[4] = {-1, 1, 0, 0};
        int dc[4] = {0, 0, -1, 1};
        for (int r = 0; r < n; r++) {
            for (int c = 0; c < n; c++) {
                if (grid[r][c] == 0) {
                    unordered_set<int> seen;
                    int area = 1;
                    for (int d = 0; d < 4; d++) {
                        int nr = r + dr[d], nc = c + dc[d];
                        if (nr >= 0 && nr < n && nc >= 0 && nc < n && grid[nr][nc] == 1) {
                            int root = find(nr * n + nc);
                            if (seen.insert(root).second) {
                                area += sz[root];
                            }
                        }
                    }
                    res = max(res, area);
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
    largestIsland(grid) {
        const n = grid.length;
        const total = n * n;
        const parent = Array.from({ length: total }, (_, i) => i);
        const size = new Array(total).fill(1);

        const find = x => {
            while (parent[x] !== x) {
                parent[x] = parent[parent[x]];
                x = parent[x];
            }
            return x;
        };

        const union = (a, b) => {
            let ra = find(a);
            let rb = find(b);
            if (ra === rb) return size[ra];
            if (size[ra] > size[rb]) [ra, rb] = [rb, ra];
            parent[ra] = rb;
            size[rb] += size[ra];
            return size[rb];
        };

        let res = 0;
        for (let r = 0; r < n; r++) {
            for (let c = 0; c < n; c++) {
                if (grid[r][c] === 1) {
                    res = Math.max(res, 1);
                    const idx = r * n + c;
                    if (r + 1 < n && grid[r + 1][c] === 1) {
                        res = Math.max(res, union(idx, idx + n));
                    }
                    if (c + 1 < n && grid[r][c + 1] === 1) {
                        res = Math.max(res, union(idx, idx + 1));
                    }
                }
            }
        }

        const dr = [-1, 1, 0, 0];
        const dc = [0, 0, -1, 1];
        for (let r = 0; r < n; r++) {
            for (let c = 0; c < n; c++) {
                if (grid[r][c] === 0) {
                    const seen = new Set();
                    let area = 1;
                    for (let d = 0; d < 4; d++) {
                        const nr = r + dr[d];
                        const nc = c + dc[d];
                        if (nr >= 0 && nr < n && nc >= 0 && nc < n && grid[nr][nc] === 1) {
                            const root = find(nr * n + nc);
                            if (!seen.has(root)) {
                                seen.add(root);
                                area += size[root];
                            }
                        }
                    }
                    res = Math.max(res, area);
                }
            }
        }

        return res;
    }
}
```

```csharp
public class Solution {
    public int LargestIsland(int[][] grid) {
        int n = grid.Length;
        int total = n * n;
        int[] parent = new int[total];
        int[] size = new int[total];
        for (int i = 0; i < total; i++) {
            parent[i] = i;
            size[i] = 1;
        }

        int Find(int x) {
            while (parent[x] != x) {
                parent[x] = parent[parent[x]];
                x = parent[x];
            }
            return x;
        }

        int Union(int a, int b) {
            int ra = Find(a), rb = Find(b);
            if (ra == rb) return size[ra];
            if (size[ra] > size[rb]) {
                int tmp = ra;
                ra = rb;
                rb = tmp;
            }
            parent[ra] = rb;
            size[rb] += size[ra];
            return size[rb];
        }

        int res = 0;
        for (int r = 0; r < n; r++) {
            for (int c = 0; c < n; c++) {
                if (grid[r][c] == 1) {
                    res = Math.Max(res, 1);
                    int idx = r * n + c;
                    if (r + 1 < n && grid[r + 1][c] == 1) {
                        res = Math.Max(res, Union(idx, idx + n));
                    }
                    if (c + 1 < n && grid[r][c + 1] == 1) {
                        res = Math.Max(res, Union(idx, idx + 1));
                    }
                }
            }
        }

        int[] dr = { -1, 1, 0, 0 };
        int[] dc = { 0, 0, -1, 1 };
        for (int r = 0; r < n; r++) {
            for (int c = 0; c < n; c++) {
                if (grid[r][c] == 0) {
                    HashSet<int> seen = new HashSet<int>();
                    int area = 1;
                    for (int d = 0; d < 4; d++) {
                        int nr = r + dr[d], nc = c + dc[d];
                        if (nr >= 0 && nr < n && nc >= 0 && nc < n && grid[nr][nc] == 1) {
                            int root = Find(nr * n + nc);
                            if (seen.Add(root)) {
                                area += size[root];
                            }
                        }
                    }
                    res = Math.Max(res, area);
                }
            }
        }

        return res;
    }
}
```

```go
func largestIsland(grid [][]int) int {
    n := len(grid)
    total := n * n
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

    union := func(a, b int) int {
        ra, rb := find(a), find(b)
        if ra == rb {
            return size[ra]
        }
        if size[ra] > size[rb] {
            ra, rb = rb, ra
        }
        parent[ra] = rb
        size[rb] += size[ra]
        return size[rb]
    }

    res := 0
    for r := 0; r < n; r++ {
        for c := 0; c < n; c++ {
            if grid[r][c] == 1 {
                if res < 1 {
                    res = 1
                }
                idx := r*n + c
                if r+1 < n && grid[r+1][c] == 1 {
                    if sz := union(idx, idx+n); sz > res {
                        res = sz
                    }
                }
                if c+1 < n && grid[r][c+1] == 1 {
                    if sz := union(idx, idx+1); sz > res {
                        res = sz
                    }
                }
            }
        }
    }

    dr := []int{-1, 1, 0, 0}
    dc := []int{0, 0, -1, 1}
    for r := 0; r < n; r++ {
        for c := 0; c < n; c++ {
            if grid[r][c] == 0 {
                seen := make(map[int]bool)
                area := 1
                for d := 0; d < 4; d++ {
                    nr, nc := r+dr[d], c+dc[d]
                    if nr >= 0 && nr < n && nc >= 0 && nc < n && grid[nr][nc] == 1 {
                        root := find(nr*n + nc)
                        if !seen[root] {
                            seen[root] = true
                            area += size[root]
                        }
                    }
                }
                if area > res {
                    res = area
                }
            }
        }
    }

    return res
}
```

```kotlin
class Solution {
    fun largestIsland(grid: Array<IntArray>): Int {
        val n = grid.size
        val total = n * n
        val parent = IntArray(total) { it }
        val size = IntArray(total) { 1 }

        fun find(node: Int): Int {
            var x = node
            while (parent[x] != x) {
                parent[x] = parent[parent[x]]
                x = parent[x]
            }
            return x
        }

        fun union(a: Int, b: Int): Int {
            var ra = find(a)
            var rb = find(b)
            if (ra == rb) return size[ra]
            if (size[ra] > size[rb]) {
                val tmp = ra
                ra = rb
                rb = tmp
            }
            parent[ra] = rb
            size[rb] += size[ra]
            return size[rb]
        }

        var res = 0
        for (r in 0 until n) {
            for (c in 0 until n) {
                if (grid[r][c] == 1) {
                    res = maxOf(res, 1)
                    val idx = r * n + c
                    if (r + 1 < n && grid[r + 1][c] == 1) {
                        res = maxOf(res, union(idx, idx + n))
                    }
                    if (c + 1 < n && grid[r][c + 1] == 1) {
                        res = maxOf(res, union(idx, idx + 1))
                    }
                }
            }
        }

        val dr = intArrayOf(-1, 1, 0, 0)
        val dc = intArrayOf(0, 0, -1, 1)
        for (r in 0 until n) {
            for (c in 0 until n) {
                if (grid[r][c] == 0) {
                    val seen = HashSet<Int>()
                    var area = 1
                    for (d in 0..3) {
                        val nr = r + dr[d]
                        val nc = c + dc[d]
                        if (nr in 0 until n && nc in 0 until n && grid[nr][nc] == 1) {
                            val root = find(nr * n + nc)
                            if (seen.add(root)) {
                                area += size[root]
                            }
                        }
                    }
                    res = maxOf(res, area)
                }
            }
        }

        return res
    }
}
```

```swift
class Solution {
    func largestIsland(_ grid: [[Int]]) -> Int {
        let n = grid.count
        let total = n * n
        var parent = Array(0..<total)
        var size = Array(repeating: 1, count: total)

        func find(_ node: Int) -> Int {
            var x = node
            while parent[x] != x {
                parent[x] = parent[parent[x]]
                x = parent[x]
            }
            return x
        }

        func union(_ a: Int, _ b: Int) -> Int {
            var ra = find(a)
            var rb = find(b)
            if ra == rb { return size[ra] }
            if size[ra] > size[rb] { swap(&ra, &rb) }
            parent[ra] = rb
            size[rb] += size[ra]
            return size[rb]
        }

        var res = 0
        for r in 0..<n {
            for c in 0..<n {
                if grid[r][c] == 1 {
                    res = max(res, 1)
                    let idx = r * n + c
                    if r + 1 < n && grid[r + 1][c] == 1 {
                        res = max(res, union(idx, idx + n))
                    }
                    if c + 1 < n && grid[r][c + 1] == 1 {
                        res = max(res, union(idx, idx + 1))
                    }
                }
            }
        }

        let dr = [-1, 1, 0, 0]
        let dc = [0, 0, -1, 1]
        for r in 0..<n {
            for c in 0..<n {
                if grid[r][c] == 0 {
                    var seen = Set<Int>()
                    var area = 1
                    for d in 0..<4 {
                        let nr = r + dr[d]
                        let nc = c + dc[d]
                        if nr >= 0 && nr < n && nc >= 0 && nc < n && grid[nr][nc] == 1 {
                            let root = find(nr * n + nc)
                            if seen.insert(root).inserted {
                                area += size[root]
                            }
                        }
                    }
                    res = max(res, area)
                }
            }
        }

        return res
    }
}
```

```rust
impl Solution {
    pub fn largest_island(grid: Vec<Vec<i32>>) -> i32 {
        let n = grid.len();
        let total = n * n;
        let mut parent: Vec<usize> = (0..total).collect();
        let mut size = vec![1i32; total];

        fn find(parent: &mut [usize], mut x: usize) -> usize {
            while parent[x] != x {
                parent[x] = parent[parent[x]];
                x = parent[x];
            }
            x
        }

        fn union(parent: &mut [usize], size: &mut [i32], a: usize, b: usize) -> i32 {
            let mut ra = find(parent, a);
            let mut rb = find(parent, b);
            if ra == rb {
                return size[ra];
            }
            if size[ra] > size[rb] {
                std::mem::swap(&mut ra, &mut rb);
            }
            parent[ra] = rb;
            size[rb] += size[ra];
            size[rb]
        }

        let mut res = 0;
        for r in 0..n {
            for c in 0..n {
                if grid[r][c] == 1 {
                    res = res.max(1);
                    let idx = r * n + c;
                    if r + 1 < n && grid[r + 1][c] == 1 {
                        res = res.max(union(&mut parent, &mut size, idx, idx + n));
                    }
                    if c + 1 < n && grid[r][c + 1] == 1 {
                        res = res.max(union(&mut parent, &mut size, idx, idx + 1));
                    }
                }
            }
        }

        let dirs = [(-1i32, 0i32), (1, 0), (0, -1), (0, 1)];
        for r in 0..n {
            for c in 0..n {
                if grid[r][c] == 0 {
                    let mut seen = std::collections::HashSet::new();
                    let mut area = 1;
                    for (dr, dc) in dirs {
                        let nr = r as i32 + dr;
                        let nc = c as i32 + dc;
                        if nr >= 0 && nr < n as i32 && nc >= 0 && nc < n as i32 {
                            let (ur, uc) = (nr as usize, nc as usize);
                            if grid[ur][uc] == 1 {
                                let root = find(&mut parent, ur * n + uc);
                                if seen.insert(root) {
                                    area += size[root];
                                }
                            }
                        }
                    }
                    res = res.max(area);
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
    largestIsland(grid: number[][]): number {
        const n = grid.length;
        const total = n * n;
        const parent: number[] = Array.from({ length: total }, (_, i) => i);
        const size: number[] = new Array(total).fill(1);

        const find = (x: number): number => {
            while (parent[x] !== x) {
                parent[x] = parent[parent[x]];
                x = parent[x];
            }
            return x;
        };

        const union = (a: number, b: number): number => {
            let ra = find(a);
            let rb = find(b);
            if (ra === rb) return size[ra];
            if (size[ra] > size[rb]) [ra, rb] = [rb, ra];
            parent[ra] = rb;
            size[rb] += size[ra];
            return size[rb];
        };

        let res = 0;
        for (let r = 0; r < n; r++) {
            for (let c = 0; c < n; c++) {
                if (grid[r][c] === 1) {
                    res = Math.max(res, 1);
                    const idx = r * n + c;
                    if (r + 1 < n && grid[r + 1][c] === 1) {
                        res = Math.max(res, union(idx, idx + n));
                    }
                    if (c + 1 < n && grid[r][c + 1] === 1) {
                        res = Math.max(res, union(idx, idx + 1));
                    }
                }
            }
        }

        const dr = [-1, 1, 0, 0];
        const dc = [0, 0, -1, 1];
        for (let r = 0; r < n; r++) {
            for (let c = 0; c < n; c++) {
                if (grid[r][c] === 0) {
                    const seen = new Set<number>();
                    let area = 1;
                    for (let d = 0; d < 4; d++) {
                        const nr = r + dr[d];
                        const nc = c + dc[d];
                        if (nr >= 0 && nr < n && nc >= 0 && nc < n && grid[nr][nc] === 1) {
                            const root = find(nr * n + nc);
                            if (!seen.has(root)) {
                                seen.add(root);
                                area += size[root];
                            }
                        }
                    }
                    res = Math.max(res, area);
                }
            }
        }

        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n^2 \cdot \alpha(n^2))$
- Space complexity: $O(n^2)$

> Where $n$ is the side length of the square `grid` and $\alpha$ is the inverse Ackermann function, which is effectively constant.

---

## Common Pitfalls

### Double-Counting the Same Island Around a Water Cell

A single water cell can touch the same island on two, three, or all four sides (for example, the center of a `3 x 3` ring of `1`s). If you sum neighbor areas directly without deduplicating island IDs or DSU roots in a set, you will count that island multiple times and return an inflated area.

### Forgetting the All-Land Grid Case

The problem allows changing **at most** one `0` to `1`. If the entire grid consists of `1`s, the second loop over `0` cells never executes. Always initialize the result with the maximum existing island size from the first pass so an all-`1` grid returns $n^2$ instead of `0`.

### Stack Overflow with Recursive DFS

When $n = 500$, a single island can span all $250{,}000$ cells. A recursive DFS can exceed the default call stack limit and crash on large inputs; using an iterative stack, BFS, or iterative Union-Find avoids this completely.
