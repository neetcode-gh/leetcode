## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Graph Representation (Adjacency List)** - Building and traversing undirected graphs
- **Dijkstra's Algorithm** - Computing shortest paths using a min-heap (priority queue)
- **Breadth-First Search (BFS)** - Finding shortest paths in unweighted graphs by tracking edge counts

---

## 1. Dijkstra's Algorithm

### Intuition

Instead of tracking only the shortest arrival time at each vertex, we need the **second strictly smallest** arrival time at vertex `n`. Because revisiting vertices and edges is allowed, a second-best path to `n` might visit some intermediate vertex at its second-best arrival time, so we track two strictly distinct shortest arrival times per vertex: `dist1[u]` and `dist2[u]`.

Whenever we depart vertex `u` at arrival time `t`, we check the traffic light cycle `(t // change)`:
- If `(t // change)` is even, the light is green and we depart immediately at `t`.
- If `(t // change)` is odd, the light is red and we must wait until the start of the next green interval at `(t // change + 1) * change`.

Adding `time` gives the arrival time at every neighbor `v`. Running Dijkstra's algorithm with a min-heap guarantees that the first time we pop `(t, n)` with `t == dist2[n]`, `t` is the exact second minimum arrival time.

### Algorithm

1. Build an undirected adjacency list `adj` for vertices `1` through `n`.
2. Initialize `dist1` and `dist2` arrays of size `n + 1` with `∞`, and set `dist1[1] = 0`.
3. Push `(0, 1)` into a min-heap ordered by arrival time.
4. While the heap is not empty:
   - Pop `(t, u)`. If `t > dist2[u]`, skip this stale entry.
   - If `u == n` and `t == dist2[n]`, return `t`.
   - Compute departure time `depart`: if `(t // change) % 2 == 1`, set `depart = (t // change + 1) * change`, else `depart = t`.
   - Set `nextTime = depart + time`.
   - For each neighbor `v` of `u`:
     - If `nextTime < dist1[v]`, shift `dist2[v] = dist1[v]`, set `dist1[v] = nextTime`, and push `(nextTime, v)`.
     - Else if `dist1[v] < nextTime < dist2[v]`, set `dist2[v] = nextTime` and push `(nextTime, v)`.
5. Return `dist2[n]`.

::tabs-start

```python
class Solution:
    def secondMinimum(self, n: int, edges: List[List[int]], time: int, change: int) -> int:
        adj = [[] for _ in range(n + 1)]
        for u, v in edges:
            adj[u].append(v)
            adj[v].append(u)

        inf = float("inf")
        dist1 = [inf] * (n + 1)
        dist2 = [inf] * (n + 1)
        dist1[1] = 0

        heap = [(0, 1)]
        while heap:
            t, u = heapq.heappop(heap)
            if t > dist2[u]:
                continue
            if u == n and t == dist2[n]:
                return t

            depart = t
            if (depart // change) % 2 == 1:
                depart = (depart // change + 1) * change
            nextTime = depart + time

            for v in adj[u]:
                if nextTime < dist1[v]:
                    dist2[v] = dist1[v]
                    dist1[v] = nextTime
                    heapq.heappush(heap, (nextTime, v))
                elif dist1[v] < nextTime < dist2[v]:
                    dist2[v] = nextTime
                    heapq.heappush(heap, (nextTime, v))

        return dist2[n]
```

```java
public class Solution {
    public int secondMinimum(int n, int[][] edges, int time, int change) {
        List<Integer>[] adj = new ArrayList[n + 1];
        for (int i = 1; i <= n; i++) {
            adj[i] = new ArrayList<>();
        }
        for (int[] e : edges) {
            adj[e[0]].add(e[1]);
            adj[e[1]].add(e[0]);
        }

        int[] dist1 = new int[n + 1];
        int[] dist2 = new int[n + 1];
        Arrays.fill(dist1, Integer.MAX_VALUE);
        Arrays.fill(dist2, Integer.MAX_VALUE);
        dist1[1] = 0;

        PriorityQueue<int[]> pq = new PriorityQueue<>(Comparator.comparingInt(a -> a[0]));
        pq.offer(new int[]{0, 1});

        while (!pq.isEmpty()) {
            int[] cur = pq.poll();
            int t = cur[0], u = cur[1];
            if (t > dist2[u]) {
                continue;
            }
            if (u == n && t == dist2[n]) {
                return t;
            }

            int depart = t;
            if ((depart / change) % 2 == 1) {
                depart = (depart / change + 1) * change;
            }
            int nextTime = depart + time;

            for (int v : adj[u]) {
                if (nextTime < dist1[v]) {
                    dist2[v] = dist1[v];
                    dist1[v] = nextTime;
                    pq.offer(new int[]{nextTime, v});
                } else if (nextTime > dist1[v] && nextTime < dist2[v]) {
                    dist2[v] = nextTime;
                    pq.offer(new int[]{nextTime, v});
                }
            }
        }

        return dist2[n];
    }
}
```

```cpp
class Solution {
public:
    int secondMinimum(int n, vector<vector<int>>& edges, int time, int change) {
        vector<vector<int>> adj(n + 1);
        for (const auto& e : edges) {
            adj[e[0]].push_back(e[1]);
            adj[e[1]].push_back(e[0]);
        }

        vector<int> dist1(n + 1, INT_MAX), dist2(n + 1, INT_MAX);
        dist1[1] = 0;

        priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> pq;
        pq.push({0, 1});

        while (!pq.empty()) {
            auto [t, u] = pq.top();
            pq.pop();
            if (t > dist2[u]) {
                continue;
            }
            if (u == n && t == dist2[n]) {
                return t;
            }

            int depart = t;
            if ((depart / change) % 2 == 1) {
                depart = (depart / change + 1) * change;
            }
            int nextTime = depart + time;

            for (int v : adj[u]) {
                if (nextTime < dist1[v]) {
                    dist2[v] = dist1[v];
                    dist1[v] = nextTime;
                    pq.push({nextTime, v});
                } else if (nextTime > dist1[v] && nextTime < dist2[v]) {
                    dist2[v] = nextTime;
                    pq.push({nextTime, v});
                }
            }
        }

        return dist2[n];
    }
};
```

```javascript
class Solution {
    /**
     * @param {number} n
     * @param {number[][]} edges
     * @param {number} time
     * @param {number} change
     * @returns {number}
     */
    secondMinimum(n, edges, time, change) {
        const adj = Array.from({ length: n + 1 }, () => []);
        for (const [u, v] of edges) {
            adj[u].push(v);
            adj[v].push(u);
        }

        const dist1 = Array(n + 1).fill(Infinity);
        const dist2 = Array(n + 1).fill(Infinity);
        dist1[1] = 0;

        const heap = [[0, 1]];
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
                while (true) {
                    let smallest = i;
                    const l = 2 * i + 1;
                    const r = 2 * i + 2;
                    if (l < heap.length && heap[l][0] < heap[smallest][0]) smallest = l;
                    if (r < heap.length && heap[r][0] < heap[smallest][0]) smallest = r;
                    if (smallest === i) break;
                    [heap[i], heap[smallest]] = [heap[smallest], heap[i]];
                    i = smallest;
                }
            }
            return top;
        };

        while (heap.length > 0) {
            const [t, u] = pop();
            if (t > dist2[u]) {
                continue;
            }
            if (u === n && t === dist2[n]) {
                return t;
            }

            let depart = t;
            if (Math.floor(depart / change) % 2 === 1) {
                depart = (Math.floor(depart / change) + 1) * change;
            }
            const nextTime = depart + time;

            for (const v of adj[u]) {
                if (nextTime < dist1[v]) {
                    dist2[v] = dist1[v];
                    dist1[v] = nextTime;
                    push([nextTime, v]);
                } else if (nextTime > dist1[v] && nextTime < dist2[v]) {
                    dist2[v] = nextTime;
                    push([nextTime, v]);
                }
            }
        }

        return dist2[n];
    }
}
```

```csharp
public class Solution {
    public int SecondMinimum(int n, int[][] edges, int time, int change) {
        var adj = new List<int>[n + 1];
        for (int i = 1; i <= n; i++) {
            adj[i] = new List<int>();
        }
        foreach (var e in edges) {
            adj[e[0]].Add(e[1]);
            adj[e[1]].Add(e[0]);
        }

        int[] dist1 = new int[n + 1];
        int[] dist2 = new int[n + 1];
        Array.Fill(dist1, int.MaxValue);
        Array.Fill(dist2, int.MaxValue);
        dist1[1] = 0;

        var pq = new PriorityQueue<int, int>();
        pq.Enqueue(1, 0);

        while (pq.TryDequeue(out int u, out int t)) {
            if (t > dist2[u]) {
                continue;
            }
            if (u == n && t == dist2[n]) {
                return t;
            }

            int depart = t;
            if ((depart / change) % 2 == 1) {
                depart = (depart / change + 1) * change;
            }
            int nextTime = depart + time;

            foreach (int v in adj[u]) {
                if (nextTime < dist1[v]) {
                    dist2[v] = dist1[v];
                    dist1[v] = nextTime;
                    pq.Enqueue(v, nextTime);
                } else if (nextTime > dist1[v] && nextTime < dist2[v]) {
                    dist2[v] = nextTime;
                    pq.Enqueue(v, nextTime);
                }
            }
        }

        return dist2[n];
    }
}
```

```go
type timeState struct {
    t, u int
}

type timeMinHeap []timeState

func (h timeMinHeap) Len() int            { return len(h) }
func (h timeMinHeap) Less(i, j int) bool  { return h[i].t < h[j].t }
func (h timeMinHeap) Swap(i, j int)       { h[i], h[j] = h[j], h[i] }
func (h *timeMinHeap) Push(x interface{}) { *h = append(*h, x.(timeState)) }
func (h *timeMinHeap) Pop() interface{} {
    old := *h
    n := len(old)
    x := old[n-1]
    *h = old[:n-1]
    return x
}

func secondMinimum(n int, edges [][]int, time int, change int) int {
    adj := make([][]int, n+1)
    for _, e := range edges {
        adj[e[0]] = append(adj[e[0]], e[1])
        adj[e[1]] = append(adj[e[1]], e[0])
    }

    dist1 := make([]int, n+1)
    dist2 := make([]int, n+1)
    for i := 1; i <= n; i++ {
        dist1[i] = math.MaxInt
        dist2[i] = math.MaxInt
    }
    dist1[1] = 0

    pq := &timeMinHeap{{0, 1}}
    heap.Init(pq)

    for pq.Len() > 0 {
        cur := heap.Pop(pq).(timeState)
        t, u := cur.t, cur.u
        if t > dist2[u] {
            continue
        }
        if u == n && t == dist2[n] {
            return t
        }

        depart := t
        if (depart/change)%2 == 1 {
            depart = (depart/change + 1) * change
        }
        nextTime := depart + time

        for _, v := range adj[u] {
            if nextTime < dist1[v] {
                dist2[v] = dist1[v]
                dist1[v] = nextTime
                heap.Push(pq, timeState{nextTime, v})
            } else if nextTime > dist1[v] && nextTime < dist2[v] {
                dist2[v] = nextTime
                heap.Push(pq, timeState{nextTime, v})
            }
        }
    }

    return dist2[n]
}
```

```kotlin
class Solution {
    fun secondMinimum(n: Int, edges: Array<IntArray>, time: Int, change: Int): Int {
        val adj = Array(n + 1) { mutableListOf<Int>() }
        for (e in edges) {
            adj[e[0]].add(e[1])
            adj[e[1]].add(e[0])
        }

        val dist1 = IntArray(n + 1) { Int.MAX_VALUE }
        val dist2 = IntArray(n + 1) { Int.MAX_VALUE }
        dist1[1] = 0

        val pq = PriorityQueue<IntArray>(compareBy { it[0] })
        pq.offer(intArrayOf(0, 1))

        while (pq.isNotEmpty()) {
            val cur = pq.poll()
            val t = cur[0]
            val u = cur[1]
            if (t > dist2[u]) {
                continue
            }
            if (u == n && t == dist2[n]) {
                return t
            }

            var depart = t
            if ((depart / change) % 2 == 1) {
                depart = (depart / change + 1) * change
            }
            val nextTime = depart + time

            for (v in adj[u]) {
                if (nextTime < dist1[v]) {
                    dist2[v] = dist1[v]
                    dist1[v] = nextTime
                    pq.offer(intArrayOf(nextTime, v))
                } else if (nextTime > dist1[v] && nextTime < dist2[v]) {
                    dist2[v] = nextTime
                    pq.offer(intArrayOf(nextTime, v))
                }
            }
        }

        return dist2[n]
    }
}
```

```swift
class Solution {
    func secondMinimum(_ n: Int, _ edges: [[Int]], _ time: Int, _ change: Int) -> Int {
        var adj = Array(repeating: [Int](), count: n + 1)
        for e in edges {
            adj[e[0]].append(e[1])
            adj[e[1]].append(e[0])
        }

        var dist1 = Array(repeating: Int.max, count: n + 1)
        var dist2 = Array(repeating: Int.max, count: n + 1)
        dist1[1] = 0

        var heap = [(0, 1)]
        func push(_ item: (Int, Int)) {
            heap.append(item)
            var i = heap.count - 1
            while i > 0 {
                let p = (i - 1) / 2
                if heap[p].0 <= heap[i].0 { break }
                heap.swapAt(p, i)
                i = p
            }
        }
        func pop() -> (Int, Int) {
            let top = heap[0]
            let last = heap.removeLast()
            if !heap.isEmpty {
                heap[0] = last
                var i = 0
                while true {
                    var smallest = i
                    let l = 2 * i + 1
                    let r = 2 * i + 2
                    if l < heap.count && heap[l].0 < heap[smallest].0 { smallest = l }
                    if r < heap.count && heap[r].0 < heap[smallest].0 { smallest = r }
                    if smallest == i { break }
                    heap.swapAt(i, smallest)
                    i = smallest
                }
            }
            return top
        }

        while !heap.isEmpty {
            let (t, u) = pop()
            if t > dist2[u] {
                continue
            }
            if u == n && t == dist2[n] {
                return t
            }

            var depart = t
            if (depart / change) % 2 == 1 {
                depart = (depart / change + 1) * change
            }
            let nextTime = depart + time

            for v in adj[u] {
                if nextTime < dist1[v] {
                    dist2[v] = dist1[v]
                    dist1[v] = nextTime
                    push((nextTime, v))
                } else if nextTime > dist1[v] && nextTime < dist2[v] {
                    dist2[v] = nextTime
                    push((nextTime, v))
                }
            }
        }

        return dist2[n]
    }
}
```

```rust
impl Solution {
    pub fn second_minimum(n: i32, edges: Vec<Vec<i32>>, time: i32, change: i32) -> i32 {
        let n = n as usize;
        let mut adj = vec![vec![]; n + 1];
        for e in edges {
            let (u, v) = (e[0] as usize, e[1] as usize);
            adj[u].push(v);
            adj[v].push(u);
        }

        let mut dist1 = vec![i32::MAX; n + 1];
        let mut dist2 = vec![i32::MAX; n + 1];
        dist1[1] = 0;

        let mut pq = std::collections::BinaryHeap::new();
        pq.push(std::cmp::Reverse((0i32, 1usize)));

        while let Some(std::cmp::Reverse((t, u))) = pq.pop() {
            if t > dist2[u] {
                continue;
            }
            if u == n && t == dist2[n] {
                return t;
            }

            let mut depart = t;
            if (depart / change) % 2 == 1 {
                depart = (depart / change + 1) * change;
            }
            let next_time = depart + time;

            for &v in &adj[u] {
                if next_time < dist1[v] {
                    dist2[v] = dist1[v];
                    dist1[v] = next_time;
                    pq.push(std::cmp::Reverse((next_time, v)));
                } else if next_time > dist1[v] && next_time < dist2[v] {
                    dist2[v] = next_time;
                    pq.push(std::cmp::Reverse((next_time, v)));
                }
            }
        }

        dist2[n]
    }
}
```

```typescript
class Solution {
    /**
     * @param {number} n
     * @param {number[][]} edges
     * @param {number} time
     * @param {number} change
     * @returns {number}
     */
    secondMinimum(
        n: number,
        edges: number[][],
        time: number,
        change: number,
    ): number {
        const adj: number[][] = Array.from({ length: n + 1 }, () => []);
        for (const [u, v] of edges) {
            adj[u].push(v);
            adj[v].push(u);
        }

        const dist1: number[] = Array(n + 1).fill(Infinity);
        const dist2: number[] = Array(n + 1).fill(Infinity);
        dist1[1] = 0;

        const heap: [number, number][] = [[0, 1]];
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
                while (true) {
                    let smallest = i;
                    const l = 2 * i + 1;
                    const r = 2 * i + 2;
                    if (l < heap.length && heap[l][0] < heap[smallest][0]) smallest = l;
                    if (r < heap.length && heap[r][0] < heap[smallest][0]) smallest = r;
                    if (smallest === i) break;
                    [heap[i], heap[smallest]] = [heap[smallest], heap[i]];
                    i = smallest;
                }
            }
            return top;
        };

        while (heap.length > 0) {
            const [t, u] = pop();
            if (t > dist2[u]) {
                continue;
            }
            if (u === n && t === dist2[n]) {
                return t;
            }

            let depart = t;
            if (Math.floor(depart / change) % 2 === 1) {
                depart = (Math.floor(depart / change) + 1) * change;
            }
            const nextTime = depart + time;

            for (const v of adj[u]) {
                if (nextTime < dist1[v]) {
                    dist2[v] = dist1[v];
                    dist1[v] = nextTime;
                    push([nextTime, v]);
                } else if (nextTime > dist1[v] && nextTime < dist2[v]) {
                    dist2[v] = nextTime;
                    push([nextTime, v]);
                }
            }
        }

        return dist2[n];
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O((V + E) \log V)$
- Space complexity: $O(V + E)$

> Where $V = n$ is the number of vertices and $E$ is the number of edges. Each vertex is relaxed at most twice (for `dist1` and `dist2`), so the priority queue processes $O(V)$ entries.

---

## 2. Breadth-First Search (BFS)

### Intuition

Every edge takes the exact same traversal `time`, and all traffic lights are synchronized globally. By induction on the number of edges $k$, **every walk of length $k$ arrives at the exact same timestamp $T(k)$**, and because $\text{time} \ge 1$, $T(k)$ is strictly increasing with $k$:

$T(0) < T(1) < T(2) < \dots$

This eliminates the need for a priority queue altogether. Two walks have distinct arrival times if and only if they traverse a different number of edges. We can run a standard unweighted BFS to find the second smallest **edge count** `dist2[n]` from vertex `1` to vertex `n`, and then simulate the traffic light transitions for `dist2[n]` steps to compute the final arrival time.

### Algorithm

1. Build an undirected adjacency list `adj` for vertices `1` through `n`.
2. Initialize `dist1` and `dist2` arrays with `-1` (representing unvisited edge counts) and set `dist1[1] = 0`.
3. Push `(1, 0)` into a FIFO queue.
4. While the queue is not empty and `dist2[n] == -1`:
   - Pop `(u, d)` from the front of the queue and let `nextDist = d + 1`.
   - For each neighbor `v` of `u`:
     - If `dist1[v] == -1`, set `dist1[v] = nextDist` and enqueue `(v, nextDist)`.
     - Else if `dist2[v] == -1` and `dist1[v] < nextDist`, set `dist2[v] = nextDist` and enqueue `(v, nextDist)`.
5. Convert `dist2[n]` edges into total elapsed time by repeating `dist2[n]` times from `ans = 0`:
   - If `(ans // change) % 2 == 1`, set `ans = (ans // change + 1) * change`.
   - Add `time` to `ans`.
6. Return `ans`.

::tabs-start

```python
class Solution:
    def secondMinimum(self, n: int, edges: List[List[int]], time: int, change: int) -> int:
        adj = [[] for _ in range(n + 1)]
        for u, v in edges:
            adj[u].append(v)
            adj[v].append(u)

        dist1 = [-1] * (n + 1)
        dist2 = [-1] * (n + 1)
        dist1[1] = 0

        queue = deque([(1, 0)])
        while queue and dist2[n] == -1:
            u, d = queue.popleft()
            nextDist = d + 1
            for v in adj[u]:
                if dist1[v] == -1:
                    dist1[v] = nextDist
                    queue.append((v, nextDist))
                elif dist2[v] == -1 and dist1[v] < nextDist:
                    dist2[v] = nextDist
                    queue.append((v, nextDist))

        ans = 0
        for _ in range(dist2[n]):
            if (ans // change) % 2 == 1:
                ans = (ans // change + 1) * change
            ans += time

        return ans
```

```java
public class Solution {
    public int secondMinimum(int n, int[][] edges, int time, int change) {
        List<Integer>[] adj = new ArrayList[n + 1];
        for (int i = 1; i <= n; i++) {
            adj[i] = new ArrayList<>();
        }
        for (int[] e : edges) {
            adj[e[0]].add(e[1]);
            adj[e[1]].add(e[0]);
        }

        int[] dist1 = new int[n + 1];
        int[] dist2 = new int[n + 1];
        Arrays.fill(dist1, -1);
        Arrays.fill(dist2, -1);
        dist1[1] = 0;

        Deque<int[]> queue = new ArrayDeque<>();
        queue.offer(new int[]{1, 0});

        while (!queue.isEmpty() && dist2[n] == -1) {
            int[] cur = queue.poll();
            int u = cur[0], nextDist = cur[1] + 1;
            for (int v : adj[u]) {
                if (dist1[v] == -1) {
                    dist1[v] = nextDist;
                    queue.offer(new int[]{v, nextDist});
                } else if (dist2[v] == -1 && dist1[v] < nextDist) {
                    dist2[v] = nextDist;
                    queue.offer(new int[]{v, nextDist});
                }
            }
        }

        int ans = 0;
        for (int i = 0; i < dist2[n]; i++) {
            if ((ans / change) % 2 == 1) {
                ans = (ans / change + 1) * change;
            }
            ans += time;
        }

        return ans;
    }
}
```

```cpp
class Solution {
public:
    int secondMinimum(int n, vector<vector<int>>& edges, int time, int change) {
        vector<vector<int>> adj(n + 1);
        for (const auto& e : edges) {
            adj[e[0]].push_back(e[1]);
            adj[e[1]].push_back(e[0]);
        }

        vector<int> dist1(n + 1, -1), dist2(n + 1, -1);
        dist1[1] = 0;

        queue<pair<int, int>> q;
        q.push({1, 0});

        while (!q.empty() && dist2[n] == -1) {
            auto [u, d] = q.front();
            q.pop();
            int nextDist = d + 1;
            for (int v : adj[u]) {
                if (dist1[v] == -1) {
                    dist1[v] = nextDist;
                    q.push({v, nextDist});
                } else if (dist2[v] == -1 && dist1[v] < nextDist) {
                    dist2[v] = nextDist;
                    q.push({v, nextDist});
                }
            }
        }

        int ans = 0;
        for (int i = 0; i < dist2[n]; i++) {
            if ((ans / change) % 2 == 1) {
                ans = (ans / change + 1) * change;
            }
            ans += time;
        }

        return ans;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number} n
     * @param {number[][]} edges
     * @param {number} time
     * @param {number} change
     * @returns {number}
     */
    secondMinimum(n, edges, time, change) {
        const adj = Array.from({ length: n + 1 }, () => []);
        for (const [u, v] of edges) {
            adj[u].push(v);
            adj[v].push(u);
        }

        const dist1 = Array(n + 1).fill(-1);
        const dist2 = Array(n + 1).fill(-1);
        dist1[1] = 0;

        const queue = [[1, 0]];
        let head = 0;
        while (head < queue.length && dist2[n] === -1) {
            const [u, d] = queue[head++];
            const nextDist = d + 1;
            for (const v of adj[u]) {
                if (dist1[v] === -1) {
                    dist1[v] = nextDist;
                    queue.push([v, nextDist]);
                } else if (dist2[v] === -1 && dist1[v] < nextDist) {
                    dist2[v] = nextDist;
                    queue.push([v, nextDist]);
                }
            }
        }

        let ans = 0;
        for (let i = 0; i < dist2[n]; i++) {
            if (Math.floor(ans / change) % 2 === 1) {
                ans = (Math.floor(ans / change) + 1) * change;
            }
            ans += time;
        }

        return ans;
    }
}
```

```csharp
public class Solution {
    public int SecondMinimum(int n, int[][] edges, int time, int change) {
        var adj = new List<int>[n + 1];
        for (int i = 1; i <= n; i++) {
            adj[i] = new List<int>();
        }
        foreach (var e in edges) {
            adj[e[0]].Add(e[1]);
            adj[e[1]].Add(e[0]);
        }

        int[] dist1 = new int[n + 1];
        int[] dist2 = new int[n + 1];
        Array.Fill(dist1, -1);
        Array.Fill(dist2, -1);
        dist1[1] = 0;

        var queue = new Queue<(int, int)>();
        queue.Enqueue((1, 0));

        while (queue.Count > 0 && dist2[n] == -1) {
            var (u, d) = queue.Dequeue();
            int nextDist = d + 1;
            foreach (int v in adj[u]) {
                if (dist1[v] == -1) {
                    dist1[v] = nextDist;
                    queue.Enqueue((v, nextDist));
                } else if (dist2[v] == -1 && dist1[v] < nextDist) {
                    dist2[v] = nextDist;
                    queue.Enqueue((v, nextDist));
                }
            }
        }

        int ans = 0;
        for (int i = 0; i < dist2[n]; i++) {
            if ((ans / change) % 2 == 1) {
                ans = (ans / change + 1) * change;
            }
            ans += time;
        }

        return ans;
    }
}
```

```go
func secondMinimum(n int, edges [][]int, time int, change int) int {
    adj := make([][]int, n+1)
    for _, e := range edges {
        adj[e[0]] = append(adj[e[0]], e[1])
        adj[e[1]] = append(adj[e[1]], e[0])
    }

    dist1 := make([]int, n+1)
    dist2 := make([]int, n+1)
    for i := 1; i <= n; i++ {
        dist1[i] = -1
        dist2[i] = -1
    }
    dist1[1] = 0

    queue := [][2]int{{1, 0}}
    for head := 0; head < len(queue) && dist2[n] == -1; head++ {
        u, nextDist := queue[head][0], queue[head][1]+1
        for _, v := range adj[u] {
            if dist1[v] == -1 {
                dist1[v] = nextDist
                queue = append(queue, [2]int{v, nextDist})
            } else if dist2[v] == -1 && dist1[v] < nextDist {
                dist2[v] = nextDist
                queue = append(queue, [2]int{v, nextDist})
            }
        }
    }

    ans := 0
    for i := 0; i < dist2[n]; i++ {
        if (ans/change)%2 == 1 {
            ans = (ans/change + 1) * change
        }
        ans += time
    }

    return ans
}
```

```kotlin
class Solution {
    fun secondMinimum(n: Int, edges: Array<IntArray>, time: Int, change: Int): Int {
        val adj = Array(n + 1) { mutableListOf<Int>() }
        for (e in edges) {
            adj[e[0]].add(e[1])
            adj[e[1]].add(e[0])
        }

        val dist1 = IntArray(n + 1) { -1 }
        val dist2 = IntArray(n + 1) { -1 }
        dist1[1] = 0

        val queue = java.util.ArrayDeque<IntArray>()
        queue.add(intArrayOf(1, 0))

        while (queue.isNotEmpty() && dist2[n] == -1) {
            val cur = queue.poll()
            val u = cur[0]
            val nextDist = cur[1] + 1
            for (v in adj[u]) {
                if (dist1[v] == -1) {
                    dist1[v] = nextDist
                    queue.add(intArrayOf(v, nextDist))
                } else if (dist2[v] == -1 && dist1[v] < nextDist) {
                    dist2[v] = nextDist
                    queue.add(intArrayOf(v, nextDist))
                }
            }
        }

        var ans = 0
        repeat(dist2[n]) {
            if ((ans / change) % 2 == 1) {
                ans = (ans / change + 1) * change
            }
            ans += time
        }

        return ans
    }
}
```

```swift
class Solution {
    func secondMinimum(_ n: Int, _ edges: [[Int]], _ time: Int, _ change: Int) -> Int {
        var adj = Array(repeating: [Int](), count: n + 1)
        for e in edges {
            adj[e[0]].append(e[1])
            adj[e[1]].append(e[0])
        }

        var dist1 = Array(repeating: -1, count: n + 1)
        var dist2 = Array(repeating: -1, count: n + 1)
        dist1[1] = 0

        var queue = [(1, 0)]
        var head = 0
        while head < queue.count && dist2[n] == -1 {
            let (u, d) = queue[head]
            head += 1
            let nextDist = d + 1
            for v in adj[u] {
                if dist1[v] == -1 {
                    dist1[v] = nextDist
                    queue.append((v, nextDist))
                } else if dist2[v] == -1 && dist1[v] < nextDist {
                    dist2[v] = nextDist
                    queue.append((v, nextDist))
                }
            }
        }

        var ans = 0
        for _ in 0..<dist2[n] {
            if (ans / change) % 2 == 1 {
                ans = (ans / change + 1) * change
            }
            ans += time
        }

        return ans
    }
}
```

```rust
impl Solution {
    pub fn second_minimum(n: i32, edges: Vec<Vec<i32>>, time: i32, change: i32) -> i32 {
        let n = n as usize;
        let mut adj = vec![vec![]; n + 1];
        for e in edges {
            let (u, v) = (e[0] as usize, e[1] as usize);
            adj[u].push(v);
            adj[v].push(u);
        }

        let mut dist1 = vec![-1i32; n + 1];
        let mut dist2 = vec![-1i32; n + 1];
        dist1[1] = 0;

        let mut queue = std::collections::VecDeque::new();
        queue.push_back((1usize, 0i32));

        while let Some((u, d)) = queue.pop_front() {
            if dist2[n] != -1 {
                break;
            }
            let next_dist = d + 1;
            for &v in &adj[u] {
                if dist1[v] == -1 {
                    dist1[v] = next_dist;
                    queue.push_back((v, next_dist));
                } else if dist2[v] == -1 && dist1[v] < next_dist {
                    dist2[v] = next_dist;
                    queue.push_back((v, next_dist));
                }
            }
        }

        let mut ans = 0;
        for _ in 0..dist2[n] {
            if (ans / change) % 2 == 1 {
                ans = (ans / change + 1) * change;
            }
            ans += time;
        }

        ans
    }
}
```

```typescript
class Solution {
    /**
     * @param {number} n
     * @param {number[][]} edges
     * @param {number} time
     * @param {number} change
     * @returns {number}
     */
    secondMinimum(
        n: number,
        edges: number[][],
        time: number,
        change: number,
    ): number {
        const adj: number[][] = Array.from({ length: n + 1 }, () => []);
        for (const [u, v] of edges) {
            adj[u].push(v);
            adj[v].push(u);
        }

        const dist1: number[] = Array(n + 1).fill(-1);
        const dist2: number[] = Array(n + 1).fill(-1);
        dist1[1] = 0;

        const queue: [number, number][] = [[1, 0]];
        let head = 0;
        while (head < queue.length && dist2[n] === -1) {
            const [u, d] = queue[head++];
            const nextDist = d + 1;
            for (const v of adj[u]) {
                if (dist1[v] === -1) {
                    dist1[v] = nextDist;
                    queue.push([v, nextDist]);
                } else if (dist2[v] === -1 && dist1[v] < nextDist) {
                    dist2[v] = nextDist;
                    queue.push([v, nextDist]);
                }
            }
        }

        let ans = 0;
        for (let i = 0; i < dist2[n]; i++) {
            if (Math.floor(ans / change) % 2 === 1) {
                ans = (Math.floor(ans / change) + 1) * change;
            }
            ans += time;
        }

        return ans;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(V + E)$
- Space complexity: $O(V + E)$

> Where $V = n$ is the number of vertices and $E$ is the number of edges. Every vertex is enqueued at most twice (once for `dist1`, once for `dist2`), and the final time calculation loops at most $V + 1$ times.

---

## Common Pitfalls

### Allowing Equal Arrival Times as the Second Minimum

The problem asks for a **strictly greater** second minimum time, not simply the second path to arrive at vertex `n`. If two distinct shortest paths both arrive at `dist1[v]`, you must not record `dist1[v]` as `dist2[v]` — always require `dist1[v] < nextTime` (or `dist1[v] < nextDist`).

### Waiting at the Destination Vertex

Traffic light delays only apply before **departing** a vertex along the next edge, never upon arriving at vertex `n`. Apply the red-light wait check before adding `time` for each edge traversal, not after the final arrival.

### Stopping Exploration Upon Reaching Vertex `n` Once

Because revisiting vertices (including vertex `n` itself) is allowed, you cannot stop expanding from `n` when `dist1[n]` is discovered. For example, on a single-edge graph `1 - 2`, the second minimum walk is `1 -> 2 -> 1 -> 2`, which must leave vertex `2` after its first arrival.
