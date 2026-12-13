## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Tree Traversal (BFS / Iterative DFS)** - Visiting all nodes of a tree without hitting recursion stack limits
- **Modular Arithmetic & Fermat's Little Theorem** - Computing modular multiplicative inverses modulo a prime $M = 10^9 + 7$ via $x^{-1} \equiv x^{M - 2} \pmod M$
- **Binary Exponentiation** - Computing $x^e \bmod M$ in $O(\log e)$ time

---

## 1. Breadth-First Search

### Intuition

Because the $n - 1$ conversions form a connected tree when edge directions are ignored, there is a unique conversion ratio between any pair of unit types. Rather than running a graph search for every query, we can root the tree at unit `0` and compute `weight[u]`, the number of units of type `u` equal to one unit of type `0`, modulo $M = 10^9 + 7$.

If one unit of `a` equals `factor` units of `b`, then moving `a -> b` multiplies the ratio by `factor`, while moving `b -> a` divides by `factor` (multiplying by $\text{factor}^{M - 2} \bmod M$). Once `weight` is computed for all nodes, converting one unit of `a` to `b` passes through the root `0`: one unit of `a` equals $\text{weight}[a]^{-1}$ units of `0`, which in turn equals $\text{weight}[b] \cdot \text{weight}[a]^{-1} \bmod M$ units of `b`.

### Algorithm

1. Let $M = 10^9 + 7$ and $n = \text{conversions.length} + 1$.
2. Build an undirected adjacency list: for each `[a, b, factor]`, add `(b, factor)` to `adj[a]` and `(a, modPow(factor, M - 2))` to `adj[b]`.
3. Initialize `weight` of size $n$ to `0`, set `weight[0] = 1`, and enqueue `0`.
4. Run BFS: for each popped node `u` and neighbor `(v, f)`, if `weight[v] == 0`, set `weight[v] = (weight[u] * f) % M` and enqueue `v`.
5. For each query `[a, b]`, compute `(weight[b] * modPow(weight[a], M - 2)) % M` and return the results.

::tabs-start

```python
class Solution:
    def queryConversions(self, conversions: List[List[int]], queries: List[List[int]]) -> List[int]:
        MOD = 10**9 + 7
        n = len(conversions) + 1
        adj = [[] for _ in range(n)]

        for a, b, factor in conversions:
            adj[a].append((b, factor))
            adj[b].append((a, pow(factor, MOD - 2, MOD)))

        weight = [0] * n
        weight[0] = 1
        queue = deque([0])

        while queue:
            u = queue.popleft()
            for v, f in adj[u]:
                if weight[v] == 0:
                    weight[v] = (weight[u] * f) % MOD
                    queue.append(v)

        return [(weight[b] * pow(weight[a], MOD - 2, MOD)) % MOD for a, b in queries]
```

```java
class Solution {
    private static final long MOD = 1_000_000_007L;

    private long modPow(long base, long exp) {
        long res = 1;
        base %= MOD;
        while (exp > 0) {
            if ((exp & 1) == 1) {
                res = (res * base) % MOD;
            }
            base = (base * base) % MOD;
            exp >>= 1;
        }
        return res;
    }

    public int[] queryConversions(int[][] conversions, int[][] queries) {
        int n = conversions.length + 1;
        List<long[]>[] adj = new List[n];
        for (int i = 0; i < n; i++) {
            adj[i] = new ArrayList<>();
        }

        for (int[] e : conversions) {
            int a = e[0], b = e[1];
            long factor = e[2];
            adj[a].add(new long[] {b, factor});
            adj[b].add(new long[] {a, modPow(factor, MOD - 2)});
        }

        long[] weight = new long[n];
        weight[0] = 1;
        Deque<Integer> queue = new ArrayDeque<>();
        queue.offer(0);

        while (!queue.isEmpty()) {
            int u = queue.poll();
            for (long[] edge : adj[u]) {
                int v = (int) edge[0];
                if (weight[v] == 0) {
                    weight[v] = (weight[u] * edge[1]) % MOD;
                    queue.offer(v);
                }
            }
        }

        int[] res = new int[queries.length];
        for (int i = 0; i < queries.length; i++) {
            int a = queries[i][0], b = queries[i][1];
            res[i] = (int) ((weight[b] * modPow(weight[a], MOD - 2)) % MOD);
        }
        return res;
    }
}
```

```cpp
class Solution {
public:
    vector<int> queryConversions(vector<vector<int>>& conversions, vector<vector<int>>& queries) {
        const long long MOD = 1000000007LL;
        auto modPow = [&](long long base, long long exp) {
            long long res = 1;
            base %= MOD;
            while (exp > 0) {
                if (exp & 1) {
                    res = (res * base) % MOD;
                }
                base = (base * base) % MOD;
                exp >>= 1;
            }
            return res;
        };

        int n = conversions.size() + 1;
        vector<vector<pair<int, long long>>> adj(n);
        for (auto& e : conversions) {
            int a = e[0], b = e[1];
            long long factor = e[2];
            adj[a].push_back({b, factor});
            adj[b].push_back({a, modPow(factor, MOD - 2)});
        }

        vector<long long> weight(n, 0);
        weight[0] = 1;
        queue<int> q;
        q.push(0);

        while (!q.empty()) {
            int u = q.front();
            q.pop();
            for (auto& [v, f] : adj[u]) {
                if (weight[v] == 0) {
                    weight[v] = (weight[u] * f) % MOD;
                    q.push(v);
                }
            }
        }

        vector<int> res;
        res.reserve(queries.size());
        for (auto& query : queries) {
            long long ans = (weight[query[1]] * modPow(weight[query[0]], MOD - 2)) % MOD;
            res.push_back((int)ans);
        }
        return res;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[][]} conversions
     * @param {number[][]} queries
     * @return {number[]}
     */
    queryConversions(conversions, queries) {
        const MOD = 1000000007n;
        const modPow = (base, exp) => {
            let res = 1n;
            base %= MOD;
            while (exp > 0n) {
                if (exp & 1n) {
                    res = (res * base) % MOD;
                }
                base = (base * base) % MOD;
                exp >>= 1n;
            }
            return res;
        };

        const n = conversions.length + 1;
        const adj = Array.from({ length: n }, () => []);
        for (const [a, b, factor] of conversions) {
            const f = BigInt(factor);
            adj[a].push([b, f]);
            adj[b].push([a, modPow(f, MOD - 2n)]);
        }

        const weight = Array(n).fill(0n);
        weight[0] = 1n;
        const queue = [0];

        for (let head = 0; head < queue.length; head++) {
            const u = queue[head];
            for (const [v, f] of adj[u]) {
                if (weight[v] === 0n) {
                    weight[v] = (weight[u] * f) % MOD;
                    queue.push(v);
                }
            }
        }

        return queries.map(([a, b]) =>
            Number((weight[b] * modPow(weight[a], MOD - 2n)) % MOD),
        );
    }
}
```

```csharp
public class Solution {
    public int[] QueryConversions(int[][] conversions, int[][] queries) {
        const long MOD = 1000000007L;
        long ModPow(long b, long exp) {
            long res = 1;
            b %= MOD;
            while (exp > 0) {
                if ((exp & 1) == 1) {
                    res = (res * b) % MOD;
                }
                b = (b * b) % MOD;
                exp >>= 1;
            }
            return res;
        }

        int n = conversions.Length + 1;
        var adj = new List<(int to, long factor)>[n];
        for (int i = 0; i < n; i++) {
            adj[i] = new List<(int, long)>();
        }

        foreach (var e in conversions) {
            int a = e[0], b = e[1];
            long factor = e[2];
            adj[a].Add((b, factor));
            adj[b].Add((a, ModPow(factor, MOD - 2)));
        }

        long[] weight = new long[n];
        weight[0] = 1;
        var queue = new Queue<int>();
        queue.Enqueue(0);

        while (queue.Count > 0) {
            int u = queue.Dequeue();
            foreach (var (v, f) in adj[u]) {
                if (weight[v] == 0) {
                    weight[v] = (weight[u] * f) % MOD;
                    queue.Enqueue(v);
                }
            }
        }

        int[] res = new int[queries.Length];
        for (int i = 0; i < queries.Length; i++) {
            int a = queries[i][0], b = queries[i][1];
            res[i] = (int)((weight[b] * ModPow(weight[a], MOD - 2)) % MOD);
        }
        return res;
    }
}
```

```go
func queryConversions(conversions [][]int, queries [][]int) []int {
    const mod int64 = 1000000007
    modPow := func(base, exp int64) int64 {
        res := int64(1)
        base %= mod
        for exp > 0 {
            if exp&1 == 1 {
                res = (res * base) % mod
            }
            base = (base * base) % mod
            exp >>= 1
        }
        return res
    }

    type edge struct {
        to     int
        factor int64
    }

    n := len(conversions) + 1
    adj := make([][]edge, n)
    for _, e := range conversions {
        a, b, f := e[0], e[1], int64(e[2])
        adj[a] = append(adj[a], edge{b, f})
        adj[b] = append(adj[b], edge{a, modPow(f, mod-2)})
    }

    weight := make([]int64, n)
    weight[0] = 1
    queue := []int{0}

    for head := 0; head < len(queue); head++ {
        u := queue[head]
        for _, e := range adj[u] {
            if weight[e.to] == 0 {
                weight[e.to] = (weight[u] * e.factor) % mod
                queue = append(queue, e.to)
            }
        }
    }

    res := make([]int, len(queries))
    for i, q := range queries {
        res[i] = int((weight[q[1]] * modPow(weight[q[0]], mod-2)) % mod)
    }
    return res
}
```

```kotlin
class Solution {
    fun queryConversions(conversions: Array<IntArray>, queries: Array<IntArray>): IntArray {
        val mod = 1_000_000_007L
        fun modPow(base: Long, exp: Long): Long {
            var res = 1L
            var b = base % mod
            var e = exp
            while (e > 0L) {
                if ((e and 1L) == 1L) {
                    res = (res * b) % mod
                }
                b = (b * b) % mod
                e = e shr 1
            }
            return res
        }

        val n = conversions.size + 1
        val adj = Array(n) { mutableListOf<Pair<Int, Long>>() }
        for (e in conversions) {
            val a = e[0]
            val b = e[1]
            val f = e[2].toLong()
            adj[a].add(b to f)
            adj[b].add(a to modPow(f, mod - 2))
        }

        val weight = LongArray(n)
        weight[0] = 1L
        val queue = ArrayDeque<Int>()
        queue.addLast(0)

        while (queue.isNotEmpty()) {
            val u = queue.removeFirst()
            for ((v, f) in adj[u]) {
                if (weight[v] == 0L) {
                    weight[v] = (weight[u] * f) % mod
                    queue.addLast(v)
                }
            }
        }

        return IntArray(queries.size) { i ->
            val a = queries[i][0]
            val b = queries[i][1]
            ((weight[b] * modPow(weight[a], mod - 2)) % mod).toInt()
        }
    }
}
```

```swift
class Solution {
    func queryConversions(_ conversions: [[Int]], _ queries: [[Int]]) -> [Int] {
        let mod = 1_000_000_007
        func modPow(_ base: Int, _ exp: Int) -> Int {
            var res = 1
            var b = base % mod
            var e = exp
            while e > 0 {
                if e & 1 == 1 {
                    res = (res * b) % mod
                }
                b = (b * b) % mod
                e >>= 1
            }
            return res
        }

        let n = conversions.count + 1
        var adj = Array(repeating: [(Int, Int)](), count: n)
        for e in conversions {
            let a = e[0], b = e[1], f = e[2]
            adj[a].append((b, f))
            adj[b].append((a, modPow(f, mod - 2)))
        }

        var weight = Array(repeating: 0, count: n)
        weight[0] = 1
        var queue = [0]
        var head = 0

        while head < queue.count {
            let u = queue[head]
            head += 1
            for (v, f) in adj[u] where weight[v] == 0 {
                weight[v] = (weight[u] * f) % mod
                queue.append(v)
            }
        }

        return queries.map { (weight[$0[1]] * modPow(weight[$0[0]], mod - 2)) % mod }
    }
}
```

```rust
impl Solution {
    pub fn query_conversions(conversions: Vec<Vec<i32>>, queries: Vec<Vec<i32>>) -> Vec<i32> {
        const MOD: i64 = 1_000_000_007;
        fn mod_pow(mut base: i64, mut exp: i64) -> i64 {
            let mut res = 1;
            base %= MOD;
            while exp > 0 {
                if exp & 1 == 1 {
                    res = (res * base) % MOD;
                }
                base = (base * base) % MOD;
                exp >>= 1;
            }
            res
        }

        let n = conversions.len() + 1;
        let mut adj = vec![Vec::<(usize, i64)>::new(); n];
        for e in &conversions {
            let (a, b, f) = (e[0] as usize, e[1] as usize, e[2] as i64);
            adj[a].push((b, f));
            adj[b].push((a, mod_pow(f, MOD - 2)));
        }

        let mut weight = vec![0i64; n];
        weight[0] = 1;
        let mut queue = VecDeque::new();
        queue.push_back(0);

        while let Some(u) = queue.pop_front() {
            for &(v, f) in &adj[u] {
                if weight[v] == 0 {
                    weight[v] = (weight[u] * f) % MOD;
                    queue.push_back(v);
                }
            }
        }

        queries
            .iter()
            .map(|q| (weight[q[1] as usize] * mod_pow(weight[q[0] as usize], MOD - 2) % MOD) as i32)
            .collect()
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[][]} conversions
     * @param {number[][]} queries
     * @return {number[]}
     */
    queryConversions(conversions: number[][], queries: number[][]): number[] {
        const MOD = 1000000007n;
        const modPow = (base: bigint, exp: bigint): bigint => {
            let res = 1n;
            base %= MOD;
            while (exp > 0n) {
                if (exp & 1n) {
                    res = (res * base) % MOD;
                }
                base = (base * base) % MOD;
                exp >>= 1n;
            }
            return res;
        };

        const n = conversions.length + 1;
        const adj: [number, bigint][][] = Array.from({ length: n }, () => []);
        for (const [a, b, factor] of conversions) {
            const f = BigInt(factor);
            adj[a].push([b, f]);
            adj[b].push([a, modPow(f, MOD - 2n)]);
        }

        const weight: bigint[] = Array(n).fill(0n);
        weight[0] = 1n;
        const queue: number[] = [0];

        for (let head = 0; head < queue.length; head++) {
            const u = queue[head];
            for (const [v, f] of adj[u]) {
                if (weight[v] === 0n) {
                    weight[v] = (weight[u] * f) % MOD;
                    queue.push(v);
                }
            }
        }

        return queries.map(([a, b]) =>
            Number((weight[b] * modPow(weight[a], MOD - 2n)) % MOD),
        );
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O((n + q) \log M)$
- Space complexity: $O(n)$ extra space, $O(q)$ for the output array

> Where $n$ is the number of unit types, $q$ is the number of queries, and $M = 10^9 + 7$.

---

## 2. Iterative DFS with Precomputed Inverses

### Intuition

In the previous approach, every query recomputes $\text{weight}[a]^{-1} \bmod M$ via binary exponentiation. We can eliminate that per-query $O(\log M)$ cost completely by maintaining both `weight[u]` (units of `u` per one unit of `0`) and `invWeight[u]` (units of `0` per one unit of `u`) during a single traversal.

Since we already compute the inverse of every conversion factor when building the bidirectional graph, traversing from `u` to `v` with factor `f` and inverse factor `invF` updates `weight[v] = weight[u] * f % M` and `invWeight[v] = invWeight[u] * invF % M`. Every query `[a, b]` is then answered in $O(1)$ time using `weight[b] * invWeight[a] % M`. Using an explicit stack for iterative DFS avoids call-stack overflow on deep chain trees with up to $10^5$ nodes.

### Algorithm

1. Let $M = 10^9 + 7$ and $n = \text{conversions.length} + 1$.
2. For each conversion `[a, b, factor]`, compute `invF = modPow(factor, M - 2)`. Add `(b, factor, invF)` to `adj[a]` and `(a, invF, factor)` to `adj[b]`.
3. Initialize `weight` and `invWeight` of size $n$ to `0`, with `weight[0] = 1` and `invWeight[0] = 1`.
4. Push `0` onto an explicit stack and run iterative DFS: for each unvisited neighbor `(v, f, invF)` of `u`, set `weight[v] = (weight[u] * f) % M`, `invWeight[v] = (invWeight[u] * invF) % M`, and push `v`.
5. For each query `[a, b]`, return `(weight[b] * invWeight[a]) % M`.

::tabs-start

```python
class Solution:
    def queryConversions(self, conversions: List[List[int]], queries: List[List[int]]) -> List[int]:
        MOD = 10**9 + 7
        n = len(conversions) + 1
        adj = [[] for _ in range(n)]

        for a, b, factor in conversions:
            inv_f = pow(factor, MOD - 2, MOD)
            adj[a].append((b, factor, inv_f))
            adj[b].append((a, inv_f, factor))

        weight = [0] * n
        inv_weight = [0] * n
        weight[0] = 1
        inv_weight[0] = 1

        stack = [0]
        while stack:
            u = stack.pop()
            for v, f, inv_f in adj[u]:
                if weight[v] == 0:
                    weight[v] = (weight[u] * f) % MOD
                    inv_weight[v] = (inv_weight[u] * inv_f) % MOD
                    stack.append(v)

        return [(weight[b] * inv_weight[a]) % MOD for a, b in queries]
```

```java
class Solution {
    private static final long MOD = 1_000_000_007L;

    private long modPow(long base, long exp) {
        long res = 1;
        base %= MOD;
        while (exp > 0) {
            if ((exp & 1) == 1) {
                res = (res * base) % MOD;
            }
            base = (base * base) % MOD;
            exp >>= 1;
        }
        return res;
    }

    public int[] queryConversions(int[][] conversions, int[][] queries) {
        int n = conversions.length + 1;
        List<long[]>[] adj = new List[n];
        for (int i = 0; i < n; i++) {
            adj[i] = new ArrayList<>();
        }

        for (int[] e : conversions) {
            int a = e[0], b = e[1];
            long f = e[2];
            long invF = modPow(f, MOD - 2);
            adj[a].add(new long[] {b, f, invF});
            adj[b].add(new long[] {a, invF, f});
        }

        long[] weight = new long[n];
        long[] invWeight = new long[n];
        weight[0] = 1;
        invWeight[0] = 1;

        Deque<Integer> stack = new ArrayDeque<>();
        stack.push(0);
        while (!stack.isEmpty()) {
            int u = stack.pop();
            for (long[] edge : adj[u]) {
                int v = (int) edge[0];
                if (weight[v] == 0) {
                    weight[v] = (weight[u] * edge[1]) % MOD;
                    invWeight[v] = (invWeight[u] * edge[2]) % MOD;
                    stack.push(v);
                }
            }
        }

        int[] res = new int[queries.length];
        for (int i = 0; i < queries.length; i++) {
            res[i] = (int) ((weight[queries[i][1]] * invWeight[queries[i][0]]) % MOD);
        }
        return res;
    }
}
```

```cpp
class Solution {
public:
    vector<int> queryConversions(vector<vector<int>>& conversions, vector<vector<int>>& queries) {
        const long long MOD = 1000000007LL;
        auto modPow = [&](long long base, long long exp) {
            long long res = 1;
            base %= MOD;
            while (exp > 0) {
                if (exp & 1) {
                    res = (res * base) % MOD;
                }
                base = (base * base) % MOD;
                exp >>= 1;
            }
            return res;
        };

        int n = conversions.size() + 1;
        vector<vector<tuple<int, long long, long long>>> adj(n);
        for (auto& e : conversions) {
            int a = e[0], b = e[1];
            long long f = e[2];
            long long invF = modPow(f, MOD - 2);
            adj[a].push_back({b, f, invF});
            adj[b].push_back({a, invF, f});
        }

        vector<long long> weight(n, 0), invWeight(n, 0);
        weight[0] = 1;
        invWeight[0] = 1;

        vector<int> st = {0};
        while (!st.empty()) {
            int u = st.back();
            st.pop_back();
            for (auto& [v, f, invF] : adj[u]) {
                if (weight[v] == 0) {
                    weight[v] = (weight[u] * f) % MOD;
                    invWeight[v] = (invWeight[u] * invF) % MOD;
                    st.push_back(v);
                }
            }
        }

        vector<int> res;
        res.reserve(queries.size());
        for (auto& q : queries) {
            res.push_back((int)((weight[q[1]] * invWeight[q[0]]) % MOD));
        }
        return res;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[][]} conversions
     * @param {number[][]} queries
     * @return {number[]}
     */
    queryConversions(conversions, queries) {
        const MOD = 1000000007n;
        const modPow = (base, exp) => {
            let res = 1n;
            base %= MOD;
            while (exp > 0n) {
                if (exp & 1n) {
                    res = (res * base) % MOD;
                }
                base = (base * base) % MOD;
                exp >>= 1n;
            }
            return res;
        };

        const n = conversions.length + 1;
        const adj = Array.from({ length: n }, () => []);
        for (const [a, b, factor] of conversions) {
            const f = BigInt(factor);
            const invF = modPow(f, MOD - 2n);
            adj[a].push([b, f, invF]);
            adj[b].push([a, invF, f]);
        }

        const weight = Array(n).fill(0n);
        const invWeight = Array(n).fill(0n);
        weight[0] = 1n;
        invWeight[0] = 1n;

        const stack = [0];
        while (stack.length > 0) {
            const u = stack.pop();
            for (const [v, f, invF] of adj[u]) {
                if (weight[v] === 0n) {
                    weight[v] = (weight[u] * f) % MOD;
                    invWeight[v] = (invWeight[u] * invF) % MOD;
                    stack.push(v);
                }
            }
        }

        return queries.map(([a, b]) =>
            Number((weight[b] * invWeight[a]) % MOD),
        );
    }
}
```

```csharp
public class Solution {
    public int[] QueryConversions(int[][] conversions, int[][] queries) {
        const long MOD = 1000000007L;
        long ModPow(long b, long exp) {
            long res = 1;
            b %= MOD;
            while (exp > 0) {
                if ((exp & 1) == 1) {
                    res = (res * b) % MOD;
                }
                b = (b * b) % MOD;
                exp >>= 1;
            }
            return res;
        }

        int n = conversions.Length + 1;
        var adj = new List<(int to, long f, long invF)>[n];
        for (int i = 0; i < n; i++) {
            adj[i] = new List<(int, long, long)>();
        }

        foreach (var e in conversions) {
            int a = e[0], b = e[1];
            long f = e[2];
            long invF = ModPow(f, MOD - 2);
            adj[a].Add((b, f, invF));
            adj[b].Add((a, invF, f));
        }

        long[] weight = new long[n];
        long[] invWeight = new long[n];
        weight[0] = 1;
        invWeight[0] = 1;

        var stack = new Stack<int>();
        stack.Push(0);
        while (stack.Count > 0) {
            int u = stack.Pop();
            foreach (var (v, f, invF) in adj[u]) {
                if (weight[v] == 0) {
                    weight[v] = (weight[u] * f) % MOD;
                    invWeight[v] = (invWeight[u] * invF) % MOD;
                    stack.Push(v);
                }
            }
        }

        int[] res = new int[queries.Length];
        for (int i = 0; i < queries.Length; i++) {
            res[i] = (int)((weight[queries[i][1]] * invWeight[queries[i][0]]) % MOD);
        }
        return res;
    }
}
```

```go
func queryConversions(conversions [][]int, queries [][]int) []int {
    const mod int64 = 1000000007
    modPow := func(base, exp int64) int64 {
        res := int64(1)
        base %= mod
        for exp > 0 {
            if exp&1 == 1 {
                res = (res * base) % mod
            }
            base = (base * base) % mod
            exp >>= 1
        }
        return res
    }

    type edge struct {
        to   int
        f    int64
        invF int64
    }

    n := len(conversions) + 1
    adj := make([][]edge, n)
    for _, e := range conversions {
        a, b, f := e[0], e[1], int64(e[2])
        invF := modPow(f, mod-2)
        adj[a] = append(adj[a], edge{b, f, invF})
        adj[b] = append(adj[b], edge{a, invF, f})
    }

    weight := make([]int64, n)
    invWeight := make([]int64, n)
    weight[0] = 1
    invWeight[0] = 1

    stack := []int{0}
    for len(stack) > 0 {
        u := stack[len(stack)-1]
        stack = stack[:len(stack)-1]
        for _, e := range adj[u] {
            if weight[e.to] == 0 {
                weight[e.to] = (weight[u] * e.f) % mod
                invWeight[e.to] = (invWeight[u] * e.invF) % mod
                stack = append(stack, e.to)
            }
        }
    }

    res := make([]int, len(queries))
    for i, q := range queries {
        res[i] = int((weight[q[1]] * invWeight[q[0]]) % mod)
    }
    return res
}
```

```kotlin
class Solution {
    fun queryConversions(conversions: Array<IntArray>, queries: Array<IntArray>): IntArray {
        val mod = 1_000_000_007L
        fun modPow(base: Long, exp: Long): Long {
            var res = 1L
            var b = base % mod
            var e = exp
            while (e > 0L) {
                if ((e and 1L) == 1L) {
                    res = (res * b) % mod
                }
                b = (b * b) % mod
                e = e shr 1
            }
            return res
        }

        val n = conversions.size + 1
        val adj = Array(n) { mutableListOf<Triple<Int, Long, Long>>() }
        for (e in conversions) {
            val a = e[0]
            val b = e[1]
            val f = e[2].toLong()
            val invF = modPow(f, mod - 2)
            adj[a].add(Triple(b, f, invF))
            adj[b].add(Triple(a, invF, f))
        }

        val weight = LongArray(n)
        val invWeight = LongArray(n)
        weight[0] = 1L
        invWeight[0] = 1L

        val stack = ArrayDeque<Int>()
        stack.addLast(0)
        while (stack.isNotEmpty()) {
            val u = stack.removeLast()
            for ((v, f, invF) in adj[u]) {
                if (weight[v] == 0L) {
                    weight[v] = (weight[u] * f) % mod
                    invWeight[v] = (invWeight[u] * invF) % mod
                    stack.addLast(v)
                }
            }
        }

        return IntArray(queries.size) { i ->
            ((weight[queries[i][1]] * invWeight[queries[i][0]]) % mod).toInt()
        }
    }
}
```

```swift
class Solution {
    func queryConversions(_ conversions: [[Int]], _ queries: [[Int]]) -> [Int] {
        let mod = 1_000_000_007
        func modPow(_ base: Int, _ exp: Int) -> Int {
            var res = 1
            var b = base % mod
            var e = exp
            while e > 0 {
                if e & 1 == 1 {
                    res = (res * b) % mod
                }
                b = (b * b) % mod
                e >>= 1
            }
            return res
        }

        let n = conversions.count + 1
        var adj = Array(repeating: [(Int, Int, Int)](), count: n)
        for e in conversions {
            let a = e[0], b = e[1], f = e[2]
            let invF = modPow(f, mod - 2)
            adj[a].append((b, f, invF))
            adj[b].append((a, invF, f))
        }

        var weight = Array(repeating: 0, count: n)
        var invWeight = Array(repeating: 0, count: n)
        weight[0] = 1
        invWeight[0] = 1

        var stack = [0]
        while let u = stack.popLast() {
            for (v, f, invF) in adj[u] where weight[v] == 0 {
                weight[v] = (weight[u] * f) % mod
                invWeight[v] = (invWeight[u] * invF) % mod
                stack.append(v)
            }
        }

        return queries.map { (weight[$0[1]] * invWeight[$0[0]]) % mod }
    }
}
```

```rust
impl Solution {
    pub fn query_conversions(conversions: Vec<Vec<i32>>, queries: Vec<Vec<i32>>) -> Vec<i32> {
        const MOD: i64 = 1_000_000_007;
        fn mod_pow(mut base: i64, mut exp: i64) -> i64 {
            let mut res = 1;
            base %= MOD;
            while exp > 0 {
                if exp & 1 == 1 {
                    res = (res * base) % MOD;
                }
                base = (base * base) % MOD;
                exp >>= 1;
            }
            res
        }

        let n = conversions.len() + 1;
        let mut adj = vec![Vec::<(usize, i64, i64)>::new(); n];
        for e in &conversions {
            let (a, b, f) = (e[0] as usize, e[1] as usize, e[2] as i64);
            let inv_f = mod_pow(f, MOD - 2);
            adj[a].push((b, f, inv_f));
            adj[b].push((a, inv_f, f));
        }

        let mut weight = vec![0i64; n];
        let mut inv_weight = vec![0i64; n];
        weight[0] = 1;
        inv_weight[0] = 1;

        let mut stack = vec![0usize];
        while let Some(u) = stack.pop() {
            for &(v, f, inv_f) in &adj[u] {
                if weight[v] == 0 {
                    weight[v] = (weight[u] * f) % MOD;
                    inv_weight[v] = (inv_weight[u] * inv_f) % MOD;
                    stack.push(v);
                }
            }
        }

        queries
            .iter()
            .map(|q| ((weight[q[1] as usize] * inv_weight[q[0] as usize]) % MOD) as i32)
            .collect()
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[][]} conversions
     * @param {number[][]} queries
     * @return {number[]}
     */
    queryConversions(conversions: number[][], queries: number[][]): number[] {
        const MOD = 1000000007n;
        const modPow = (base: bigint, exp: bigint): bigint => {
            let res = 1n;
            base %= MOD;
            while (exp > 0n) {
                if (exp & 1n) {
                    res = (res * base) % MOD;
                }
                base = (base * base) % MOD;
                exp >>= 1n;
            }
            return res;
        };

        const n = conversions.length + 1;
        const adj: [number, bigint, bigint][][] = Array.from(
            { length: n },
            () => [],
        );
        for (const [a, b, factor] of conversions) {
            const f = BigInt(factor);
            const invF = modPow(f, MOD - 2n);
            adj[a].push([b, f, invF]);
            adj[b].push([a, invF, f]);
        }

        const weight: bigint[] = Array(n).fill(0n);
        const invWeight: bigint[] = Array(n).fill(0n);
        weight[0] = 1n;
        invWeight[0] = 1n;

        const stack: number[] = [0];
        while (stack.length > 0) {
            const u = stack.pop()!;
            for (const [v, f, invF] of adj[u]) {
                if (weight[v] === 0n) {
                    weight[v] = (weight[u] * f) % MOD;
                    invWeight[v] = (invWeight[u] * invF) % MOD;
                    stack.push(v);
                }
            }
        }

        return queries.map(([a, b]) =>
            Number((weight[b] * invWeight[a]) % MOD),
        );
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n \log M + q)$
- Space complexity: $O(n)$ extra space, $O(q)$ for the output array

> Where $n$ is the number of unit types, $q$ is the number of queries, and $M = 10^9 + 7$.

---

## Common Pitfalls

### Integer Overflow During Multiplication

Multiplying two values modulo $10^9 + 7$ can produce products up to $(10^9 + 6)^2 \approx 10^{18}$, which overflows 32-bit signed integers and exceeds JavaScript's `Number.MAX_SAFE_INTEGER` ($2^{53} - 1$). Always use 64-bit integers (`long`, `long long`, `int64`, `i64`) or `BigInt` in JavaScript and TypeScript before taking the modulus.

### Inverting the Query Direction or Skipping Reverse Edges

A conversion `[a, b, factor]` means one unit of `a` equals `factor` units of `b`, so a query `[a, b]` computes `weight[b] / weight[a]`, not `weight[a] / weight[b]`. Likewise, the input edges can point toward or away from node `0`, so you must add both forward and modular-inverse reverse edges to traverse the entire tree.

### Recursion Depth Limit on Chain Trees

With $n$ up to $10^5$, a straight-line tree reaches recursion depth $10^5$ and triggers a stack overflow in recursive DFS. Use BFS or an iterative DFS with an explicit stack to guarantee safe traversal.
