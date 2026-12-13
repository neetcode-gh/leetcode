## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Directed Weighted Graphs** - Modeling character conversion rules as directed edges between the 26 lowercase letters
- **Dijkstra's Algorithm** - Computing single-source shortest paths with non-negative weights using a min-heap
- **Floyd-Warshall Algorithm** - Computing all-pairs shortest paths on small graphs with a $26 \times 26$ distance matrix

---

## 1. Dijkstra's Algorithm

### Intuition

Each position `i` in `source` can be converted independently into `target[i]`, and each rule `(original[j] -> changed[j], cost[j])` defines a directed weighted edge in a 26-vertex graph of lowercase letters. Rather than searching for a conversion path on every character of the `10^5`-length strings, we can precompute the cheapest conversion cost from each of the 26 letters to every other letter.

Running Dijkstra's algorithm once from each of the 26 characters produces a `26 x 26` shortest-cost table `minCost`. Once precomputed, answering the total string conversion cost is a single $O(n)$ scan over `(source[i], target[i])`, returning `-1` immediately if any required conversion is unreachable.

### Algorithm

1. Build a directed adjacency list `adj` of size `26`, adding `(changed[i] - 'a', cost[i])` to `adj[original[i] - 'a']`.
2. For each starting letter `src` from `0` to `25`:
   - Initialize `minCost[src]` of length `26` to `INF`, set `minCost[src][src] = 0`, and push `(0, src)` into a min-heap.
   - Pop `(d, u)` from the heap; if `d > minCost[src][u]`, skip it.
   - For each outgoing edge `(v, w)` from `u`, if `d + w < minCost[src][v]`, update `minCost[src][v] = d + w` and push `(d + w, v)`.
3. Initialize `total = 0`. For each index `i` from `0` to `source.length - 1`:
   - Let `c = minCost[source[i] - 'a'][target[i] - 'a']`.
   - If `c == INF`, return `-1`; otherwise add `c` to `total`.
4. Return `total`.

::tabs-start

```python
class Solution:
    def minimumCost(
        self,
        source: str,
        target: str,
        original: List[str],
        changed: List[str],
        cost: List[int],
    ) -> int:
        import heapq

        adj = [[] for _ in range(26)]
        for a, b, c in zip(original, changed, cost):
            adj[ord(a) - 97].append((ord(b) - 97, c))

        inf = 10**15
        min_cost = [[inf] * 26 for _ in range(26)]

        for src in range(26):
            dist = min_cost[src]
            dist[src] = 0
            heap = [(0, src)]
            while heap:
                d, u = heapq.heappop(heap)
                if d > dist[u]:
                    continue
                for v, w in adj[u]:
                    nd = d + w
                    if nd < dist[v]:
                        dist[v] = nd
                        heapq.heappush(heap, (nd, v))

        total = 0
        for a, b in zip(source, target):
            c = min_cost[ord(a) - 97][ord(b) - 97]
            if c == inf:
                return -1
            total += c
        return total
```

```java
class Solution {
    public long minimumCost(String source, String target, char[] original, char[] changed, int[] cost) {
        List<int[]>[] adj = new ArrayList[26];
        for (int i = 0; i < 26; i++) {
            adj[i] = new ArrayList<>();
        }
        for (int i = 0; i < cost.length; i++) {
            adj[original[i] - 'a'].add(new int[]{changed[i] - 'a', cost[i]});
        }

        long inf = 1_000_000_000_000_000L;
        long[][] minCost = new long[26][26];

        for (int src = 0; src < 26; src++) {
            long[] dist = minCost[src];
            Arrays.fill(dist, inf);
            dist[src] = 0;
            PriorityQueue<long[]> minHeap = new PriorityQueue<>((a, b) -> Long.compare(a[0], b[0]));
            minHeap.offer(new long[]{0, src});

            while (!minHeap.isEmpty()) {
                long[] cur = minHeap.poll();
                long d = cur[0];
                int u = (int) cur[1];
                if (d > dist[u]) continue;
                for (int[] edge : adj[u]) {
                    int v = edge[0];
                    long nd = d + edge[1];
                    if (nd < dist[v]) {
                        dist[v] = nd;
                        minHeap.offer(new long[]{nd, v});
                    }
                }
            }
        }

        long total = 0;
        for (int i = 0; i < source.length(); i++) {
            long c = minCost[source.charAt(i) - 'a'][target.charAt(i) - 'a'];
            if (c == inf) return -1;
            total += c;
        }
        return total;
    }
}
```

```cpp
class Solution {
public:
    long long minimumCost(string source, string target, vector<char>& original, vector<char>& changed, vector<int>& cost) {
        vector<vector<pair<int, int>>> adj(26);
        for (size_t i = 0; i < cost.size(); i++) {
            adj[original[i] - 'a'].emplace_back(changed[i] - 'a', cost[i]);
        }

        const long long INF = 1e15;
        vector<vector<long long>> minCost(26, vector<long long>(26, INF));

        for (int src = 0; src < 26; src++) {
            auto& dist = minCost[src];
            dist[src] = 0;
            priority_queue<pair<long long, int>, vector<pair<long long, int>>, greater<>> minHeap;
            minHeap.emplace(0, src);

            while (!minHeap.empty()) {
                auto [d, u] = minHeap.top();
                minHeap.pop();
                if (d > dist[u]) continue;
                for (auto [v, w] : adj[u]) {
                    long long nd = d + w;
                    if (nd < dist[v]) {
                        dist[v] = nd;
                        minHeap.emplace(nd, v);
                    }
                }
            }
        }

        long long total = 0;
        for (size_t i = 0; i < source.size(); i++) {
            long long c = minCost[source[i] - 'a'][target[i] - 'a'];
            if (c == INF) return -1;
            total += c;
        }
        return total;
    }
};
```

```javascript
class Solution {
    /**
     * @param {string} source
     * @param {string} target
     * @param {string[]} original
     * @param {string[]} changed
     * @param {number[]} cost
     * @return {number}
     */
    minimumCost(source, target, original, changed, cost) {
        const adj = Array.from({ length: 26 }, () => []);
        for (let i = 0; i < cost.length; i++) {
            adj[original[i].charCodeAt(0) - 97].push([
                changed[i].charCodeAt(0) - 97,
                cost[i],
            ]);
        }

        const minCost = Array.from({ length: 26 }, () =>
            Array(26).fill(Infinity),
        );

        for (let src = 0; src < 26; src++) {
            const dist = minCost[src];
            dist[src] = 0;
            const heap = [[0, src]];

            const push = (item) => {
                heap.push(item);
                let i = heap.length - 1;
                while (i > 0) {
                    const p = (i - 1) >> 1;
                    if (heap[p][0] <= heap[i][0]) break;
                    [heap[p], heap[i]] = [heap[i], heap[p]];
                    i = p;
                }
            };

            const pop = () => {
                const top = heap[0];
                const last = heap.pop();
                if (heap.length > 0) {
                    heap[0] = last;
                    let i = 0;
                    const n = heap.length;
                    while (true) {
                        let s = i;
                        const l = 2 * i + 1;
                        const r = 2 * i + 2;
                        if (l < n && heap[l][0] < heap[s][0]) s = l;
                        if (r < n && heap[r][0] < heap[s][0]) s = r;
                        if (s === i) break;
                        [heap[i], heap[s]] = [heap[s], heap[i]];
                        i = s;
                    }
                }
                return top;
            };

            while (heap.length > 0) {
                const [d, u] = pop();
                if (d > dist[u]) continue;
                for (const [v, w] of adj[u]) {
                    const nd = d + w;
                    if (nd < dist[v]) {
                        dist[v] = nd;
                        push([nd, v]);
                    }
                }
            }
        }

        let total = 0;
        for (let i = 0; i < source.length; i++) {
            const c =
                minCost[source.charCodeAt(i) - 97][target.charCodeAt(i) - 97];
            if (c === Infinity) return -1;
            total += c;
        }
        return total;
    }
}
```

```csharp
public class Solution {
    public long MinimumCost(string source, string target, char[] original, char[] changed, int[] cost) {
        var adj = new List<(int, int)>[26];
        for (int i = 0; i < 26; i++) {
            adj[i] = new List<(int, int)>();
        }
        for (int i = 0; i < cost.Length; i++) {
            adj[original[i] - 'a'].Add((changed[i] - 'a', cost[i]));
        }

        const long INF = 1_000_000_000_000_000L;
        long[][] minCost = new long[26][];

        for (int src = 0; src < 26; src++) {
            long[] dist = new long[26];
            Array.Fill(dist, INF);
            dist[src] = 0;
            var pq = new PriorityQueue<int, long>();
            pq.Enqueue(src, 0);

            while (pq.TryDequeue(out int u, out long d)) {
                if (d > dist[u]) continue;
                foreach (var (v, w) in adj[u]) {
                    long nd = d + w;
                    if (nd < dist[v]) {
                        dist[v] = nd;
                        pq.Enqueue(v, nd);
                    }
                }
            }
            minCost[src] = dist;
        }

        long total = 0;
        for (int i = 0; i < source.Length; i++) {
            long c = minCost[source[i] - 'a'][target[i] - 'a'];
            if (c == INF) return -1;
            total += c;
        }
        return total;
    }
}
```

```go
type charNode struct {
	dist int64
	ch   int
}

func minimumCost(source string, target string, original []byte, changed []byte, cost []int) int64 {
	var adj [26][][2]int
	for i, c := range cost {
		u := int(original[i] - 'a')
		v := int(changed[i] - 'a')
		adj[u] = append(adj[u], [2]int{v, c})
	}

	const inf int64 = 1_000_000_000_000_000
	var minCost [26][26]int64

	for src := 0; src < 26; src++ {
		for j := 0; j < 26; j++ {
			minCost[src][j] = inf
		}
		minCost[src][src] = 0

		heap := []charNode{{0, src}}
		push := func(x charNode) {
			heap = append(heap, x)
			i := len(heap) - 1
			for i > 0 {
				p := (i - 1) / 2
				if heap[p].dist <= heap[i].dist {
					break
				}
				heap[p], heap[i] = heap[i], heap[p]
				i = p
			}
		}
		pop := func() charNode {
			top := heap[0]
			last := heap[len(heap)-1]
			heap = heap[:len(heap)-1]
			if len(heap) > 0 {
				heap[0] = last
				i, n := 0, len(heap)
				for {
					s, l, r := i, 2*i+1, 2*i+2
					if l < n && heap[l].dist < heap[s].dist {
						s = l
					}
					if r < n && heap[r].dist < heap[s].dist {
						s = r
					}
					if s == i {
						break
					}
					heap[i], heap[s] = heap[s], heap[i]
					i = s
				}
			}
			return top
		}

		for len(heap) > 0 {
			cur := pop()
			if cur.dist > minCost[src][cur.ch] {
				continue
			}
			for _, edge := range adj[cur.ch] {
				v, nd := edge[0], cur.dist+int64(edge[1])
				if nd < minCost[src][v] {
					minCost[src][v] = nd
					push(charNode{nd, v})
				}
			}
		}
	}

	var total int64
	for i := 0; i < len(source); i++ {
		c := minCost[source[i]-'a'][target[i]-'a']
		if c == inf {
			return -1
		}
		total += c
	}
	return total
}
```

```kotlin
class Solution {
    fun minimumCost(source: String, target: String, original: CharArray, changed: CharArray, cost: IntArray): Long {
        val adj = Array(26) { ArrayList<IntArray>() }
        for (i in cost.indices) {
            adj[original[i] - 'a'].add(intArrayOf(changed[i] - 'a', cost[i]))
        }

        val inf = 1_000_000_000_000_000L
        val minCost = Array(26) { LongArray(26) { inf } }

        for (src in 0 until 26) {
            val dist = minCost[src]
            dist[src] = 0L
            val minHeap = java.util.PriorityQueue<LongArray>(compareBy { it[0] })
            minHeap.offer(longArrayOf(0L, src.toLong()))

            while (minHeap.isNotEmpty()) {
                val cur = minHeap.poll()
                val d = cur[0]
                val u = cur[1].toInt()
                if (d > dist[u]) continue
                for (edge in adj[u]) {
                    val v = edge[0]
                    val nd = d + edge[1]
                    if (nd < dist[v]) {
                        dist[v] = nd
                        minHeap.offer(longArrayOf(nd, v.toLong()))
                    }
                }
            }
        }

        var total = 0L
        for (i in source.indices) {
            val c = minCost[source[i] - 'a'][target[i] - 'a']
            if (c == inf) return -1L
            total += c
        }
        return total
    }
}
```

```swift
class Solution {
    struct MinHeap {
        private var data: [(Int, Int)] = []

        var isEmpty: Bool { data.isEmpty }

        mutating func push(_ item: (Int, Int)) {
            data.append(item)
            var i = data.count - 1
            while i > 0 {
                let p = (i - 1) / 2
                if data[p].0 <= data[i].0 { break }
                data.swapAt(p, i)
                i = p
            }
        }

        mutating func pop() -> (Int, Int) {
            let top = data[0]
            let last = data.removeLast()
            if !data.isEmpty {
                data[0] = last
                var i = 0
                let n = data.count
                while true {
                    var s = i
                    let l = 2 * i + 1
                    let r = 2 * i + 2
                    if l < n && data[l].0 < data[s].0 { s = l }
                    if r < n && data[r].0 < data[s].0 { s = r }
                    if s == i { break }
                    data.swapAt(i, s)
                    i = s
                }
            }
            return top
        }
    }

    func minimumCost(_ source: String, _ target: String, _ original: [Character], _ changed: [Character], _ cost: [Int]) -> Int {
        var adj = Array(repeating: [(Int, Int)](), count: 26)
        for i in cost.indices {
            let u = Int(original[i].asciiValue!) - 97
            let v = Int(changed[i].asciiValue!) - 97
            adj[u].append((v, cost[i]))
        }

        let inf = 1_000_000_000_000_000
        var minCost = Array(repeating: Array(repeating: inf, count: 26), count: 26)

        for src in 0..<26 {
            minCost[src][src] = 0
            var heap = MinHeap()
            heap.push((0, src))

            while !heap.isEmpty {
                let (d, u) = heap.pop()
                if d > minCost[src][u] { continue }
                for (v, w) in adj[u] {
                    let nd = d + w
                    if nd < minCost[src][v] {
                        minCost[src][v] = nd
                        heap.push((nd, v))
                    }
                }
            }
        }

        var total = 0
        for (a, b) in zip(source.utf8, target.utf8) {
            let c = minCost[Int(a) - 97][Int(b) - 97]
            if c == inf { return -1 }
            total += c
        }
        return total
    }
}
```

```rust
impl Solution {
    pub fn minimum_cost(
        source: String,
        target: String,
        original: Vec<char>,
        changed: Vec<char>,
        cost: Vec<i32>,
    ) -> i64 {
        let mut adj = vec![Vec::new(); 26];
        for i in 0..cost.len() {
            let u = (original[i] as u8 - b'a') as usize;
            let v = (changed[i] as u8 - b'a') as usize;
            adj[u].push((v, cost[i] as i64));
        }

        let inf = 1_000_000_000_000_000i64;
        let mut min_cost = vec![vec![inf; 26]; 26];

        for src in 0..26 {
            min_cost[src][src] = 0;
            let mut heap = std::collections::BinaryHeap::new();
            heap.push(std::cmp::Reverse((0i64, src)));

            while let Some(std::cmp::Reverse((d, u))) = heap.pop() {
                if d > min_cost[src][u] {
                    continue;
                }
                for &(v, w) in &adj[u] {
                    let nd = d + w;
                    if nd < min_cost[src][v] {
                        min_cost[src][v] = nd;
                        heap.push(std::cmp::Reverse((nd, v)));
                    }
                }
            }
        }

        let mut total = 0i64;
        for (a, b) in source.bytes().zip(target.bytes()) {
            let c = min_cost[(a - b'a') as usize][(b - b'a') as usize];
            if c == inf {
                return -1;
            }
            total += c;
        }
        total
    }
}
```

```typescript
class Solution {
    /**
     * @param {string} source
     * @param {string} target
     * @param {string[]} original
     * @param {string[]} changed
     * @param {number[]} cost
     * @return {number}
     */
    minimumCost(
        source: string,
        target: string,
        original: string[],
        changed: string[],
        cost: number[],
    ): number {
        const adj: [number, number][][] = Array.from({ length: 26 }, () => []);
        for (let i = 0; i < cost.length; i++) {
            adj[original[i].charCodeAt(0) - 97].push([
                changed[i].charCodeAt(0) - 97,
                cost[i],
            ]);
        }

        const minCost: number[][] = Array.from({ length: 26 }, () =>
            Array(26).fill(Infinity),
        );

        for (let src = 0; src < 26; src++) {
            const dist = minCost[src];
            dist[src] = 0;
            const heap: [number, number][] = [[0, src]];

            const push = (item: [number, number]): void => {
                heap.push(item);
                let i = heap.length - 1;
                while (i > 0) {
                    const p = (i - 1) >> 1;
                    if (heap[p][0] <= heap[i][0]) break;
                    [heap[p], heap[i]] = [heap[i], heap[p]];
                    i = p;
                }
            };

            const pop = (): [number, number] => {
                const top = heap[0];
                const last = heap.pop()!;
                if (heap.length > 0) {
                    heap[0] = last;
                    let i = 0;
                    const n = heap.length;
                    while (true) {
                        let s = i;
                        const l = 2 * i + 1;
                        const r = 2 * i + 2;
                        if (l < n && heap[l][0] < heap[s][0]) s = l;
                        if (r < n && heap[r][0] < heap[s][0]) s = r;
                        if (s === i) break;
                        [heap[i], heap[s]] = [heap[s], heap[i]];
                        i = s;
                    }
                }
                return top;
            };

            while (heap.length > 0) {
                const [d, u] = pop();
                if (d > dist[u]) continue;
                for (const [v, w] of adj[u]) {
                    const nd = d + w;
                    if (nd < dist[v]) {
                        dist[v] = nd;
                        push([nd, v]);
                    }
                }
            }
        }

        let total = 0;
        for (let i = 0; i < source.length; i++) {
            const c =
                minCost[source.charCodeAt(i) - 97][target.charCodeAt(i) - 97];
            if (c === Infinity) return -1;
            total += c;
        }
        return total;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n + A \cdot (m + A) \log A)$, which simplifies to $O(n + m)$ since $A = 26$
- Space complexity: $O(A^2 + m)$, which simplifies to $O(m)$ since $A = 26$

> Where $n$ is the length of `source`, $m$ is the number of conversion rules (`cost.length`), and $A = 26$ is the alphabet size.

---

## 2. Floyd-Warshall Algorithm

### Intuition

Because the graph has only `26` vertices, the Floyd-Warshall algorithm needs at most $26^3 = 17,576$ iterations to compute the shortest conversion cost between every pair of lowercase letters. Unlike building an adjacency list and managing a priority queue, Floyd-Warshall works directly on a fixed `26 x 26` matrix with minimal code and constant extra space.

Since multiple rules can share the same `(original[i], changed[i])` pair with different costs, we keep only the minimum direct cost for each directed pair before running the triple loop.

### Algorithm

1. Initialize a `26 x 26` matrix `dist` with `INF = 10^15`, setting `dist[i][i] = 0` for all `0 <= i < 26`.
2. For each conversion rule `i`, set `u = original[i] - 'a'`, `v = changed[i] - 'a'`, and `dist[u][v] = min(dist[u][v], cost[i])`.
3. For `k` from `0` to `25`, for `i` from `0` to `25`, for `j` from `0` to `25`:
   - Update `dist[i][j] = min(dist[i][j], dist[i][k] + dist[k][j])`.
4. Initialize `total = 0`. For each character pair `(source[i], target[i])`:
   - Look up `c = dist[source[i] - 'a'][target[i] - 'a']`.
   - If `c == INF`, return `-1`; otherwise add `c` to `total`.
5. Return `total`.

::tabs-start

```python
class Solution:
    def minimumCost(
        self,
        source: str,
        target: str,
        original: List[str],
        changed: List[str],
        cost: List[int],
    ) -> int:
        inf = 10**15
        dist = [[inf] * 26 for _ in range(26)]
        for i in range(26):
            dist[i][i] = 0

        for a, b, c in zip(original, changed, cost):
            u, v = ord(a) - 97, ord(b) - 97
            if c < dist[u][v]:
                dist[u][v] = c

        for k in range(26):
            for i in range(26):
                for j in range(26):
                    if dist[i][k] + dist[k][j] < dist[i][j]:
                        dist[i][j] = dist[i][k] + dist[k][j]

        total = 0
        for a, b in zip(source, target):
            c = dist[ord(a) - 97][ord(b) - 97]
            if c == inf:
                return -1
            total += c
        return total
```

```java
class Solution {
    public long minimumCost(String source, String target, char[] original, char[] changed, int[] cost) {
        long inf = 1_000_000_000_000_000L;
        long[][] dist = new long[26][26];
        for (int i = 0; i < 26; i++) {
            Arrays.fill(dist[i], inf);
            dist[i][i] = 0;
        }

        for (int i = 0; i < cost.length; i++) {
            int u = original[i] - 'a';
            int v = changed[i] - 'a';
            dist[u][v] = Math.min(dist[u][v], cost[i]);
        }

        for (int k = 0; k < 26; k++) {
            for (int i = 0; i < 26; i++) {
                for (int j = 0; j < 26; j++) {
                    if (dist[i][k] + dist[k][j] < dist[i][j]) {
                        dist[i][j] = dist[i][k] + dist[k][j];
                    }
                }
            }
        }

        long total = 0;
        for (int i = 0; i < source.length(); i++) {
            long c = dist[source.charAt(i) - 'a'][target.charAt(i) - 'a'];
            if (c == inf) return -1;
            total += c;
        }
        return total;
    }
}
```

```cpp
class Solution {
public:
    long long minimumCost(string source, string target, vector<char>& original, vector<char>& changed, vector<int>& cost) {
        const long long INF = 1e15;
        long long dist[26][26];
        for (int i = 0; i < 26; i++) {
            for (int j = 0; j < 26; j++) {
                dist[i][j] = (i == j) ? 0 : INF;
            }
        }

        for (size_t i = 0; i < cost.size(); i++) {
            int u = original[i] - 'a';
            int v = changed[i] - 'a';
            dist[u][v] = min(dist[u][v], (long long)cost[i]);
        }

        for (int k = 0; k < 26; k++) {
            for (int i = 0; i < 26; i++) {
                for (int j = 0; j < 26; j++) {
                    if (dist[i][k] + dist[k][j] < dist[i][j]) {
                        dist[i][j] = dist[i][k] + dist[k][j];
                    }
                }
            }
        }

        long long total = 0;
        for (size_t i = 0; i < source.size(); i++) {
            long long c = dist[source[i] - 'a'][target[i] - 'a'];
            if (c == INF) return -1;
            total += c;
        }
        return total;
    }
};
```

```javascript
class Solution {
    /**
     * @param {string} source
     * @param {string} target
     * @param {string[]} original
     * @param {string[]} changed
     * @param {number[]} cost
     * @return {number}
     */
    minimumCost(source, target, original, changed, cost) {
        const dist = Array.from({ length: 26 }, () => Array(26).fill(Infinity));
        for (let i = 0; i < 26; i++) {
            dist[i][i] = 0;
        }

        for (let i = 0; i < cost.length; i++) {
            const u = original[i].charCodeAt(0) - 97;
            const v = changed[i].charCodeAt(0) - 97;
            if (cost[i] < dist[u][v]) {
                dist[u][v] = cost[i];
            }
        }

        for (let k = 0; k < 26; k++) {
            for (let i = 0; i < 26; i++) {
                for (let j = 0; j < 26; j++) {
                    if (dist[i][k] + dist[k][j] < dist[i][j]) {
                        dist[i][j] = dist[i][k] + dist[k][j];
                    }
                }
            }
        }

        let total = 0;
        for (let i = 0; i < source.length; i++) {
            const c =
                dist[source.charCodeAt(i) - 97][target.charCodeAt(i) - 97];
            if (c === Infinity) return -1;
            total += c;
        }
        return total;
    }
}
```

```csharp
public class Solution {
    public long MinimumCost(string source, string target, char[] original, char[] changed, int[] cost) {
        const long INF = 1_000_000_000_000_000L;
        long[,] dist = new long[26, 26];
        for (int i = 0; i < 26; i++) {
            for (int j = 0; j < 26; j++) {
                dist[i, j] = i == j ? 0 : INF;
            }
        }

        for (int i = 0; i < cost.Length; i++) {
            int u = original[i] - 'a';
            int v = changed[i] - 'a';
            if (cost[i] < dist[u, v]) {
                dist[u, v] = cost[i];
            }
        }

        for (int k = 0; k < 26; k++) {
            for (int i = 0; i < 26; i++) {
                for (int j = 0; j < 26; j++) {
                    if (dist[i, k] + dist[k, j] < dist[i, j]) {
                        dist[i, j] = dist[i, k] + dist[k, j];
                    }
                }
            }
        }

        long total = 0;
        for (int i = 0; i < source.Length; i++) {
            long c = dist[source[i] - 'a', target[i] - 'a'];
            if (c == INF) return -1;
            total += c;
        }
        return total;
    }
}
```

```go
func minimumCost(source string, target string, original []byte, changed []byte, cost []int) int64 {
	const inf int64 = 1_000_000_000_000_000
	var dist [26][26]int64
	for i := 0; i < 26; i++ {
		for j := 0; j < 26; j++ {
			if i != j {
				dist[i][j] = inf
			}
		}
	}

	for i, c := range cost {
		u, v := original[i]-'a', changed[i]-'a'
		if int64(c) < dist[u][v] {
			dist[u][v] = int64(c)
		}
	}

	for k := 0; k < 26; k++ {
		for i := 0; i < 26; i++ {
			for j := 0; j < 26; j++ {
				if dist[i][k]+dist[k][j] < dist[i][j] {
					dist[i][j] = dist[i][k] + dist[k][j]
				}
			}
		}
	}

	var total int64
	for i := 0; i < len(source); i++ {
		c := dist[source[i]-'a'][target[i]-'a']
		if c == inf {
			return -1
		}
		total += c
	}
	return total
}
```

```kotlin
class Solution {
    fun minimumCost(source: String, target: String, original: CharArray, changed: CharArray, cost: IntArray): Long {
        val inf = 1_000_000_000_000_000L
        val dist = Array(26) { i -> LongArray(26) { j -> if (i == j) 0L else inf } }

        for (i in cost.indices) {
            val u = original[i] - 'a'
            val v = changed[i] - 'a'
            if (cost[i].toLong() < dist[u][v]) {
                dist[u][v] = cost[i].toLong()
            }
        }

        for (k in 0 until 26) {
            for (i in 0 until 26) {
                for (j in 0 until 26) {
                    if (dist[i][k] + dist[k][j] < dist[i][j]) {
                        dist[i][j] = dist[i][k] + dist[k][j]
                    }
                }
            }
        }

        var total = 0L
        for (i in source.indices) {
            val c = dist[source[i] - 'a'][target[i] - 'a']
            if (c == inf) return -1L
            total += c
        }
        return total
    }
}
```

```swift
class Solution {
    func minimumCost(_ source: String, _ target: String, _ original: [Character], _ changed: [Character], _ cost: [Int]) -> Int {
        let inf = 1_000_000_000_000_000
        var dist = (0..<26).map { i in (0..<26).map { j in i == j ? 0 : inf } }

        for i in cost.indices {
            let u = Int(original[i].asciiValue!) - 97
            let v = Int(changed[i].asciiValue!) - 97
            dist[u][v] = min(dist[u][v], cost[i])
        }

        for k in 0..<26 {
            for i in 0..<26 {
                for j in 0..<26 {
                    if dist[i][k] + dist[k][j] < dist[i][j] {
                        dist[i][j] = dist[i][k] + dist[k][j]
                    }
                }
            }
        }

        var total = 0
        for (a, b) in zip(source.utf8, target.utf8) {
            let c = dist[Int(a) - 97][Int(b) - 97]
            if c == inf { return -1 }
            total += c
        }
        return total
    }
}
```

```rust
impl Solution {
    pub fn minimum_cost(
        source: String,
        target: String,
        original: Vec<char>,
        changed: Vec<char>,
        cost: Vec<i32>,
    ) -> i64 {
        let inf = 1_000_000_000_000_000i64;
        let mut dist = vec![vec![inf; 26]; 26];
        for i in 0..26 {
            dist[i][i] = 0;
        }

        for i in 0..cost.len() {
            let u = (original[i] as u8 - b'a') as usize;
            let v = (changed[i] as u8 - b'a') as usize;
            dist[u][v] = dist[u][v].min(cost[i] as i64);
        }

        for k in 0..26 {
            for i in 0..26 {
                for j in 0..26 {
                    if dist[i][k] + dist[k][j] < dist[i][j] {
                        dist[i][j] = dist[i][k] + dist[k][j];
                    }
                }
            }
        }

        let mut total = 0i64;
        for (a, b) in source.bytes().zip(target.bytes()) {
            let c = dist[(a - b'a') as usize][(b - b'a') as usize];
            if c == inf {
                return -1;
            }
            total += c;
        }
        total
    }
}
```

```typescript
class Solution {
    /**
     * @param {string} source
     * @param {string} target
     * @param {string[]} original
     * @param {string[]} changed
     * @param {number[]} cost
     * @return {number}
     */
    minimumCost(
        source: string,
        target: string,
        original: string[],
        changed: string[],
        cost: number[],
    ): number {
        const dist: number[][] = Array.from({ length: 26 }, () =>
            Array(26).fill(Infinity),
        );
        for (let i = 0; i < 26; i++) {
            dist[i][i] = 0;
        }

        for (let i = 0; i < cost.length; i++) {
            const u = original[i].charCodeAt(0) - 97;
            const v = changed[i].charCodeAt(0) - 97;
            if (cost[i] < dist[u][v]) {
                dist[u][v] = cost[i];
            }
        }

        for (let k = 0; k < 26; k++) {
            for (let i = 0; i < 26; i++) {
                for (let j = 0; j < 26; j++) {
                    if (dist[i][k] + dist[k][j] < dist[i][j]) {
                        dist[i][j] = dist[i][k] + dist[k][j];
                    }
                }
            }
        }

        let total = 0;
        for (let i = 0; i < source.length; i++) {
            const c =
                dist[source.charCodeAt(i) - 97][target.charCodeAt(i) - 97];
            if (c === Infinity) return -1;
            total += c;
        }
        return total;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n + m + A^3)$, which simplifies to $O(n + m)$ since $A = 26$
- Space complexity: $O(A^2)$, which simplifies to $O(1)$ since $A = 26$

> Where $n$ is the length of `source`, $m$ is the number of conversion rules (`cost.length`), and $A = 26$ is the alphabet size.

---

## Common Pitfalls

### Overwriting Cheaper Duplicate Rules

Multiple entries in `original` and `changed` can share the same directed character pair with different costs. Assigning `dist[u][v] = cost[i]` blindly can overwrite a cheaper rule with a more expensive one; always take `min(dist[u][v], cost[i])`.

### Using 32-Bit Integers for the Total Cost

Although each individual rule costs at most `10^6`, a string of length `10^5` converting each character across several hops can accumulate a total cost well beyond the 32-bit signed integer limit (`2.14 * 10^9`). Always accumulate the answer and shortest path distances in 64-bit integers.

### Treating Conversion Rules as Undirected

Rules are strictly directed: being able to convert `'a'` to `'b'` does not allow converting `'b'` to `'a'`. Populating both `dist[u][v]` and `dist[v][u]` introduces invalid reverse transitions and produces wrong answers.
