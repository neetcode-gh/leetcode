## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Graph Representation** - Building and traversing an undirected adjacency list
- **2-D Dynamic Programming** - Formulating state transitions over two dimensions (step index and current node)
- **Path Reconstruction** - Backtracking or following optimal choices through a DP table to recover an optimal solution

---

## 1. Dynamic Programming (Top-Down)

### Intuition

At each position `i` of `targetPath`, the edit distance of the remaining walk depends only on the current position `i` and the current city `u`, not on how we arrived at `u`. Because the graph is undirected and cities may be revisited, this defines a state space of size $m \times n$ where $m$ is `targetPath.length`.

We define `dfs(i, u)` as the minimum edit distance for matching `targetPath[i .. m - 1]` starting from city `u`. The cost at step `i` is `0` if `names[u] == targetPath[i]` and `1` otherwise, plus the minimum `dfs(i + 1, v)` across all neighbors `v` of `u`. By recording the best next neighbor in a `nextCity` table alongside our memoization table, we can start from the optimal city at index `0` and follow `nextCity` pointers to reconstruct the walk.

### Algorithm

1. Build an undirected adjacency list `adj` of size `n` from `roads`.
2. Allocate memoization tables `memo[m][n]` and `nextCity[m][n]`, both initialized to `-1`.
3. Define `dfs(i, u)`:
   - If `memo[i][u] != -1`, return `memo[i][u]`.
   - Set `cost = 0` if `names[u] == targetPath[i]`, else `1`.
   - If `i == m - 1`, store and return `memo[i][u] = cost`.
   - Iterate over every neighbor `v` in `adj[u]`, compute `dfs(i + 1, v)`, and track the minimum distance `bestDist` along with the corresponding neighbor `bestNext`.
   - Store `nextCity[i][u] = bestNext` and `memo[i][u] = cost + bestDist`, then return it.
4. Evaluate `dfs(0, u)` for every city `u` from `0` to `n - 1` and pick the starting city `curr` with the smallest edit distance.
5. Reconstruct the answer of length `m` by repeatedly appending `curr` and advancing `curr = nextCity[i][curr]`.

::tabs-start

```python
class Solution:
    def mostSimilar(
        self, n: int, roads: List[List[int]], names: List[str], targetPath: List[str]
    ) -> List[int]:
        adj = [[] for _ in range(n)]
        for u, v in roads:
            adj[u].append(v)
            adj[v].append(u)

        m = len(targetPath)
        memo = [[-1] * n for _ in range(m)]
        next_city = [[-1] * n for _ in range(m)]

        def dfs(i: int, u: int) -> int:
            if memo[i][u] != -1:
                return memo[i][u]
            cost = 0 if names[u] == targetPath[i] else 1
            if i == m - 1:
                memo[i][u] = cost
                return cost

            best_dist = m + 1
            best_next = -1
            for v in adj[u]:
                cand = dfs(i + 1, v)
                if cand < best_dist:
                    best_dist = cand
                    best_next = v

            next_city[i][u] = best_next
            memo[i][u] = cost + best_dist
            return memo[i][u]

        start = 0
        best_total = m + 1
        for u in range(n):
            cand = dfs(0, u)
            if cand < best_total:
                best_total = cand
                start = u

        res = []
        curr = start
        for i in range(m):
            res.append(curr)
            curr = next_city[i][curr]
        return res
```

```java
class Solution {
    private List<Integer>[] adj;
    private String[] names;
    private String[] targetPath;
    private int[][] memo;
    private int[][] nextCity;
    private int m;

    public List<Integer> mostSimilar(int n, int[][] roads, String[] names, String[] targetPath) {
        this.adj = new ArrayList[n];
        for (int u = 0; u < n; u++) {
            adj[u] = new ArrayList<>();
        }
        for (int[] road : roads) {
            adj[road[0]].add(road[1]);
            adj[road[1]].add(road[0]);
        }

        this.names = names;
        this.targetPath = targetPath;
        this.m = targetPath.length;
        this.memo = new int[m][n];
        this.nextCity = new int[m][n];
        for (int i = 0; i < m; i++) {
            Arrays.fill(memo[i], -1);
            Arrays.fill(nextCity[i], -1);
        }

        int start = 0;
        int bestTotal = m + 1;
        for (int u = 0; u < n; u++) {
            int cand = dfs(0, u);
            if (cand < bestTotal) {
                bestTotal = cand;
                start = u;
            }
        }

        List<Integer> res = new ArrayList<>();
        int curr = start;
        for (int i = 0; i < m; i++) {
            res.add(curr);
            curr = nextCity[i][curr];
        }
        return res;
    }

    private int dfs(int i, int u) {
        if (memo[i][u] != -1) {
            return memo[i][u];
        }
        int cost = names[u].equals(targetPath[i]) ? 0 : 1;
        if (i == m - 1) {
            return memo[i][u] = cost;
        }

        int bestDist = m + 1;
        int bestNext = -1;
        for (int v : adj[u]) {
            int cand = dfs(i + 1, v);
            if (cand < bestDist) {
                bestDist = cand;
                bestNext = v;
            }
        }

        nextCity[i][u] = bestNext;
        return memo[i][u] = cost + bestDist;
    }
}
```

```cpp
class Solution {
public:
    vector<int> mostSimilar(int n, vector<vector<int>>& roads, vector<string>& names, vector<string>& targetPath) {
        vector<vector<int>> adj(n);
        for (const auto& road : roads) {
            adj[road[0]].push_back(road[1]);
            adj[road[1]].push_back(road[0]);
        }

        int m = targetPath.size();
        vector<vector<int>> memo(m, vector<int>(n, -1));
        vector<vector<int>> nextCity(m, vector<int>(n, -1));

        function<int(int, int)> dfs = [&](int i, int u) -> int {
            if (memo[i][u] != -1) {
                return memo[i][u];
            }
            int cost = (names[u] == targetPath[i]) ? 0 : 1;
            if (i == m - 1) {
                return memo[i][u] = cost;
            }

            int bestDist = m + 1;
            int bestNext = -1;
            for (int v : adj[u]) {
                int cand = dfs(i + 1, v);
                if (cand < bestDist) {
                    bestDist = cand;
                    bestNext = v;
                }
            }

            nextCity[i][u] = bestNext;
            return memo[i][u] = cost + bestDist;
        };

        int start = 0;
        int bestTotal = m + 1;
        for (int u = 0; u < n; u++) {
            int cand = dfs(0, u);
            if (cand < bestTotal) {
                bestTotal = cand;
                start = u;
            }
        }

        vector<int> res;
        res.reserve(m);
        int curr = start;
        for (int i = 0; i < m; i++) {
            res.push_back(curr);
            curr = nextCity[i][curr];
        }
        return res;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number} n
     * @param {number[][]} roads
     * @param {string[]} names
     * @param {string[]} targetPath
     * @return {number[]}
     */
    mostSimilar(n, roads, names, targetPath) {
        const adj = Array.from({ length: n }, () => []);
        for (const [u, v] of roads) {
            adj[u].push(v);
            adj[v].push(u);
        }

        const m = targetPath.length;
        const memo = Array.from({ length: m }, () => Array(n).fill(-1));
        const nextCity = Array.from({ length: m }, () => Array(n).fill(-1));

        const dfs = (i, u) => {
            if (memo[i][u] !== -1) {
                return memo[i][u];
            }
            const cost = names[u] === targetPath[i] ? 0 : 1;
            if (i === m - 1) {
                memo[i][u] = cost;
                return cost;
            }

            let bestDist = m + 1;
            let bestNext = -1;
            for (const v of adj[u]) {
                const cand = dfs(i + 1, v);
                if (cand < bestDist) {
                    bestDist = cand;
                    bestNext = v;
                }
            }

            nextCity[i][u] = bestNext;
            memo[i][u] = cost + bestDist;
            return memo[i][u];
        };

        let start = 0;
        let bestTotal = m + 1;
        for (let u = 0; u < n; u++) {
            const cand = dfs(0, u);
            if (cand < bestTotal) {
                bestTotal = cand;
                start = u;
            }
        }

        const res = [];
        let curr = start;
        for (let i = 0; i < m; i++) {
            res.push(curr);
            curr = nextCity[i][curr];
        }
        return res;
    }
}
```

```csharp
public class Solution {
    public IList<int> MostSimilar(int n, int[][] roads, string[] names, string[] targetPath) {
        var adj = new List<int>[n];
        for (int u = 0; u < n; u++) {
            adj[u] = new List<int>();
        }
        foreach (var road in roads) {
            adj[road[0]].Add(road[1]);
            adj[road[1]].Add(road[0]);
        }

        int m = targetPath.Length;
        var memo = new int[m, n];
        var nextCity = new int[m, n];
        for (int i = 0; i < m; i++) {
            for (int u = 0; u < n; u++) {
                memo[i, u] = -1;
                nextCity[i, u] = -1;
            }
        }

        int Dfs(int i, int u) {
            if (memo[i, u] != -1) {
                return memo[i, u];
            }
            int cost = names[u] == targetPath[i] ? 0 : 1;
            if (i == m - 1) {
                return memo[i, u] = cost;
            }

            int bestDist = m + 1;
            int bestNext = -1;
            foreach (int v in adj[u]) {
                int cand = Dfs(i + 1, v);
                if (cand < bestDist) {
                    bestDist = cand;
                    bestNext = v;
                }
            }

            nextCity[i, u] = bestNext;
            return memo[i, u] = cost + bestDist;
        }

        int start = 0;
        int bestTotal = m + 1;
        for (int u = 0; u < n; u++) {
            int cand = Dfs(0, u);
            if (cand < bestTotal) {
                bestTotal = cand;
                start = u;
            }
        }

        var res = new List<int>();
        int curr = start;
        for (int i = 0; i < m; i++) {
            res.Add(curr);
            curr = nextCity[i, curr];
        }
        return res;
    }
}
```

```go
func mostSimilar(n int, roads [][]int, names []string, targetPath []string) []int {
    adj := make([][]int, n)
    for _, road := range roads {
        adj[road[0]] = append(adj[road[0]], road[1])
        adj[road[1]] = append(adj[road[1]], road[0])
    }

    m := len(targetPath)
    memo := make([][]int, m)
    nextCity := make([][]int, m)
    for i := 0; i < m; i++ {
        memo[i] = make([]int, n)
        nextCity[i] = make([]int, n)
        for u := 0; u < n; u++ {
            memo[i][u] = -1
            nextCity[i][u] = -1
        }
    }

    var dfs func(i, u int) int
    dfs = func(i, u int) int {
        if memo[i][u] != -1 {
            return memo[i][u]
        }
        cost := 0
        if names[u] != targetPath[i] {
            cost = 1
        }
        if i == m-1 {
            memo[i][u] = cost
            return cost
        }

        bestDist := m + 1
        bestNext := -1
        for _, v := range adj[u] {
            cand := dfs(i+1, v)
            if cand < bestDist {
                bestDist = cand
                bestNext = v
            }
        }

        nextCity[i][u] = bestNext
        memo[i][u] = cost + bestDist
        return memo[i][u]
    }

    start := 0
    bestTotal := m + 1
    for u := 0; u < n; u++ {
        cand := dfs(0, u)
        if cand < bestTotal {
            bestTotal = cand
            start = u
        }
    }

    res := make([]int, m)
    curr := start
    for i := 0; i < m; i++ {
        res[i] = curr
        curr = nextCity[i][curr]
    }
    return res
}
```

```kotlin
class Solution {
    fun mostSimilar(
        n: Int,
        roads: Array<IntArray>,
        names: Array<String>,
        targetPath: Array<String>
    ): List<Int> {
        val adj = Array(n) { mutableListOf<Int>() }
        for (road in roads) {
            adj[road[0]].add(road[1])
            adj[road[1]].add(road[0])
        }

        val m = targetPath.size
        val memo = Array(m) { IntArray(n) { -1 } }
        val nextCity = Array(m) { IntArray(n) { -1 } }

        fun dfs(i: Int, u: Int): Int {
            if (memo[i][u] != -1) {
                return memo[i][u]
            }
            val cost = if (names[u] == targetPath[i]) 0 else 1
            if (i == m - 1) {
                memo[i][u] = cost
                return cost
            }

            var bestDist = m + 1
            var bestNext = -1
            for (v in adj[u]) {
                val cand = dfs(i + 1, v)
                if (cand < bestDist) {
                    bestDist = cand
                    bestNext = v
                }
            }

            nextCity[i][u] = bestNext
            memo[i][u] = cost + bestDist
            return memo[i][u]
        }

        var start = 0
        var bestTotal = m + 1
        for (u in 0 until n) {
            val cand = dfs(0, u)
            if (cand < bestTotal) {
                bestTotal = cand
                start = u
            }
        }

        val res = mutableListOf<Int>()
        var curr = start
        for (i in 0 until m) {
            res.add(curr)
            curr = nextCity[i][curr]
        }
        return res
    }
}
```

```swift
class Solution {
    func mostSimilar(_ n: Int, _ roads: [[Int]], _ names: [String], _ targetPath: [String]) -> [Int] {
        var adj = Array(repeating: [Int](), count: n)
        for road in roads {
            adj[road[0]].append(road[1])
            adj[road[1]].append(road[0])
        }

        let m = targetPath.count
        var memo = Array(repeating: Array(repeating: -1, count: n), count: m)
        var nextCity = Array(repeating: Array(repeating: -1, count: n), count: m)

        func dfs(_ i: Int, _ u: Int) -> Int {
            if memo[i][u] != -1 {
                return memo[i][u]
            }
            let cost = names[u] == targetPath[i] ? 0 : 1
            if i == m - 1 {
                memo[i][u] = cost
                return cost
            }

            var bestDist = m + 1
            var bestNext = -1
            for v in adj[u] {
                let cand = dfs(i + 1, v)
                if cand < bestDist {
                    bestDist = cand
                    bestNext = v
                }
            }

            nextCity[i][u] = bestNext
            memo[i][u] = cost + bestDist
            return memo[i][u]
        }

        var start = 0
        var bestTotal = m + 1
        for u in 0..<n {
            let cand = dfs(0, u)
            if cand < bestTotal {
                bestTotal = cand
                start = u
            }
        }

        var res = [Int]()
        res.reserveCapacity(m)
        var curr = start
        for i in 0..<m {
            res.append(curr)
            curr = nextCity[i][curr]
        }
        return res
    }
}
```

```rust
impl Solution {
    pub fn most_similar(
        n: i32,
        roads: Vec<Vec<i32>>,
        names: Vec<String>,
        target_path: Vec<String>,
    ) -> Vec<i32> {
        let n = n as usize;
        let m = target_path.len();
        let mut adj = vec![vec![]; n];
        for road in roads {
            let u = road[0] as usize;
            let v = road[1] as usize;
            adj[u].push(v);
            adj[v].push(u);
        }

        let mut memo = vec![vec![-1i32; n]; m];
        let mut next_city = vec![vec![0usize; n]; m];

        fn dfs(
            i: usize,
            u: usize,
            adj: &[Vec<usize>],
            names: &[String],
            target_path: &[String],
            memo: &mut [Vec<i32>],
            next_city: &mut [Vec<usize>],
        ) -> i32 {
            if memo[i][u] != -1 {
                return memo[i][u];
            }
            let cost = i32::from(names[u] != target_path[i]);
            if i + 1 == target_path.len() {
                memo[i][u] = cost;
                return cost;
            }

            let mut best_dist = (target_path.len() + 1) as i32;
            let mut best_next = 0;
            for &v in &adj[u] {
                let cand = dfs(i + 1, v, adj, names, target_path, memo, next_city);
                if cand < best_dist {
                    best_dist = cand;
                    best_next = v;
                }
            }

            next_city[i][u] = best_next;
            memo[i][u] = cost + best_dist;
            memo[i][u]
        }

        let mut start = 0;
        let mut best_total = (m + 1) as i32;
        for u in 0..n {
            let cand = dfs(0, u, &adj, &names, &target_path, &mut memo, &mut next_city);
            if cand < best_total {
                best_total = cand;
                start = u;
            }
        }

        let mut res = Vec::with_capacity(m);
        let mut curr = start;
        for i in 0..m {
            res.push(curr as i32);
            curr = next_city[i][curr];
        }
        res
    }
}
```

```typescript
class Solution {
    /**
     * @param {number} n
     * @param {number[][]} roads
     * @param {string[]} names
     * @param {string[]} targetPath
     * @return {number[]}
     */
    mostSimilar(
        n: number,
        roads: number[][],
        names: string[],
        targetPath: string[],
    ): number[] {
        const adj: number[][] = Array.from({ length: n }, () => []);
        for (const [u, v] of roads) {
            adj[u].push(v);
            adj[v].push(u);
        }

        const m = targetPath.length;
        const memo: number[][] = Array.from({ length: m }, () =>
            Array(n).fill(-1),
        );
        const nextCity: number[][] = Array.from({ length: m }, () =>
            Array(n).fill(-1),
        );

        const dfs = (i: number, u: number): number => {
            if (memo[i][u] !== -1) {
                return memo[i][u];
            }
            const cost = names[u] === targetPath[i] ? 0 : 1;
            if (i === m - 1) {
                memo[i][u] = cost;
                return cost;
            }

            let bestDist = m + 1;
            let bestNext = -1;
            for (const v of adj[u]) {
                const cand = dfs(i + 1, v);
                if (cand < bestDist) {
                    bestDist = cand;
                    bestNext = v;
                }
            }

            nextCity[i][u] = bestNext;
            memo[i][u] = cost + bestDist;
            return memo[i][u];
        };

        let start = 0;
        let bestTotal = m + 1;
        for (let u = 0; u < n; u++) {
            const cand = dfs(0, u);
            if (cand < bestTotal) {
                bestTotal = cand;
                start = u;
            }
        }

        const res: number[] = [];
        let curr = start;
        for (let i = 0; i < m; i++) {
            res.push(curr);
            curr = nextCity[i][curr];
        }
        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(m \cdot (n + E))$
- Space complexity: $O(m \cdot n + E)$

> Where $n$ is the number of cities, $E$ is the number of roads, and $m$ is the length of `targetPath`. Each state `(i, u)` is computed once and iterates over the degree of `u`, summing to $2E$ edge checks per step `i`.

---

## 2. Dynamic Programming (Bottom-Up)

### Intuition

We can eliminate recursion overhead by filling the DP table bottom-up from the last step `i = m - 1` back to `0`. Here `dp[i][u]` represents the minimum edit distance for matching `targetPath[i .. m - 1]` starting at city `u`.

Filling backward also removes the need for a separate `nextCity` table. Once `dp` is computed, we pick the starting city `u` that minimizes `dp[0][u]`, and at each subsequent step `i` from `1` to `m - 1`, we simply pick the neighbor `v` of `u` that minimizes `dp[i][v]`.

### Algorithm

1. Build an undirected adjacency list `adj` of size `n` from `roads`.
2. Create a 2D array `dp` of size `m x n`.
3. For `i` from `m - 1` down to `0`:
   - For each city `u` from `0` to `n - 1`:
     - If `i == m - 1`, set `best = 0`; otherwise set `best = min(dp[i + 1][v] for v in adj[u])`.
     - Set `dp[i][u] = best + (0 if names[u] == targetPath[i] else 1)`.
4. Find the city `curr` with the minimum `dp[0][curr]` and add it to `res`.
5. For `i` from `1` to `m - 1`:
   - Choose a neighbor `bestNext` of `curr` with the minimum `dp[i][bestNext]`.
   - Set `curr = bestNext` and append it to `res`.
6. Return `res`.

::tabs-start

```python
class Solution:
    def mostSimilar(
        self, n: int, roads: List[List[int]], names: List[str], targetPath: List[str]
    ) -> List[int]:
        adj = [[] for _ in range(n)]
        for u, v in roads:
            adj[u].append(v)
            adj[v].append(u)

        m = len(targetPath)
        dp = [[0] * n for _ in range(m)]

        for i in range(m - 1, -1, -1):
            for u in range(n):
                cost = 0 if names[u] == targetPath[i] else 1
                if i == m - 1:
                    dp[i][u] = cost
                else:
                    dp[i][u] = cost + min(dp[i + 1][v] for v in adj[u])

        curr = min(range(n), key=lambda u: dp[0][u])
        res = [curr]
        for i in range(1, m):
            curr = min(adj[curr], key=lambda v: dp[i][v])
            res.append(curr)
        return res
```

```java
class Solution {
    public List<Integer> mostSimilar(int n, int[][] roads, String[] names, String[] targetPath) {
        List<Integer>[] adj = new ArrayList[n];
        for (int u = 0; u < n; u++) {
            adj[u] = new ArrayList<>();
        }
        for (int[] road : roads) {
            adj[road[0]].add(road[1]);
            adj[road[1]].add(road[0]);
        }

        int m = targetPath.length;
        int[][] dp = new int[m][n];
        for (int i = m - 1; i >= 0; i--) {
            for (int u = 0; u < n; u++) {
                int best = 0;
                if (i + 1 < m) {
                    best = m + 1;
                    for (int v : adj[u]) {
                        best = Math.min(best, dp[i + 1][v]);
                    }
                }
                dp[i][u] = best + (names[u].equals(targetPath[i]) ? 0 : 1);
            }
        }

        int curr = 0;
        for (int u = 1; u < n; u++) {
            if (dp[0][u] < dp[0][curr]) {
                curr = u;
            }
        }

        List<Integer> res = new ArrayList<>();
        res.add(curr);
        for (int i = 1; i < m; i++) {
            int bestNext = adj[curr].get(0);
            for (int v : adj[curr]) {
                if (dp[i][v] < dp[i][bestNext]) {
                    bestNext = v;
                }
            }
            curr = bestNext;
            res.add(curr);
        }
        return res;
    }
}
```

```cpp
class Solution {
public:
    vector<int> mostSimilar(int n, vector<vector<int>>& roads, vector<string>& names, vector<string>& targetPath) {
        vector<vector<int>> adj(n);
        for (const auto& road : roads) {
            adj[road[0]].push_back(road[1]);
            adj[road[1]].push_back(road[0]);
        }

        int m = targetPath.size();
        vector<vector<int>> dp(m, vector<int>(n, 0));
        for (int i = m - 1; i >= 0; i--) {
            for (int u = 0; u < n; u++) {
                int best = 0;
                if (i + 1 < m) {
                    best = m + 1;
                    for (int v : adj[u]) {
                        best = min(best, dp[i + 1][v]);
                    }
                }
                dp[i][u] = best + (names[u] != targetPath[i]);
            }
        }

        int curr = min_element(dp[0].begin(), dp[0].end()) - dp[0].begin();
        vector<int> res = {curr};
        for (int i = 1; i < m; i++) {
            int bestNext = adj[curr][0];
            for (int v : adj[curr]) {
                if (dp[i][v] < dp[i][bestNext]) {
                    bestNext = v;
                }
            }
            curr = bestNext;
            res.push_back(curr);
        }
        return res;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number} n
     * @param {number[][]} roads
     * @param {string[]} names
     * @param {string[]} targetPath
     * @return {number[]}
     */
    mostSimilar(n, roads, names, targetPath) {
        const adj = Array.from({ length: n }, () => []);
        for (const [u, v] of roads) {
            adj[u].push(v);
            adj[v].push(u);
        }

        const m = targetPath.length;
        const dp = Array.from({ length: m }, () => Array(n).fill(0));
        for (let i = m - 1; i >= 0; i--) {
            for (let u = 0; u < n; u++) {
                let best = 0;
                if (i + 1 < m) {
                    best = m + 1;
                    for (const v of adj[u]) {
                        if (dp[i + 1][v] < best) {
                            best = dp[i + 1][v];
                        }
                    }
                }
                dp[i][u] = best + (names[u] === targetPath[i] ? 0 : 1);
            }
        }

        let curr = 0;
        for (let u = 1; u < n; u++) {
            if (dp[0][u] < dp[0][curr]) {
                curr = u;
            }
        }

        const res = [curr];
        for (let i = 1; i < m; i++) {
            let bestNext = adj[curr][0];
            for (const v of adj[curr]) {
                if (dp[i][v] < dp[i][bestNext]) {
                    bestNext = v;
                }
            }
            curr = bestNext;
            res.push(curr);
        }
        return res;
    }
}
```

```csharp
public class Solution {
    public IList<int> MostSimilar(int n, int[][] roads, string[] names, string[] targetPath) {
        var adj = new List<int>[n];
        for (int u = 0; u < n; u++) {
            adj[u] = new List<int>();
        }
        foreach (var road in roads) {
            adj[road[0]].Add(road[1]);
            adj[road[1]].Add(road[0]);
        }

        int m = targetPath.Length;
        var dp = new int[m, n];
        for (int i = m - 1; i >= 0; i--) {
            for (int u = 0; u < n; u++) {
                int best = 0;
                if (i + 1 < m) {
                    best = m + 1;
                    foreach (int v in adj[u]) {
                        best = Math.Min(best, dp[i + 1, v]);
                    }
                }
                dp[i, u] = best + (names[u] == targetPath[i] ? 0 : 1);
            }
        }

        int curr = 0;
        for (int u = 1; u < n; u++) {
            if (dp[0, u] < dp[0, curr]) {
                curr = u;
            }
        }

        var res = new List<int> { curr };
        for (int i = 1; i < m; i++) {
            int bestNext = adj[curr][0];
            foreach (int v in adj[curr]) {
                if (dp[i, v] < dp[i, bestNext]) {
                    bestNext = v;
                }
            }
            curr = bestNext;
            res.Add(curr);
        }
        return res;
    }
}
```

```go
func mostSimilar(n int, roads [][]int, names []string, targetPath []string) []int {
    adj := make([][]int, n)
    for _, road := range roads {
        adj[road[0]] = append(adj[road[0]], road[1])
        adj[road[1]] = append(adj[road[1]], road[0])
    }

    m := len(targetPath)
    dp := make([][]int, m)
    for i := range dp {
        dp[i] = make([]int, n)
    }

    for i := m - 1; i >= 0; i-- {
        for u := 0; u < n; u++ {
            best := 0
            if i+1 < m {
                best = m + 1
                for _, v := range adj[u] {
                    if dp[i+1][v] < best {
                        best = dp[i+1][v]
                    }
                }
            }
            dp[i][u] = best
            if names[u] != targetPath[i] {
                dp[i][u]++
            }
        }
    }

    curr := 0
    for u := 1; u < n; u++ {
        if dp[0][u] < dp[0][curr] {
            curr = u
        }
    }

    res := make([]int, m)
    res[0] = curr
    for i := 1; i < m; i++ {
        bestNext := adj[curr][0]
        for _, v := range adj[curr] {
            if dp[i][v] < dp[i][bestNext] {
                bestNext = v
            }
        }
        curr = bestNext
        res[i] = curr
    }
    return res
}
```

```kotlin
class Solution {
    fun mostSimilar(
        n: Int,
        roads: Array<IntArray>,
        names: Array<String>,
        targetPath: Array<String>
    ): List<Int> {
        val adj = Array(n) { mutableListOf<Int>() }
        for (road in roads) {
            adj[road[0]].add(road[1])
            adj[road[1]].add(road[0])
        }

        val m = targetPath.size
        val dp = Array(m) { IntArray(n) }
        for (i in m - 1 downTo 0) {
            for (u in 0 until n) {
                var best = 0
                if (i + 1 < m) {
                    best = m + 1
                    for (v in adj[u]) {
                        best = minOf(best, dp[i + 1][v])
                    }
                }
                dp[i][u] = best + if (names[u] == targetPath[i]) 0 else 1
            }
        }

        var curr = 0
        for (u in 1 until n) {
            if (dp[0][u] < dp[0][curr]) {
                curr = u
            }
        }

        val res = mutableListOf(curr)
        for (i in 1 until m) {
            var bestNext = adj[curr][0]
            for (v in adj[curr]) {
                if (dp[i][v] < dp[i][bestNext]) {
                    bestNext = v
                }
            }
            curr = bestNext
            res.add(curr)
        }
        return res
    }
}
```

```swift
class Solution {
    func mostSimilar(_ n: Int, _ roads: [[Int]], _ names: [String], _ targetPath: [String]) -> [Int] {
        var adj = Array(repeating: [Int](), count: n)
        for road in roads {
            adj[road[0]].append(road[1])
            adj[road[1]].append(road[0])
        }

        let m = targetPath.count
        var dp = Array(repeating: Array(repeating: 0, count: n), count: m)
        for i in stride(from: m - 1, through: 0, by: -1) {
            for u in 0..<n {
                var best = 0
                if i + 1 < m {
                    best = m + 1
                    for v in adj[u] {
                        if dp[i + 1][v] < best {
                            best = dp[i + 1][v]
                        }
                    }
                }
                dp[i][u] = best + (names[u] == targetPath[i] ? 0 : 1)
            }
        }

        var curr = 0
        for u in 1..<n {
            if dp[0][u] < dp[0][curr] {
                curr = u
            }
        }

        var res = [curr]
        res.reserveCapacity(m)
        for i in 1..<m {
            var bestNext = adj[curr][0]
            for v in adj[curr] {
                if dp[i][v] < dp[i][bestNext] {
                    bestNext = v
                }
            }
            curr = bestNext
            res.append(curr)
        }
        return res
    }
}
```

```rust
impl Solution {
    pub fn most_similar(
        n: i32,
        roads: Vec<Vec<i32>>,
        names: Vec<String>,
        target_path: Vec<String>,
    ) -> Vec<i32> {
        let n = n as usize;
        let m = target_path.len();
        let mut adj = vec![vec![]; n];
        for road in roads {
            let u = road[0] as usize;
            let v = road[1] as usize;
            adj[u].push(v);
            adj[v].push(u);
        }

        let mut dp = vec![vec![0i32; n]; m];
        for i in (0..m).rev() {
            for u in 0..n {
                let mut best = 0;
                if i + 1 < m {
                    best = (m + 1) as i32;
                    for &v in &adj[u] {
                        best = best.min(dp[i + 1][v]);
                    }
                }
                dp[i][u] = best + i32::from(names[u] != target_path[i]);
            }
        }

        let mut curr = (0..n).min_by_key(|&u| dp[0][u]).unwrap();
        let mut res = Vec::with_capacity(m);
        res.push(curr as i32);
        for i in 1..m {
            curr = *adj[curr].iter().min_by_key(|&&v| dp[i][v]).unwrap();
            res.push(curr as i32);
        }
        res
    }
}
```

```typescript
class Solution {
    /**
     * @param {number} n
     * @param {number[][]} roads
     * @param {string[]} names
     * @param {string[]} targetPath
     * @return {number[]}
     */
    mostSimilar(
        n: number,
        roads: number[][],
        names: string[],
        targetPath: string[],
    ): number[] {
        const adj: number[][] = Array.from({ length: n }, () => []);
        for (const [u, v] of roads) {
            adj[u].push(v);
            adj[v].push(u);
        }

        const m = targetPath.length;
        const dp: number[][] = Array.from({ length: m }, () =>
            Array(n).fill(0),
        );
        for (let i = m - 1; i >= 0; i--) {
            for (let u = 0; u < n; u++) {
                let best = 0;
                if (i + 1 < m) {
                    best = m + 1;
                    for (const v of adj[u]) {
                        if (dp[i + 1][v] < best) {
                            best = dp[i + 1][v];
                        }
                    }
                }
                dp[i][u] = best + (names[u] === targetPath[i] ? 0 : 1);
            }
        }

        let curr = 0;
        for (let u = 1; u < n; u++) {
            if (dp[0][u] < dp[0][curr]) {
                curr = u;
            }
        }

        const res: number[] = [curr];
        for (let i = 1; i < m; i++) {
            let bestNext = adj[curr][0];
            for (const v of adj[curr]) {
                if (dp[i][v] < dp[i][bestNext]) {
                    bestNext = v;
                }
            }
            curr = bestNext;
            res.push(curr);
        }
        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(m \cdot (n + E))$
- Space complexity: $O(m \cdot n + E)$

> Where $n$ is the number of cities, $E$ is the number of roads, and $m$ is the length of `targetPath`.

---

## Common Pitfalls

### Allowing a City to Stay Put Between Steps

Every consecutive pair of cities in the walk must be connected by a direct road, and roads only join distinct cities. Transitioning from city `u` back to `u` at the next step produces an invalid walk; always iterate strictly over `adj[u]`.

### Treating Roads as Directed Edges

Each entry `[u, v]` in `roads` is an undirected road, so both `u -> v` and `v -> u` must be added to the adjacency list. Adding only one direction misses valid walks and can leave nodes with no outgoing transitions.

### Assuming City Names Are Unique

Multiple cities can share the same three-letter name, so indexing or keying DP states by city name instead of city ID `u` merges distinct vertices with different neighbors. Always index DP states by city ID.
