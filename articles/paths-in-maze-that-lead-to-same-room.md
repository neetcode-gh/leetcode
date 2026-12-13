## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Graph Representation** - Building adjacency sets from an undirected edge list
- **Set Intersection & Bitsets** - Counting common neighbors between two vertices efficiently
- **Graph Orientation (DAG Construction)** - Directing undirected edges to count triangles without duplicates

---

## 1. Hash Set Intersection (Label-Oriented Graph)

### Intuition

A cycle of three distinct rooms is simply a triangle `{u, v, w}` in the undirected graph. If we count triangles naively across undirected adjacency lists, every triangle is discovered $6$ times (once for each ordering of its three rooms). By orienting every corridor from the smaller room label to the larger room label (`u -> v` where `u < v`), every triangle `{u, v, w}` with `u < v < w` has directed edges `u -> v`, `u -> w`, and `v -> w`. Therefore, for each directed edge `u -> v`, the number of common out-neighbors `w` in both `adj[u]` and `adj[v]` counts each distinct triangle **exactly once**. Iterating over the smaller of the two neighbor sets keeps intersections fast.

### Algorithm

1. Create an array `adj` of `n + 1` hash sets.
2. For each corridor `[a, b]`, orient it so `u = min(a, b)` and `v = max(a, b)`, and insert `v` into `adj[u]`.
3. Initialize `res = 0`. For each corridor `[a, b]`:
   - Let `u = min(a, b)` and `v = max(a, b)`.
   - Pick the smaller set between `adj[u]` and `adj[v]` as `small` and the other as `large`.
   - For every room `w` in `small`, if `w` is in `large`, increment `res`.
4. Return `res`.

::tabs-start

```python
class Solution:
    def numberOfPaths(self, n: int, corridors: List[List[int]]) -> int:
        adj = [set() for _ in range(n + 1)]
        for a, b in corridors:
            if a < b:
                adj[a].add(b)
            else:
                adj[b].add(a)

        res = 0
        for a, b in corridors:
            u, v = (a, b) if a < b else (b, a)
            small, large = adj[u], adj[v]
            if len(small) > len(large):
                small, large = large, small
            for w in small:
                if w in large:
                    res += 1

        return res
```

```java
class Solution {
    public int numberOfPaths(int n, int[][] corridors) {
        Set<Integer>[] adj = new HashSet[n + 1];
        for (int i = 0; i <= n; i++) {
            adj[i] = new HashSet<>();
        }

        for (int[] e : corridors) {
            int u = Math.min(e[0], e[1]);
            int v = Math.max(e[0], e[1]);
            adj[u].add(v);
        }

        int res = 0;
        for (int[] e : corridors) {
            int u = Math.min(e[0], e[1]);
            int v = Math.max(e[0], e[1]);
            Set<Integer> small = adj[u];
            Set<Integer> large = adj[v];
            if (small.size() > large.size()) {
                small = adj[v];
                large = adj[u];
            }
            for (int w : small) {
                if (large.contains(w)) {
                    res++;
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
    int numberOfPaths(int n, vector<vector<int>>& corridors) {
        vector<unordered_set<int>> adj(n + 1);
        for (const auto& e : corridors) {
            int u = min(e[0], e[1]);
            int v = max(e[0], e[1]);
            adj[u].insert(v);
        }

        int res = 0;
        for (const auto& e : corridors) {
            int u = min(e[0], e[1]);
            int v = max(e[0], e[1]);
            const auto& small = adj[u].size() <= adj[v].size() ? adj[u] : adj[v];
            const auto& large = adj[u].size() <= adj[v].size() ? adj[v] : adj[u];
            for (int w : small) {
                if (large.count(w)) {
                    res++;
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
     * @param {number} n
     * @param {number[][]} corridors
     * @return {number}
     */
    numberOfPaths(n, corridors) {
        const adj = Array.from({ length: n + 1 }, () => new Set());
        for (const [a, b] of corridors) {
            if (a < b) {
                adj[a].add(b);
            } else {
                adj[b].add(a);
            }
        }

        let res = 0;
        for (const [a, b] of corridors) {
            const u = a < b ? a : b;
            const v = a < b ? b : a;
            let small = adj[u];
            let large = adj[v];
            if (small.size > large.size) {
                small = adj[v];
                large = adj[u];
            }
            for (const w of small) {
                if (large.has(w)) {
                    res++;
                }
            }
        }

        return res;
    }
}
```

```csharp
public class Solution {
    public int NumberOfPaths(int n, int[][] corridors) {
        var adj = new HashSet<int>[n + 1];
        for (int i = 0; i <= n; i++) {
            adj[i] = new HashSet<int>();
        }

        foreach (var e in corridors) {
            int u = Math.Min(e[0], e[1]);
            int v = Math.Max(e[0], e[1]);
            adj[u].Add(v);
        }

        int res = 0;
        foreach (var e in corridors) {
            int u = Math.Min(e[0], e[1]);
            int v = Math.Max(e[0], e[1]);
            var small = adj[u];
            var large = adj[v];
            if (small.Count > large.Count) {
                small = adj[v];
                large = adj[u];
            }
            foreach (int w in small) {
                if (large.Contains(w)) {
                    res++;
                }
            }
        }

        return res;
    }
}
```

```go
func numberOfPaths(n int, corridors [][]int) int {
	adj := make([]map[int]struct{}, n+1)
	for i := range adj {
		adj[i] = make(map[int]struct{})
	}

	for _, e := range corridors {
		u, v := e[0], e[1]
		if u > v {
			u, v = v, u
		}
		adj[u][v] = struct{}{}
	}

	res := 0
	for _, e := range corridors {
		u, v := e[0], e[1]
		if u > v {
			u, v = v, u
		}
		small, large := adj[u], adj[v]
		if len(small) > len(large) {
			small, large = large, small
		}
		for w := range small {
			if _, ok := large[w]; ok {
				res++
			}
		}
	}

	return res
}
```

```kotlin
class Solution {
    fun numberOfPaths(n: Int, corridors: Array<IntArray>): Int {
        val adj = Array(n + 1) { HashSet<Int>() }
        for (e in corridors) {
            val u = minOf(e[0], e[1])
            val v = maxOf(e[0], e[1])
            adj[u].add(v)
        }

        var res = 0
        for (e in corridors) {
            val u = minOf(e[0], e[1])
            val v = maxOf(e[0], e[1])
            val (small, large) = if (adj[u].size <= adj[v].size) {
                adj[u] to adj[v]
            } else {
                adj[v] to adj[u]
            }
            for (w in small) {
                if (w in large) {
                    res++
                }
            }
        }

        return res
    }
}
```

```swift
class Solution {
    func numberOfPaths(_ n: Int, _ corridors: [[Int]]) -> Int {
        var adj = Array(repeating: Set<Int>(), count: n + 1)
        for e in corridors {
            let u = min(e[0], e[1])
            let v = max(e[0], e[1])
            adj[u].insert(v)
        }

        var res = 0
        for e in corridors {
            let u = min(e[0], e[1])
            let v = max(e[0], e[1])
            let (small, large) = adj[u].count <= adj[v].count ? (adj[u], adj[v]) : (adj[v], adj[u])
            for w in small where large.contains(w) {
                res += 1
            }
        }

        return res
    }
}
```

```rust
impl Solution {
    pub fn number_of_paths(n: i32, corridors: Vec<Vec<i32>>) -> i32 {
        let n = n as usize;
        let mut adj = vec![HashSet::new(); n + 1];
        for e in &corridors {
            let (a, b) = (e[0] as usize, e[1] as usize);
            if a < b {
                adj[a].insert(b);
            } else {
                adj[b].insert(a);
            }
        }

        let mut res = 0;
        for e in &corridors {
            let (a, b) = (e[0] as usize, e[1] as usize);
            let (u, v) = if a < b { (a, b) } else { (b, a) };
            let (small, large) = if adj[u].len() <= adj[v].len() {
                (&adj[u], &adj[v])
            } else {
                (&adj[v], &adj[u])
            };
            for w in small {
                if large.contains(w) {
                    res += 1;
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
     * @param {number} n
     * @param {number[][]} corridors
     * @return {number}
     */
    numberOfPaths(n: number, corridors: number[][]): number {
        const adj: Set<number>[] = Array.from(
            { length: n + 1 },
            () => new Set<number>(),
        );
        for (const [a, b] of corridors) {
            if (a < b) {
                adj[a].add(b);
            } else {
                adj[b].add(a);
            }
        }

        let res = 0;
        for (const [a, b] of corridors) {
            const u = a < b ? a : b;
            const v = a < b ? b : a;
            let small = adj[u];
            let large = adj[v];
            if (small.size > large.size) {
                small = adj[v];
                large = adj[u];
            }
            for (const w of small) {
                if (large.has(w)) {
                    res++;
                }
            }
        }

        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n + m \cdot \min(n, m))$
- Space complexity: $O(n + m)$

> Where $n$ is the number of rooms and $m$ is the number of corridors. Each corridor intersects two neighbor sets of size up to $O(\min(n, m))$.

---

## 2. Bitset Common Neighbors

### Intuition

Because $n \le 1000$, each room's set of higher-labeled neighbors fits into a compact bitset of at most $16$ 64-bit words (or $32$ 32-bit words). Instead of checking hash sets one element at a time, we can intersect the neighbor sets of `u` and `v` in parallel using bitwise AND and count the matching bits with popcount. That reduces the work per corridor by a factor of the machine word size $w$, making dense graphs run dramatically faster.

### Algorithm

1. Allocate a bitset `bits[i]` of `n + 1` bits for each room `1 <= i <= n`.
2. For each corridor `[a, b]`, let `u = min(a, b)` and `v = max(a, b)`, and set bit `v` in `bits[u]`.
3. Initialize `res = 0`. For each corridor `[a, b]`:
   - Let `u = min(a, b)` and `v = max(a, b)`.
   - Add the number of set bits in `bits[u] & bits[v]` to `res`.
4. Return `res`.

::tabs-start

```python
class Solution:
    def numberOfPaths(self, n: int, corridors: List[List[int]]) -> int:
        bits = [0] * (n + 1)
        for a, b in corridors:
            if a < b:
                bits[a] |= 1 << b
            else:
                bits[b] |= 1 << a

        res = 0
        for a, b in corridors:
            res += bin(bits[a] & bits[b]).count("1")

        return res
```

```java
class Solution {
    public int numberOfPaths(int n, int[][] corridors) {
        int words = n / 64 + 1;
        long[][] bits = new long[n + 1][words];

        for (int[] e : corridors) {
            int u = Math.min(e[0], e[1]);
            int v = Math.max(e[0], e[1]);
            bits[u][v >>> 6] |= 1L << (v & 63);
        }

        int res = 0;
        for (int[] e : corridors) {
            int u = e[0];
            int v = e[1];
            for (int w = 0; w < words; w++) {
                res += Long.bitCount(bits[u][w] & bits[v][w]);
            }
        }

        return res;
    }
}
```

```cpp
class Solution {
public:
    int numberOfPaths(int n, vector<vector<int>>& corridors) {
        int words = n / 64 + 1;
        vector<vector<uint64_t>> bits(n + 1, vector<uint64_t>(words, 0));

        for (const auto& e : corridors) {
            int u = min(e[0], e[1]);
            int v = max(e[0], e[1]);
            bits[u][v >> 6] |= 1ULL << (v & 63);
        }

        int res = 0;
        for (const auto& e : corridors) {
            int u = e[0], v = e[1];
            for (int w = 0; w < words; w++) {
                res += __builtin_popcountll(bits[u][w] & bits[v][w]);
            }
        }

        return res;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number} n
     * @param {number[][]} corridors
     * @return {number}
     */
    numberOfPaths(n, corridors) {
        const words = (n >>> 5) + 1;
        const bits = Array.from({ length: n + 1 }, () => new Uint32Array(words));

        for (const [a, b] of corridors) {
            const u = a < b ? a : b;
            const v = a < b ? b : a;
            bits[u][v >>> 5] |= 1 << (v & 31);
        }

        let res = 0;
        for (const [u, v] of corridors) {
            const bu = bits[u];
            const bv = bits[v];
            for (let w = 0; w < words; w++) {
                let x = bu[w] & bv[w];
                if (x === 0) {
                    continue;
                }
                x = x - ((x >>> 1) & 0x55555555);
                x = (x & 0x33333333) + ((x >>> 2) & 0x33333333);
                res += Math.imul((x + (x >>> 4)) & 0x0f0f0f0f, 0x01010101) >>> 24;
            }
        }

        return res;
    }
}
```

```csharp
public class Solution {
    public int NumberOfPaths(int n, int[][] corridors) {
        int words = n / 64 + 1;
        ulong[][] bits = new ulong[n + 1][];
        for (int i = 0; i <= n; i++) {
            bits[i] = new ulong[words];
        }

        foreach (var e in corridors) {
            int u = Math.Min(e[0], e[1]);
            int v = Math.Max(e[0], e[1]);
            bits[u][v >> 6] |= 1UL << (v & 63);
        }

        int res = 0;
        foreach (var e in corridors) {
            ulong[] bu = bits[e[0]];
            ulong[] bv = bits[e[1]];
            for (int w = 0; w < words; w++) {
                ulong x = bu[w] & bv[w];
                if (x == 0) {
                    continue;
                }
                x -= (x >> 1) & 0x5555555555555555UL;
                x = (x & 0x3333333333333333UL) + ((x >> 2) & 0x3333333333333333UL);
                x = (x + (x >> 4)) & 0x0F0F0F0F0F0F0F0FUL;
                res += (int)((x * 0x0101010101010101UL) >> 56);
            }
        }

        return res;
    }
}
```

```go
func numberOfPaths(n int, corridors [][]int) int {
	words := n/64 + 1
	bits := make([][]uint64, n+1)
	for i := range bits {
		bits[i] = make([]uint64, words)
	}

	for _, e := range corridors {
		u, v := e[0], e[1]
		if u > v {
			u, v = v, u
		}
		bits[u][v>>6] |= 1 << (v & 63)
	}

	res := 0
	for _, e := range corridors {
		bu, bv := bits[e[0]], bits[e[1]]
		for w := 0; w < words; w++ {
			x := bu[w] & bv[w]
			if x == 0 {
				continue
			}
			x -= (x >> 1) & 0x5555555555555555
			x = (x & 0x3333333333333333) + ((x >> 2) & 0x3333333333333333)
			x = (x + (x >> 4)) & 0x0f0f0f0f0f0f0f0f
			res += int((x * 0x0101010101010101) >> 56)
		}
	}

	return res
}
```

```kotlin
class Solution {
    fun numberOfPaths(n: Int, corridors: Array<IntArray>): Int {
        val words = n / 64 + 1
        val bits = Array(n + 1) { LongArray(words) }

        for (e in corridors) {
            val u = minOf(e[0], e[1])
            val v = maxOf(e[0], e[1])
            bits[u][v ushr 6] = bits[u][v ushr 6] or (1L shl (v and 63))
        }

        var res = 0
        for (e in corridors) {
            val bu = bits[e[0]]
            val bv = bits[e[1]]
            for (w in 0 until words) {
                res += (bu[w] and bv[w]).countOneBits()
            }
        }

        return res
    }
}
```

```swift
class Solution {
    func numberOfPaths(_ n: Int, _ corridors: [[Int]]) -> Int {
        let words = n / 64 + 1
        var bits = Array(repeating: Array(repeating: UInt64(0), count: words), count: n + 1)

        for e in corridors {
            let u = min(e[0], e[1])
            let v = max(e[0], e[1])
            bits[u][v >> 6] |= UInt64(1) << (v & 63)
        }

        var res = 0
        for e in corridors {
            let u = e[0], v = e[1]
            for w in 0..<words {
                res += (bits[u][w] & bits[v][w]).nonzeroBitCount
            }
        }

        return res
    }
}
```

```rust
impl Solution {
    pub fn number_of_paths(n: i32, corridors: Vec<Vec<i32>>) -> i32 {
        let n = n as usize;
        let words = n / 64 + 1;
        let mut bits = vec![vec![0u64; words]; n + 1];

        for e in &corridors {
            let (a, b) = (e[0] as usize, e[1] as usize);
            let (u, v) = if a < b { (a, b) } else { (b, a) };
            bits[u][v >> 6] |= 1u64 << (v & 63);
        }

        let mut res = 0i32;
        for e in &corridors {
            let (u, v) = (e[0] as usize, e[1] as usize);
            for w in 0..words {
                res += (bits[u][w] & bits[v][w]).count_ones() as i32;
            }
        }

        res
    }
}
```

```typescript
class Solution {
    /**
     * @param {number} n
     * @param {number[][]} corridors
     * @return {number}
     */
    numberOfPaths(n: number, corridors: number[][]): number {
        const words = (n >>> 5) + 1;
        const bits: Uint32Array[] = Array.from(
            { length: n + 1 },
            () => new Uint32Array(words),
        );

        for (const [a, b] of corridors) {
            const u = a < b ? a : b;
            const v = a < b ? b : a;
            bits[u][v >>> 5] |= 1 << (v & 31);
        }

        let res = 0;
        for (const [u, v] of corridors) {
            const bu = bits[u];
            const bv = bits[v];
            for (let w = 0; w < words; w++) {
                let x = bu[w] & bv[w];
                if (x === 0) {
                    continue;
                }
                x = x - ((x >>> 1) & 0x55555555);
                x = (x & 0x33333333) + ((x >>> 2) & 0x33333333);
                res += Math.imul((x + (x >>> 4)) & 0x0f0f0f0f, 0x01010101) >>> 24;
            }
        }

        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n + m \cdot \frac{n}{w})$
- Space complexity: $O(\frac{n^2}{w})$

> Where $n$ is the number of rooms, $m$ is the number of corridors, and $w$ is the machine word size ($64$ bits, or $32$ bits in JavaScript/TypeScript).

---

## 3. Degree-Oriented Graph (Optimal)

### Intuition

Orienting edges solely by room label can still leave a low-numbered vertex with $O(n)$ out-neighbors. Instead, orient every undirected corridor from the endpoint with the **smaller total degree** to the endpoint with the **larger total degree**, breaking ties by smaller room label. In this DAG, every vertex has out-degree at most $\sqrt{2m}$: if a room `u` had out-degree $d$, each of its $d$ out-neighbors would have degree at least $d$, requiring at least $d^2 \le 2m$ total degree across the graph. Iterating over every directed edge `u -> v` and every `w` in `forward[v]` therefore performs at most $O(m \sqrt{m})$ checks in total, and every triangle `{u, v, w}` has a unique ordering by `(degree, label)` so it is counted exactly once.

### Algorithm

1. Compute the undirected `degree` of every room `1 <= i <= n`.
2. Create an array `forward` of `n + 1` hash sets. For each corridor `[a, b]`:
   - If `degree[a] > degree[b]` or (`degree[a] == degree[b]` and `a > b`), swap `a` and `b`.
   - Insert `b` into `forward[a]`.
3. Initialize `res = 0`. For each room `u` from `1` to `n`:
   - For each `v` in `forward[u]`:
     - For each `w` in `forward[v]`:
       - If `w` is in `forward[u]`, increment `res`.
4. Return `res`.

::tabs-start

```python
class Solution:
    def numberOfPaths(self, n: int, corridors: List[List[int]]) -> int:
        degree = [0] * (n + 1)
        for a, b in corridors:
            degree[a] += 1
            degree[b] += 1

        forward = [set() for _ in range(n + 1)]
        for a, b in corridors:
            if (degree[a], a) > (degree[b], b):
                a, b = b, a
            forward[a].add(b)

        res = 0
        for u in range(1, n + 1):
            fu = forward[u]
            for v in fu:
                for w in forward[v]:
                    if w in fu:
                        res += 1

        return res
```

```java
class Solution {
    public int numberOfPaths(int n, int[][] corridors) {
        int[] degree = new int[n + 1];
        for (int[] e : corridors) {
            degree[e[0]]++;
            degree[e[1]]++;
        }

        Set<Integer>[] forward = new HashSet[n + 1];
        for (int i = 0; i <= n; i++) {
            forward[i] = new HashSet<>();
        }

        for (int[] e : corridors) {
            int a = e[0], b = e[1];
            if (degree[a] > degree[b] || (degree[a] == degree[b] && a > b)) {
                int tmp = a;
                a = b;
                b = tmp;
            }
            forward[a].add(b);
        }

        int res = 0;
        for (int u = 1; u <= n; u++) {
            for (int v : forward[u]) {
                for (int w : forward[v]) {
                    if (forward[u].contains(w)) {
                        res++;
                    }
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
    int numberOfPaths(int n, vector<vector<int>>& corridors) {
        vector<int> degree(n + 1, 0);
        for (const auto& e : corridors) {
            degree[e[0]]++;
            degree[e[1]]++;
        }

        vector<unordered_set<int>> forward(n + 1);
        for (const auto& e : corridors) {
            int a = e[0], b = e[1];
            if (degree[a] > degree[b] || (degree[a] == degree[b] && a > b)) {
                swap(a, b);
            }
            forward[a].insert(b);
        }

        int res = 0;
        for (int u = 1; u <= n; u++) {
            for (int v : forward[u]) {
                for (int w : forward[v]) {
                    if (forward[u].count(w)) {
                        res++;
                    }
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
     * @param {number} n
     * @param {number[][]} corridors
     * @return {number}
     */
    numberOfPaths(n, corridors) {
        const degree = new Array(n + 1).fill(0);
        for (const [a, b] of corridors) {
            degree[a]++;
            degree[b]++;
        }

        const forward = Array.from({ length: n + 1 }, () => new Set());
        for (let [a, b] of corridors) {
            if (degree[a] > degree[b] || (degree[a] === degree[b] && a > b)) {
                [a, b] = [b, a];
            }
            forward[a].add(b);
        }

        let res = 0;
        for (let u = 1; u <= n; u++) {
            const fu = forward[u];
            for (const v of fu) {
                for (const w of forward[v]) {
                    if (fu.has(w)) {
                        res++;
                    }
                }
            }
        }

        return res;
    }
}
```

```csharp
public class Solution {
    public int NumberOfPaths(int n, int[][] corridors) {
        int[] degree = new int[n + 1];
        foreach (var e in corridors) {
            degree[e[0]]++;
            degree[e[1]]++;
        }

        var forward = new HashSet<int>[n + 1];
        for (int i = 0; i <= n; i++) {
            forward[i] = new HashSet<int>();
        }

        foreach (var e in corridors) {
            int a = e[0], b = e[1];
            if (degree[a] > degree[b] || (degree[a] == degree[b] && a > b)) {
                int tmp = a;
                a = b;
                b = tmp;
            }
            forward[a].Add(b);
        }

        int res = 0;
        for (int u = 1; u <= n; u++) {
            foreach (int v in forward[u]) {
                foreach (int w in forward[v]) {
                    if (forward[u].Contains(w)) {
                        res++;
                    }
                }
            }
        }

        return res;
    }
}
```

```go
func numberOfPaths(n int, corridors [][]int) int {
	degree := make([]int, n+1)
	for _, e := range corridors {
		degree[e[0]]++
		degree[e[1]]++
	}

	forward := make([]map[int]struct{}, n+1)
	for i := range forward {
		forward[i] = make(map[int]struct{})
	}

	for _, e := range corridors {
		a, b := e[0], e[1]
		if degree[a] > degree[b] || (degree[a] == degree[b] && a > b) {
			a, b = b, a
		}
		forward[a][b] = struct{}{}
	}

	res := 0
	for u := 1; u <= n; u++ {
		for v := range forward[u] {
			for w := range forward[v] {
				if _, ok := forward[u][w]; ok {
					res++
				}
			}
		}
	}

	return res
}
```

```kotlin
class Solution {
    fun numberOfPaths(n: Int, corridors: Array<IntArray>): Int {
        val degree = IntArray(n + 1)
        for (e in corridors) {
            degree[e[0]]++
            degree[e[1]]++
        }

        val forward = Array(n + 1) { HashSet<Int>() }
        for (e in corridors) {
            var a = e[0]
            var b = e[1]
            if (degree[a] > degree[b] || (degree[a] == degree[b] && a > b)) {
                val tmp = a
                a = b
                b = tmp
            }
            forward[a].add(b)
        }

        var res = 0
        for (u in 1..n) {
            for (v in forward[u]) {
                for (w in forward[v]) {
                    if (w in forward[u]) {
                        res++
                    }
                }
            }
        }

        return res
    }
}
```

```swift
class Solution {
    func numberOfPaths(_ n: Int, _ corridors: [[Int]]) -> Int {
        var degree = Array(repeating: 0, count: n + 1)
        for e in corridors {
            degree[e[0]] += 1
            degree[e[1]] += 1
        }

        var forward = Array(repeating: Set<Int>(), count: n + 1)
        for e in corridors {
            var a = e[0], b = e[1]
            if degree[a] > degree[b] || (degree[a] == degree[b] && a > b) {
                swap(&a, &b)
            }
            forward[a].insert(b)
        }

        var res = 0
        for u in 1...n {
            for v in forward[u] {
                for w in forward[v] where forward[u].contains(w) {
                    res += 1
                }
            }
        }

        return res
    }
}
```

```rust
impl Solution {
    pub fn number_of_paths(n: i32, corridors: Vec<Vec<i32>>) -> i32 {
        let n = n as usize;
        let mut degree = vec![0usize; n + 1];
        for e in &corridors {
            degree[e[0] as usize] += 1;
            degree[e[1] as usize] += 1;
        }

        let mut forward = vec![HashSet::new(); n + 1];
        for e in &corridors {
            let (mut a, mut b) = (e[0] as usize, e[1] as usize);
            if (degree[a], a) > (degree[b], b) {
                std::mem::swap(&mut a, &mut b);
            }
            forward[a].insert(b);
        }

        let mut res = 0;
        for u in 1..=n {
            for &v in &forward[u] {
                for w in &forward[v] {
                    if forward[u].contains(w) {
                        res += 1;
                    }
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
     * @param {number} n
     * @param {number[][]} corridors
     * @return {number}
     */
    numberOfPaths(n: number, corridors: number[][]): number {
        const degree: number[] = new Array(n + 1).fill(0);
        for (const [a, b] of corridors) {
            degree[a]++;
            degree[b]++;
        }

        const forward: Set<number>[] = Array.from(
            { length: n + 1 },
            () => new Set<number>(),
        );
        for (let [a, b] of corridors) {
            if (degree[a] > degree[b] || (degree[a] === degree[b] && a > b)) {
                [a, b] = [b, a];
            }
            forward[a].add(b);
        }

        let res = 0;
        for (let u = 1; u <= n; u++) {
            const fu = forward[u];
            for (const v of fu) {
                for (const w of forward[v]) {
                    if (fu.has(w)) {
                        res++;
                    }
                }
            }
        }

        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n + m \sqrt{m})$
- Space complexity: $O(n + m)$

> Where $n$ is the number of rooms and $m$ is the number of corridors. Every vertex has out-degree at most $\sqrt{2m}$, bounding the nested traversal over all $m$ directed edges to $O(m \sqrt{m})$.

---

## Common Pitfalls

### Overcounting Triangles with Undirected Adjacency Lists

If you store both directions `a -> b` and `b -> a` and count common neighbors for every corridor, each triangle `{u, v, w}` is counted $3$ times (once per edge). Orienting every edge consistently (by smaller room label or by smaller `(degree, room)`) guarantees each triangle is counted exactly once without needing division or deduplication sets.

### Off-by-One Indexing for 1-Indexed Rooms

Rooms are labeled from `1` to `n`, not `0` to `n - 1`. Allocating arrays or bitsets of length `n` instead of `n + 1` causes out-of-bounds errors when accessing room `n`.

### Missing Tie-Breaking in Degree Orientation

When orienting edges by degree, if two rooms have the same degree and you do not break ties deterministically (for example, by room label `a > b`), an edge can be oriented inconsistently or create directed cycles, causing triangles to be missed or double-counted.
