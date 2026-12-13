## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Grid Traversal (DFS / BFS)** - Finding connected components of land cells (`1`s) in a 2D binary matrix
- **2D Coordinate Transformations** - Generating all 8 symmetries of a shape under rotations ($0^\circ, 90^\circ, 180^\circ, 270^\circ$) and reflections
- **Canonical Representation & Sorting** - Normalizing equivalent shapes to a single deterministic signature for deduplication in a hash set

---

## 1. Depth-First Search (DFS) + Canonical Coordinate Sorting

### Intuition

Two islands have the same shape if one can be mapped onto the other by translation plus any combination of $90^\circ$ rotations and axis reflections. Together, these transformations form the 8 symmetries of a square (the dihedral group $D_4$): for each cell `(r, c)` of an island, transforming it into `(r, c)`, `(r, -c)`, `(-r, c)`, `(-r, -c)`, `(c, r)`, `(c, -r)`, `(-c, r)`, and `(-c, -r)` produces all 8 possible orientations.

To make every orientation translation-invariant and independent of traversal order, we shift each transformed point set so its minimum row and minimum column are both `0`, then sort the shifted points lexicographically. Because two congruent islands produce the exact same set of 8 normalized shapes, choosing the lexicographically smallest one gives a unique canonical signature we can store in a hash set.

### Algorithm

1. Create a `visited` matrix matching the dimensions of `grid` and an empty hash set `shapes`.
2. Scan every cell `(r, c)` in `grid`. Whenever `grid[r][c] == 1` and `!visited[r][c]`:
   - Run DFS to collect all coordinates `(x, y)` belonging to this island.
   - Generate all 8 transformed point lists using the signs and swapped coordinates of `(x, y)`.
   - For each transformed list, subtract `minX` from every x-coordinate and `minY` from every y-coordinate, sort the points lexicographically, and serialize them into a key (e.g., `"x:y,"`).
   - Pick the lexicographically smallest key among the 8 orientations and add it to `shapes`.
3. Return the number of unique canonical signatures in `shapes`.

::tabs-start

```python
class Solution:
    def numDistinctIslands2(self, grid: List[List[int]]) -> int:
        rows, cols = len(grid), len(grid[0])
        visited = [[False] * cols for _ in range(rows)]
        shapes = set()

        def dfs(r: int, c: int, cells: List[tuple]) -> None:
            stack = [(r, c)]
            visited[r][c] = True
            while stack:
                cr, cc = stack.pop()
                cells.append((cr, cc))
                for dr, dc in ((1, 0), (-1, 0), (0, 1), (0, -1)):
                    nr, nc = cr + dr, cc + dc
                    if 0 <= nr < rows and 0 <= nc < cols and grid[nr][nc] == 1 and not visited[nr][nc]:
                        visited[nr][nc] = True
                        stack.append((nr, nc))

        def canonical(cells: List[tuple]) -> tuple:
            candidates = []
            transforms = [
                lambda x, y: (x, y),
                lambda x, y: (x, -y),
                lambda x, y: (-x, y),
                lambda x, y: (-x, -y),
                lambda x, y: (y, x),
                lambda x, y: (y, -x),
                lambda x, y: (-y, x),
                lambda x, y: (-y, -x),
            ]
            for fn in transforms:
                pts = [fn(x, y) for x, y in cells]
                min_x = min(p[0] for p in pts)
                min_y = min(p[1] for p in pts)
                norm = tuple(sorted((x - min_x, y - min_y) for x, y in pts))
                candidates.append(norm)
            return min(candidates)

        for r in range(rows):
            for c in range(cols):
                if grid[r][c] == 1 and not visited[r][c]:
                    cells = []
                    dfs(r, c, cells)
                    shapes.add(canonical(cells))

        return len(shapes)
```

```java
class Solution {
    public int numDistinctIslands2(int[][] grid) {
        int rows = grid.length, cols = grid[0].length;
        boolean[][] visited = new boolean[rows][cols];
        Set<String> shapes = new HashSet<>();

        for (int r = 0; r < rows; r++) {
            for (int c = 0; c < cols; c++) {
                if (grid[r][c] == 1 && !visited[r][c]) {
                    List<int[]> cells = new ArrayList<>();
                    dfs(grid, visited, r, c, cells);
                    shapes.add(canonical(cells));
                }
            }
        }

        return shapes.size();
    }

    private void dfs(int[][] grid, boolean[][] visited, int r, int c, List<int[]> cells) {
        int rows = grid.length, cols = grid[0].length;
        Deque<int[]> stack = new ArrayDeque<>();
        stack.push(new int[]{r, c});
        visited[r][c] = true;
        int[][] dirs = {{1, 0}, {-1, 0}, {0, 1}, {0, -1}};

        while (!stack.isEmpty()) {
            int[] curr = stack.pop();
            cells.add(curr);
            for (int[] d : dirs) {
                int nr = curr[0] + d[0], nc = curr[1] + d[1];
                if (nr >= 0 && nr < rows && nc >= 0 && nc < cols
                        && grid[nr][nc] == 1 && !visited[nr][nc]) {
                    visited[nr][nc] = true;
                    stack.push(new int[]{nr, nc});
                }
            }
        }
    }

    private String canonical(List<int[]> cells) {
        int n = cells.size();
        String best = null;
        int[][] pts = new int[n][2];

        for (int t = 0; t < 8; t++) {
            int minX = Integer.MAX_VALUE, minY = Integer.MAX_VALUE;
            for (int i = 0; i < n; i++) {
                int x = cells.get(i)[0], y = cells.get(i)[1];
                int nx = (t < 4) ? ((t < 2) ? x : -x) : ((t < 6) ? y : -y);
                int ny = (t < 4) ? ((t % 2 == 0) ? y : -y) : ((t % 2 == 0) ? x : -x);
                pts[i][0] = nx;
                pts[i][1] = ny;
                minX = Math.min(minX, nx);
                minY = Math.min(minY, ny);
            }
            for (int i = 0; i < n; i++) {
                pts[i][0] -= minX;
                pts[i][1] -= minY;
            }
            Arrays.sort(pts, (a, b) -> a[0] != b[0] ? Integer.compare(a[0], b[0]) : Integer.compare(a[1], b[1]));
            StringBuilder sb = new StringBuilder();
            for (int[] p : pts) {
                sb.append(p[0]).append(':').append(p[1]).append(',');
            }
            String cand = sb.toString();
            if (best == null || cand.compareTo(best) < 0) {
                best = cand;
            }
        }

        return best;
    }
}
```

```cpp
class Solution {
public:
    int numDistinctIslands2(vector<vector<int>>& grid) {
        int rows = grid.size(), cols = grid[0].size();
        vector<vector<bool>> visited(rows, vector<bool>(cols, false));
        unordered_set<string> shapes;

        for (int r = 0; r < rows; r++) {
            for (int c = 0; c < cols; c++) {
                if (grid[r][c] == 1 && !visited[r][c]) {
                    vector<pair<int, int>> cells;
                    dfs(grid, visited, r, c, cells);
                    shapes.insert(canonical(cells));
                }
            }
        }

        return shapes.size();
    }

private:
    void dfs(const vector<vector<int>>& grid, vector<vector<bool>>& visited,
             int r, int c, vector<pair<int, int>>& cells) {
        int rows = grid.size(), cols = grid[0].size();
        vector<pair<int, int>> stack = {{r, c}};
        visited[r][c] = true;
        const int dirs[4][2] = {{1, 0}, {-1, 0}, {0, 1}, {0, -1}};

        while (!stack.empty()) {
            auto [cr, cc] = stack.back();
            stack.pop_back();
            cells.push_back({cr, cc});
            for (const auto& d : dirs) {
                int nr = cr + d[0], nc = cc + d[1];
                if (nr >= 0 && nr < rows && nc >= 0 && nc < cols
                        && grid[nr][nc] == 1 && !visited[nr][nc]) {
                    visited[nr][nc] = true;
                    stack.push_back({nr, nc});
                }
            }
        }
    }

    string canonical(const vector<pair<int, int>>& cells) {
        int n = cells.size();
        string best;
        vector<pair<int, int>> pts(n);

        for (int t = 0; t < 8; t++) {
            int minX = INT_MAX, minY = INT_MAX;
            for (int i = 0; i < n; i++) {
                auto [x, y] = cells[i];
                int nx = (t < 4) ? ((t < 2) ? x : -x) : ((t < 6) ? y : -y);
                int ny = (t < 4) ? ((t % 2 == 0) ? y : -y) : ((t % 2 == 0) ? x : -x);
                pts[i] = {nx, ny};
                minX = min(minX, nx);
                minY = min(minY, ny);
            }
            for (auto& p : pts) {
                p.first -= minX;
                p.second -= minY;
            }
            sort(pts.begin(), pts.end());
            string cand;
            for (const auto& p : pts) {
                cand += to_string(p.first) + ":" + to_string(p.second) + ",";
            }
            if (best.empty() || cand < best) {
                best = move(cand);
            }
        }

        return best;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[][]} grid
     * @return {number}
     */
    numDistinctIslands2(grid) {
        const rows = grid.length;
        const cols = grid[0].length;
        const visited = Array.from({ length: rows }, () => new Uint8Array(cols));
        const dirs = [
            [1, 0],
            [-1, 0],
            [0, 1],
            [0, -1],
        ];
        const shapes = new Set();

        const dfs = (r, c) => {
            const cells = [];
            const stack = [[r, c]];
            visited[r][c] = 1;
            while (stack.length > 0) {
                const [cr, cc] = stack.pop();
                cells.push([cr, cc]);
                for (const [dr, dc] of dirs) {
                    const nr = cr + dr;
                    const nc = cc + dc;
                    if (
                        nr >= 0 &&
                        nr < rows &&
                        nc >= 0 &&
                        nc < cols &&
                        grid[nr][nc] === 1 &&
                        !visited[nr][nc]
                    ) {
                        visited[nr][nc] = 1;
                        stack.push([nr, nc]);
                    }
                }
            }
            return cells;
        };

        const canonical = (cells) => {
            let best = null;
            for (let t = 0; t < 8; t++) {
                let minX = Infinity;
                let minY = Infinity;
                const pts = new Array(cells.length);
                for (let i = 0; i < cells.length; i++) {
                    const [x, y] = cells[i];
                    const nx = t < 4 ? (t < 2 ? x : -x) : t < 6 ? y : -y;
                    const ny =
                        t < 4
                            ? t % 2 === 0
                                ? y
                                : -y
                            : t % 2 === 0
                              ? x
                              : -x;
                    pts[i] = [nx, ny];
                    if (nx < minX) minX = nx;
                    if (ny < minY) minY = ny;
                }
                for (let i = 0; i < pts.length; i++) {
                    pts[i][0] -= minX;
                    pts[i][1] -= minY;
                }
                pts.sort((a, b) => (a[0] !== b[0] ? a[0] - b[0] : a[1] - b[1]));
                const cand = pts.map((p) => `${p[0]}:${p[1]}`).join(',');
                if (best === null || cand < best) {
                    best = cand;
                }
            }
            return best;
        };

        for (let r = 0; r < rows; r++) {
            for (let c = 0; c < cols; c++) {
                if (grid[r][c] === 1 && !visited[r][c]) {
                    const cells = dfs(r, c);
                    shapes.add(canonical(cells));
                }
            }
        }

        return shapes.size;
    }
}
```

```csharp
public class Solution {
    public int NumDistinctIslands2(int[][] grid) {
        int rows = grid.Length, cols = grid[0].Length;
        var visited = new bool[rows, cols];
        var shapes = new HashSet<string>();

        for (int r = 0; r < rows; r++) {
            for (int c = 0; c < cols; c++) {
                if (grid[r][c] == 1 && !visited[r, c]) {
                    var cells = new List<(int x, int y)>();
                    Dfs(grid, visited, r, c, cells);
                    shapes.Add(Canonical(cells));
                }
            }
        }

        return shapes.Count;
    }

    private void Dfs(int[][] grid, bool[,] visited, int r, int c, List<(int x, int y)> cells) {
        int rows = grid.Length, cols = grid[0].Length;
        var stack = new Stack<(int x, int y)>();
        stack.Push((r, c));
        visited[r, c] = true;
        int[][] dirs = new int[][] {
            new int[] { 1, 0 }, new int[] { -1, 0 },
            new int[] { 0, 1 }, new int[] { 0, -1 }
        };

        while (stack.Count > 0) {
            var (cr, cc) = stack.Pop();
            cells.Add((cr, cc));
            foreach (var d in dirs) {
                int nr = cr + d[0], nc = cc + d[1];
                if (nr >= 0 && nr < rows && nc >= 0 && nc < cols
                        && grid[nr][nc] == 1 && !visited[nr, nc]) {
                    visited[nr, nc] = true;
                    stack.Push((nr, nc));
                }
            }
        }
    }

    private string Canonical(List<(int x, int y)> cells) {
        int n = cells.Count;
        string best = null;
        var pts = new (int x, int y)[n];

        for (int t = 0; t < 8; t++) {
            int minX = int.MaxValue, minY = int.MaxValue;
            for (int i = 0; i < n; i++) {
                var (x, y) = cells[i];
                int nx = (t < 4) ? ((t < 2) ? x : -x) : ((t < 6) ? y : -y);
                int ny = (t < 4) ? ((t % 2 == 0) ? y : -y) : ((t % 2 == 0) ? x : -x);
                pts[i] = (nx, ny);
                if (nx < minX) minX = nx;
                if (ny < minY) minY = ny;
            }
            for (int i = 0; i < n; i++) {
                pts[i] = (pts[i].x - minX, pts[i].y - minY);
            }
            Array.Sort(pts, (a, b) => a.x != b.x ? a.x.CompareTo(b.x) : a.y.CompareTo(b.y));
            var sb = new StringBuilder();
            foreach (var p in pts) {
                sb.Append(p.x).Append(':').Append(p.y).Append(',');
            }
            string cand = sb.ToString();
            if (best == null || string.CompareOrdinal(cand, best) < 0) {
                best = cand;
            }
        }

        return best;
    }
}
```

```go
func numDistinctIslands2(grid [][]int) int {
    rows, cols := len(grid), len(grid[0])
    visited := make([][]bool, rows)
    for i := range visited {
        visited[i] = make([]bool, cols)
    }
    dirs := [4][2]int{{1, 0}, {-1, 0}, {0, 1}, {0, -1}}

    dfs := func(r, c int) [][2]int {
        var cells [][2]int
        stack := [][2]int{{r, c}}
        visited[r][c] = true
        for len(stack) > 0 {
            curr := stack[len(stack)-1]
            stack = stack[:len(stack)-1]
            cells = append(cells, curr)
            for _, d := range dirs {
                nr, nc := curr[0]+d[0], curr[1]+d[1]
                if nr >= 0 && nr < rows && nc >= 0 && nc < cols && grid[nr][nc] == 1 && !visited[nr][nc] {
                    visited[nr][nc] = true
                    stack = append(stack, [2]int{nr, nc})
                }
            }
        }
        return cells
    }

    canonical := func(cells [][2]int) string {
        n := len(cells)
        pts := make([][2]int, n)
        best := ""

        for t := 0; t < 8; t++ {
            minX, minY := math.MaxInt32, math.MaxInt32
            for i, p := range cells {
                x, y := p[0], p[1]
                var nx, ny int
                if t < 4 {
                    if t < 2 {
                        nx = x
                    } else {
                        nx = -x
                    }
                    if t%2 == 0 {
                        ny = y
                    } else {
                        ny = -y
                    }
                } else {
                    if t < 6 {
                        nx = y
                    } else {
                        nx = -y
                    }
                    if t%2 == 0 {
                        ny = x
                    } else {
                        ny = -x
                    }
                }
                pts[i] = [2]int{nx, ny}
                if nx < minX {
                    minX = nx
                }
                if ny < minY {
                    minY = ny
                }
            }
            for i := range pts {
                pts[i][0] -= minX
                pts[i][1] -= minY
            }
            sort.Slice(pts, func(i, j int) bool {
                if pts[i][0] != pts[j][0] {
                    return pts[i][0] < pts[j][0]
                }
                return pts[i][1] < pts[j][1]
            })
            var sb strings.Builder
            for _, p := range pts {
                sb.WriteString(strconv.Itoa(p[0]))
                sb.WriteByte(':')
                sb.WriteString(strconv.Itoa(p[1]))
                sb.WriteByte(',')
            }
            cand := sb.String()
            if best == "" || cand < best {
                best = cand
            }
        }
        return best
    }

    shapes := make(map[string]bool)
    for r := 0; r < rows; r++ {
        for c := 0; c < cols; c++ {
            if grid[r][c] == 1 && !visited[r][c] {
                cells := dfs(r, c)
                shapes[canonical(cells)] = true
            }
        }
    }

    return len(shapes)
}
```

```kotlin
class Solution {
    fun numDistinctIslands2(grid: Array<IntArray>): Int {
        val rows = grid.size
        val cols = grid[0].size
        val visited = Array(rows) { BooleanArray(cols) }
        val shapes = HashSet<String>()

        for (r in 0 until rows) {
            for (c in 0 until cols) {
                if (grid[r][c] == 1 && !visited[r][c]) {
                    val cells = dfs(grid, visited, r, c)
                    shapes.add(canonical(cells))
                }
            }
        }

        return shapes.size
    }

    private fun dfs(
        grid: Array<IntArray>,
        visited: Array<BooleanArray>,
        r: Int,
        c: Int
    ): List<IntArray> {
        val rows = grid.size
        val cols = grid[0].size
        val cells = mutableListOf<IntArray>()
        val stack = ArrayDeque<IntArray>()
        stack.addLast(intArrayOf(r, c))
        visited[r][c] = true
        val dirs = arrayOf(intArrayOf(1, 0), intArrayOf(-1, 0), intArrayOf(0, 1), intArrayOf(0, -1))

        while (stack.isNotEmpty()) {
            val curr = stack.removeLast()
            cells.add(curr)
            for (d in dirs) {
                val nr = curr[0] + d[0]
                val nc = curr[1] + d[1]
                if (nr in 0 until rows && nc in 0 until cols && grid[nr][nc] == 1 && !visited[nr][nc]) {
                    visited[nr][nc] = true
                    stack.addLast(intArrayOf(nr, nc))
                }
            }
        }
        return cells
    }

    private fun canonical(cells: List<IntArray>): String {
        val n = cells.size
        var best: String? = null
        val pts = Array(n) { IntArray(2) }

        for (t in 0 until 8) {
            var minX = Int.MAX_VALUE
            var minY = Int.MAX_VALUE
            for (i in 0 until n) {
                val x = cells[i][0]
                val y = cells[i][1]
                val nx = if (t < 4) (if (t < 2) x else -x) else (if (t < 6) y else -y)
                val ny = if (t < 4) (if (t % 2 == 0) y else -y) else (if (t % 2 == 0) x else -x)
                pts[i][0] = nx
                pts[i][1] = ny
                if (nx < minX) minX = nx
                if (ny < minY) minY = ny
            }
            for (i in 0 until n) {
                pts[i][0] -= minX
                pts[i][1] -= minY
            }
            pts.sortWith(compareBy({ it[0] }, { it[1] }))
            val sb = StringBuilder()
            for (p in pts) {
                sb.append(p[0]).append(':').append(p[1]).append(',')
            }
            val cand = sb.toString()
            if (best == null || cand < best) {
                best = cand
            }
        }

        return best!!
    }
}
```

```swift
class Solution {
    func numDistinctIslands2(_ grid: [[Int]]) -> Int {
        let rows = grid.count
        let cols = grid[0].count
        var visited = Array(repeating: Array(repeating: false, count: cols), count: rows)
        let dirs = [(1, 0), (-1, 0), (0, 1), (0, -1)]
        var shapes = Set<String>()

        func dfs(_ r: Int, _ c: Int) -> [(Int, Int)] {
            var cells = [(Int, Int)]()
            var stack = [(r, c)]
            visited[r][c] = true
            while let (cr, cc) = stack.popLast() {
                cells.append((cr, cc))
                for (dr, dc) in dirs {
                    let nr = cr + dr
                    let nc = cc + dc
                    if nr >= 0 && nr < rows && nc >= 0 && nc < cols && grid[nr][nc] == 1 && !visited[nr][nc] {
                        visited[nr][nc] = true
                        stack.append((nr, nc))
                    }
                }
            }
            return cells
        }

        func canonical(_ cells: [(Int, Int)]) -> String {
            var best: String? = nil
            for t in 0..<8 {
                var minX = Int.max
                var minY = Int.max
                var pts = [(Int, Int)]()
                pts.reserveCapacity(cells.count)
                for (x, y) in cells {
                    let nx = t < 4 ? (t < 2 ? x : -x) : (t < 6 ? y : -y)
                    let ny = t < 4 ? (t % 2 == 0 ? y : -y) : (t % 2 == 0 ? x : -x)
                    pts.append((nx, ny))
                    if nx < minX { minX = nx }
                    if ny < minY { minY = ny }
                }
                for i in 0..<pts.count {
                    pts[i] = (pts[i].0 - minX, pts[i].1 - minY)
                }
                pts.sort { $0.0 != $1.0 ? $0.0 < $1.0 : $0.1 < $1.1 }
                let cand = pts.map { "\($0.0):\($0.1)" }.joined(separator: ",")
                if best == nil || cand < best! {
                    best = cand
                }
            }
            return best!
        }

        for r in 0..<rows {
            for c in 0..<cols {
                if grid[r][c] == 1 && !visited[r][c] {
                    let cells = dfs(r, c)
                    shapes.insert(canonical(cells))
                }
            }
        }

        return shapes.count
    }
}
```

```rust
impl Solution {
    pub fn num_distinct_islands2(grid: Vec<Vec<i32>>) -> i32 {
        use std::collections::HashSet;

        let rows = grid.len();
        let cols = grid[0].len();
        let mut visited = vec![vec![false; cols]; rows];
        let mut shapes = HashSet::new();
        let dirs: [(isize, isize); 4] = [(1, 0), (-1, 0), (0, 1), (0, -1)];

        for r in 0..rows {
            for c in 0..cols {
                if grid[r][c] == 1 && !visited[r][c] {
                    let mut cells = Vec::new();
                    let mut stack = vec![(r, c)];
                    visited[r][c] = true;

                    while let Some((cr, cc)) = stack.pop() {
                        cells.push((cr as i32, cc as i32));
                        for &(dr, dc) in &dirs {
                            let nr = cr as isize + dr;
                            let nc = cc as isize + dc;
                            if nr >= 0 && nr < rows as isize && nc >= 0 && nc < cols as isize {
                                let (nr, nc) = (nr as usize, nc as usize);
                                if grid[nr][nc] == 1 && !visited[nr][nc] {
                                    visited[nr][nc] = true;
                                    stack.push((nr, nc));
                                }
                            }
                        }
                    }

                    let mut best: Option<Vec<(i32, i32)>> = None;
                    for t in 0..8 {
                        let mut pts: Vec<(i32, i32)> = cells
                            .iter()
                            .map(|&(x, y)| {
                                let nx = if t < 4 {
                                    if t < 2 { x } else { -x }
                                } else if t < 6 {
                                    y
                                } else {
                                    -y
                                };
                                let ny = if t < 4 {
                                    if t % 2 == 0 { y } else { -y }
                                } else if t % 2 == 0 {
                                    x
                                } else {
                                    -x
                                };
                                (nx, ny)
                            })
                            .collect();
                        let min_x = pts.iter().map(|p| p.0).min().unwrap();
                        let min_y = pts.iter().map(|p| p.1).min().unwrap();
                        for p in &mut pts {
                            p.0 -= min_x;
                            p.1 -= min_y;
                        }
                        pts.sort_unstable();
                        if best.as_ref().map_or(true, |b| pts < *b) {
                            best = Some(pts);
                        }
                    }

                    shapes.insert(best.unwrap());
                }
            }
        }

        shapes.len() as i32
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[][]} grid
     * @return {number}
     */
    numDistinctIslands2(grid: number[][]): number {
        const rows = grid.length;
        const cols = grid[0].length;
        const visited: Uint8Array[] = Array.from(
            { length: rows },
            () => new Uint8Array(cols),
        );
        const dirs: [number, number][] = [
            [1, 0],
            [-1, 0],
            [0, 1],
            [0, -1],
        ];
        const shapes = new Set<string>();

        const dfs = (r: number, c: number): [number, number][] => {
            const cells: [number, number][] = [];
            const stack: [number, number][] = [[r, c]];
            visited[r][c] = 1;
            while (stack.length > 0) {
                const [cr, cc] = stack.pop()!;
                cells.push([cr, cc]);
                for (const [dr, dc] of dirs) {
                    const nr = cr + dr;
                    const nc = cc + dc;
                    if (
                        nr >= 0 &&
                        nr < rows &&
                        nc >= 0 &&
                        nc < cols &&
                        grid[nr][nc] === 1 &&
                        !visited[nr][nc]
                    ) {
                        visited[nr][nc] = 1;
                        stack.push([nr, nc]);
                    }
                }
            }
            return cells;
        };

        const canonical = (cells: [number, number][]): string => {
            let best: string | null = null;
            for (let t = 0; t < 8; t++) {
                let minX = Infinity;
                let minY = Infinity;
                const pts: [number, number][] = new Array(cells.length);
                for (let i = 0; i < cells.length; i++) {
                    const [x, y] = cells[i];
                    const nx = t < 4 ? (t < 2 ? x : -x) : t < 6 ? y : -y;
                    const ny =
                        t < 4
                            ? t % 2 === 0
                                ? y
                                : -y
                            : t % 2 === 0
                              ? x
                              : -x;
                    pts[i] = [nx, ny];
                    if (nx < minX) minX = nx;
                    if (ny < minY) minY = ny;
                }
                for (let i = 0; i < pts.length; i++) {
                    pts[i][0] -= minX;
                    pts[i][1] -= minY;
                }
                pts.sort((a, b) => (a[0] !== b[0] ? a[0] - b[0] : a[1] - b[1]));
                const cand = pts.map((p) => `${p[0]}:${p[1]}`).join(',');
                if (best === null || cand < best) {
                    best = cand;
                }
            }
            return best!;
        };

        for (let r = 0; r < rows; r++) {
            for (let c = 0; c < cols; c++) {
                if (grid[r][c] === 1 && !visited[r][c]) {
                    const cells = dfs(r, c);
                    shapes.add(canonical(cells));
                }
            }
        }

        return shapes.size;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(m \cdot n \log(m \cdot n))$
- Space complexity: $O(m \cdot n)$

> Where $m$ and $n$ are the number of rows and columns in `grid`. Each land cell belongs to exactly one island, and sorting an island of size $k$ across 8 transformations takes $O(k \log k)$, summing to at most $O(m \cdot n \log(m \cdot n))$ across the entire grid.

---

## 2. Breadth-First Search (BFS) + Compact 1D Encoding

### Intuition

Instead of allocating and sorting 2D coordinate pairs for every transformation, we can pack each normalized coordinate `(dx, dy)` into a single integer `dx * lift + dy` where `lift = rows + cols`. Because both `dx` and `dy` are strictly less than `max(rows, cols) < lift` even after a $90^\circ$ rotation, this 1D encoding is collision-free and preserves lexicographical order.

Exploring each island with BFS collects flattened cell indices `r * cols + c`, and canonicalization only sorts primitive integer arrays before selecting the lexicographically smallest serialized signature.

### Algorithm

1. Let `rows = grid.length`, `cols = grid[0].length`, and `lift = rows + cols`. Initialize `visited` and an empty set `shapes`.
2. For each unvisited land cell `(r, c)`, run BFS to collect all cells of the island as flattened integers `r * cols + c`.
3. For each of the 8 dihedral transformations:
   - Unpack `x = z / cols` and `y = z % cols`, compute transformed coordinates `(nx, ny)`, and track `minX` and `minY`.
   - Encode every normalized cell as `(nx - minX) * lift + (ny - minY)` into a primitive integer array `encoded`.
   - Sort `encoded`, serialize it into a comma-separated string, and keep the lexicographically smallest string across all 8 transformations.
4. Insert the canonical string into `shapes` and return `shapes.size`.

::tabs-start

```python
class Solution:
    def numDistinctIslands2(self, grid: List[List[int]]) -> int:
        rows, cols = len(grid), len(grid[0])
        lift = rows + cols
        visited = [[False] * cols for _ in range(rows)]
        shapes = set()

        def bfs(r: int, c: int) -> List[int]:
            cells = []
            queue = deque([(r, c)])
            visited[r][c] = True
            while queue:
                cr, cc = queue.popleft()
                cells.append(cr * cols + cc)
                for dr, dc in ((1, 0), (-1, 0), (0, 1), (0, -1)):
                    nr, nc = cr + dr, cc + dc
                    if 0 <= nr < rows and 0 <= nc < cols and grid[nr][nc] == 1 and not visited[nr][nc]:
                        visited[nr][nc] = True
                        queue.append((nr, nc))
            return cells

        def canonical(cells: List[int]) -> tuple:
            best = None
            for t in range(8):
                xs, ys = [], []
                for z in cells:
                    x, y = divmod(z, cols)
                    nx = (x if t < 2 else -x) if t < 4 else (y if t < 6 else -y)
                    ny = (y if t % 2 == 0 else -y) if t < 4 else (x if t % 2 == 0 else -x)
                    xs.append(nx)
                    ys.append(ny)
                min_x, min_y = min(xs), min(ys)
                encoded = tuple(sorted((x - min_x) * lift + (y - min_y) for x, y in zip(xs, ys)))
                if best is None or encoded < best:
                    best = encoded
            return best

        for r in range(rows):
            for c in range(cols):
                if grid[r][c] == 1 and not visited[r][c]:
                    shapes.add(canonical(bfs(r, c)))

        return len(shapes)
```

```java
class Solution {
    public int numDistinctIslands2(int[][] grid) {
        int rows = grid.length, cols = grid[0].length;
        int lift = rows + cols;
        boolean[][] visited = new boolean[rows][cols];
        Set<String> shapes = new HashSet<>();

        for (int r = 0; r < rows; r++) {
            for (int c = 0; c < cols; c++) {
                if (grid[r][c] == 1 && !visited[r][c]) {
                    List<Integer> cells = bfs(grid, visited, r, c);
                    shapes.add(canonical(cells, cols, lift));
                }
            }
        }

        return shapes.size();
    }

    private List<Integer> bfs(int[][] grid, boolean[][] visited, int r, int c) {
        int rows = grid.length, cols = grid[0].length;
        List<Integer> cells = new ArrayList<>();
        Queue<int[]> queue = new ArrayDeque<>();
        queue.offer(new int[]{r, c});
        visited[r][c] = true;
        int[][] dirs = {{1, 0}, {-1, 0}, {0, 1}, {0, -1}};

        while (!queue.isEmpty()) {
            int[] curr = queue.poll();
            cells.add(curr[0] * cols + curr[1]);
            for (int[] d : dirs) {
                int nr = curr[0] + d[0], nc = curr[1] + d[1];
                if (nr >= 0 && nr < rows && nc >= 0 && nc < cols
                        && grid[nr][nc] == 1 && !visited[nr][nc]) {
                    visited[nr][nc] = true;
                    queue.offer(new int[]{nr, nc});
                }
            }
        }

        return cells;
    }

    private String canonical(List<Integer> cells, int cols, int lift) {
        int n = cells.size();
        int[] xs = new int[n];
        int[] ys = new int[n];
        int[] encoded = new int[n];
        String best = null;

        for (int t = 0; t < 8; t++) {
            int minX = Integer.MAX_VALUE, minY = Integer.MAX_VALUE;
            for (int i = 0; i < n; i++) {
                int z = cells.get(i);
                int x = z / cols, y = z % cols;
                int nx = (t < 4) ? ((t < 2) ? x : -x) : ((t < 6) ? y : -y);
                int ny = (t < 4) ? ((t % 2 == 0) ? y : -y) : ((t % 2 == 0) ? x : -x);
                xs[i] = nx;
                ys[i] = ny;
                minX = Math.min(minX, nx);
                minY = Math.min(minY, ny);
            }
            for (int i = 0; i < n; i++) {
                encoded[i] = (xs[i] - minX) * lift + (ys[i] - minY);
            }
            Arrays.sort(encoded);
            String cand = Arrays.toString(encoded);
            if (best == null || cand.compareTo(best) < 0) {
                best = cand;
            }
        }

        return best;
    }
}
```

```cpp
class Solution {
public:
    int numDistinctIslands2(vector<vector<int>>& grid) {
        int rows = grid.size(), cols = grid[0].size();
        int lift = rows + cols;
        vector<vector<bool>> visited(rows, vector<bool>(cols, false));
        unordered_set<string> shapes;

        for (int r = 0; r < rows; r++) {
            for (int c = 0; c < cols; c++) {
                if (grid[r][c] == 1 && !visited[r][c]) {
                    vector<int> cells = bfs(grid, visited, r, c);
                    shapes.insert(canonical(cells, cols, lift));
                }
            }
        }

        return shapes.size();
    }

private:
    vector<int> bfs(const vector<vector<int>>& grid, vector<vector<bool>>& visited, int r, int c) {
        int rows = grid.size(), cols = grid[0].size();
        vector<int> cells;
        queue<pair<int, int>> q;
        q.push({r, c});
        visited[r][c] = true;
        const int dirs[4][2] = {{1, 0}, {-1, 0}, {0, 1}, {0, -1}};

        while (!q.empty()) {
            auto [cr, cc] = q.front();
            q.pop();
            cells.push_back(cr * cols + cc);
            for (const auto& d : dirs) {
                int nr = cr + d[0], nc = cc + d[1];
                if (nr >= 0 && nr < rows && nc >= 0 && nc < cols
                        && grid[nr][nc] == 1 && !visited[nr][nc]) {
                    visited[nr][nc] = true;
                    q.push({nr, nc});
                }
            }
        }

        return cells;
    }

    string canonical(const vector<int>& cells, int cols, int lift) {
        int n = cells.size();
        vector<int> xs(n), ys(n), encoded(n);
        string best;

        for (int t = 0; t < 8; t++) {
            int minX = INT_MAX, minY = INT_MAX;
            for (int i = 0; i < n; i++) {
                int x = cells[i] / cols, y = cells[i] % cols;
                int nx = (t < 4) ? ((t < 2) ? x : -x) : ((t < 6) ? y : -y);
                int ny = (t < 4) ? ((t % 2 == 0) ? y : -y) : ((t % 2 == 0) ? x : -x);
                xs[i] = nx;
                ys[i] = ny;
                minX = min(minX, nx);
                minY = min(minY, ny);
            }
            for (int i = 0; i < n; i++) {
                encoded[i] = (xs[i] - minX) * lift + (ys[i] - minY);
            }
            sort(encoded.begin(), encoded.end());
            string cand;
            for (int v : encoded) {
                cand += to_string(v) + ",";
            }
            if (best.empty() || cand < best) {
                best = move(cand);
            }
        }

        return best;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[][]} grid
     * @return {number}
     */
    numDistinctIslands2(grid) {
        const rows = grid.length;
        const cols = grid[0].length;
        const lift = rows + cols;
        const visited = Array.from({ length: rows }, () => new Uint8Array(cols));
        const dirs = [
            [1, 0],
            [-1, 0],
            [0, 1],
            [0, -1],
        ];
        const shapes = new Set();

        const bfs = (r, c) => {
            const cells = [];
            const queue = [[r, c]];
            visited[r][c] = 1;
            let head = 0;
            while (head < queue.length) {
                const [cr, cc] = queue[head++];
                cells.push(cr * cols + cc);
                for (const [dr, dc] of dirs) {
                    const nr = cr + dr;
                    const nc = cc + dc;
                    if (
                        nr >= 0 &&
                        nr < rows &&
                        nc >= 0 &&
                        nc < cols &&
                        grid[nr][nc] === 1 &&
                        !visited[nr][nc]
                    ) {
                        visited[nr][nc] = 1;
                        queue.push([nr, nc]);
                    }
                }
            }
            return cells;
        };

        const canonical = (cells) => {
            const n = cells.length;
            const xs = new Int32Array(n);
            const ys = new Int32Array(n);
            const encoded = new Int32Array(n);
            let best = null;

            for (let t = 0; t < 8; t++) {
                let minX = Infinity;
                let minY = Infinity;
                for (let i = 0; i < n; i++) {
                    const x = Math.floor(cells[i] / cols);
                    const y = cells[i] % cols;
                    const nx = t < 4 ? (t < 2 ? x : -x) : t < 6 ? y : -y;
                    const ny =
                        t < 4
                            ? t % 2 === 0
                                ? y
                                : -y
                            : t % 2 === 0
                              ? x
                              : -x;
                    xs[i] = nx;
                    ys[i] = ny;
                    if (nx < minX) minX = nx;
                    if (ny < minY) minY = ny;
                }
                for (let i = 0; i < n; i++) {
                    encoded[i] = (xs[i] - minX) * lift + (ys[i] - minY);
                }
                encoded.sort();
                const cand = encoded.join(',');
                if (best === null || cand < best) {
                    best = cand;
                }
            }
            return best;
        };

        for (let r = 0; r < rows; r++) {
            for (let c = 0; c < cols; c++) {
                if (grid[r][c] === 1 && !visited[r][c]) {
                    shapes.add(canonical(bfs(r, c)));
                }
            }
        }

        return shapes.size;
    }
}
```

```csharp
public class Solution {
    public int NumDistinctIslands2(int[][] grid) {
        int rows = grid.Length, cols = grid[0].Length;
        int lift = rows + cols;
        var visited = new bool[rows, cols];
        var shapes = new HashSet<string>();

        for (int r = 0; r < rows; r++) {
            for (int c = 0; c < cols; c++) {
                if (grid[r][c] == 1 && !visited[r, c]) {
                    var cells = Bfs(grid, visited, r, c);
                    shapes.Add(Canonical(cells, cols, lift));
                }
            }
        }

        return shapes.Count;
    }

    private List<int> Bfs(int[][] grid, bool[,] visited, int r, int c) {
        int rows = grid.Length, cols = grid[0].Length;
        var cells = new List<int>();
        var queue = new Queue<(int r, int c)>();
        queue.Enqueue((r, c));
        visited[r, c] = true;
        int[][] dirs = new int[][] {
            new int[] { 1, 0 }, new int[] { -1, 0 },
            new int[] { 0, 1 }, new int[] { 0, -1 }
        };

        while (queue.Count > 0) {
            var (cr, cc) = queue.Dequeue();
            cells.Add(cr * cols + cc);
            foreach (var d in dirs) {
                int nr = cr + d[0], nc = cc + d[1];
                if (nr >= 0 && nr < rows && nc >= 0 && nc < cols
                        && grid[nr][nc] == 1 && !visited[nr, nc]) {
                    visited[nr, nc] = true;
                    queue.Enqueue((nr, nc));
                }
            }
        }

        return cells;
    }

    private string Canonical(List<int> cells, int cols, int lift) {
        int n = cells.Count;
        var xs = new int[n];
        var ys = new int[n];
        var encoded = new int[n];
        string best = null;

        for (int t = 0; t < 8; t++) {
            int minX = int.MaxValue, minY = int.MaxValue;
            for (int i = 0; i < n; i++) {
                int x = cells[i] / cols, y = cells[i] % cols;
                int nx = (t < 4) ? ((t < 2) ? x : -x) : ((t < 6) ? y : -y);
                int ny = (t < 4) ? ((t % 2 == 0) ? y : -y) : ((t % 2 == 0) ? x : -x);
                xs[i] = nx;
                ys[i] = ny;
                if (nx < minX) minX = nx;
                if (ny < minY) minY = ny;
            }
            for (int i = 0; i < n; i++) {
                encoded[i] = (xs[i] - minX) * lift + (ys[i] - minY);
            }
            Array.Sort(encoded);
            string cand = string.Join(",", encoded);
            if (best == null || string.CompareOrdinal(cand, best) < 0) {
                best = cand;
            }
        }

        return best;
    }
}
```

```go
func numDistinctIslands2(grid [][]int) int {
    rows, cols := len(grid), len(grid[0])
    lift := rows + cols
    visited := make([][]bool, rows)
    for i := range visited {
        visited[i] = make([]bool, cols)
    }
    dirs := [4][2]int{{1, 0}, {-1, 0}, {0, 1}, {0, -1}}

    bfs := func(r, c int) []int {
        var cells []int
        queue := [][2]int{{r, c}}
        visited[r][c] = true
        for head := 0; head < len(queue); head++ {
            curr := queue[head]
            cells = append(cells, curr[0]*cols+curr[1])
            for _, d := range dirs {
                nr, nc := curr[0]+d[0], curr[1]+d[1]
                if nr >= 0 && nr < rows && nc >= 0 && nc < cols && grid[nr][nc] == 1 && !visited[nr][nc] {
                    visited[nr][nc] = true
                    queue = append(queue, [2]int{nr, nc})
                }
            }
        }
        return cells
    }

    canonical := func(cells []int) string {
        n := len(cells)
        xs := make([]int, n)
        ys := make([]int, n)
        encoded := make([]int, n)
        best := ""

        for t := 0; t < 8; t++ {
            minX, minY := math.MaxInt32, math.MaxInt32
            for i, z := range cells {
                x, y := z/cols, z%cols
                var nx, ny int
                if t < 4 {
                    if t < 2 {
                        nx = x
                    } else {
                        nx = -x
                    }
                    if t%2 == 0 {
                        ny = y
                    } else {
                        ny = -y
                    }
                } else {
                    if t < 6 {
                        nx = y
                    } else {
                        nx = -y
                    }
                    if t%2 == 0 {
                        ny = x
                    } else {
                        ny = -x
                    }
                }
                xs[i], ys[i] = nx, ny
                if nx < minX {
                    minX = nx
                }
                if ny < minY {
                    minY = ny
                }
            }
            for i := 0; i < n; i++ {
                encoded[i] = (xs[i]-minX)*lift + (ys[i] - minY)
            }
            sort.Ints(encoded)
            cand := fmt.Sprintf("%v", encoded)
            if best == "" || cand < best {
                best = cand
            }
        }
        return best
    }

    shapes := make(map[string]bool)
    for r := 0; r < rows; r++ {
        for c := 0; c < cols; c++ {
            if grid[r][c] == 1 && !visited[r][c] {
                shapes[canonical(bfs(r, c))] = true
            }
        }
    }

    return len(shapes)
}
```

```kotlin
class Solution {
    fun numDistinctIslands2(grid: Array<IntArray>): Int {
        val rows = grid.size
        val cols = grid[0].size
        val lift = rows + cols
        val visited = Array(rows) { BooleanArray(cols) }
        val shapes = HashSet<String>()

        for (r in 0 until rows) {
            for (c in 0 until cols) {
                if (grid[r][c] == 1 && !visited[r][c]) {
                    val cells = bfs(grid, visited, r, c)
                    shapes.add(canonical(cells, cols, lift))
                }
            }
        }

        return shapes.size
    }

    private fun bfs(
        grid: Array<IntArray>,
        visited: Array<BooleanArray>,
        r: Int,
        c: Int
    ): List<Int> {
        val rows = grid.size
        val cols = grid[0].size
        val cells = mutableListOf<Int>()
        val queue = ArrayDeque<IntArray>()
        queue.addLast(intArrayOf(r, c))
        visited[r][c] = true
        val dirs = arrayOf(intArrayOf(1, 0), intArrayOf(-1, 0), intArrayOf(0, 1), intArrayOf(0, -1))

        while (queue.isNotEmpty()) {
            val curr = queue.removeFirst()
            cells.add(curr[0] * cols + curr[1])
            for (d in dirs) {
                val nr = curr[0] + d[0]
                val nc = curr[1] + d[1]
                if (nr in 0 until rows && nc in 0 until cols && grid[nr][nc] == 1 && !visited[nr][nc]) {
                    visited[nr][nc] = true
                    queue.addLast(intArrayOf(nr, nc))
                }
            }
        }
        return cells
    }

    private fun canonical(cells: List<Int>, cols: Int, lift: Int): String {
        val n = cells.size
        val xs = IntArray(n)
        val ys = IntArray(n)
        val encoded = IntArray(n)
        var best: String? = null

        for (t in 0 until 8) {
            var minX = Int.MAX_VALUE
            var minY = Int.MAX_VALUE
            for (i in 0 until n) {
                val x = cells[i] / cols
                val y = cells[i] % cols
                val nx = if (t < 4) (if (t < 2) x else -x) else (if (t < 6) y else -y)
                val ny = if (t < 4) (if (t % 2 == 0) y else -y) else (if (t % 2 == 0) x else -x)
                xs[i] = nx
                ys[i] = ny
                if (nx < minX) minX = nx
                if (ny < minY) minY = ny
            }
            for (i in 0 until n) {
                encoded[i] = (xs[i] - minX) * lift + (ys[i] - minY)
            }
            encoded.sort()
            val cand = encoded.joinToString(",")
            if (best == null || cand < best) {
                best = cand
            }
        }

        return best!!
    }
}
```

```swift
class Solution {
    func numDistinctIslands2(_ grid: [[Int]]) -> Int {
        let rows = grid.count
        let cols = grid[0].count
        let lift = rows + cols
        var visited = Array(repeating: Array(repeating: false, count: cols), count: rows)
        let dirs = [(1, 0), (-1, 0), (0, 1), (0, -1)]
        var shapes = Set<String>()

        func bfs(_ r: Int, _ c: Int) -> [Int] {
            var cells = [Int]()
            var queue = [(r, c)]
            visited[r][c] = true
            var head = 0
            while head < queue.count {
                let (cr, cc) = queue[head]
                head += 1
                cells.append(cr * cols + cc)
                for (dr, dc) in dirs {
                    let nr = cr + dr
                    let nc = cc + dc
                    if nr >= 0 && nr < rows && nc >= 0 && nc < cols && grid[nr][nc] == 1 && !visited[nr][nc] {
                        visited[nr][nc] = true
                        queue.append((nr, nc))
                    }
                }
            }
            return cells
        }

        func canonical(_ cells: [Int]) -> String {
            let n = cells.count
            var xs = [Int](repeating: 0, count: n)
            var ys = [Int](repeating: 0, count: n)
            var encoded = [Int](repeating: 0, count: n)
            var best: String? = nil

            for t in 0..<8 {
                var minX = Int.max
                var minY = Int.max
                for i in 0..<n {
                    let x = cells[i] / cols
                    let y = cells[i] % cols
                    let nx = t < 4 ? (t < 2 ? x : -x) : (t < 6 ? y : -y)
                    let ny = t < 4 ? (t % 2 == 0 ? y : -y) : (t % 2 == 0 ? x : -x)
                    xs[i] = nx
                    ys[i] = ny
                    if nx < minX { minX = nx }
                    if ny < minY { minY = ny }
                }
                for i in 0..<n {
                    encoded[i] = (xs[i] - minX) * lift + (ys[i] - minY)
                }
                encoded.sort()
                let cand = encoded.map { String($0) }.joined(separator: ",")
                if best == nil || cand < best! {
                    best = cand
                }
            }
            return best!
        }

        for r in 0..<rows {
            for c in 0..<cols {
                if grid[r][c] == 1 && !visited[r][c] {
                    shapes.insert(canonical(bfs(r, c)))
                }
            }
        }

        return shapes.count
    }
}
```

```rust
impl Solution {
    pub fn num_distinct_islands2(grid: Vec<Vec<i32>>) -> i32 {
        use std::collections::{HashSet, VecDeque};

        let rows = grid.len();
        let cols = grid[0].len();
        let lift = (rows + cols) as i32;
        let mut visited = vec![vec![false; cols]; rows];
        let mut shapes: HashSet<Vec<i32>> = HashSet::new();
        let dirs: [(isize, isize); 4] = [(1, 0), (-1, 0), (0, 1), (0, -1)];

        for r in 0..rows {
            for c in 0..cols {
                if grid[r][c] == 1 && !visited[r][c] {
                    let mut cells = Vec::new();
                    let mut queue = VecDeque::new();
                    queue.push_back((r, c));
                    visited[r][c] = true;

                    while let Some((cr, cc)) = queue.pop_front() {
                        cells.push((cr * cols + cc) as i32);
                        for &(dr, dc) in &dirs {
                            let nr = cr as isize + dr;
                            let nc = cc as isize + dc;
                            if nr >= 0 && nr < rows as isize && nc >= 0 && nc < cols as isize {
                                let (nr, nc) = (nr as usize, nc as usize);
                                if grid[nr][nc] == 1 && !visited[nr][nc] {
                                    visited[nr][nc] = true;
                                    queue.push_back((nr, nc));
                                }
                            }
                        }
                    }

                    let n = cells.len();
                    let mut xs = vec![0i32; n];
                    let mut ys = vec![0i32; n];
                    let mut best: Option<Vec<i32>> = None;

                    for t in 0..8 {
                        let mut min_x = i32::MAX;
                        let mut min_y = i32::MAX;
                        for i in 0..n {
                            let x = cells[i] / cols as i32;
                            let y = cells[i] % cols as i32;
                            let nx = if t < 4 {
                                if t < 2 { x } else { -x }
                            } else if t < 6 {
                                y
                            } else {
                                -y
                            };
                            let ny = if t < 4 {
                                if t % 2 == 0 { y } else { -y }
                            } else if t % 2 == 0 {
                                x
                            } else {
                                -x
                            };
                            xs[i] = nx;
                            ys[i] = ny;
                            min_x = min_x.min(nx);
                            min_y = min_y.min(ny);
                        }
                        let mut encoded = vec![0i32; n];
                        for i in 0..n {
                            encoded[i] = (xs[i] - min_x) * lift + (ys[i] - min_y);
                        }
                        encoded.sort_unstable();
                        if best.as_ref().map_or(true, |b| encoded < *b) {
                            best = Some(encoded);
                        }
                    }

                    shapes.insert(best.unwrap());
                }
            }
        }

        shapes.len() as i32
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[][]} grid
     * @return {number}
     */
    numDistinctIslands2(grid: number[][]): number {
        const rows = grid.length;
        const cols = grid[0].length;
        const lift = rows + cols;
        const visited: Uint8Array[] = Array.from(
            { length: rows },
            () => new Uint8Array(cols),
        );
        const dirs: [number, number][] = [
            [1, 0],
            [-1, 0],
            [0, 1],
            [0, -1],
        ];
        const shapes = new Set<string>();

        const bfs = (r: number, c: number): number[] => {
            const cells: number[] = [];
            const queue: [number, number][] = [[r, c]];
            visited[r][c] = 1;
            let head = 0;
            while (head < queue.length) {
                const [cr, cc] = queue[head++];
                cells.push(cr * cols + cc);
                for (const [dr, dc] of dirs) {
                    const nr = cr + dr;
                    const nc = cc + dc;
                    if (
                        nr >= 0 &&
                        nr < rows &&
                        nc >= 0 &&
                        nc < cols &&
                        grid[nr][nc] === 1 &&
                        !visited[nr][nc]
                    ) {
                        visited[nr][nc] = 1;
                        queue.push([nr, nc]);
                    }
                }
            }
            return cells;
        };

        const canonical = (cells: number[]): string => {
            const n = cells.length;
            const xs = new Int32Array(n);
            const ys = new Int32Array(n);
            const encoded = new Int32Array(n);
            let best: string | null = null;

            for (let t = 0; t < 8; t++) {
                let minX = Infinity;
                let minY = Infinity;
                for (let i = 0; i < n; i++) {
                    const x = Math.floor(cells[i] / cols);
                    const y = cells[i] % cols;
                    const nx = t < 4 ? (t < 2 ? x : -x) : t < 6 ? y : -y;
                    const ny =
                        t < 4
                            ? t % 2 === 0
                                ? y
                                : -y
                            : t % 2 === 0
                              ? x
                              : -x;
                    xs[i] = nx;
                    ys[i] = ny;
                    if (nx < minX) minX = nx;
                    if (ny < minY) minY = ny;
                }
                for (let i = 0; i < n; i++) {
                    encoded[i] = (xs[i] - minX) * lift + (ys[i] - minY);
                }
                encoded.sort();
                const cand = encoded.join(',');
                if (best === null || cand < best) {
                    best = cand;
                }
            }
            return best!;
        };

        for (let r = 0; r < rows; r++) {
            for (let c = 0; c < cols; c++) {
                if (grid[r][c] === 1 && !visited[r][c]) {
                    shapes.add(canonical(bfs(r, c)));
                }
            }
        }

        return shapes.size;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(m \cdot n \log(m \cdot n))$
- Space complexity: $O(m \cdot n)$

> Where $m$ and $n$ are the dimensions of `grid`. Each cell is visited once during BFS, and sorting the encoded 1D arrays across all islands sums to $O(m \cdot n \log(m \cdot n))$.

---

## Common Pitfalls

### Generating Only 4 Rotations Instead of All 8 Symmetries

Rotating a shape by $0^\circ, 90^\circ, 180^\circ, 270^\circ$ covers only 4 orientations and misses reflections (such as an S-shape versus a Z-shape). You must generate all 8 symmetries of the dihedral group $D_4$: both `(x, y)` and `(y, x)` combined with all 4 sign choices `(±, ±)`.

### Using `cols` Instead of `rows + cols` for 1D Coordinate Encoding

After a $90^\circ$ rotation, the old row span becomes the new column span, so a rotated y-coordinate can be as large as `rows - 1`. If `rows > cols`, encoding with `dx * cols + dy` causes collisions between distinct coordinates; always use a stride of at least `max(rows, cols)` (such as `rows + cols`).

### Forgetting to Sort Coordinates After Each Transformation

DFS or BFS discovers cells in an order that depends on the island's original orientation, not the transformed orientation. If you skip sorting the normalized points for each of the 8 transformations, two identical shapes rotated differently will serialize in different orders and be counted as distinct.
