## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Graph Representation** - Building adjacency lists for weighted undirected graphs
- **Bit Manipulation** - Using bitmasks to represent subsets of visited nodes
- **Dynamic Programming** - Memoizing overlapping subproblems and transitioning between DP states

---

## 1. Top-Down Dynamic Programming (Bitmask Memoization)

### Intuition

A trip of `k` highways visits `k + 1` distinct cities, so if `k >= n`, no valid trip exists and we can immediately return `-1`. Since `n <= 15`, we can represent the set of visited cities as an `n`-bit integer `mask`.

When deciding how to continue a trip from city `u`, the order in which earlier cities were visited does not affect which remaining cities are still available. Only `(mask, u)` matters (the remaining number of highways `rem` is uniquely determined by how many bits are set in `mask`). Caching the maximum additional toll obtainable from `(mask, u)` eliminates redundant work across overlapping path prefixes.

### Algorithm

1. If `k >= n`, return `-1`.
2. Build an undirected adjacency list `adj` storing `(neighbor, toll)` pairs for each city.
3. Allocate a flat memoization array `memo` of size `(1 << n) * n` initialized to `-2` (`-2` marks an uncomputed state, while `-1` marks a valid state from which no `rem`-step trip is possible).
4. Define `dfs(mask, u, rem)`:
   - If `rem == 0`, return `0`.
   - Look up `idx = mask * n + u`; if `memo[idx] != -2`, return `memo[idx]`.
   - Set `best = -1`. For each `(v, toll)` in `adj[u]`, if bit `v` is not set in `mask`, compute `sub = dfs(mask | (1 << v), v, rem - 1)`. If `sub != -1`, update `best = max(best, toll + sub)`.
   - Store and return `memo[idx] = best`.
5. Try every starting city `i` from `0` to `n - 1` by taking the maximum of `dfs(1 << i, i, k)` and return the result.

::tabs-start

```python
class Solution:
    def maximumCost(self, n: int, highways: List[List[int]], k: int) -> int:
        if k >= n:
            return -1

        adj = [[] for _ in range(n)]
        for a, b, toll in highways:
            adj[a].append((b, toll))
            adj[b].append((a, toll))

        memo = [-2] * ((1 << n) * n)

        def dfs(mask: int, u: int, rem: int) -> int:
            if rem == 0:
                return 0
            idx = mask * n + u
            if memo[idx] != -2:
                return memo[idx]

            best = -1
            for v, toll in adj[u]:
                if not (mask & (1 << v)):
                    sub = dfs(mask | (1 << v), v, rem - 1)
                    if sub != -1:
                        best = max(best, toll + sub)

            memo[idx] = best
            return best

        ans = -1
        for i in range(n):
            ans = max(ans, dfs(1 << i, i, k))
        return ans
```

```java
class Solution {
    public int maximumCost(int n, int[][] highways, int k) {
        if (k >= n) {
            return -1;
        }

        List<int[]>[] adj = new ArrayList[n];
        for (int i = 0; i < n; i++) {
            adj[i] = new ArrayList<>();
        }
        for (int[] e : highways) {
            adj[e[0]].add(new int[]{e[1], e[2]});
            adj[e[1]].add(new int[]{e[0], e[2]});
        }

        int[] memo = new int[(1 << n) * n];
        Arrays.fill(memo, -2);

        int ans = -1;
        for (int i = 0; i < n; i++) {
            ans = Math.max(ans, dfs(1 << i, i, k, n, adj, memo));
        }
        return ans;
    }

    private int dfs(int mask, int u, int rem, int n, List<int[]>[] adj, int[] memo) {
        if (rem == 0) {
            return 0;
        }
        int idx = mask * n + u;
        if (memo[idx] != -2) {
            return memo[idx];
        }

        int best = -1;
        for (int[] e : adj[u]) {
            int v = e[0], toll = e[1];
            if ((mask & (1 << v)) == 0) {
                int sub = dfs(mask | (1 << v), v, rem - 1, n, adj, memo);
                if (sub != -1) {
                    best = Math.max(best, toll + sub);
                }
            }
        }
        memo[idx] = best;
        return best;
    }
}
```

```cpp
class Solution {
public:
    int maximumCost(int n, vector<vector<int>>& highways, int k) {
        if (k >= n) {
            return -1;
        }

        vector<vector<pair<int, int>>> adj(n);
        for (const auto& e : highways) {
            adj[e[0]].push_back({e[1], e[2]});
            adj[e[1]].push_back({e[0], e[2]});
        }

        vector<int> memo((1 << n) * n, -2);

        auto dfs = [&](auto&& self, int mask, int u, int rem) -> int {
            if (rem == 0) {
                return 0;
            }
            int idx = mask * n + u;
            if (memo[idx] != -2) {
                return memo[idx];
            }

            int best = -1;
            for (const auto& [v, toll] : adj[u]) {
                if ((mask & (1 << v)) == 0) {
                    int sub = self(self, mask | (1 << v), v, rem - 1);
                    if (sub != -1) {
                        best = max(best, toll + sub);
                    }
                }
            }
            return memo[idx] = best;
        };

        int ans = -1;
        for (int i = 0; i < n; i++) {
            ans = max(ans, dfs(dfs, 1 << i, i, k));
        }
        return ans;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number} n
     * @param {number[][]} highways
     * @param {number} k
     * @return {number}
     */
    maximumCost(n, highways, k) {
        if (k >= n) {
            return -1;
        }

        const adj = Array.from({ length: n }, () => []);
        for (const [a, b, toll] of highways) {
            adj[a].push([b, toll]);
            adj[b].push([a, toll]);
        }

        const memo = new Int32Array((1 << n) * n).fill(-2);

        const dfs = (mask, u, rem) => {
            if (rem === 0) {
                return 0;
            }
            const idx = mask * n + u;
            if (memo[idx] !== -2) {
                return memo[idx];
            }

            let best = -1;
            for (const [v, toll] of adj[u]) {
                if ((mask & (1 << v)) === 0) {
                    const sub = dfs(mask | (1 << v), v, rem - 1);
                    if (sub !== -1) {
                        best = Math.max(best, toll + sub);
                    }
                }
            }
            memo[idx] = best;
            return best;
        };

        let ans = -1;
        for (let i = 0; i < n; i++) {
            ans = Math.max(ans, dfs(1 << i, i, k));
        }
        return ans;
    }
}
```

```csharp
public class Solution {
    public int MaximumCost(int n, int[][] highways, int k) {
        if (k >= n) {
            return -1;
        }

        var adj = new List<(int v, int toll)>[n];
        for (int i = 0; i < n; i++) {
            adj[i] = new List<(int, int)>();
        }
        foreach (var e in highways) {
            adj[e[0]].Add((e[1], e[2]));
            adj[e[1]].Add((e[0], e[2]));
        }

        int[] memo = new int[(1 << n) * n];
        Array.Fill(memo, -2);

        int Dfs(int mask, int u, int rem) {
            if (rem == 0) {
                return 0;
            }
            int idx = mask * n + u;
            if (memo[idx] != -2) {
                return memo[idx];
            }

            int best = -1;
            foreach (var (v, toll) in adj[u]) {
                if ((mask & (1 << v)) == 0) {
                    int sub = Dfs(mask | (1 << v), v, rem - 1);
                    if (sub != -1) {
                        best = Math.Max(best, toll + sub);
                    }
                }
            }
            memo[idx] = best;
            return best;
        }

        int ans = -1;
        for (int i = 0; i < n; i++) {
            ans = Math.Max(ans, Dfs(1 << i, i, k));
        }
        return ans;
    }
}
```

```go
func maximumCost(n int, highways [][]int, k int) int {
    if k >= n {
        return -1
    }

    adj := make([][][2]int, n)
    for _, e := range highways {
        adj[e[0]] = append(adj[e[0]], [2]int{e[1], e[2]})
        adj[e[1]] = append(adj[e[1]], [2]int{e[0], e[2]})
    }

    memo := make([]int, (1<<n)*n)
    for i := range memo {
        memo[i] = -2
    }

    var dfs func(mask, u, rem int) int
    dfs = func(mask, u, rem int) int {
        if rem == 0 {
            return 0
        }
        idx := mask*n + u
        if memo[idx] != -2 {
            return memo[idx]
        }

        best := -1
        for _, e := range adj[u] {
            v, toll := e[0], e[1]
            if mask&(1<<v) == 0 {
                sub := dfs(mask|(1<<v), v, rem-1)
                if sub != -1 && toll+sub > best {
                    best = toll + sub
                }
            }
        }
        memo[idx] = best
        return best
    }

    ans := -1
    for i := 0; i < n; i++ {
        if cur := dfs(1<<i, i, k); cur > ans {
            ans = cur
        }
    }
    return ans
}
```

```kotlin
class Solution {
    fun maximumCost(n: Int, highways: Array<IntArray>, k: Int): Int {
        if (k >= n) {
            return -1
        }

        val adj = Array(n) { mutableListOf<Pair<Int, Int>>() }
        for (e in highways) {
            adj[e[0]].add(e[1] to e[2])
            adj[e[1]].add(e[0] to e[2])
        }

        val memo = IntArray((1 shl n) * n) { -2 }

        fun dfs(mask: Int, u: Int, rem: Int): Int {
            if (rem == 0) {
                return 0
            }
            val idx = mask * n + u
            if (memo[idx] != -2) {
                return memo[idx]
            }

            var best = -1
            for ((v, toll) in adj[u]) {
                if ((mask and (1 shl v)) == 0) {
                    val sub = dfs(mask or (1 shl v), v, rem - 1)
                    if (sub != -1) {
                        best = maxOf(best, toll + sub)
                    }
                }
            }
            memo[idx] = best
            return best
        }

        var ans = -1
        for (i in 0 until n) {
            ans = maxOf(ans, dfs(1 shl i, i, k))
        }
        return ans
    }
}
```

```swift
class Solution {
    func maximumCost(_ n: Int, _ highways: [[Int]], _ k: Int) -> Int {
        if k >= n {
            return -1
        }

        var adj = Array(repeating: [(Int, Int)](), count: n)
        for e in highways {
            adj[e[0]].append((e[1], e[2]))
            adj[e[1]].append((e[0], e[2]))
        }

        var memo = Array(repeating: -2, count: (1 << n) * n)

        func dfs(_ mask: Int, _ u: Int, _ rem: Int) -> Int {
            if rem == 0 {
                return 0
            }
            let idx = mask * n + u
            if memo[idx] != -2 {
                return memo[idx]
            }

            var best = -1
            for (v, toll) in adj[u] {
                if (mask & (1 << v)) == 0 {
                    let sub = dfs(mask | (1 << v), v, rem - 1)
                    if sub != -1 {
                        best = max(best, toll + sub)
                    }
                }
            }
            memo[idx] = best
            return best
        }

        var ans = -1
        for i in 0..<n {
            ans = max(ans, dfs(1 << i, i, k))
        }
        return ans
    }
}
```

```rust
impl Solution {
    pub fn maximum_cost(n: i32, highways: Vec<Vec<i32>>, k: i32) -> i32 {
        if k >= n {
            return -1;
        }
        let n = n as usize;
        let mut adj = vec![vec![]; n];
        for e in highways {
            let (a, b, toll) = (e[0] as usize, e[1] as usize, e[2]);
            adj[a].push((b, toll));
            adj[b].push((a, toll));
        }

        let mut memo = vec![-2; (1 << n) * n];

        fn dfs(
            mask: usize,
            u: usize,
            rem: i32,
            n: usize,
            adj: &Vec<Vec<(usize, i32)>>,
            memo: &mut Vec<i32>,
        ) -> i32 {
            if rem == 0 {
                return 0;
            }
            let idx = mask * n + u;
            if memo[idx] != -2 {
                return memo[idx];
            }

            let mut best = -1;
            for &(v, toll) in &adj[u] {
                if (mask & (1 << v)) == 0 {
                    let sub = dfs(mask | (1 << v), v, rem - 1, n, adj, memo);
                    if sub != -1 {
                        best = best.max(toll + sub);
                    }
                }
            }
            memo[idx] = best;
            best
        }

        let mut ans = -1;
        for i in 0..n {
            ans = ans.max(dfs(1 << i, i, k, n, &adj, &mut memo));
        }
        ans
    }
}
```

```typescript
class Solution {
    /**
     * @param {number} n
     * @param {number[][]} highways
     * @param {number} k
     * @return {number}
     */
    maximumCost(n: number, highways: number[][], k: number): number {
        if (k >= n) {
            return -1;
        }

        const adj: [number, number][][] = Array.from({ length: n }, () => []);
        for (const [a, b, toll] of highways) {
            adj[a].push([b, toll]);
            adj[b].push([a, toll]);
        }

        const memo = new Int32Array((1 << n) * n).fill(-2);

        const dfs = (mask: number, u: number, rem: number): number => {
            if (rem === 0) {
                return 0;
            }
            const idx = mask * n + u;
            if (memo[idx] !== -2) {
                return memo[idx];
            }

            let best = -1;
            for (const [v, toll] of adj[u]) {
                if ((mask & (1 << v)) === 0) {
                    const sub = dfs(mask | (1 << v), v, rem - 1);
                    if (sub !== -1) {
                        best = Math.max(best, toll + sub);
                    }
                }
            }
            memo[idx] = best;
            return best;
        };

        let ans = -1;
        for (let i = 0; i < n; i++) {
            ans = Math.max(ans, dfs(1 << i, i, k));
        }
        return ans;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O((n + m) \cdot 2^n)$
- Space complexity: $O(n \cdot 2^n)$

> Where $n$ is the number of cities and $m$ is the number of highways.

---

## 2. Bottom-Up Dynamic Programming (Layered Bitmask DP)

### Intuition

Instead of allocating a full `(1 << n) * n` table up front, we can build valid trips layer by layer, one highway at a time. At step `s`, every reachable state has exactly `s + 1` bits set in its visited mask.

By storing only the reachable `(mask, u) -> maxCost` states for the current layer in a hash map and discarding the previous layer after each transition, we skip unreachable states entirely and keep memory proportional to a single layer of the search space.

### Algorithm

1. If `k >= n`, return `-1`.
2. Build an undirected adjacency list `adj` storing `(neighbor, toll)` pairs.
3. Initialize a map `states` with `(1 << i, i) -> 0` for every city `i` in `0..n - 1` (representing 0 highways taken).
4. Repeat `k` times:
   - Create an empty map `nextStates`.
   - For each `(mask, u) -> cost` in `states`:
     - For each `(v, toll)` in `adj[u]`:
       - If bit `v` is not set in `mask`, update `nextStates[(mask | (1 << v), v)]` with `max(existing, cost + toll)`.
   - Replace `states` with `nextStates`. If `states` is empty, return `-1`.
5. Return the maximum cost across all entries in `states` (or `-1` if `states` is empty).

::tabs-start

```python
class Solution:
    def maximumCost(self, n: int, highways: List[List[int]], k: int) -> int:
        if k >= n:
            return -1

        adj = [[] for _ in range(n)]
        for a, b, toll in highways:
            adj[a].append((b, toll))
            adj[b].append((a, toll))

        states = {(1 << i) * n + i: 0 for i in range(n)}

        for _ in range(k):
            next_states = {}
            for key, cost in states.items():
                mask, u = divmod(key, n)
                for v, toll in adj[u]:
                    if not (mask & (1 << v)):
                        next_key = (mask | (1 << v)) * n + v
                        new_cost = cost + toll
                        if new_cost > next_states.get(next_key, -1):
                            next_states[next_key] = new_cost
            states = next_states
            if not states:
                return -1

        return max(states.values())
```

```java
class Solution {
    public int maximumCost(int n, int[][] highways, int k) {
        if (k >= n) {
            return -1;
        }

        List<int[]>[] adj = new ArrayList[n];
        for (int i = 0; i < n; i++) {
            adj[i] = new ArrayList<>();
        }
        for (int[] e : highways) {
            adj[e[0]].add(new int[]{e[1], e[2]});
            adj[e[1]].add(new int[]{e[0], e[2]});
        }

        Map<Integer, Integer> states = new HashMap<>();
        for (int i = 0; i < n; i++) {
            states.put((1 << i) * n + i, 0);
        }

        for (int step = 0; step < k; step++) {
            Map<Integer, Integer> nextStates = new HashMap<>();
            for (Map.Entry<Integer, Integer> entry : states.entrySet()) {
                int key = entry.getKey();
                int cost = entry.getValue();
                int mask = key / n, u = key % n;

                for (int[] e : adj[u]) {
                    int v = e[0], toll = e[1];
                    if ((mask & (1 << v)) == 0) {
                        int nextKey = (mask | (1 << v)) * n + v;
                        nextStates.merge(nextKey, cost + toll, Math::max);
                    }
                }
            }
            states = nextStates;
            if (states.isEmpty()) {
                return -1;
            }
        }

        int ans = -1;
        for (int cost : states.values()) {
            ans = Math.max(ans, cost);
        }
        return ans;
    }
}
```

```cpp
class Solution {
public:
    int maximumCost(int n, vector<vector<int>>& highways, int k) {
        if (k >= n) {
            return -1;
        }

        vector<vector<pair<int, int>>> adj(n);
        for (const auto& e : highways) {
            adj[e[0]].push_back({e[1], e[2]});
            adj[e[1]].push_back({e[0], e[2]});
        }

        unordered_map<int, int> states;
        for (int i = 0; i < n; i++) {
            states[(1 << i) * n + i] = 0;
        }

        for (int step = 0; step < k; step++) {
            unordered_map<int, int> nextStates;
            for (const auto& [key, cost] : states) {
                int mask = key / n, u = key % n;
                for (const auto& [v, toll] : adj[u]) {
                    if ((mask & (1 << v)) == 0) {
                        int nextKey = (mask | (1 << v)) * n + v;
                        auto it = nextStates.find(nextKey);
                        if (it == nextStates.end() || cost + toll > it->second) {
                            nextStates[nextKey] = cost + toll;
                        }
                    }
                }
            }
            states = move(nextStates);
            if (states.empty()) {
                return -1;
            }
        }

        int ans = -1;
        for (const auto& [key, cost] : states) {
            ans = max(ans, cost);
        }
        return ans;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number} n
     * @param {number[][]} highways
     * @param {number} k
     * @return {number}
     */
    maximumCost(n, highways, k) {
        if (k >= n) {
            return -1;
        }

        const adj = Array.from({ length: n }, () => []);
        for (const [a, b, toll] of highways) {
            adj[a].push([b, toll]);
            adj[b].push([a, toll]);
        }

        let states = new Map();
        for (let i = 0; i < n; i++) {
            states.set((1 << i) * n + i, 0);
        }

        for (let step = 0; step < k; step++) {
            const nextStates = new Map();
            for (const [key, cost] of states) {
                const mask = Math.floor(key / n);
                const u = key % n;
                for (const [v, toll] of adj[u]) {
                    if ((mask & (1 << v)) === 0) {
                        const nextKey = (mask | (1 << v)) * n + v;
                        const prev = nextStates.get(nextKey);
                        if (prev === undefined || cost + toll > prev) {
                            nextStates.set(nextKey, cost + toll);
                        }
                    }
                }
            }
            states = nextStates;
            if (states.size === 0) {
                return -1;
            }
        }

        let ans = -1;
        for (const cost of states.values()) {
            ans = Math.max(ans, cost);
        }
        return ans;
    }
}
```

```csharp
public class Solution {
    public int MaximumCost(int n, int[][] highways, int k) {
        if (k >= n) {
            return -1;
        }

        var adj = new List<(int v, int toll)>[n];
        for (int i = 0; i < n; i++) {
            adj[i] = new List<(int, int)>();
        }
        foreach (var e in highways) {
            adj[e[0]].Add((e[1], e[2]));
            adj[e[1]].Add((e[0], e[2]));
        }

        var states = new Dictionary<int, int>();
        for (int i = 0; i < n; i++) {
            states[(1 << i) * n + i] = 0;
        }

        for (int step = 0; step < k; step++) {
            var nextStates = new Dictionary<int, int>();
            foreach (var entry in states) {
                int mask = entry.Key / n, u = entry.Key % n;
                int cost = entry.Value;
                foreach (var (v, toll) in adj[u]) {
                    if ((mask & (1 << v)) == 0) {
                        int nextKey = (mask | (1 << v)) * n + v;
                        if (!nextStates.TryGetValue(nextKey, out int prev) || cost + toll > prev) {
                            nextStates[nextKey] = cost + toll;
                        }
                    }
                }
            }
            states = nextStates;
            if (states.Count == 0) {
                return -1;
            }
        }

        int ans = -1;
        foreach (int cost in states.Values) {
            ans = Math.Max(ans, cost);
        }
        return ans;
    }
}
```

```go
func maximumCost(n int, highways [][]int, k int) int {
    if k >= n {
        return -1
    }

    adj := make([][][2]int, n)
    for _, e := range highways {
        adj[e[0]] = append(adj[e[0]], [2]int{e[1], e[2]})
        adj[e[1]] = append(adj[e[1]], [2]int{e[0], e[2]})
    }

    states := make(map[int]int, n)
    for i := 0; i < n; i++ {
        states[(1<<i)*n+i] = 0
    }

    for step := 0; step < k; step++ {
        nextStates := make(map[int]int)
        for key, cost := range states {
            mask, u := key/n, key%n
            for _, e := range adj[u] {
                v, toll := e[0], e[1]
                if mask&(1<<v) == 0 {
                    nextKey := (mask|(1<<v))*n + v
                    if prev, ok := nextStates[nextKey]; !ok || cost+toll > prev {
                        nextStates[nextKey] = cost + toll
                    }
                }
            }
        }
        states = nextStates
        if len(states) == 0 {
            return -1
        }
    }

    ans := -1
    for _, cost := range states {
        if cost > ans {
            ans = cost
        }
    }
    return ans
}
```

```kotlin
class Solution {
    fun maximumCost(n: Int, highways: Array<IntArray>, k: Int): Int {
        if (k >= n) {
            return -1
        }

        val adj = Array(n) { mutableListOf<Pair<Int, Int>>() }
        for (e in highways) {
            adj[e[0]].add(e[1] to e[2])
            adj[e[1]].add(e[0] to e[2])
        }

        var states = HashMap<Int, Int>()
        for (i in 0 until n) {
            states[(1 shl i) * n + i] = 0
        }

        for (step in 0 until k) {
            val nextStates = HashMap<Int, Int>()
            for ((key, cost) in states) {
                val mask = key / n
                val u = key % n
                for ((v, toll) in adj[u]) {
                    if ((mask and (1 shl v)) == 0) {
                        val nextKey = (mask or (1 shl v)) * n + v
                        val prev = nextStates[nextKey]
                        if (prev == null || cost + toll > prev) {
                            nextStates[nextKey] = cost + toll
                        }
                    }
                }
            }
            states = nextStates
            if (states.isEmpty()) {
                return -1
            }
        }

        var ans = -1
        for (cost in states.values) {
            ans = maxOf(ans, cost)
        }
        return ans
    }
}
```

```swift
class Solution {
    func maximumCost(_ n: Int, _ highways: [[Int]], _ k: Int) -> Int {
        if k >= n {
            return -1
        }

        var adj = Array(repeating: [(Int, Int)](), count: n)
        for e in highways {
            adj[e[0]].append((e[1], e[2]))
            adj[e[1]].append((e[0], e[2]))
        }

        var states = [Int: Int]()
        for i in 0..<n {
            states[(1 << i) * n + i] = 0
        }

        for _ in 0..<k {
            var nextStates = [Int: Int]()
            for (key, cost) in states {
                let mask = key / n
                let u = key % n
                for (v, toll) in adj[u] {
                    if (mask & (1 << v)) == 0 {
                        let nextKey = (mask | (1 << v)) * n + v
                        if let prev = nextStates[nextKey] {
                            if cost + toll > prev {
                                nextStates[nextKey] = cost + toll
                            }
                        } else {
                            nextStates[nextKey] = cost + toll
                        }
                    }
                }
            }
            states = nextStates
            if states.isEmpty {
                return -1
            }
        }

        return states.values.max() ?? -1
    }
}
```

```rust
use std::collections::HashMap;

impl Solution {
    pub fn maximum_cost(n: i32, highways: Vec<Vec<i32>>, k: i32) -> i32 {
        if k >= n {
            return -1;
        }
        let n = n as usize;
        let mut adj = vec![vec![]; n];
        for e in highways {
            let (a, b, toll) = (e[0] as usize, e[1] as usize, e[2]);
            adj[a].push((b, toll));
            adj[b].push((a, toll));
        }

        let mut states = HashMap::new();
        for i in 0..n {
            states.insert((1 << i) * n + i, 0);
        }

        for _ in 0..k {
            let mut next_states = HashMap::new();
            for (key, cost) in states {
                let (mask, u) = (key / n, key % n);
                for &(v, toll) in &adj[u] {
                    if (mask & (1 << v)) == 0 {
                        let next_key = (mask | (1 << v)) * n + v;
                        let entry = next_states.entry(next_key).or_insert(-1);
                        *entry = (*entry).max(cost + toll);
                    }
                }
            }
            states = next_states;
            if states.is_empty() {
                return -1;
            }
        }

        states.values().copied().max().unwrap_or(-1)
    }
}
```

```typescript
class Solution {
    /**
     * @param {number} n
     * @param {number[][]} highways
     * @param {number} k
     * @return {number}
     */
    maximumCost(n: number, highways: number[][], k: number): number {
        if (k >= n) {
            return -1;
        }

        const adj: [number, number][][] = Array.from({ length: n }, () => []);
        for (const [a, b, toll] of highways) {
            adj[a].push([b, toll]);
            adj[b].push([a, toll]);
        }

        let states = new Map<number, number>();
        for (let i = 0; i < n; i++) {
            states.set((1 << i) * n + i, 0);
        }

        for (let step = 0; step < k; step++) {
            const nextStates = new Map<number, number>();
            for (const [key, cost] of states) {
                const mask = Math.floor(key / n);
                const u = key % n;
                for (const [v, toll] of adj[u]) {
                    if ((mask & (1 << v)) === 0) {
                        const nextKey = (mask | (1 << v)) * n + v;
                        const prev = nextStates.get(nextKey);
                        if (prev === undefined || cost + toll > prev) {
                            nextStates.set(nextKey, cost + toll);
                        }
                    }
                }
            }
            states = nextStates;
            if (states.size === 0) {
                return -1;
            }
        }

        let ans = -1;
        for (const cost of states.values()) {
            ans = Math.max(ans, cost);
        }
        return ans;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(m \cdot 2^n)$
- Space complexity: $O(n \cdot 2^n)$

> Where $n$ is the number of cities and $m$ is the number of highways.

---

## Common Pitfalls

### Forgetting the `k >= n` Check

A simple path using `k` highways must visit `k + 1` distinct cities, which is impossible whenever `k >= n`. Because constraints allow `k` up to `50` while `n` is at most `15`, skipping an early `k >= n` check causes unnecessary iterations or out-of-bounds state transitions.

### Treating Zero-Cost Trips as Unreachable

Highway tolls can be `0`, meaning a valid `k`-highway trip can have a total toll of `0`. Initializing DP entries or answer variables to `0` instead of a negative sentinel (like `-1` for impossible and `-2` for uncomputed) causes the algorithm to return `0` when no trip exists or to ignore valid zero-toll extensions.

### Plain Backtracking Without Memoization

Exploring all simple paths of length `k` via DFS without caching `(mask, currentCity)` leads to $O(n!)$ worst-case behavior and times out when `n = 15` and `k = 14`. Memoizing on the visited bitmask and current city merges all path prefixes that visit the same subset of cities and end at the same node.
