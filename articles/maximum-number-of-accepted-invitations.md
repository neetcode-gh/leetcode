## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Bipartite Graphs** - Modeling relationships between two disjoint groups (boys and girls) as a bipartite graph
- **Depth First Search (DFS) & Breadth First Search (BFS)** - Traversing graphs and building shortest-path level graphs
- **Augmenting Paths** - Reassigning existing matches along alternating paths to increase matching size

---

## 1. Kuhn's Algorithm (DFS Augmenting Paths)

### Intuition

This problem asks for the **maximum bipartite matching** between `m` boys and `n` girls, where an edge `(boy, girl)` exists if `grid[boy][girl] == 1`. Greedily assigning each boy to his first available girl can fail (as shown in Example 1) because locking in an early match can block a later boy who has no other choice.

Kuhn's algorithm fixes this by searching for an **augmenting path** for each boy using DFS. When boy `u` considers girl `v`, either `v` is currently unmatched, or we ask her current partner `matchGirl[v]` to recursively look for another available girl (without revisiting girls already checked in this DFS). If an augmenting path is found, reassigning every edge along that path increases the total number of matched pairs by `1`.

### Algorithm

1. Initialize an array `matchGirl` of length `n` filled with `-1` to record which boy is currently matched with each girl.
2. Define a recursive helper `augment(boy, seen)`:
   - For each `girl` from `0` to `n - 1`:
     - If `grid[boy][girl] == 1` and `seen[girl]` is `false`:
       - Mark `seen[girl] = true`.
       - If `matchGirl[girl] == -1` or `augment(matchGirl[girl], seen)` returns `true`:
         - Set `matchGirl[girl] = boy` and return `true`.
   - Return `false`.
3. Loop `boy` from `0` to `m - 1`, creating a fresh `seen` array of size `n` for each boy, and increment `accepted` whenever `augment(boy, seen)` returns `true`.
4. Return `accepted`.

::tabs-start

```python
class Solution:
    def maximumInvitations(self, grid: List[List[int]]) -> int:
        m, n = len(grid), len(grid[0])
        match_girl = [-1] * n

        def augment(boy: int, seen: List[bool]) -> bool:
            for girl in range(n):
                if grid[boy][girl] == 1 and not seen[girl]:
                    seen[girl] = True
                    if match_girl[girl] == -1 or augment(match_girl[girl], seen):
                        match_girl[girl] = boy
                        return True
            return False

        accepted = 0
        for boy in range(m):
            if augment(boy, [False] * n):
                accepted += 1
        return accepted
```

```java
class Solution {
    private boolean augment(int boy, int[][] grid, int[] matchGirl, boolean[] seen) {
        for (int girl = 0; girl < matchGirl.length; girl++) {
            if (grid[boy][girl] == 1 && !seen[girl]) {
                seen[girl] = true;
                if (matchGirl[girl] == -1 || augment(matchGirl[girl], grid, matchGirl, seen)) {
                    matchGirl[girl] = boy;
                    return true;
                }
            }
        }
        return false;
    }

    public int maximumInvitations(int[][] grid) {
        int m = grid.length, n = grid[0].length;
        int[] matchGirl = new int[n];
        Arrays.fill(matchGirl, -1);

        int accepted = 0;
        for (int boy = 0; boy < m; boy++) {
            if (augment(boy, grid, matchGirl, new boolean[n])) {
                accepted++;
            }
        }
        return accepted;
    }
}
```

```cpp
class Solution {
    bool augment(int boy, const vector<vector<int>>& grid, vector<int>& matchGirl, vector<bool>& seen) {
        for (int girl = 0; girl < (int)matchGirl.size(); girl++) {
            if (grid[boy][girl] == 1 && !seen[girl]) {
                seen[girl] = true;
                if (matchGirl[girl] == -1 || augment(matchGirl[girl], grid, matchGirl, seen)) {
                    matchGirl[girl] = boy;
                    return true;
                }
            }
        }
        return false;
    }

public:
    int maximumInvitations(vector<vector<int>>& grid) {
        int m = grid.size(), n = grid[0].size();
        vector<int> matchGirl(n, -1);

        int accepted = 0;
        for (int boy = 0; boy < m; boy++) {
            vector<bool> seen(n, false);
            if (augment(boy, grid, matchGirl, seen)) {
                accepted++;
            }
        }
        return accepted;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[][]} grid
     * @return {number}
     */
    maximumInvitations(grid) {
        const m = grid.length;
        const n = grid[0].length;
        const matchGirl = new Array(n).fill(-1);

        const augment = (boy, seen) => {
            for (let girl = 0; girl < n; girl++) {
                if (grid[boy][girl] === 1 && !seen[girl]) {
                    seen[girl] = true;
                    if (matchGirl[girl] === -1 || augment(matchGirl[girl], seen)) {
                        matchGirl[girl] = boy;
                        return true;
                    }
                }
            }
            return false;
        };

        let accepted = 0;
        for (let boy = 0; boy < m; boy++) {
            if (augment(boy, new Array(n).fill(false))) {
                accepted++;
            }
        }
        return accepted;
    }
}
```

```csharp
public class Solution {
    private bool Augment(int boy, int[][] grid, int[] matchGirl, bool[] seen) {
        for (int girl = 0; girl < matchGirl.Length; girl++) {
            if (grid[boy][girl] == 1 && !seen[girl]) {
                seen[girl] = true;
                if (matchGirl[girl] == -1 || Augment(matchGirl[girl], grid, matchGirl, seen)) {
                    matchGirl[girl] = boy;
                    return true;
                }
            }
        }
        return false;
    }

    public int MaximumInvitations(int[][] grid) {
        int m = grid.Length, n = grid[0].Length;
        int[] matchGirl = new int[n];
        Array.Fill(matchGirl, -1);

        int accepted = 0;
        for (int boy = 0; boy < m; boy++) {
            if (Augment(boy, grid, matchGirl, new bool[n])) {
                accepted++;
            }
        }
        return accepted;
    }
}
```

```go
func maximumInvitations(grid [][]int) int {
    m, n := len(grid), len(grid[0])
    matchGirl := make([]int, n)
    for i := range matchGirl {
        matchGirl[i] = -1
    }

    var augment func(boy int, seen []bool) bool
    augment = func(boy int, seen []bool) bool {
        for girl := 0; girl < n; girl++ {
            if grid[boy][girl] == 1 && !seen[girl] {
                seen[girl] = true
                if matchGirl[girl] == -1 || augment(matchGirl[girl], seen) {
                    matchGirl[girl] = boy
                    return true
                }
            }
        }
        return false
    }

    accepted := 0
    for boy := 0; boy < m; boy++ {
        if augment(boy, make([]bool, n)) {
            accepted++
        }
    }
    return accepted
}
```

```kotlin
class Solution {
    fun maximumInvitations(grid: Array<IntArray>): Int {
        val m = grid.size
        val n = grid[0].size
        val matchGirl = IntArray(n) { -1 }

        fun augment(boy: Int, seen: BooleanArray): Boolean {
            for (girl in 0 until n) {
                if (grid[boy][girl] == 1 && !seen[girl]) {
                    seen[girl] = true
                    if (matchGirl[girl] == -1 || augment(matchGirl[girl], seen)) {
                        matchGirl[girl] = boy
                        return true
                    }
                }
            }
            return false
        }

        var accepted = 0
        for (boy in 0 until m) {
            if (augment(boy, BooleanArray(n))) {
                accepted++
            }
        }
        return accepted
    }
}
```

```swift
class Solution {
    func maximumInvitations(_ grid: [[Int]]) -> Int {
        let m = grid.count
        let n = grid[0].count
        var matchGirl = Array(repeating: -1, count: n)

        func augment(_ boy: Int, _ seen: inout [Bool]) -> Bool {
            for girl in 0..<n {
                if grid[boy][girl] == 1 && !seen[girl] {
                    seen[girl] = true
                    let prevBoy = matchGirl[girl]
                    if prevBoy == -1 || augment(prevBoy, &seen) {
                        matchGirl[girl] = boy
                        return true
                    }
                }
            }
            return false
        }

        var accepted = 0
        for boy in 0..<m {
            var seen = Array(repeating: false, count: n)
            if augment(boy, &seen) {
                accepted += 1
            }
        }
        return accepted
    }
}
```

```rust
impl Solution {
    pub fn maximum_invitations(grid: Vec<Vec<i32>>) -> i32 {
        fn augment(
            boy: usize,
            grid: &[Vec<i32>],
            match_girl: &mut [i32],
            seen: &mut [bool],
        ) -> bool {
            for girl in 0..match_girl.len() {
                if grid[boy][girl] == 1 && !seen[girl] {
                    seen[girl] = true;
                    if match_girl[girl] == -1
                        || augment(match_girl[girl] as usize, grid, match_girl, seen)
                    {
                        match_girl[girl] = boy as i32;
                        return true;
                    }
                }
            }
            false
        }

        let m = grid.len();
        let n = grid[0].len();
        let mut match_girl = vec![-1; n];
        let mut accepted = 0;

        for boy in 0..m {
            let mut seen = vec![false; n];
            if augment(boy, &grid, &mut match_girl, &mut seen) {
                accepted += 1;
            }
        }
        accepted
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[][]} grid
     * @return {number}
     */
    maximumInvitations(grid: number[][]): number {
        const m = grid.length;
        const n = grid[0].length;
        const matchGirl: number[] = new Array(n).fill(-1);

        const augment = (boy: number, seen: boolean[]): boolean => {
            for (let girl = 0; girl < n; girl++) {
                if (grid[boy][girl] === 1 && !seen[girl]) {
                    seen[girl] = true;
                    if (matchGirl[girl] === -1 || augment(matchGirl[girl], seen)) {
                        matchGirl[girl] = boy;
                        return true;
                    }
                }
            }
            return false;
        };

        let accepted = 0;
        for (let boy = 0; boy < m; boy++) {
            if (augment(boy, new Array(n).fill(false))) {
                accepted++;
            }
        }
        return accepted;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(m^2 \cdot n)$
- Space complexity: $O(m + n)$

> Where $m$ is the number of boys and $n$ is the number of girls.

---

## 2. Hopcroft-Karp Algorithm

### Intuition

Kuhn's algorithm finds one augmenting path at a time, potentially taking $O(m)$ DFS phases. The **Hopcroft-Karp algorithm** improves the worst-case runtime to $O(E \sqrt{m + n})$ by finding a maximal set of vertex-disjoint **shortest** augmenting paths in each phase.

Each phase has two stages:

1. **Multi-source BFS** starts simultaneously from all unmatched boys and computes shortest alternating-path distances `dist[u]` to every reachable boy, stopping once it determines the shortest distance `dist[NIL]` to any unmatched girl (represented by sentinel index `NIL = m`).
2. **DFS** follows only shortest-path edges (`dist[pairV[v]] == dist[u] + 1`) to augment along disjoint shortest paths in one sweep, marking dead-end nodes with `dist[u] = INF` so they are never revisited in the same phase.

Because the shortest augmenting path length strictly increases after every phase, at most $O(\sqrt{m + n})$ phases are ever required.

### Algorithm

1. Extract adjacency lists `adj[boy]` containing all girls `girl` where `grid[boy][girl] == 1`.
2. Let `NIL = m`. Initialize `pairU` of size `m` with `-1` (unmatched boys), `pairV` of size `n` with `NIL` (unmatched girls), and `dist` of size `m + 1`.
3. Define `bfs()`:
   - Set `dist[NIL] = INF`. Enqueue all unmatched boys (`pairU[u] == -1`) with `dist[u] = 0`, and set `dist[u] = INF` for matched boys.
   - While the queue is not empty, pop `u`. If `dist[u] < dist[NIL]`, inspect each `v` in `adj[u]`: let `nextU = pairV[v]`. If `dist[nextU] == INF`, set `dist[nextU] = dist[u] + 1`, and enqueue `nextU` if `nextU != NIL`.
   - Return `dist[NIL] != INF`.
4. Define `dfs(u)`:
   - If `u == NIL`, return `true`.
   - For each `v` in `adj[u]`: let `nextU = pairV[v]`. If `dist[nextU] == dist[u] + 1` and `dfs(nextU)` is `true`, assign `pairU[u] = v` and `pairV[v] = u`, and return `true`.
   - Set `dist[u] = INF` to prune dead ends and return `false`.
5. Repeatedly call `bfs()`. While it returns `true`, run `dfs(u)` for every unmatched boy `u` and increment `accepted` on each success.
6. Return `accepted`.

::tabs-start

```python
class Solution:
    def maximumInvitations(self, grid: List[List[int]]) -> int:
        m, n = len(grid), len(grid[0])
        adj = [[v for v in range(n) if grid[u][v] == 1] for u in range(m)]

        NIL = m
        INF = 10**9
        pair_u = [-1] * m
        pair_v = [NIL] * n
        dist = [0] * (m + 1)

        def bfs() -> bool:
            queue = []
            for u in range(m):
                if pair_u[u] == -1:
                    dist[u] = 0
                    queue.append(u)
                else:
                    dist[u] = INF
            dist[NIL] = INF

            head = 0
            while head < len(queue):
                u = queue[head]
                head += 1
                if dist[u] < dist[NIL]:
                    for v in adj[u]:
                        next_u = pair_v[v]
                        if dist[next_u] == INF:
                            dist[next_u] = dist[u] + 1
                            if next_u != NIL:
                                queue.append(next_u)
            return dist[NIL] != INF

        def dfs(u: int) -> bool:
            if u == NIL:
                return True
            for v in adj[u]:
                next_u = pair_v[v]
                if dist[next_u] == dist[u] + 1 and dfs(next_u):
                    pair_u[u] = v
                    pair_v[v] = u
                    return True
            dist[u] = INF
            return False

        accepted = 0
        while bfs():
            for u in range(m):
                if pair_u[u] == -1 and dfs(u):
                    accepted += 1
        return accepted
```

```java
class Solution {
    private static final int INF = 1_000_000_000;

    private boolean bfs(List<Integer>[] adj, int[] pairU, int[] pairV, int[] dist, int m) {
        ArrayDeque<Integer> queue = new ArrayDeque<>();
        for (int u = 0; u < m; u++) {
            if (pairU[u] == -1) {
                dist[u] = 0;
                queue.add(u);
            } else {
                dist[u] = INF;
            }
        }
        dist[m] = INF;

        while (!queue.isEmpty()) {
            int u = queue.poll();
            if (dist[u] < dist[m]) {
                for (int v : adj[u]) {
                    int nextU = pairV[v];
                    if (dist[nextU] == INF) {
                        dist[nextU] = dist[u] + 1;
                        if (nextU != m) {
                            queue.add(nextU);
                        }
                    }
                }
            }
        }
        return dist[m] != INF;
    }

    private boolean dfs(int u, List<Integer>[] adj, int[] pairU, int[] pairV, int[] dist, int m) {
        if (u == m) {
            return true;
        }
        for (int v : adj[u]) {
            int nextU = pairV[v];
            if (dist[nextU] == dist[u] + 1 && dfs(nextU, adj, pairU, pairV, dist, m)) {
                pairU[u] = v;
                pairV[v] = u;
                return true;
            }
        }
        dist[u] = INF;
        return false;
    }

    public int maximumInvitations(int[][] grid) {
        int m = grid.length, n = grid[0].length;
        List<Integer>[] adj = new ArrayList[m];
        for (int u = 0; u < m; u++) {
            adj[u] = new ArrayList<>();
            for (int v = 0; v < n; v++) {
                if (grid[u][v] == 1) {
                    adj[u].add(v);
                }
            }
        }

        int[] pairU = new int[m];
        Arrays.fill(pairU, -1);
        int[] pairV = new int[n];
        Arrays.fill(pairV, m);
        int[] dist = new int[m + 1];

        int accepted = 0;
        while (bfs(adj, pairU, pairV, dist, m)) {
            for (int u = 0; u < m; u++) {
                if (pairU[u] == -1 && dfs(u, adj, pairU, pairV, dist, m)) {
                    accepted++;
                }
            }
        }
        return accepted;
    }
}
```

```cpp
class Solution {
    static constexpr int INF = 1e9;

    bool bfs(const vector<vector<int>>& adj, vector<int>& pairU, vector<int>& pairV, vector<int>& dist, int m) {
        queue<int> q;
        for (int u = 0; u < m; u++) {
            if (pairU[u] == -1) {
                dist[u] = 0;
                q.push(u);
            } else {
                dist[u] = INF;
            }
        }
        dist[m] = INF;

        while (!q.empty()) {
            int u = q.front();
            q.pop();
            if (dist[u] < dist[m]) {
                for (int v : adj[u]) {
                    int nextU = pairV[v];
                    if (dist[nextU] == INF) {
                        dist[nextU] = dist[u] + 1;
                        if (nextU != m) {
                            q.push(nextU);
                        }
                    }
                }
            }
        }
        return dist[m] != INF;
    }

    bool dfs(int u, const vector<vector<int>>& adj, vector<int>& pairU, vector<int>& pairV, vector<int>& dist, int m) {
        if (u == m) {
            return true;
        }
        for (int v : adj[u]) {
            int nextU = pairV[v];
            if (dist[nextU] == dist[u] + 1 && dfs(nextU, adj, pairU, pairV, dist, m)) {
                pairU[u] = v;
                pairV[v] = u;
                return true;
            }
        }
        dist[u] = INF;
        return false;
    }

public:
    int maximumInvitations(vector<vector<int>>& grid) {
        int m = grid.size(), n = grid[0].size();
        vector<vector<int>> adj(m);
        for (int u = 0; u < m; u++) {
            for (int v = 0; v < n; v++) {
                if (grid[u][v] == 1) {
                    adj[u].push_back(v);
                }
            }
        }

        vector<int> pairU(m, -1), pairV(n, m), dist(m + 1);
        int accepted = 0;
        while (bfs(adj, pairU, pairV, dist, m)) {
            for (int u = 0; u < m; u++) {
                if (pairU[u] == -1 && dfs(u, adj, pairU, pairV, dist, m)) {
                    accepted++;
                }
            }
        }
        return accepted;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[][]} grid
     * @return {number}
     */
    maximumInvitations(grid) {
        const m = grid.length;
        const n = grid[0].length;
        const adj = Array.from({ length: m }, (_, u) => {
            const list = [];
            for (let v = 0; v < n; v++) {
                if (grid[u][v] === 1) list.push(v);
            }
            return list;
        });

        const NIL = m;
        const INF = 1e9;
        const pairU = new Array(m).fill(-1);
        const pairV = new Array(n).fill(NIL);
        const dist = new Array(m + 1).fill(0);

        const bfs = () => {
            const queue = [];
            for (let u = 0; u < m; u++) {
                if (pairU[u] === -1) {
                    dist[u] = 0;
                    queue.push(u);
                } else {
                    dist[u] = INF;
                }
            }
            dist[NIL] = INF;

            for (let head = 0; head < queue.length; head++) {
                const u = queue[head];
                if (dist[u] < dist[NIL]) {
                    for (const v of adj[u]) {
                        const nextU = pairV[v];
                        if (dist[nextU] === INF) {
                            dist[nextU] = dist[u] + 1;
                            if (nextU !== NIL) {
                                queue.push(nextU);
                            }
                        }
                    }
                }
            }
            return dist[NIL] !== INF;
        };

        const dfs = (u) => {
            if (u === NIL) return true;
            for (const v of adj[u]) {
                const nextU = pairV[v];
                if (dist[nextU] === dist[u] + 1 && dfs(nextU)) {
                    pairU[u] = v;
                    pairV[v] = u;
                    return true;
                }
            }
            dist[u] = INF;
            return false;
        };

        let accepted = 0;
        while (bfs()) {
            for (let u = 0; u < m; u++) {
                if (pairU[u] === -1 && dfs(u)) {
                    accepted++;
                }
            }
        }
        return accepted;
    }
}
```

```csharp
public class Solution {
    private const int INF = 1_000_000_000;

    private bool Bfs(List<int>[] adj, int[] pairU, int[] pairV, int[] dist, int m) {
        var queue = new Queue<int>();
        for (int u = 0; u < m; u++) {
            if (pairU[u] == -1) {
                dist[u] = 0;
                queue.Enqueue(u);
            } else {
                dist[u] = INF;
            }
        }
        dist[m] = INF;

        while (queue.Count > 0) {
            int u = queue.Dequeue();
            if (dist[u] < dist[m]) {
                foreach (int v in adj[u]) {
                    int nextU = pairV[v];
                    if (dist[nextU] == INF) {
                        dist[nextU] = dist[u] + 1;
                        if (nextU != m) {
                            queue.Enqueue(nextU);
                        }
                    }
                }
            }
        }
        return dist[m] != INF;
    }

    private bool Dfs(int u, List<int>[] adj, int[] pairU, int[] pairV, int[] dist, int m) {
        if (u == m) {
            return true;
        }
        foreach (int v in adj[u]) {
            int nextU = pairV[v];
            if (dist[nextU] == dist[u] + 1 && Dfs(nextU, adj, pairU, pairV, dist, m)) {
                pairU[u] = v;
                pairV[v] = u;
                return true;
            }
        }
        dist[u] = INF;
        return false;
    }

    public int MaximumInvitations(int[][] grid) {
        int m = grid.Length, n = grid[0].Length;
        var adj = new List<int>[m];
        for (int u = 0; u < m; u++) {
            adj[u] = new List<int>();
            for (int v = 0; v < n; v++) {
                if (grid[u][v] == 1) {
                    adj[u].Add(v);
                }
            }
        }

        int[] pairU = new int[m];
        Array.Fill(pairU, -1);
        int[] pairV = new int[n];
        Array.Fill(pairV, m);
        int[] dist = new int[m + 1];

        int accepted = 0;
        while (Bfs(adj, pairU, pairV, dist, m)) {
            for (int u = 0; u < m; u++) {
                if (pairU[u] == -1 && Dfs(u, adj, pairU, pairV, dist, m)) {
                    accepted++;
                }
            }
        }
        return accepted;
    }
}
```

```go
func maximumInvitations(grid [][]int) int {
    m, n := len(grid), len(grid[0])
    adj := make([][]int, m)
    for u := 0; u < m; u++ {
        for v := 0; v < n; v++ {
            if grid[u][v] == 1 {
                adj[u] = append(adj[u], v)
            }
        }
    }

    const inf = 1_000_000_000
    pairU := make([]int, m)
    for u := range pairU {
        pairU[u] = -1
    }
    pairV := make([]int, n)
    for v := range pairV {
        pairV[v] = m
    }
    dist := make([]int, m+1)

    bfs := func() bool {
        queue := make([]int, 0, m)
        for u := 0; u < m; u++ {
            if pairU[u] == -1 {
                dist[u] = 0
                queue = append(queue, u)
            } else {
                dist[u] = inf
            }
        }
        dist[m] = inf

        for head := 0; head < len(queue); head++ {
            u := queue[head]
            if dist[u] < dist[m] {
                for _, v := range adj[u] {
                    nextU := pairV[v]
                    if dist[nextU] == inf {
                        dist[nextU] = dist[u] + 1
                        if nextU != m {
                            queue = append(queue, nextU)
                        }
                    }
                }
            }
        }
        return dist[m] != inf
    }

    var dfs func(u int) bool
    dfs = func(u int) bool {
        if u == m {
            return true
        }
        for _, v := range adj[u] {
            nextU := pairV[v]
            if dist[nextU] == dist[u]+1 && dfs(nextU) {
                pairU[u] = v
                pairV[v] = u
                return true
            }
        }
        dist[u] = inf
        return false
    }

    accepted := 0
    for bfs() {
        for u := 0; u < m; u++ {
            if pairU[u] == -1 && dfs(u) {
                accepted++
            }
        }
    }
    return accepted
}
```

```kotlin
class Solution {
    fun maximumInvitations(grid: Array<IntArray>): Int {
        val m = grid.size
        val n = grid[0].size
        val adj = Array(m) { u ->
            val list = mutableListOf<Int>()
            for (v in 0 until n) {
                if (grid[u][v] == 1) list.add(v)
            }
            list
        }

        val inf = 1_000_000_000
        val pairU = IntArray(m) { -1 }
        val pairV = IntArray(n) { m }
        val dist = IntArray(m + 1)

        fun bfs(): Boolean {
            val queue = ArrayDeque<Int>()
            for (u in 0 until m) {
                if (pairU[u] == -1) {
                    dist[u] = 0
                    queue.add(u)
                } else {
                    dist[u] = inf
                }
            }
            dist[m] = inf

            while (queue.isNotEmpty()) {
                val u = queue.removeFirst()
                if (dist[u] < dist[m]) {
                    for (v in adj[u]) {
                        val nextU = pairV[v]
                        if (dist[nextU] == inf) {
                            dist[nextU] = dist[u] + 1
                            if (nextU != m) {
                                queue.add(nextU)
                            }
                        }
                    }
                }
            }
            return dist[m] != inf
        }

        fun dfs(u: Int): Boolean {
            if (u == m) return true
            for (v in adj[u]) {
                val nextU = pairV[v]
                if (dist[nextU] == dist[u] + 1 && dfs(nextU)) {
                    pairU[u] = v
                    pairV[v] = u
                    return true
                }
            }
            dist[u] = inf
            return false
        }

        var accepted = 0
        while (bfs()) {
            for (u in 0 until m) {
                if (pairU[u] == -1 && dfs(u)) {
                    accepted++
                }
            }
        }
        return accepted
    }
}
```

```swift
class Solution {
    func maximumInvitations(_ grid: [[Int]]) -> Int {
        let m = grid.count
        let n = grid[0].count
        var adj = Array(repeating: [Int](), count: m)
        for u in 0..<m {
            for v in 0..<n {
                if grid[u][v] == 1 {
                    adj[u].append(v)
                }
            }
        }

        let inf = 1_000_000_000
        var pairU = Array(repeating: -1, count: m)
        var pairV = Array(repeating: m, count: n)
        var dist = Array(repeating: 0, count: m + 1)

        func bfs() -> Bool {
            var queue = [Int]()
            queue.reserveCapacity(m)
            for u in 0..<m {
                if pairU[u] == -1 {
                    dist[u] = 0
                    queue.append(u)
                } else {
                    dist[u] = inf
                }
            }
            dist[m] = inf

            var head = 0
            while head < queue.count {
                let u = queue[head]
                head += 1
                if dist[u] < dist[m] {
                    for v in adj[u] {
                        let nextU = pairV[v]
                        if dist[nextU] == inf {
                            dist[nextU] = dist[u] + 1
                            if nextU != m {
                                queue.append(nextU)
                            }
                        }
                    }
                }
            }
            return dist[m] != inf
        }

        func dfs(_ u: Int) -> Bool {
            if u == m { return true }
            for v in adj[u] {
                let nextU = pairV[v]
                if dist[nextU] == dist[u] + 1 && dfs(nextU) {
                    pairU[u] = v
                    pairV[v] = u
                    return true
                }
            }
            dist[u] = inf
            return false
        }

        var accepted = 0
        while bfs() {
            for u in 0..<m {
                if pairU[u] == -1 && dfs(u) {
                    accepted += 1
                }
            }
        }
        return accepted
    }
}
```

```rust
impl Solution {
    pub fn maximum_invitations(grid: Vec<Vec<i32>>) -> i32 {
        const INF: i32 = 1_000_000_000;
        let m = grid.len();
        let n = grid[0].len();

        let mut adj = vec![vec![]; m];
        for u in 0..m {
            for v in 0..n {
                if grid[u][v] == 1 {
                    adj[u].push(v);
                }
            }
        }

        let mut pair_u = vec![usize::MAX; m];
        let mut pair_v = vec![m; n];
        let mut dist = vec![0; m + 1];

        fn bfs(
            adj: &[Vec<usize>],
            pair_u: &[usize],
            pair_v: &[usize],
            dist: &mut [i32],
            m: usize,
        ) -> bool {
            let mut queue = Vec::with_capacity(m);
            for u in 0..m {
                if pair_u[u] == usize::MAX {
                    dist[u] = 0;
                    queue.push(u);
                } else {
                    dist[u] = INF;
                }
            }
            dist[m] = INF;

            let mut head = 0;
            while head < queue.len() {
                let u = queue[head];
                head += 1;
                if dist[u] < dist[m] {
                    for &v in &adj[u] {
                        let next_u = pair_v[v];
                        if dist[next_u] == INF {
                            dist[next_u] = dist[u] + 1;
                            if next_u != m {
                                queue.push(next_u);
                            }
                        }
                    }
                }
            }
            dist[m] != INF
        }

        fn dfs(
            u: usize,
            adj: &[Vec<usize>],
            pair_u: &mut [usize],
            pair_v: &mut [usize],
            dist: &mut [i32],
            m: usize,
        ) -> bool {
            if u == m {
                return true;
            }
            for &v in &adj[u] {
                let next_u = pair_v[v];
                if dist[next_u] == dist[u] + 1 && dfs(next_u, adj, pair_u, pair_v, dist, m) {
                    pair_u[u] = v;
                    pair_v[v] = u;
                    return true;
                }
            }
            dist[u] = INF;
            false
        }

        let mut accepted = 0;
        while bfs(&adj, &pair_u, &pair_v, &mut dist, m) {
            for u in 0..m {
                if pair_u[u] == usize::MAX && dfs(u, &adj, &mut pair_u, &mut pair_v, &mut dist, m) {
                    accepted += 1;
                }
            }
        }
        accepted
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[][]} grid
     * @return {number}
     */
    maximumInvitations(grid: number[][]): number {
        const m = grid.length;
        const n = grid[0].length;
        const adj: number[][] = Array.from({ length: m }, (_, u) => {
            const list: number[] = [];
            for (let v = 0; v < n; v++) {
                if (grid[u][v] === 1) list.push(v);
            }
            return list;
        });

        const NIL = m;
        const INF = 1e9;
        const pairU: number[] = new Array(m).fill(-1);
        const pairV: number[] = new Array(n).fill(NIL);
        const dist: number[] = new Array(m + 1).fill(0);

        const bfs = (): boolean => {
            const queue: number[] = [];
            for (let u = 0; u < m; u++) {
                if (pairU[u] === -1) {
                    dist[u] = 0;
                    queue.push(u);
                } else {
                    dist[u] = INF;
                }
            }
            dist[NIL] = INF;

            for (let head = 0; head < queue.length; head++) {
                const u = queue[head];
                if (dist[u] < dist[NIL]) {
                    for (const v of adj[u]) {
                        const nextU = pairV[v];
                        if (dist[nextU] === INF) {
                            dist[nextU] = dist[u] + 1;
                            if (nextU !== NIL) {
                                queue.push(nextU);
                            }
                        }
                    }
                }
            }
            return dist[NIL] !== INF;
        };

        const dfs = (u: number): boolean => {
            if (u === NIL) return true;
            for (const v of adj[u]) {
                const nextU = pairV[v];
                if (dist[nextU] === dist[u] + 1 && dfs(nextU)) {
                    pairU[u] = v;
                    pairV[v] = u;
                    return true;
                }
            }
            dist[u] = INF;
            return false;
        };

        let accepted = 0;
        while (bfs()) {
            for (let u = 0; u < m; u++) {
                if (pairU[u] === -1 && dfs(u)) {
                    accepted++;
                }
            }
        }
        return accepted;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(m \cdot n + E \sqrt{m + n})$
- Space complexity: $O(m + n + E)$

> Where $m$ is the number of boys, $n$ is the number of girls, and $E \le m \cdot n$ is the number of `1` entries in `grid`.

---

## Common Pitfalls

### Greedy Matching Without Reassignment

Matching each boy to the first unmatched girl he can invite fails even on tiny grids like `[[1, 1], [1, 0]]`, where assigning boy `0` to girl `0` leaves boy `1` unmatched. You must allow existing matches to be reassigned along augmenting paths.

### Reusing the `seen` Array Across Different Boys in Kuhn's Algorithm

In Kuhn's algorithm, `seen` only prevents infinite cycles within a **single** boy's DFS search. Sharing a single `seen` array across all boys permanently blocks girls who could have been reassigned for later boys; reset `seen` before each boy's DFS.

### Forgetting Dead-End Pruning in Hopcroft-Karp

In Hopcroft-Karp's DFS stage, setting `dist[u] = INF` when boy `u` cannot reach `NIL` prevents later DFS calls in the same phase from repeatedly exploring the same failing subgraph. Omitting this line degrades the worst-case time complexity from $O(E \sqrt{m + n})$ to exponential.
