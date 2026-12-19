## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Binary Search** - Searching for the boundary of a monotonic yes/no condition over the answer range
- **Breadth First Search (BFS)** - Checking whether a path exists between two sides of a grid
- **Union-Find (Disjoint Set Union)** - Merging cells into groups and checking whether two groups are connected
- **Grid Traversal** - Visiting the four neighbors of a cell while staying inside the bounds

---

## 1. Binary Search + Breadth First Search

### Intuition

Cells only ever turn from land into water, never back. So if you can cross on day `d`, you could also cross on every earlier day, because earlier days have fewer water cells. That means "can I cross on day `d`?" is true for a prefix of days and false afterward, and we are looking for the last `true`. This is exactly the shape binary search needs.

To check a single day `d`, we mark the first `d` cells of `cells` as water and run a BFS. We start from every land cell in the top row, move through land cells in the four directions, and report success as soon as we reach any cell in the bottom row.

Day `0` has no water, so crossing is always possible there. Day `row * col` has only water, so crossing is impossible there.

### Algorithm

1. Define `canCross(day)`:
    - Build a `row x col` grid where the first `day` cells of `cells` are water.
    - Push every land cell of the top row into a queue and mark it visited.
    - Pop cells from the queue. If a cell is in the last row, return `true`. Otherwise push each unvisited land neighbor.
    - If the queue empties, return `false`.
2. Set `l = 0` and `r = row * col`.
3. While `l < r`:
    - Let `m = (l + r + 1) / 2`.
    - If `canCross(m)`, set `l = m`. Otherwise set `r = m - 1`.
4. Return `l`.

::tabs-start

```python
class Solution:
    def latestDayToCross(self, row: int, col: int, cells: List[List[int]]) -> int:
        dirs = [(1, 0), (-1, 0), (0, 1), (0, -1)]

        def can_cross(day):
            blocked = [[False] * col for _ in range(row)]
            for r, c in cells[:day]:
                blocked[r - 1][c - 1] = True

            q = deque()
            for c in range(col):
                if not blocked[0][c]:
                    blocked[0][c] = True
                    q.append((0, c))

            while q:
                r, c = q.popleft()
                if r == row - 1:
                    return True
                for dr, dc in dirs:
                    nr, nc = r + dr, c + dc
                    if 0 <= nr < row and 0 <= nc < col and not blocked[nr][nc]:
                        blocked[nr][nc] = True
                        q.append((nr, nc))
            return False

        l, r = 0, row * col
        while l < r:
            m = (l + r + 1) // 2
            if can_cross(m):
                l = m
            else:
                r = m - 1
        return l
```

```java
public class Solution {
    private static final int[][] DIRS = {{1, 0}, {-1, 0}, {0, 1}, {0, -1}};

    public int latestDayToCross(int row, int col, int[][] cells) {
        int l = 0, r = row * col;
        while (l < r) {
            int m = (l + r + 1) / 2;
            if (canCross(row, col, cells, m)) {
                l = m;
            } else {
                r = m - 1;
            }
        }
        return l;
    }

    private boolean canCross(int row, int col, int[][] cells, int day) {
        boolean[][] blocked = new boolean[row][col];
        for (int i = 0; i < day; i++) {
            blocked[cells[i][0] - 1][cells[i][1] - 1] = true;
        }

        Queue<int[]> q = new LinkedList<>();
        for (int c = 0; c < col; c++) {
            if (!blocked[0][c]) {
                blocked[0][c] = true;
                q.offer(new int[]{0, c});
            }
        }

        while (!q.isEmpty()) {
            int[] cur = q.poll();
            if (cur[0] == row - 1) {
                return true;
            }
            for (int[] d : DIRS) {
                int nr = cur[0] + d[0], nc = cur[1] + d[1];
                if (nr >= 0 && nr < row && nc >= 0 && nc < col && !blocked[nr][nc]) {
                    blocked[nr][nc] = true;
                    q.offer(new int[]{nr, nc});
                }
            }
        }
        return false;
    }
}
```

```cpp
class Solution {
public:
    int latestDayToCross(int row, int col, vector<vector<int>>& cells) {
        int l = 0, r = row * col;
        while (l < r) {
            int m = (l + r + 1) / 2;
            if (canCross(row, col, cells, m)) {
                l = m;
            } else {
                r = m - 1;
            }
        }
        return l;
    }

private:
    bool canCross(int row, int col, vector<vector<int>>& cells, int day) {
        vector<vector<bool>> blocked(row, vector<bool>(col, false));
        for (int i = 0; i < day; i++) {
            blocked[cells[i][0] - 1][cells[i][1] - 1] = true;
        }

        queue<pair<int, int>> q;
        for (int c = 0; c < col; c++) {
            if (!blocked[0][c]) {
                blocked[0][c] = true;
                q.push({0, c});
            }
        }

        int dirs[4][2] = {{1, 0}, {-1, 0}, {0, 1}, {0, -1}};
        while (!q.empty()) {
            auto [cr, cc] = q.front();
            q.pop();
            if (cr == row - 1) {
                return true;
            }
            for (auto& d : dirs) {
                int nr = cr + d[0], nc = cc + d[1];
                if (nr >= 0 && nr < row && nc >= 0 && nc < col && !blocked[nr][nc]) {
                    blocked[nr][nc] = true;
                    q.push({nr, nc});
                }
            }
        }
        return false;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number} row
     * @param {number} col
     * @param {number[][]} cells
     * @return {number}
     */
    latestDayToCross(row, col, cells) {
        const dirs = [[1, 0], [-1, 0], [0, 1], [0, -1]];

        const canCross = (day) => {
            const blocked = Array.from({ length: row }, () => new Array(col).fill(false));
            for (let i = 0; i < day; i++) {
                blocked[cells[i][0] - 1][cells[i][1] - 1] = true;
            }

            const q = [];
            for (let c = 0; c < col; c++) {
                if (!blocked[0][c]) {
                    blocked[0][c] = true;
                    q.push([0, c]);
                }
            }

            for (let head = 0; head < q.length; head++) {
                const [cr, cc] = q[head];
                if (cr === row - 1) {
                    return true;
                }
                for (const [dr, dc] of dirs) {
                    const nr = cr + dr, nc = cc + dc;
                    if (nr >= 0 && nr < row && nc >= 0 && nc < col && !blocked[nr][nc]) {
                        blocked[nr][nc] = true;
                        q.push([nr, nc]);
                    }
                }
            }
            return false;
        };

        let l = 0, r = row * col;
        while (l < r) {
            const m = Math.floor((l + r + 1) / 2);
            if (canCross(m)) {
                l = m;
            } else {
                r = m - 1;
            }
        }
        return l;
    }
}
```

```csharp
public class Solution {
    private static readonly int[][] Dirs = {
        new int[]{1, 0}, new int[]{-1, 0}, new int[]{0, 1}, new int[]{0, -1}
    };

    public int LatestDayToCross(int row, int col, int[][] cells) {
        int l = 0, r = row * col;
        while (l < r) {
            int m = (l + r + 1) / 2;
            if (CanCross(row, col, cells, m)) {
                l = m;
            } else {
                r = m - 1;
            }
        }
        return l;
    }

    private bool CanCross(int row, int col, int[][] cells, int day) {
        bool[,] blocked = new bool[row, col];
        for (int i = 0; i < day; i++) {
            blocked[cells[i][0] - 1, cells[i][1] - 1] = true;
        }

        Queue<(int, int)> q = new Queue<(int, int)>();
        for (int c = 0; c < col; c++) {
            if (!blocked[0, c]) {
                blocked[0, c] = true;
                q.Enqueue((0, c));
            }
        }

        while (q.Count > 0) {
            var (cr, cc) = q.Dequeue();
            if (cr == row - 1) {
                return true;
            }
            foreach (var d in Dirs) {
                int nr = cr + d[0], nc = cc + d[1];
                if (nr >= 0 && nr < row && nc >= 0 && nc < col && !blocked[nr, nc]) {
                    blocked[nr, nc] = true;
                    q.Enqueue((nr, nc));
                }
            }
        }
        return false;
    }
}
```

```go
func latestDayToCross(row int, col int, cells [][]int) int {
    dirs := [][2]int{{1, 0}, {-1, 0}, {0, 1}, {0, -1}}

    canCross := func(day int) bool {
        blocked := make([][]bool, row)
        for i := range blocked {
            blocked[i] = make([]bool, col)
        }
        for i := 0; i < day; i++ {
            blocked[cells[i][0]-1][cells[i][1]-1] = true
        }

        q := [][2]int{}
        for c := 0; c < col; c++ {
            if !blocked[0][c] {
                blocked[0][c] = true
                q = append(q, [2]int{0, c})
            }
        }

        for head := 0; head < len(q); head++ {
            cr, cc := q[head][0], q[head][1]
            if cr == row-1 {
                return true
            }
            for _, d := range dirs {
                nr, nc := cr+d[0], cc+d[1]
                if nr >= 0 && nr < row && nc >= 0 && nc < col && !blocked[nr][nc] {
                    blocked[nr][nc] = true
                    q = append(q, [2]int{nr, nc})
                }
            }
        }
        return false
    }

    l, r := 0, row*col
    for l < r {
        m := (l + r + 1) / 2
        if canCross(m) {
            l = m
        } else {
            r = m - 1
        }
    }
    return l
}
```

```kotlin
class Solution {
    fun latestDayToCross(row: Int, col: Int, cells: Array<IntArray>): Int {
        val dirs = arrayOf(intArrayOf(1, 0), intArrayOf(-1, 0), intArrayOf(0, 1), intArrayOf(0, -1))

        fun canCross(day: Int): Boolean {
            val blocked = Array(row) { BooleanArray(col) }
            for (i in 0 until day) {
                blocked[cells[i][0] - 1][cells[i][1] - 1] = true
            }

            val q = ArrayDeque<IntArray>()
            for (c in 0 until col) {
                if (!blocked[0][c]) {
                    blocked[0][c] = true
                    q.addLast(intArrayOf(0, c))
                }
            }

            while (q.isNotEmpty()) {
                val cur = q.removeFirst()
                if (cur[0] == row - 1) {
                    return true
                }
                for (d in dirs) {
                    val nr = cur[0] + d[0]
                    val nc = cur[1] + d[1]
                    if (nr in 0 until row && nc in 0 until col && !blocked[nr][nc]) {
                        blocked[nr][nc] = true
                        q.addLast(intArrayOf(nr, nc))
                    }
                }
            }
            return false
        }

        var l = 0
        var r = row * col
        while (l < r) {
            val m = (l + r + 1) / 2
            if (canCross(m)) {
                l = m
            } else {
                r = m - 1
            }
        }
        return l
    }
}
```

```swift
class Solution {
    func latestDayToCross(_ row: Int, _ col: Int, _ cells: [[Int]]) -> Int {
        let dirs = [(1, 0), (-1, 0), (0, 1), (0, -1)]

        func canCross(_ day: Int) -> Bool {
            var blocked = Array(repeating: Array(repeating: false, count: col), count: row)
            for i in 0..<day {
                blocked[cells[i][0] - 1][cells[i][1] - 1] = true
            }

            var q = [(Int, Int)]()
            for c in 0..<col {
                if !blocked[0][c] {
                    blocked[0][c] = true
                    q.append((0, c))
                }
            }

            var head = 0
            while head < q.count {
                let (cr, cc) = q[head]
                head += 1
                if cr == row - 1 {
                    return true
                }
                for (dr, dc) in dirs {
                    let nr = cr + dr
                    let nc = cc + dc
                    if nr >= 0 && nr < row && nc >= 0 && nc < col && !blocked[nr][nc] {
                        blocked[nr][nc] = true
                        q.append((nr, nc))
                    }
                }
            }
            return false
        }

        var l = 0
        var r = row * col
        while l < r {
            let m = (l + r + 1) / 2
            if canCross(m) {
                l = m
            } else {
                r = m - 1
            }
        }
        return l
    }
}
```

```rust
impl Solution {
    pub fn latest_day_to_cross(row: i32, col: i32, cells: Vec<Vec<i32>>) -> i32 {
        fn can_cross(row: usize, col: usize, cells: &Vec<Vec<i32>>, day: usize) -> bool {
            let mut blocked = vec![vec![false; col]; row];
            for i in 0..day {
                blocked[(cells[i][0] - 1) as usize][(cells[i][1] - 1) as usize] = true;
            }

            let mut q = std::collections::VecDeque::new();
            for c in 0..col {
                if !blocked[0][c] {
                    blocked[0][c] = true;
                    q.push_back((0usize, c));
                }
            }

            let dirs: [(i32, i32); 4] = [(1, 0), (-1, 0), (0, 1), (0, -1)];
            while let Some((cr, cc)) = q.pop_front() {
                if cr == row - 1 {
                    return true;
                }
                for (dr, dc) in dirs.iter() {
                    let nr = cr as i32 + dr;
                    let nc = cc as i32 + dc;
                    if nr >= 0 && nr < row as i32 && nc >= 0 && nc < col as i32 {
                        let (nr, nc) = (nr as usize, nc as usize);
                        if !blocked[nr][nc] {
                            blocked[nr][nc] = true;
                            q.push_back((nr, nc));
                        }
                    }
                }
            }
            false
        }

        let (row, col) = (row as usize, col as usize);
        let (mut l, mut r) = (0usize, row * col);
        while l < r {
            let m = (l + r + 1) / 2;
            if can_cross(row, col, &cells, m) {
                l = m;
            } else {
                r = m - 1;
            }
        }
        l as i32
    }
}
```

```typescript
class Solution {
    /**
     * @param {number} row
     * @param {number} col
     * @param {number[][]} cells
     * @return {number}
     */
    latestDayToCross(row: number, col: number, cells: number[][]): number {
        const dirs = [[1, 0], [-1, 0], [0, 1], [0, -1]];

        const canCross = (day: number): boolean => {
            const blocked: boolean[][] = Array.from({ length: row }, () => new Array(col).fill(false));
            for (let i = 0; i < day; i++) {
                blocked[cells[i][0] - 1][cells[i][1] - 1] = true;
            }

            const q: number[][] = [];
            for (let c = 0; c < col; c++) {
                if (!blocked[0][c]) {
                    blocked[0][c] = true;
                    q.push([0, c]);
                }
            }

            for (let head = 0; head < q.length; head++) {
                const [cr, cc] = q[head];
                if (cr === row - 1) {
                    return true;
                }
                for (const [dr, dc] of dirs) {
                    const nr = cr + dr, nc = cc + dc;
                    if (nr >= 0 && nr < row && nc >= 0 && nc < col && !blocked[nr][nc]) {
                        blocked[nr][nc] = true;
                        q.push([nr, nc]);
                    }
                }
            }
            return false;
        };

        let l = 0, r = row * col;
        while (l < r) {
            const m = Math.floor((l + r + 1) / 2);
            if (canCross(m)) {
                l = m;
            } else {
                r = m - 1;
            }
        }
        return l;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(R \cdot C \cdot \log(R \cdot C))$
- Space complexity: $O(R \cdot C)$

> Where $R$ is the number of rows (`row`) and $C$ is the number of columns (`col`).

---

## 2. Union-Find in Reverse

### Intuition

Binary search repeats a full BFS for each guess. We can do better by running time **backward**. On the last day every cell is water. Going back one day at a time turns one water cell into land, so the land only grows. Growing connectivity is exactly what Union-Find handles well.

We add two virtual nodes: `top`, connected to every land cell in the first row, and `bottom`, connected to every land cell in the last row. Processing the days in reverse, each time a cell becomes land we union it with `top` or `bottom` if it is in the first or last row, and with each of its four neighbors that is already land. The first time `top` and `bottom` end up in the same set, there is a land path from the top row to the bottom row.

If that happens right after turning `cells[day]` into land, then the land consists of `cells[day..n-1]`, so the water cells are `cells[0..day-1]`. That is the state at the end of day `day`, so `day` is the answer.

### Algorithm

1. Let `n = row * col`. Create a Union-Find over `n + 2` nodes, where `top = n` and `bottom = n + 1`, and a `land` array of size `n` filled with `false`.
2. For `day` from `n - 1` down to `0`:
    - Let `(r, c)` be the 0-indexed position of `cells[day]` and `cell = r * col + c`. Mark it as land.
    - If `r == 0`, union `cell` with `top`. If `r == row - 1`, union `cell` with `bottom`.
    - For each of the four neighbors that is inside the grid and already land, union it with `cell`.
    - If `top` and `bottom` have the same root, return `day`.
3. Return `0`.

::tabs-start

```python
class Solution:
    def latestDayToCross(self, row: int, col: int, cells: List[List[int]]) -> int:
        n = row * col
        top, bottom = n, n + 1
        parent = list(range(n + 2))
        size = [1] * (n + 2)
        land = [False] * n

        def find(x):
            while parent[x] != x:
                parent[x] = parent[parent[x]]
                x = parent[x]
            return x

        def union(a, b):
            ra, rb = find(a), find(b)
            if ra == rb:
                return
            if size[ra] < size[rb]:
                ra, rb = rb, ra
            parent[rb] = ra
            size[ra] += size[rb]

        dirs = [(1, 0), (-1, 0), (0, 1), (0, -1)]
        for day in range(n - 1, -1, -1):
            r, c = cells[day][0] - 1, cells[day][1] - 1
            cell = r * col + c
            land[cell] = True

            if r == 0:
                union(cell, top)
            if r == row - 1:
                union(cell, bottom)
            for dr, dc in dirs:
                nr, nc = r + dr, c + dc
                if 0 <= nr < row and 0 <= nc < col and land[nr * col + nc]:
                    union(cell, nr * col + nc)

            if find(top) == find(bottom):
                return day

        return 0
```

```java
public class Solution {
    private int[] parent;
    private int[] size;

    public int latestDayToCross(int row, int col, int[][] cells) {
        int n = row * col;
        int top = n, bottom = n + 1;
        parent = new int[n + 2];
        size = new int[n + 2];
        for (int i = 0; i < n + 2; i++) {
            parent[i] = i;
            size[i] = 1;
        }
        boolean[] land = new boolean[n];
        int[][] dirs = {{1, 0}, {-1, 0}, {0, 1}, {0, -1}};

        for (int day = n - 1; day >= 0; day--) {
            int r = cells[day][0] - 1, c = cells[day][1] - 1;
            int cell = r * col + c;
            land[cell] = true;

            if (r == 0) {
                union(cell, top);
            }
            if (r == row - 1) {
                union(cell, bottom);
            }
            for (int[] d : dirs) {
                int nr = r + d[0], nc = c + d[1];
                if (nr >= 0 && nr < row && nc >= 0 && nc < col && land[nr * col + nc]) {
                    union(cell, nr * col + nc);
                }
            }

            if (find(top) == find(bottom)) {
                return day;
            }
        }

        return 0;
    }

    private int find(int x) {
        while (parent[x] != x) {
            parent[x] = parent[parent[x]];
            x = parent[x];
        }
        return x;
    }

    private void union(int a, int b) {
        int ra = find(a), rb = find(b);
        if (ra == rb) {
            return;
        }
        if (size[ra] < size[rb]) {
            int t = ra;
            ra = rb;
            rb = t;
        }
        parent[rb] = ra;
        size[ra] += size[rb];
    }
}
```

```cpp
class Solution {
    vector<int> parent, sz;

    int find(int x) {
        while (parent[x] != x) {
            parent[x] = parent[parent[x]];
            x = parent[x];
        }
        return x;
    }

    void unite(int a, int b) {
        int ra = find(a), rb = find(b);
        if (ra == rb) {
            return;
        }
        if (sz[ra] < sz[rb]) {
            swap(ra, rb);
        }
        parent[rb] = ra;
        sz[ra] += sz[rb];
    }

public:
    int latestDayToCross(int row, int col, vector<vector<int>>& cells) {
        int n = row * col;
        int top = n, bottom = n + 1;
        parent.resize(n + 2);
        sz.assign(n + 2, 1);
        for (int i = 0; i < n + 2; i++) {
            parent[i] = i;
        }
        vector<bool> land(n, false);
        int dirs[4][2] = {{1, 0}, {-1, 0}, {0, 1}, {0, -1}};

        for (int day = n - 1; day >= 0; day--) {
            int r = cells[day][0] - 1, c = cells[day][1] - 1;
            int cell = r * col + c;
            land[cell] = true;

            if (r == 0) {
                unite(cell, top);
            }
            if (r == row - 1) {
                unite(cell, bottom);
            }
            for (auto& d : dirs) {
                int nr = r + d[0], nc = c + d[1];
                if (nr >= 0 && nr < row && nc >= 0 && nc < col && land[nr * col + nc]) {
                    unite(cell, nr * col + nc);
                }
            }

            if (find(top) == find(bottom)) {
                return day;
            }
        }

        return 0;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number} row
     * @param {number} col
     * @param {number[][]} cells
     * @return {number}
     */
    latestDayToCross(row, col, cells) {
        const n = row * col;
        const top = n, bottom = n + 1;
        const parent = Array.from({ length: n + 2 }, (_, i) => i);
        const size = new Array(n + 2).fill(1);
        const land = new Array(n).fill(false);

        const find = (x) => {
            while (parent[x] !== x) {
                parent[x] = parent[parent[x]];
                x = parent[x];
            }
            return x;
        };

        const union = (a, b) => {
            let ra = find(a), rb = find(b);
            if (ra === rb) {
                return;
            }
            if (size[ra] < size[rb]) {
                [ra, rb] = [rb, ra];
            }
            parent[rb] = ra;
            size[ra] += size[rb];
        };

        const dirs = [[1, 0], [-1, 0], [0, 1], [0, -1]];
        for (let day = n - 1; day >= 0; day--) {
            const r = cells[day][0] - 1, c = cells[day][1] - 1;
            const cell = r * col + c;
            land[cell] = true;

            if (r === 0) {
                union(cell, top);
            }
            if (r === row - 1) {
                union(cell, bottom);
            }
            for (const [dr, dc] of dirs) {
                const nr = r + dr, nc = c + dc;
                if (nr >= 0 && nr < row && nc >= 0 && nc < col && land[nr * col + nc]) {
                    union(cell, nr * col + nc);
                }
            }

            if (find(top) === find(bottom)) {
                return day;
            }
        }

        return 0;
    }
}
```

```csharp
public class Solution {
    private int[] parent;
    private int[] size;

    public int LatestDayToCross(int row, int col, int[][] cells) {
        int n = row * col;
        int top = n, bottom = n + 1;
        parent = new int[n + 2];
        size = new int[n + 2];
        for (int i = 0; i < n + 2; i++) {
            parent[i] = i;
            size[i] = 1;
        }
        bool[] land = new bool[n];
        int[][] dirs = { new int[]{1, 0}, new int[]{-1, 0}, new int[]{0, 1}, new int[]{0, -1} };

        for (int day = n - 1; day >= 0; day--) {
            int r = cells[day][0] - 1, c = cells[day][1] - 1;
            int cell = r * col + c;
            land[cell] = true;

            if (r == 0) {
                Union(cell, top);
            }
            if (r == row - 1) {
                Union(cell, bottom);
            }
            foreach (var d in dirs) {
                int nr = r + d[0], nc = c + d[1];
                if (nr >= 0 && nr < row && nc >= 0 && nc < col && land[nr * col + nc]) {
                    Union(cell, nr * col + nc);
                }
            }

            if (Find(top) == Find(bottom)) {
                return day;
            }
        }

        return 0;
    }

    private int Find(int x) {
        while (parent[x] != x) {
            parent[x] = parent[parent[x]];
            x = parent[x];
        }
        return x;
    }

    private void Union(int a, int b) {
        int ra = Find(a), rb = Find(b);
        if (ra == rb) {
            return;
        }
        if (size[ra] < size[rb]) {
            int t = ra;
            ra = rb;
            rb = t;
        }
        parent[rb] = ra;
        size[ra] += size[rb];
    }
}
```

```go
func latestDayToCross(row int, col int, cells [][]int) int {
    n := row * col
    top, bottom := n, n+1
    parent := make([]int, n+2)
    size := make([]int, n+2)
    for i := range parent {
        parent[i] = i
        size[i] = 1
    }
    land := make([]bool, n)

    find := func(x int) int {
        for parent[x] != x {
            parent[x] = parent[parent[x]]
            x = parent[x]
        }
        return x
    }

    union := func(a, b int) {
        ra, rb := find(a), find(b)
        if ra == rb {
            return
        }
        if size[ra] < size[rb] {
            ra, rb = rb, ra
        }
        parent[rb] = ra
        size[ra] += size[rb]
    }

    dirs := [][2]int{{1, 0}, {-1, 0}, {0, 1}, {0, -1}}
    for day := n - 1; day >= 0; day-- {
        r, c := cells[day][0]-1, cells[day][1]-1
        cell := r*col + c
        land[cell] = true

        if r == 0 {
            union(cell, top)
        }
        if r == row-1 {
            union(cell, bottom)
        }
        for _, d := range dirs {
            nr, nc := r+d[0], c+d[1]
            if nr >= 0 && nr < row && nc >= 0 && nc < col && land[nr*col+nc] {
                union(cell, nr*col+nc)
            }
        }

        if find(top) == find(bottom) {
            return day
        }
    }

    return 0
}
```

```kotlin
class Solution {
    fun latestDayToCross(row: Int, col: Int, cells: Array<IntArray>): Int {
        val n = row * col
        val top = n
        val bottom = n + 1
        val parent = IntArray(n + 2) { it }
        val size = IntArray(n + 2) { 1 }
        val land = BooleanArray(n)

        fun find(x: Int): Int {
            var cur = x
            while (parent[cur] != cur) {
                parent[cur] = parent[parent[cur]]
                cur = parent[cur]
            }
            return cur
        }

        fun union(a: Int, b: Int) {
            var ra = find(a)
            var rb = find(b)
            if (ra == rb) {
                return
            }
            if (size[ra] < size[rb]) {
                val t = ra
                ra = rb
                rb = t
            }
            parent[rb] = ra
            size[ra] += size[rb]
        }

        val dirs = arrayOf(intArrayOf(1, 0), intArrayOf(-1, 0), intArrayOf(0, 1), intArrayOf(0, -1))
        for (day in n - 1 downTo 0) {
            val r = cells[day][0] - 1
            val c = cells[day][1] - 1
            val cell = r * col + c
            land[cell] = true

            if (r == 0) {
                union(cell, top)
            }
            if (r == row - 1) {
                union(cell, bottom)
            }
            for (d in dirs) {
                val nr = r + d[0]
                val nc = c + d[1]
                if (nr in 0 until row && nc in 0 until col && land[nr * col + nc]) {
                    union(cell, nr * col + nc)
                }
            }

            if (find(top) == find(bottom)) {
                return day
            }
        }

        return 0
    }
}
```

```swift
class Solution {
    func latestDayToCross(_ row: Int, _ col: Int, _ cells: [[Int]]) -> Int {
        let n = row * col
        let top = n
        let bottom = n + 1
        var parent = Array(0..<(n + 2))
        var size = Array(repeating: 1, count: n + 2)
        var land = Array(repeating: false, count: n)

        func find(_ x: Int) -> Int {
            var cur = x
            while parent[cur] != cur {
                parent[cur] = parent[parent[cur]]
                cur = parent[cur]
            }
            return cur
        }

        func union(_ a: Int, _ b: Int) {
            var ra = find(a)
            var rb = find(b)
            if ra == rb {
                return
            }
            if size[ra] < size[rb] {
                swap(&ra, &rb)
            }
            parent[rb] = ra
            size[ra] += size[rb]
        }

        let dirs = [(1, 0), (-1, 0), (0, 1), (0, -1)]
        for day in stride(from: n - 1, through: 0, by: -1) {
            let r = cells[day][0] - 1
            let c = cells[day][1] - 1
            let cell = r * col + c
            land[cell] = true

            if r == 0 {
                union(cell, top)
            }
            if r == row - 1 {
                union(cell, bottom)
            }
            for (dr, dc) in dirs {
                let nr = r + dr
                let nc = c + dc
                if nr >= 0 && nr < row && nc >= 0 && nc < col && land[nr * col + nc] {
                    union(cell, nr * col + nc)
                }
            }

            if find(top) == find(bottom) {
                return day
            }
        }

        return 0
    }
}
```

```rust
impl Solution {
    pub fn latest_day_to_cross(row: i32, col: i32, cells: Vec<Vec<i32>>) -> i32 {
        fn find(parent: &mut Vec<usize>, mut x: usize) -> usize {
            while parent[x] != x {
                parent[x] = parent[parent[x]];
                x = parent[x];
            }
            x
        }

        fn union(parent: &mut Vec<usize>, size: &mut Vec<usize>, a: usize, b: usize) {
            let mut ra = find(parent, a);
            let mut rb = find(parent, b);
            if ra == rb {
                return;
            }
            if size[ra] < size[rb] {
                std::mem::swap(&mut ra, &mut rb);
            }
            parent[rb] = ra;
            size[ra] += size[rb];
        }

        let (row, col) = (row as usize, col as usize);
        let n = row * col;
        let (top, bottom) = (n, n + 1);
        let mut parent: Vec<usize> = (0..n + 2).collect();
        let mut size = vec![1usize; n + 2];
        let mut land = vec![false; n];
        let dirs: [(i32, i32); 4] = [(1, 0), (-1, 0), (0, 1), (0, -1)];

        for day in (0..n).rev() {
            let r = (cells[day][0] - 1) as usize;
            let c = (cells[day][1] - 1) as usize;
            let cell = r * col + c;
            land[cell] = true;

            if r == 0 {
                union(&mut parent, &mut size, cell, top);
            }
            if r == row - 1 {
                union(&mut parent, &mut size, cell, bottom);
            }
            for (dr, dc) in dirs.iter() {
                let nr = r as i32 + dr;
                let nc = c as i32 + dc;
                if nr >= 0 && nr < row as i32 && nc >= 0 && nc < col as i32 {
                    let next = nr as usize * col + nc as usize;
                    if land[next] {
                        union(&mut parent, &mut size, cell, next);
                    }
                }
            }

            if find(&mut parent, top) == find(&mut parent, bottom) {
                return day as i32;
            }
        }

        0
    }
}
```

```typescript
class Solution {
    /**
     * @param {number} row
     * @param {number} col
     * @param {number[][]} cells
     * @return {number}
     */
    latestDayToCross(row: number, col: number, cells: number[][]): number {
        const n = row * col;
        const top = n, bottom = n + 1;
        const parent: number[] = Array.from({ length: n + 2 }, (_, i) => i);
        const size: number[] = new Array(n + 2).fill(1);
        const land: boolean[] = new Array(n).fill(false);

        const find = (x: number): number => {
            while (parent[x] !== x) {
                parent[x] = parent[parent[x]];
                x = parent[x];
            }
            return x;
        };

        const union = (a: number, b: number): void => {
            let ra = find(a), rb = find(b);
            if (ra === rb) {
                return;
            }
            if (size[ra] < size[rb]) {
                [ra, rb] = [rb, ra];
            }
            parent[rb] = ra;
            size[ra] += size[rb];
        };

        const dirs = [[1, 0], [-1, 0], [0, 1], [0, -1]];
        for (let day = n - 1; day >= 0; day--) {
            const r = cells[day][0] - 1, c = cells[day][1] - 1;
            const cell = r * col + c;
            land[cell] = true;

            if (r === 0) {
                union(cell, top);
            }
            if (r === row - 1) {
                union(cell, bottom);
            }
            for (const [dr, dc] of dirs) {
                const nr = r + dr, nc = c + dc;
                if (nr >= 0 && nr < row && nc >= 0 && nc < col && land[nr * col + nc]) {
                    union(cell, nr * col + nc);
                }
            }

            if (find(top) === find(bottom)) {
                return day;
            }
        }

        return 0;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(R \cdot C \cdot \alpha(R \cdot C))$
- Space complexity: $O(R \cdot C)$

> Where $R$ is the number of rows (`row`), $C$ is the number of columns (`col`), and $\alpha()$ is the [Inverse Ackermann function](https://en.wikipedia.org/wiki/Ackermann_function#Inverse).

---

## Common Pitfalls

### Allowing Diagonal Moves

Movement is only up, down, left and right. In the first example, `[1,1]` and `[2,2]` are both land on day `2`, but they touch only at a corner, so there is no path. Adding diagonal neighbors to either the BFS or the unions makes the answer too large.

### Off-by-One in the Day Number

`cells[i]` floods on day `i + 1`, so after `d` days exactly the first `d` entries are water. In the binary search that means flooding `cells[0..d-1]`, and in the reverse Union-Find it means the answer is the index `day` of the cell just restored, not `day + 1` or `day - 1`.

### Binary Search Mid Rounding

The search looks for the **last** day that works, so the update `l = m` must be paired with the upper midpoint `m = (l + r + 1) / 2`. Using the lower midpoint with `l = m` never moves when `r = l + 1` and loops forever.

### Forgetting to Convert to 0-Indexed Coordinates

`cells` uses 1-indexed rows and columns, while arrays are 0-indexed. Forgetting to subtract `1` either goes out of bounds or shifts every cell by one, which silently breaks the top and bottom row checks.
