## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Bipartite Graphs** - Partitioning a grid into two independent sets using checkerboard parity `(i + j) % 2`
- **Maximum Bipartite Matching & Kőnig's Theorem** - Understanding why the minimum vertex cover equals the maximum matching in any bipartite graph
- **Breadth-First Search (BFS) & Depth-First Search (DFS)** - Finding shortest augmenting paths iteratively without recursion overflow

---

## 1. Bipartite Matching (Greedy Initialization + BFS Augmenting Paths)

### Intuition

Model every `1` cell in `grid` as a vertex, and add an edge between any two `1` cells that share a side. Removing the minimum number of `1`s so that no two remaining `1`s are adjacent means picking the smallest set of vertices that touches every edge—a **Minimum Vertex Cover**.

Because orthogonal grid neighbors always have opposite checkerboard parity `(i + j) % 2`, this graph is bipartite: cells with `(i + j) % 2 == 0` form the left partition and cells with `(i + j) % 2 == 1` form the right partition. By **Kőnig's Theorem**, the size of a minimum vertex cover in a bipartite graph equals the size of a **Maximum Bipartite Matching**.

We can first build a fast greedy initial matching in one linear scan, and then use iterative BFS from each remaining unmatched left vertex to find a shortest augmenting path and expand the matching by one. Using an integer timestamp array `seen` avoids resetting visited flags on every BFS, and staying iterative avoids stack overflow on large `300 x 300` grids.

### Algorithm

1. Assign each cell `(i, j)` a flat index `i * n + j`. For every `1` cell with `(i + j) % 2 == 0`, add it to `left` and record its 4-directional `1` neighbors in `adj[u]`.
2. Initialize `match` to `-1`, `seen` to `0`, `parent` to `-1`, `answer = 0`, and `stamp = 0`.
3. **Greedy pre-matching:** For each `u` in `left`, match `u` with its first unmatched neighbor `v` in `adj[u]` and increment `answer`.
4. **BFS augmenting paths:** For each remaining unmatched `root` in `left`:
   - Increment `stamp`, mark `seen[root] = stamp`, and start a BFS queue from `root`.
   - For each popped left vertex `u` and neighbor `v` in `adj[u]`:
     - If `seen[v] == stamp`, skip it. Otherwise mark `seen[v] = stamp` and record `parent[v] = u`.
     - If `match[v] == -1`, we found an augmenting path ending at `v`; stop the BFS.
     - Otherwise push `w = match[v]` to the queue if `seen[w] != stamp`.
   - If an unmatched endpoint `end` was found, walk backward via `parent` and `match` to flip all edges along the path and increment `answer`.
5. Return `answer`.

::tabs-start

```python
class Solution:
    def minimumOperations(self, grid: List[List[int]]) -> int:
        m, n = len(grid), len(grid[0])
        size = m * n
        adj = [[] for _ in range(size)]
        left = []

        for i in range(m):
            for j in range(n):
                if grid[i][j] == 1 and (i + j) % 2 == 0:
                    u = i * n + j
                    left.append(u)
                    for r, c in ((i - 1, j), (i + 1, j), (i, j - 1), (i, j + 1)):
                        if 0 <= r < m and 0 <= c < n and grid[r][c] == 1:
                            adj[u].append(r * n + c)

        match = [-1] * size
        seen = [0] * size
        parent = [-1] * size
        answer = 0
        stamp = 0

        for u in left:
            for v in adj[u]:
                if match[v] == -1:
                    match[u] = v
                    match[v] = u
                    answer += 1
                    break

        for root in left:
            if match[root] != -1:
                continue
            stamp += 1
            seen[root] = stamp
            queue = [root]
            head = 0
            end = -1

            while head < len(queue) and end == -1:
                u = queue[head]
                head += 1
                for v in adj[u]:
                    if seen[v] == stamp:
                        continue
                    seen[v] = stamp
                    parent[v] = u
                    if match[v] == -1:
                        end = v
                        break
                    w = match[v]
                    if seen[w] != stamp:
                        seen[w] = stamp
                        queue.append(w)

            if end != -1:
                answer += 1
                while end != -1:
                    u = parent[end]
                    old = match[u]
                    match[u] = end
                    match[end] = u
                    end = old

        return answer
```

```java
class Solution {
    public int minimumOperations(int[][] grid) {
        int m = grid.length, n = grid[0].length, size = m * n;
        List<Integer>[] adj = new ArrayList[size];
        List<Integer> left = new ArrayList<>();
        for (int i = 0; i < size; i++) {
            adj[i] = new ArrayList<>();
        }

        int[] dr = {-1, 1, 0, 0};
        int[] dc = {0, 0, -1, 1};
        for (int i = 0; i < m; i++) {
            for (int j = 0; j < n; j++) {
                if (grid[i][j] == 1 && ((i + j) & 1) == 0) {
                    int u = i * n + j;
                    left.add(u);
                    for (int d = 0; d < 4; d++) {
                        int r = i + dr[d], c = j + dc[d];
                        if (r >= 0 && r < m && c >= 0 && c < n && grid[r][c] == 1) {
                            adj[u].add(r * n + c);
                        }
                    }
                }
            }
        }

        int[] match = new int[size];
        Arrays.fill(match, -1);
        int[] seen = new int[size];
        int[] parent = new int[size];
        int[] queue = new int[size];
        int answer = 0, stamp = 0;

        for (int u : left) {
            for (int v : adj[u]) {
                if (match[v] == -1) {
                    match[u] = v;
                    match[v] = u;
                    answer++;
                    break;
                }
            }
        }

        for (int root : left) {
            if (match[root] != -1) {
                continue;
            }
            stamp++;
            seen[root] = stamp;
            int head = 0, tail = 0, end = -1;
            queue[tail++] = root;

            while (head < tail && end == -1) {
                int u = queue[head++];
                for (int v : adj[u]) {
                    if (seen[v] == stamp) {
                        continue;
                    }
                    seen[v] = stamp;
                    parent[v] = u;
                    if (match[v] == -1) {
                        end = v;
                        break;
                    }
                    int w = match[v];
                    if (seen[w] != stamp) {
                        seen[w] = stamp;
                        queue[tail++] = w;
                    }
                }
            }

            if (end != -1) {
                answer++;
                while (end != -1) {
                    int u = parent[end];
                    int old = match[u];
                    match[u] = end;
                    match[end] = u;
                    end = old;
                }
            }
        }

        return answer;
    }
}
```

```cpp
class Solution {
public:
    int minimumOperations(vector<vector<int>>& grid) {
        int m = grid.size(), n = grid[0].size(), size = m * n;
        vector<vector<int>> adj(size);
        vector<int> left;
        int dr[4] = {-1, 1, 0, 0};
        int dc[4] = {0, 0, -1, 1};

        for (int i = 0; i < m; i++) {
            for (int j = 0; j < n; j++) {
                if (grid[i][j] == 1 && ((i + j) & 1) == 0) {
                    int u = i * n + j;
                    left.push_back(u);
                    for (int d = 0; d < 4; d++) {
                        int r = i + dr[d], c = j + dc[d];
                        if (r >= 0 && r < m && c >= 0 && c < n && grid[r][c] == 1) {
                            adj[u].push_back(r * n + c);
                        }
                    }
                }
            }
        }

        vector<int> match(size, -1), seen(size, 0), parent(size, -1);
        int answer = 0, stamp = 0;

        for (int u : left) {
            for (int v : adj[u]) {
                if (match[v] == -1) {
                    match[u] = v;
                    match[v] = u;
                    answer++;
                    break;
                }
            }
        }

        for (int root : left) {
            if (match[root] != -1) {
                continue;
            }
            stamp++;
            seen[root] = stamp;
            vector<int> queue = {root};
            int head = 0, end = -1;

            while (head < (int)queue.size() && end == -1) {
                int u = queue[head++];
                for (int v : adj[u]) {
                    if (seen[v] == stamp) {
                        continue;
                    }
                    seen[v] = stamp;
                    parent[v] = u;
                    if (match[v] == -1) {
                        end = v;
                        break;
                    }
                    int w = match[v];
                    if (seen[w] != stamp) {
                        seen[w] = stamp;
                        queue.push_back(w);
                    }
                }
            }

            if (end != -1) {
                answer++;
                while (end != -1) {
                    int u = parent[end];
                    int old = match[u];
                    match[u] = end;
                    match[end] = u;
                    end = old;
                }
            }
        }

        return answer;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[][]} grid
     * @return {number}
     */
    minimumOperations(grid) {
        const m = grid.length;
        const n = grid[0].length;
        const size = m * n;
        const adj = Array.from({ length: size }, () => []);
        const left = [];
        const dirs = [
            [-1, 0],
            [1, 0],
            [0, -1],
            [0, 1],
        ];

        for (let i = 0; i < m; i++) {
            for (let j = 0; j < n; j++) {
                if (grid[i][j] === 1 && ((i + j) & 1) === 0) {
                    const u = i * n + j;
                    left.push(u);
                    for (const [dr, dc] of dirs) {
                        const r = i + dr;
                        const c = j + dc;
                        if (r >= 0 && r < m && c >= 0 && c < n && grid[r][c] === 1) {
                            adj[u].push(r * n + c);
                        }
                    }
                }
            }
        }

        const match = new Int32Array(size).fill(-1);
        const seen = new Int32Array(size);
        const parent = new Int32Array(size).fill(-1);
        let answer = 0;
        let stamp = 0;

        for (const u of left) {
            for (const v of adj[u]) {
                if (match[v] === -1) {
                    match[u] = v;
                    match[v] = u;
                    answer++;
                    break;
                }
            }
        }

        for (const root of left) {
            if (match[root] !== -1) {
                continue;
            }
            stamp++;
            seen[root] = stamp;
            const queue = [root];
            let head = 0;
            let end = -1;

            while (head < queue.length && end === -1) {
                const u = queue[head++];
                for (const v of adj[u]) {
                    if (seen[v] === stamp) {
                        continue;
                    }
                    seen[v] = stamp;
                    parent[v] = u;
                    if (match[v] === -1) {
                        end = v;
                        break;
                    }
                    const w = match[v];
                    if (seen[w] !== stamp) {
                        seen[w] = stamp;
                        queue.push(w);
                    }
                }
            }

            if (end !== -1) {
                answer++;
                while (end !== -1) {
                    const u = parent[end];
                    const old = match[u];
                    match[u] = end;
                    match[end] = u;
                    end = old;
                }
            }
        }

        return answer;
    }
}
```

```csharp
public class Solution {
    public int MinimumOperations(int[][] grid) {
        int m = grid.Length, n = grid[0].Length, size = m * n;
        var adj = new List<int>[size];
        var left = new List<int>();
        for (int i = 0; i < size; i++) {
            adj[i] = new List<int>();
        }

        int[] dr = { -1, 1, 0, 0 };
        int[] dc = { 0, 0, -1, 1 };
        for (int i = 0; i < m; i++) {
            for (int j = 0; j < n; j++) {
                if (grid[i][j] == 1 && ((i + j) & 1) == 0) {
                    int u = i * n + j;
                    left.Add(u);
                    for (int d = 0; d < 4; d++) {
                        int r = i + dr[d], c = j + dc[d];
                        if (r >= 0 && r < m && c >= 0 && c < n && grid[r][c] == 1) {
                            adj[u].Add(r * n + c);
                        }
                    }
                }
            }
        }

        int[] match = new int[size];
        Array.Fill(match, -1);
        int[] seen = new int[size];
        int[] parent = new int[size];
        int[] queue = new int[size];
        int answer = 0, stamp = 0;

        foreach (int u in left) {
            foreach (int v in adj[u]) {
                if (match[v] == -1) {
                    match[u] = v;
                    match[v] = u;
                    answer++;
                    break;
                }
            }
        }

        foreach (int root in left) {
            if (match[root] != -1) {
                continue;
            }
            stamp++;
            seen[root] = stamp;
            int head = 0, tail = 0, end = -1;
            queue[tail++] = root;

            while (head < tail && end == -1) {
                int u = queue[head++];
                foreach (int v in adj[u]) {
                    if (seen[v] == stamp) {
                        continue;
                    }
                    seen[v] = stamp;
                    parent[v] = u;
                    if (match[v] == -1) {
                        end = v;
                        break;
                    }
                    int w = match[v];
                    if (seen[w] != stamp) {
                        seen[w] = stamp;
                        queue[tail++] = w;
                    }
                }
            }

            if (end != -1) {
                answer++;
                while (end != -1) {
                    int u = parent[end];
                    int old = match[u];
                    match[u] = end;
                    match[end] = u;
                    end = old;
                }
            }
        }

        return answer;
    }
}
```

```go
func minimumOperations(grid [][]int) int {
    m, n := len(grid), len(grid[0])
    size := m * n
    adj := make([][]int, size)
    left := make([]int, 0)
    dr := [4]int{-1, 1, 0, 0}
    dc := [4]int{0, 0, -1, 1}

    for i := 0; i < m; i++ {
        for j := 0; j < n; j++ {
            if grid[i][j] == 1 && (i+j)%2 == 0 {
                u := i*n + j
                left = append(left, u)
                for d := 0; d < 4; d++ {
                    r, c := i+dr[d], j+dc[d]
                    if r >= 0 && r < m && c >= 0 && c < n && grid[r][c] == 1 {
                        adj[u] = append(adj[u], r*n+c)
                    }
                }
            }
        }
    }

    match := make([]int, size)
    for i := range match {
        match[i] = -1
    }
    seen := make([]int, size)
    parent := make([]int, size)
    queue := make([]int, size)
    answer, stamp := 0, 0

    for _, u := range left {
        for _, v := range adj[u] {
            if match[v] == -1 {
                match[u] = v
                match[v] = u
                answer++
                break
            }
        }
    }

    for _, root := range left {
        if match[root] != -1 {
            continue
        }
        stamp++
        seen[root] = stamp
        head, tail, end := 0, 0, -1
        queue[tail] = root
        tail++

        for head < tail && end == -1 {
            u := queue[head]
            head++
            for _, v := range adj[u] {
                if seen[v] == stamp {
                    continue
                }
                seen[v] = stamp
                parent[v] = u
                if match[v] == -1 {
                    end = v
                    break
                }
                w := match[v]
                if seen[w] != stamp {
                    seen[w] = stamp
                    queue[tail] = w
                    tail++
                }
            }
        }

        if end != -1 {
            answer++
            for end != -1 {
                u := parent[end]
                old := match[u]
                match[u] = end
                match[end] = u
                end = old
            }
        }
    }

    return answer
}
```

```kotlin
class Solution {
    fun minimumOperations(grid: Array<IntArray>): Int {
        val m = grid.size
        val n = grid[0].size
        val size = m * n
        val adj = Array(size) { mutableListOf<Int>() }
        val left = mutableListOf<Int>()
        val dr = intArrayOf(-1, 1, 0, 0)
        val dc = intArrayOf(0, 0, -1, 1)

        for (i in 0 until m) {
            for (j in 0 until n) {
                if (grid[i][j] == 1 && ((i + j) and 1) == 0) {
                    val u = i * n + j
                    left.add(u)
                    for (d in 0 until 4) {
                        val r = i + dr[d]
                        val c = j + dc[d]
                        if (r in 0 until m && c in 0 until n && grid[r][c] == 1) {
                            adj[u].add(r * n + c)
                        }
                    }
                }
            }
        }

        val match = IntArray(size) { -1 }
        val seen = IntArray(size)
        val parent = IntArray(size) { -1 }
        val queue = IntArray(size)
        var answer = 0
        var stamp = 0

        for (u in left) {
            for (v in adj[u]) {
                if (match[v] == -1) {
                    match[u] = v
                    match[v] = u
                    answer++
                    break
                }
            }
        }

        for (root in left) {
            if (match[root] != -1) {
                continue
            }
            stamp++
            seen[root] = stamp
            var head = 0
            var tail = 0
            var end = -1
            queue[tail++] = root

            while (head < tail && end == -1) {
                val u = queue[head++]
                for (v in adj[u]) {
                    if (seen[v] == stamp) {
                        continue
                    }
                    seen[v] = stamp
                    parent[v] = u
                    if (match[v] == -1) {
                        end = v
                        break
                    }
                    val w = match[v]
                    if (seen[w] != stamp) {
                        seen[w] = stamp
                        queue[tail++] = w
                    }
                }
            }

            if (end != -1) {
                answer++
                while (end != -1) {
                    val u = parent[end]
                    val old = match[u]
                    match[u] = end
                    match[end] = u
                    end = old
                }
            }
        }

        return answer
    }
}
```

```swift
class Solution {
    func minimumOperations(_ grid: [[Int]]) -> Int {
        let m = grid.count
        let n = grid[0].count
        let size = m * n
        var adj = Array(repeating: [Int](), count: size)
        var left = [Int]()
        let dirs = [(-1, 0), (1, 0), (0, -1), (0, 1)]

        for i in 0..<m {
            for j in 0..<n {
                if grid[i][j] == 1 && (i + j) % 2 == 0 {
                    let u = i * n + j
                    left.append(u)
                    for (dr, dc) in dirs {
                        let r = i + dr
                        let c = j + dc
                        if r >= 0 && r < m && c >= 0 && c < n && grid[r][c] == 1 {
                            adj[u].append(r * n + c)
                        }
                    }
                }
            }
        }

        var match = Array(repeating: -1, count: size)
        var seen = Array(repeating: 0, count: size)
        var parent = Array(repeating: -1, count: size)
        var answer = 0
        var stamp = 0

        for u in left {
            for v in adj[u] {
                if match[v] == -1 {
                    match[u] = v
                    match[v] = u
                    answer += 1
                    break
                }
            }
        }

        for root in left {
            if match[root] != -1 {
                continue
            }
            stamp += 1
            seen[root] = stamp
            var queue = [root]
            var head = 0
            var end = -1

            while head < queue.count && end == -1 {
                let u = queue[head]
                head += 1
                for v in adj[u] {
                    if seen[v] == stamp {
                        continue
                    }
                    seen[v] = stamp
                    parent[v] = u
                    if match[v] == -1 {
                        end = v
                        break
                    }
                    let w = match[v]
                    if seen[w] != stamp {
                        seen[w] = stamp
                        queue.append(w)
                    }
                }
            }

            if end != -1 {
                answer += 1
                while end != -1 {
                    let u = parent[end]
                    let old = match[u]
                    match[u] = end
                    match[end] = u
                    end = old
                }
            }
        }

        return answer
    }
}
```

```rust
impl Solution {
    pub fn minimum_operations(grid: Vec<Vec<i32>>) -> i32 {
        let m = grid.len();
        let n = grid[0].len();
        let size = m * n;
        let mut adj = vec![Vec::new(); size];
        let mut left = Vec::new();
        let dirs: [(isize, isize); 4] = [(-1, 0), (1, 0), (0, -1), (0, 1)];

        for i in 0..m {
            for j in 0..n {
                if grid[i][j] == 1 && (i + j) % 2 == 0 {
                    let u = i * n + j;
                    left.push(u);
                    for (dr, dc) in dirs {
                        let r = i as isize + dr;
                        let c = j as isize + dc;
                        if r >= 0 && r < m as isize && c >= 0 && c < n as isize {
                            let (ru, cu) = (r as usize, c as usize);
                            if grid[ru][cu] == 1 {
                                adj[u].push(ru * n + cu);
                            }
                        }
                    }
                }
            }
        }

        let mut matched = vec![-1i32; size];
        let mut seen = vec![0i32; size];
        let mut parent = vec![-1i32; size];
        let mut answer = 0;
        let mut stamp = 0;

        for &u in &left {
            for &v in &adj[u] {
                if matched[v] == -1 {
                    matched[u] = v as i32;
                    matched[v] = u as i32;
                    answer += 1;
                    break;
                }
            }
        }

        for &root in &left {
            if matched[root] != -1 {
                continue;
            }
            stamp += 1;
            seen[root] = stamp;
            let mut queue = vec![root];
            let mut head = 0;
            let mut end: i32 = -1;

            while head < queue.len() && end == -1 {
                let u = queue[head];
                head += 1;
                for &v in &adj[u] {
                    if seen[v] == stamp {
                        continue;
                    }
                    seen[v] = stamp;
                    parent[v] = u as i32;
                    if matched[v] == -1 {
                        end = v as i32;
                        break;
                    }
                    let w = matched[v] as usize;
                    if seen[w] != stamp {
                        seen[w] = stamp;
                        queue.push(w);
                    }
                }
            }

            if end != -1 {
                answer += 1;
                while end != -1 {
                    let u = parent[end as usize] as usize;
                    let old = matched[u];
                    matched[u] = end;
                    matched[end as usize] = u as i32;
                    end = old;
                }
            }
        }

        answer
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[][]} grid
     * @return {number}
     */
    minimumOperations(grid: number[][]): number {
        const m = grid.length;
        const n = grid[0].length;
        const size = m * n;
        const adj: number[][] = Array.from({ length: size }, () => []);
        const left: number[] = [];
        const dirs: [number, number][] = [
            [-1, 0],
            [1, 0],
            [0, -1],
            [0, 1],
        ];

        for (let i = 0; i < m; i++) {
            for (let j = 0; j < n; j++) {
                if (grid[i][j] === 1 && ((i + j) & 1) === 0) {
                    const u = i * n + j;
                    left.push(u);
                    for (const [dr, dc] of dirs) {
                        const r = i + dr;
                        const c = j + dc;
                        if (r >= 0 && r < m && c >= 0 && c < n && grid[r][c] === 1) {
                            adj[u].push(r * n + c);
                        }
                    }
                }
            }
        }

        const match = new Int32Array(size).fill(-1);
        const seen = new Int32Array(size);
        const parent = new Int32Array(size).fill(-1);
        let answer = 0;
        let stamp = 0;

        for (const u of left) {
            for (const v of adj[u]) {
                if (match[v] === -1) {
                    match[u] = v;
                    match[v] = u;
                    answer++;
                    break;
                }
            }
        }

        for (const root of left) {
            if (match[root] !== -1) {
                continue;
            }
            stamp++;
            seen[root] = stamp;
            const queue: number[] = [root];
            let head = 0;
            let end = -1;

            while (head < queue.length && end === -1) {
                const u = queue[head++];
                for (const v of adj[u]) {
                    if (seen[v] === stamp) {
                        continue;
                    }
                    seen[v] = stamp;
                    parent[v] = u;
                    if (match[v] === -1) {
                        end = v;
                        break;
                    }
                    const w = match[v];
                    if (seen[w] !== stamp) {
                        seen[w] = stamp;
                        queue.push(w);
                    }
                }
            }

            if (end !== -1) {
                answer++;
                while (end !== -1) {
                    const u = parent[end];
                    const old = match[u];
                    match[u] = end;
                    match[end] = u;
                    end = old;
                }
            }
        }

        return answer;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O((m \cdot n)^2)$
- Space complexity: $O(m \cdot n)$

> Where $m$ and $n$ are the dimensions of `grid`. Each cell has at most $4$ neighbors, so $V \le m \cdot n$ and $E \le 4 m \cdot n$.

---

## 2. Hopcroft-Karp Algorithm (Optimal)

### Intuition

Finding one augmenting path at a time can take $O(V \cdot E)$ in the worst case on long alternating paths. **Hopcroft-Karp** improves the worst-case bound to $O(E \sqrt{V})$ by augmenting along a **maximal set of vertex-disjoint shortest augmenting paths** in each phase.

Each phase first runs a multi-source BFS starting simultaneously from all unmatched left vertices to compute layer distances `dist` up to the shortest augmenting path depth `maxDist`. Then an iterative DFS with current-edge pointers (`ptr`) finds vertex-disjoint augmenting paths in $O(V + E)$ total time for the phase, marking both dead-end vertices and augmented vertices with `dist = -1` so no vertex is revisited in the same phase.

### Algorithm

1. Build the bipartite adjacency list `adj` for even-parity `1` cells (`left`) pointing to adjacent odd-parity `1` cells.
2. Initialize `match` to `-1`, `dist` to `-1`, `ptr` to `0`, and `answer = 0`.
3. Repeat until no augmenting path exists:
   - **BFS layering:** Reset `ptr[u] = 0` for all `u` in `left`. Push every unmatched `u` into `queue` with `dist[u] = 0` (and set `dist[u] = -1` for matched vertices). Run BFS until reaching the shortest layer `maxDist` that touches an unmatched right vertex. If `maxDist == -1`, stop.
   - **Iterative DFS augmentation:** For each unmatched `root` in `left`, walk the layered graph using explicit stacks `stackU` and `stackV` and advancing `ptr[u]` across `adj[u]`:
     - If an edge `(u, v)` reaches an unmatched right vertex (`match[v] == -1`), flip all edges along the stack path, mark every left vertex on that path with `dist = -1`, increment `answer`, and finish this DFS.
     - Otherwise, if `dist[u] < maxDist` and `dist[match[v]] == dist[u] + 1`, push `v` and `match[v]` onto the stacks.
     - When `adj[u]` is exhausted without finding a path, mark `dist[u] = -1` and backtrack.
4. Return `answer`.

::tabs-start

```python
class Solution:
    def minimumOperations(self, grid: List[List[int]]) -> int:
        m, n = len(grid), len(grid[0])
        size = m * n
        adj = [[] for _ in range(size)]
        left = []

        for i in range(m):
            for j in range(n):
                if grid[i][j] == 1 and (i + j) % 2 == 0:
                    u = i * n + j
                    left.append(u)
                    for r, c in ((i - 1, j), (i + 1, j), (i, j - 1), (i, j + 1)):
                        if 0 <= r < m and 0 <= c < n and grid[r][c] == 1:
                            adj[u].append(r * n + c)

        match = [-1] * size
        dist = [-1] * size
        ptr = [0] * size
        answer = 0

        while True:
            queue = []
            for u in left:
                ptr[u] = 0
                if match[u] == -1:
                    dist[u] = 0
                    queue.append(u)
                else:
                    dist[u] = -1

            max_dist = -1
            head = 0
            while head < len(queue):
                u = queue[head]
                head += 1
                if max_dist != -1 and dist[u] >= max_dist:
                    break
                for v in adj[u]:
                    w = match[v]
                    if w == -1:
                        max_dist = dist[u]
                    elif max_dist == -1 and dist[w] == -1:
                        dist[w] = dist[u] + 1
                        queue.append(w)

            if max_dist == -1:
                break

            for root in left:
                if match[root] != -1:
                    continue
                stack_u = [root]
                stack_v = []
                while stack_u:
                    u = stack_u[-1]
                    advanced = False
                    while ptr[u] < len(adj[u]):
                        v = adj[u][ptr[u]]
                        ptr[u] += 1
                        w = match[v]
                        if w == -1:
                            match[u] = v
                            match[v] = u
                            dist[u] = -1
                            for k in range(len(stack_v) - 1, -1, -1):
                                pu = stack_u[k]
                                pv = stack_v[k]
                                match[pu] = pv
                                match[pv] = pu
                                dist[pu] = -1
                            answer += 1
                            stack_u.clear()
                            advanced = True
                            break
                        if dist[u] < max_dist and dist[w] == dist[u] + 1:
                            stack_v.append(v)
                            stack_u.append(w)
                            advanced = True
                            break
                    if not advanced:
                        dist[u] = -1
                        stack_u.pop()
                        if stack_v:
                            stack_v.pop()

        return answer
```

```java
class Solution {
    public int minimumOperations(int[][] grid) {
        int m = grid.length, n = grid[0].length, size = m * n;
        List<Integer>[] adj = new ArrayList[size];
        List<Integer> left = new ArrayList<>();
        for (int i = 0; i < size; i++) {
            adj[i] = new ArrayList<>();
        }

        int[] dr = {-1, 1, 0, 0};
        int[] dc = {0, 0, -1, 1};
        for (int i = 0; i < m; i++) {
            for (int j = 0; j < n; j++) {
                if (grid[i][j] == 1 && ((i + j) & 1) == 0) {
                    int u = i * n + j;
                    left.add(u);
                    for (int d = 0; d < 4; d++) {
                        int r = i + dr[d], c = j + dc[d];
                        if (r >= 0 && r < m && c >= 0 && c < n && grid[r][c] == 1) {
                            adj[u].add(r * n + c);
                        }
                    }
                }
            }
        }

        int[] match = new int[size];
        Arrays.fill(match, -1);
        int[] dist = new int[size];
        int[] ptr = new int[size];
        int[] queue = new int[size];
        int[] stackU = new int[size];
        int[] stackV = new int[size];
        int answer = 0;

        while (true) {
            int head = 0, tail = 0;
            for (int u : left) {
                ptr[u] = 0;
                if (match[u] == -1) {
                    dist[u] = 0;
                    queue[tail++] = u;
                } else {
                    dist[u] = -1;
                }
            }

            int maxDist = -1;
            while (head < tail) {
                int u = queue[head++];
                if (maxDist != -1 && dist[u] >= maxDist) {
                    break;
                }
                for (int v : adj[u]) {
                    int w = match[v];
                    if (w == -1) {
                        maxDist = dist[u];
                    } else if (maxDist == -1 && dist[w] == -1) {
                        dist[w] = dist[u] + 1;
                        queue[tail++] = w;
                    }
                }
            }

            if (maxDist == -1) {
                break;
            }

            for (int root : left) {
                if (match[root] != -1) {
                    continue;
                }
                int top = 0;
                stackU[top++] = root;
                while (top > 0) {
                    int u = stackU[top - 1];
                    boolean advanced = false;
                    while (ptr[u] < adj[u].size()) {
                        int v = adj[u].get(ptr[u]++);
                        int w = match[v];
                        if (w == -1) {
                            match[u] = v;
                            match[v] = u;
                            dist[u] = -1;
                            for (int k = top - 2; k >= 0; k--) {
                                int pu = stackU[k], pv = stackV[k];
                                match[pu] = pv;
                                match[pv] = pu;
                                dist[pu] = -1;
                            }
                            answer++;
                            top = 0;
                            advanced = true;
                            break;
                        }
                        if (dist[u] < maxDist && dist[w] == dist[u] + 1) {
                            stackV[top - 1] = v;
                            stackU[top++] = w;
                            advanced = true;
                            break;
                        }
                    }
                    if (!advanced) {
                        dist[u] = -1;
                        top--;
                    }
                }
            }
        }

        return answer;
    }
}
```

```cpp
class Solution {
public:
    int minimumOperations(vector<vector<int>>& grid) {
        int m = grid.size(), n = grid[0].size(), size = m * n;
        vector<vector<int>> adj(size);
        vector<int> left;
        int dr[4] = {-1, 1, 0, 0};
        int dc[4] = {0, 0, -1, 1};

        for (int i = 0; i < m; i++) {
            for (int j = 0; j < n; j++) {
                if (grid[i][j] == 1 && ((i + j) & 1) == 0) {
                    int u = i * n + j;
                    left.push_back(u);
                    for (int d = 0; d < 4; d++) {
                        int r = i + dr[d], c = j + dc[d];
                        if (r >= 0 && r < m && c >= 0 && c < n && grid[r][c] == 1) {
                            adj[u].push_back(r * n + c);
                        }
                    }
                }
            }
        }

        vector<int> match(size, -1), dist(size, -1), ptr(size, 0);
        vector<int> queue(size), stackU(size), stackV(size);
        int answer = 0;

        while (true) {
            int head = 0, tail = 0;
            for (int u : left) {
                ptr[u] = 0;
                if (match[u] == -1) {
                    dist[u] = 0;
                    queue[tail++] = u;
                } else {
                    dist[u] = -1;
                }
            }

            int maxDist = -1;
            while (head < tail) {
                int u = queue[head++];
                if (maxDist != -1 && dist[u] >= maxDist) {
                    break;
                }
                for (int v : adj[u]) {
                    int w = match[v];
                    if (w == -1) {
                        maxDist = dist[u];
                    } else if (maxDist == -1 && dist[w] == -1) {
                        dist[w] = dist[u] + 1;
                        queue[tail++] = w;
                    }
                }
            }

            if (maxDist == -1) {
                break;
            }

            for (int root : left) {
                if (match[root] != -1) {
                    continue;
                }
                int top = 0;
                stackU[top++] = root;
                while (top > 0) {
                    int u = stackU[top - 1];
                    bool advanced = false;
                    while (ptr[u] < (int)adj[u].size()) {
                        int v = adj[u][ptr[u]++];
                        int w = match[v];
                        if (w == -1) {
                            match[u] = v;
                            match[v] = u;
                            dist[u] = -1;
                            for (int k = top - 2; k >= 0; k--) {
                                int pu = stackU[k], pv = stackV[k];
                                match[pu] = pv;
                                match[pv] = pu;
                                dist[pu] = -1;
                            }
                            answer++;
                            top = 0;
                            advanced = true;
                            break;
                        }
                        if (dist[u] < maxDist && dist[w] == dist[u] + 1) {
                            stackV[top - 1] = v;
                            stackU[top++] = w;
                            advanced = true;
                            break;
                        }
                    }
                    if (!advanced) {
                        dist[u] = -1;
                        top--;
                    }
                }
            }
        }

        return answer;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[][]} grid
     * @return {number}
     */
    minimumOperations(grid) {
        const m = grid.length;
        const n = grid[0].length;
        const size = m * n;
        const adj = Array.from({ length: size }, () => []);
        const left = [];
        const dirs = [
            [-1, 0],
            [1, 0],
            [0, -1],
            [0, 1],
        ];

        for (let i = 0; i < m; i++) {
            for (let j = 0; j < n; j++) {
                if (grid[i][j] === 1 && ((i + j) & 1) === 0) {
                    const u = i * n + j;
                    left.push(u);
                    for (const [dr, dc] of dirs) {
                        const r = i + dr;
                        const c = j + dc;
                        if (r >= 0 && r < m && c >= 0 && c < n && grid[r][c] === 1) {
                            adj[u].push(r * n + c);
                        }
                    }
                }
            }
        }

        const match = new Int32Array(size).fill(-1);
        const dist = new Int32Array(size).fill(-1);
        const ptr = new Int32Array(size);
        const queue = new Int32Array(size);
        const stackU = new Int32Array(size);
        const stackV = new Int32Array(size);
        let answer = 0;

        while (true) {
            let head = 0;
            let tail = 0;
            for (const u of left) {
                ptr[u] = 0;
                if (match[u] === -1) {
                    dist[u] = 0;
                    queue[tail++] = u;
                } else {
                    dist[u] = -1;
                }
            }

            let maxDist = -1;
            while (head < tail) {
                const u = queue[head++];
                if (maxDist !== -1 && dist[u] >= maxDist) {
                    break;
                }
                for (const v of adj[u]) {
                    const w = match[v];
                    if (w === -1) {
                        maxDist = dist[u];
                    } else if (maxDist === -1 && dist[w] === -1) {
                        dist[w] = dist[u] + 1;
                        queue[tail++] = w;
                    }
                }
            }

            if (maxDist === -1) {
                break;
            }

            for (const root of left) {
                if (match[root] !== -1) {
                    continue;
                }
                let top = 0;
                stackU[top++] = root;
                while (top > 0) {
                    const u = stackU[top - 1];
                    let advanced = false;
                    while (ptr[u] < adj[u].length) {
                        const v = adj[u][ptr[u]++];
                        const w = match[v];
                        if (w === -1) {
                            match[u] = v;
                            match[v] = u;
                            dist[u] = -1;
                            for (let k = top - 2; k >= 0; k--) {
                                const pu = stackU[k];
                                const pv = stackV[k];
                                match[pu] = pv;
                                match[pv] = pu;
                                dist[pu] = -1;
                            }
                            answer++;
                            top = 0;
                            advanced = true;
                            break;
                        }
                        if (dist[u] < maxDist && dist[w] === dist[u] + 1) {
                            stackV[top - 1] = v;
                            stackU[top++] = w;
                            advanced = true;
                            break;
                        }
                    }
                    if (!advanced) {
                        dist[u] = -1;
                        top--;
                    }
                }
            }
        }

        return answer;
    }
}
```

```csharp
public class Solution {
    public int MinimumOperations(int[][] grid) {
        int m = grid.Length, n = grid[0].Length, size = m * n;
        var adj = new List<int>[size];
        var left = new List<int>();
        for (int i = 0; i < size; i++) {
            adj[i] = new List<int>();
        }

        int[] dr = { -1, 1, 0, 0 };
        int[] dc = { 0, 0, -1, 1 };
        for (int i = 0; i < m; i++) {
            for (int j = 0; j < n; j++) {
                if (grid[i][j] == 1 && ((i + j) & 1) == 0) {
                    int u = i * n + j;
                    left.Add(u);
                    for (int d = 0; d < 4; d++) {
                        int r = i + dr[d], c = j + dc[d];
                        if (r >= 0 && r < m && c >= 0 && c < n && grid[r][c] == 1) {
                            adj[u].Add(r * n + c);
                        }
                    }
                }
            }
        }

        int[] match = new int[size];
        Array.Fill(match, -1);
        int[] dist = new int[size];
        int[] ptr = new int[size];
        int[] queue = new int[size];
        int[] stackU = new int[size];
        int[] stackV = new int[size];
        int answer = 0;

        while (true) {
            int head = 0, tail = 0;
            foreach (int u in left) {
                ptr[u] = 0;
                if (match[u] == -1) {
                    dist[u] = 0;
                    queue[tail++] = u;
                } else {
                    dist[u] = -1;
                }
            }

            int maxDist = -1;
            while (head < tail) {
                int u = queue[head++];
                if (maxDist != -1 && dist[u] >= maxDist) {
                    break;
                }
                foreach (int v in adj[u]) {
                    int w = match[v];
                    if (w == -1) {
                        maxDist = dist[u];
                    } else if (maxDist == -1 && dist[w] == -1) {
                        dist[w] = dist[u] + 1;
                        queue[tail++] = w;
                    }
                }
            }

            if (maxDist == -1) {
                break;
            }

            foreach (int root in left) {
                if (match[root] != -1) {
                    continue;
                }
                int top = 0;
                stackU[top++] = root;
                while (top > 0) {
                    int u = stackU[top - 1];
                    bool advanced = false;
                    while (ptr[u] < adj[u].Count) {
                        int v = adj[u][ptr[u]++];
                        int w = match[v];
                        if (w == -1) {
                            match[u] = v;
                            match[v] = u;
                            dist[u] = -1;
                            for (int k = top - 2; k >= 0; k--) {
                                int pu = stackU[k], pv = stackV[k];
                                match[pu] = pv;
                                match[pv] = pu;
                                dist[pu] = -1;
                            }
                            answer++;
                            top = 0;
                            advanced = true;
                            break;
                        }
                        if (dist[u] < maxDist && dist[w] == dist[u] + 1) {
                            stackV[top - 1] = v;
                            stackU[top++] = w;
                            advanced = true;
                            break;
                        }
                    }
                    if (!advanced) {
                        dist[u] = -1;
                        top--;
                    }
                }
            }
        }

        return answer;
    }
}
```

```go
func minimumOperations(grid [][]int) int {
    m, n := len(grid), len(grid[0])
    size := m * n
    adj := make([][]int, size)
    left := make([]int, 0)
    dr := [4]int{-1, 1, 0, 0}
    dc := [4]int{0, 0, -1, 1}

    for i := 0; i < m; i++ {
        for j := 0; j < n; j++ {
            if grid[i][j] == 1 && (i+j)%2 == 0 {
                u := i*n + j
                left = append(left, u)
                for d := 0; d < 4; d++ {
                    r, c := i+dr[d], j+dc[d]
                    if r >= 0 && r < m && c >= 0 && c < n && grid[r][c] == 1 {
                        adj[u] = append(adj[u], r*n+c)
                    }
                }
            }
        }
    }

    match := make([]int, size)
    for i := range match {
        match[i] = -1
    }
    dist := make([]int, size)
    ptr := make([]int, size)
    queue := make([]int, size)
    stackU := make([]int, size)
    stackV := make([]int, size)
    answer := 0

    for {
        head, tail := 0, 0
        for _, u := range left {
            ptr[u] = 0
            if match[u] == -1 {
                dist[u] = 0
                queue[tail] = u
                tail++
            } else {
                dist[u] = -1
            }
        }

        maxDist := -1
        for head < tail {
            u := queue[head]
            head++
            if maxDist != -1 && dist[u] >= maxDist {
                break
            }
            for _, v := range adj[u] {
                w := match[v]
                if w == -1 {
                    maxDist = dist[u]
                } else if maxDist == -1 && dist[w] == -1 {
                    dist[w] = dist[u] + 1
                    queue[tail] = w
                    tail++
                }
            }
        }

        if maxDist == -1 {
            break
        }

        for _, root := range left {
            if match[root] != -1 {
                continue
            }
            top := 0
            stackU[top] = root
            top++
            for top > 0 {
                u := stackU[top-1]
                advanced := false
                for ptr[u] < len(adj[u]) {
                    v := adj[u][ptr[u]]
                    ptr[u]++
                    w := match[v]
                    if w == -1 {
                        match[u] = v
                        match[v] = u
                        dist[u] = -1
                        for k := top - 2; k >= 0; k-- {
                            pu, pv := stackU[k], stackV[k]
                            match[pu] = pv
                            match[pv] = pu
                            dist[pu] = -1
                        }
                        answer++
                        top = 0
                        advanced = true
                        break
                    }
                    if dist[u] < maxDist && dist[w] == dist[u]+1 {
                        stackV[top-1] = v
                        stackU[top] = w
                        top++
                        advanced = true
                        break
                    }
                }
                if !advanced {
                    dist[u] = -1
                    top--
                }
            }
        }
    }

    return answer
}
```

```kotlin
class Solution {
    fun minimumOperations(grid: Array<IntArray>): Int {
        val m = grid.size
        val n = grid[0].size
        val size = m * n
        val adj = Array(size) { mutableListOf<Int>() }
        val left = mutableListOf<Int>()
        val dr = intArrayOf(-1, 1, 0, 0)
        val dc = intArrayOf(0, 0, -1, 1)

        for (i in 0 until m) {
            for (j in 0 until n) {
                if (grid[i][j] == 1 && ((i + j) and 1) == 0) {
                    val u = i * n + j
                    left.add(u)
                    for (d in 0 until 4) {
                        val r = i + dr[d]
                        val c = j + dc[d]
                        if (r in 0 until m && c in 0 until n && grid[r][c] == 1) {
                            adj[u].add(r * n + c)
                        }
                    }
                }
            }
        }

        val match = IntArray(size) { -1 }
        val dist = IntArray(size) { -1 }
        val ptr = IntArray(size)
        val queue = IntArray(size)
        val stackU = IntArray(size)
        val stackV = IntArray(size)
        var answer = 0

        while (true) {
            var head = 0
            var tail = 0
            for (u in left) {
                ptr[u] = 0
                if (match[u] == -1) {
                    dist[u] = 0
                    queue[tail++] = u
                } else {
                    dist[u] = -1
                }
            }

            var maxDist = -1
            while (head < tail) {
                val u = queue[head++]
                if (maxDist != -1 && dist[u] >= maxDist) {
                    break
                }
                for (v in adj[u]) {
                    val w = match[v]
                    if (w == -1) {
                        maxDist = dist[u]
                    } else if (maxDist == -1 && dist[w] == -1) {
                        dist[w] = dist[u] + 1
                        queue[tail++] = w
                    }
                }
            }

            if (maxDist == -1) {
                break
            }

            for (root in left) {
                if (match[root] != -1) {
                    continue
                }
                var top = 0
                stackU[top++] = root
                while (top > 0) {
                    val u = stackU[top - 1]
                    var advanced = false
                    while (ptr[u] < adj[u].size) {
                        val v = adj[u][ptr[u]++]
                        val w = match[v]
                        if (w == -1) {
                            match[u] = v
                            match[v] = u
                            dist[u] = -1
                            for (k in top - 2 downTo 0) {
                                val pu = stackU[k]
                                val pv = stackV[k]
                                match[pu] = pv
                                match[pv] = pu
                                dist[pu] = -1
                            }
                            answer++
                            top = 0
                            advanced = true
                            break
                        }
                        if (dist[u] < maxDist && dist[w] == dist[u] + 1) {
                            stackV[top - 1] = v
                            stackU[top++] = w
                            advanced = true
                            break
                        }
                    }
                    if (!advanced) {
                        dist[u] = -1
                        top--
                    }
                }
            }
        }

        return answer
    }
}
```

```swift
class Solution {
    func minimumOperations(_ grid: [[Int]]) -> Int {
        let m = grid.count
        let n = grid[0].count
        let size = m * n
        var adj = Array(repeating: [Int](), count: size)
        var left = [Int]()
        let dirs = [(-1, 0), (1, 0), (0, -1), (0, 1)]

        for i in 0..<m {
            for j in 0..<n {
                if grid[i][j] == 1 && (i + j) % 2 == 0 {
                    let u = i * n + j
                    left.append(u)
                    for (dr, dc) in dirs {
                        let r = i + dr
                        let c = j + dc
                        if r >= 0 && r < m && c >= 0 && c < n && grid[r][c] == 1 {
                            adj[u].append(r * n + c)
                        }
                    }
                }
            }
        }

        var match = Array(repeating: -1, count: size)
        var dist = Array(repeating: -1, count: size)
        var ptr = Array(repeating: 0, count: size)
        var queue = Array(repeating: 0, count: size)
        var stackU = Array(repeating: 0, count: size)
        var stackV = Array(repeating: 0, count: size)
        var answer = 0

        while true {
            var head = 0
            var tail = 0
            for u in left {
                ptr[u] = 0
                if match[u] == -1 {
                    dist[u] = 0
                    queue[tail] = u
                    tail += 1
                } else {
                    dist[u] = -1
                }
            }

            var maxDist = -1
            while head < tail {
                let u = queue[head]
                head += 1
                if maxDist != -1 && dist[u] >= maxDist {
                    break
                }
                for v in adj[u] {
                    let w = match[v]
                    if w == -1 {
                        maxDist = dist[u]
                    } else if maxDist == -1 && dist[w] == -1 {
                        dist[w] = dist[u] + 1
                        queue[tail] = w
                        tail += 1
                    }
                }
            }

            if maxDist == -1 {
                break
            }

            for root in left {
                if match[root] != -1 {
                    continue
                }
                var top = 0
                stackU[top] = root
                top += 1
                while top > 0 {
                    let u = stackU[top - 1]
                    var advanced = false
                    while ptr[u] < adj[u].count {
                        let v = adj[u][ptr[u]]
                        ptr[u] += 1
                        let w = match[v]
                        if w == -1 {
                            match[u] = v
                            match[v] = u
                            dist[u] = -1
                            if top >= 2 {
                                for k in stride(from: top - 2, through: 0, by: -1) {
                                    let pu = stackU[k]
                                    let pv = stackV[k]
                                    match[pu] = pv
                                    match[pv] = pu
                                    dist[pu] = -1
                                }
                            }
                            answer += 1
                            top = 0
                            advanced = true
                            break
                        }
                        if dist[u] < maxDist && dist[w] == dist[u] + 1 {
                            stackV[top - 1] = v
                            stackU[top] = w
                            top += 1
                            advanced = true
                            break
                        }
                    }
                    if !advanced {
                        dist[u] = -1
                        top -= 1
                    }
                }
            }
        }

        return answer
    }
}
```

```rust
impl Solution {
    pub fn minimum_operations(grid: Vec<Vec<i32>>) -> i32 {
        let m = grid.len();
        let n = grid[0].len();
        let size = m * n;
        let mut adj = vec![Vec::new(); size];
        let mut left = Vec::new();
        let dirs: [(isize, isize); 4] = [(-1, 0), (1, 0), (0, -1), (0, 1)];

        for i in 0..m {
            for j in 0..n {
                if grid[i][j] == 1 && (i + j) % 2 == 0 {
                    let u = i * n + j;
                    left.push(u);
                    for (dr, dc) in dirs {
                        let r = i as isize + dr;
                        let c = j as isize + dc;
                        if r >= 0 && r < m as isize && c >= 0 && c < n as isize {
                            let (ru, cu) = (r as usize, c as usize);
                            if grid[ru][cu] == 1 {
                                adj[u].push(ru * n + cu);
                            }
                        }
                    }
                }
            }
        }

        let mut matched = vec![-1i32; size];
        let mut dist = vec![-1i32; size];
        let mut ptr = vec![0usize; size];
        let mut queue = vec![0usize; size];
        let mut stack_u = vec![0usize; size];
        let mut stack_v = vec![0usize; size];
        let mut answer = 0;

        loop {
            let mut head = 0;
            let mut tail = 0;
            for &u in &left {
                ptr[u] = 0;
                if matched[u] == -1 {
                    dist[u] = 0;
                    queue[tail] = u;
                    tail += 1;
                } else {
                    dist[u] = -1;
                }
            }

            let mut max_dist = -1;
            while head < tail {
                let u = queue[head];
                head += 1;
                if max_dist != -1 && dist[u] >= max_dist {
                    break;
                }
                for &v in &adj[u] {
                    let w = matched[v];
                    if w == -1 {
                        max_dist = dist[u];
                    } else if max_dist == -1 && dist[w as usize] == -1 {
                        dist[w as usize] = dist[u] + 1;
                        queue[tail] = w as usize;
                        tail += 1;
                    }
                }
            }

            if max_dist == -1 {
                break;
            }

            for &root in &left {
                if matched[root] != -1 {
                    continue;
                }
                let mut top = 0;
                stack_u[top] = root;
                top += 1;
                while top > 0 {
                    let u = stack_u[top - 1];
                    let mut advanced = false;
                    while ptr[u] < adj[u].len() {
                        let v = adj[u][ptr[u]];
                        ptr[u] += 1;
                        let w = matched[v];
                        if w == -1 {
                            matched[u] = v as i32;
                            matched[v] = u as i32;
                            dist[u] = -1;
                            for k in (0..top - 1).rev() {
                                let pu = stack_u[k];
                                let pv = stack_v[k];
                                matched[pu] = pv as i32;
                                matched[pv] = pu as i32;
                                dist[pu] = -1;
                            }
                            answer += 1;
                            top = 0;
                            advanced = true;
                            break;
                        }
                        let wu = w as usize;
                        if dist[u] < max_dist && dist[wu] == dist[u] + 1 {
                            stack_v[top - 1] = v;
                            stack_u[top] = wu;
                            top += 1;
                            advanced = true;
                            break;
                        }
                    }
                    if !advanced {
                        dist[u] = -1;
                        top -= 1;
                    }
                }
            }
        }

        answer
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[][]} grid
     * @return {number}
     */
    minimumOperations(grid: number[][]): number {
        const m = grid.length;
        const n = grid[0].length;
        const size = m * n;
        const adj: number[][] = Array.from({ length: size }, () => []);
        const left: number[] = [];
        const dirs: [number, number][] = [
            [-1, 0],
            [1, 0],
            [0, -1],
            [0, 1],
        ];

        for (let i = 0; i < m; i++) {
            for (let j = 0; j < n; j++) {
                if (grid[i][j] === 1 && ((i + j) & 1) === 0) {
                    const u = i * n + j;
                    left.push(u);
                    for (const [dr, dc] of dirs) {
                        const r = i + dr;
                        const c = j + dc;
                        if (r >= 0 && r < m && c >= 0 && c < n && grid[r][c] === 1) {
                            adj[u].push(r * n + c);
                        }
                    }
                }
            }
        }

        const match = new Int32Array(size).fill(-1);
        const dist = new Int32Array(size).fill(-1);
        const ptr = new Int32Array(size);
        const queue = new Int32Array(size);
        const stackU = new Int32Array(size);
        const stackV = new Int32Array(size);
        let answer = 0;

        while (true) {
            let head = 0;
            let tail = 0;
            for (const u of left) {
                ptr[u] = 0;
                if (match[u] === -1) {
                    dist[u] = 0;
                    queue[tail++] = u;
                } else {
                    dist[u] = -1;
                }
            }

            let maxDist = -1;
            while (head < tail) {
                const u = queue[head++];
                if (maxDist !== -1 && dist[u] >= maxDist) {
                    break;
                }
                for (const v of adj[u]) {
                    const w = match[v];
                    if (w === -1) {
                        maxDist = dist[u];
                    } else if (maxDist === -1 && dist[w] === -1) {
                        dist[w] = dist[u] + 1;
                        queue[tail++] = w;
                    }
                }
            }

            if (maxDist === -1) {
                break;
            }

            for (const root of left) {
                if (match[root] !== -1) {
                    continue;
                }
                let top = 0;
                stackU[top++] = root;
                while (top > 0) {
                    const u = stackU[top - 1];
                    let advanced = false;
                    while (ptr[u] < adj[u].length) {
                        const v = adj[u][ptr[u]++];
                        const w = match[v];
                        if (w === -1) {
                            match[u] = v;
                            match[v] = u;
                            dist[u] = -1;
                            for (let k = top - 2; k >= 0; k--) {
                                const pu = stackU[k];
                                const pv = stackV[k];
                                match[pu] = pv;
                                match[pv] = pu;
                                dist[pu] = -1;
                            }
                            answer++;
                            top = 0;
                            advanced = true;
                            break;
                        }
                        if (dist[u] < maxDist && dist[w] === dist[u] + 1) {
                            stackV[top - 1] = v;
                            stackU[top++] = w;
                            advanced = true;
                            break;
                        }
                    }
                    if (!advanced) {
                        dist[u] = -1;
                        top--;
                    }
                }
            }
        }

        return answer;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O((m \cdot n)^{1.5})$
- Space complexity: $O(m \cdot n)$

> Where $m$ and $n$ are the dimensions of `grid`. Hopcroft-Karp runs in $O(E \sqrt{V})$, and here $V \le m \cdot n$ and $E \le 4 m \cdot n$.

---

## Common Pitfalls

### Using Greedy Degree-Based Removal

Repeatedly removing the `1` cell with the largest number of adjacent `1`s does not guarantee a minimum vertex cover. Even on simple bipartite graphs (such as paths or trees of `1`s), greedy degree selection can pick more vertices than necessary instead of computing the maximum bipartite matching.

### Recursive DFS Stack Overflow on Large Grids

With grids up to `300 x 300`, a single alternating path can span tens of thousands of cells. Implementing augmenting-path DFS recursively hits the default call-stack limit in Python, Java, JavaScript, and other runtimes; use an iterative BFS or an explicit stack for DFS instead.

### Including Diagonal Neighbors

Two `1` cells conflict only when they share an edge (up, down, left, or right). Adding diagonal neighbors breaks both the problem constraints and the checkerboard bipartition of the grid.
