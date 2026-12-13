## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Functional Graphs** - Directed graphs where every vertex has out-degree `1`, decomposing each component into one cycle with trees feeding into it
- **Cycle Detection** - Finding directed cycles iteratively using visit timestamps
- **Topological Sort (Kahn's Algorithm)** - Pruning leaf chains layer by layer while computing longest incoming path depths via dynamic programming

---

## 1. Cycle Detection + Reverse Graph BFS

### Intuition

Because every employee has exactly one favorite (`favorite[i] != i`), every connected component of the directed graph `i -> favorite[i]` contains **exactly one directed cycle**, with trees of employees pointing inward toward that cycle. There are only two valid ways to seat employees around a circular table:

1. **A single cycle of length $\ge 3$:** Everyone in the cycle sits in order so each person is adjacent to their favorite. No outsiders can be attached without breaking a cycle adjacency, and two separate cycles of length $\ge 3$ cannot share one circular table. Thus, this case contributes the **maximum cycle length** among all cycles of length $\ge 3$.
2. **Cycles of length `2` (mutual favorites `a <-> b`):** Since `a` and `b` satisfy each other on one side, their other sides are free to attach the longest incoming chains ending at `a` and `b`. Moreover, multiple such extended pairs do not constrain their outer endpoints, so **all** 2-cycle components can be placed side by side around the same circular table. This case contributes the **sum** of `maxChain(a) + maxChain(b)` across every 2-cycle.

The final answer is the maximum of these two cases.

### Algorithm

1. Build a reversed adjacency list `rev` where `rev[favorite[i]]` stores `i`, allowing traversal backward along incoming chains.
2. Detect every cycle iteratively using a `visitTime` array (initialized to `0`) and a monotonically increasing `timer = 1`:
   - For each unvisited node `i`, record `startTime = timer` and follow `favorite` pointers until hitting an already visited node `curr`.
   - If `visitTime[curr] >= startTime`, we found a new cycle of length `cycleLen = timer - visitTime[curr]`.
   - If `cycleLen == 2`, record the mutual pair `(curr, favorite[curr])`; otherwise update `longestCycle = max(longestCycle, cycleLen)`.
3. For each mutual pair `(a, b)`, run level-by-level BFS on `rev` starting from `a` (skipping edge `a -> b`) to compute the longest chain length ending at `a` (including `a`), and similarly from `b` (skipping `b -> a`). Add both chain lengths to `twoCycleInvitations`.
4. Return `max(longestCycle, twoCycleInvitations)`.

::tabs-start

```python
class Solution:
    def maximumInvitations(self, favorite: List[int]) -> int:
        n = len(favorite)
        rev = [[] for _ in range(n)]
        for i, fav in enumerate(favorite):
            rev[fav].append(i)

        visit_time = [0] * n
        timer = 1
        longest_cycle = 0
        two_cycles = []

        for i in range(n):
            if visit_time[i]:
                continue
            start_time = timer
            curr = i
            while not visit_time[curr]:
                visit_time[curr] = timer
                timer += 1
                curr = favorite[curr]
            if visit_time[curr] >= start_time:
                cycle_len = timer - visit_time[curr]
                if cycle_len == 2:
                    two_cycles.append((curr, favorite[curr]))
                else:
                    longest_cycle = max(longest_cycle, cycle_len)

        def max_chain(start: int, blocked: int) -> int:
            queue = deque([start])
            depth = 0
            while queue:
                depth += 1
                for _ in range(len(queue)):
                    u = queue.popleft()
                    for v in rev[u]:
                        if v != blocked:
                            queue.append(v)
            return depth

        two_cycle_invitations = 0
        for a, b in two_cycles:
            two_cycle_invitations += max_chain(a, b) + max_chain(b, a)

        return max(longest_cycle, two_cycle_invitations)
```

```java
class Solution {
    private int maxChain(List<List<Integer>> rev, int start, int blocked) {
        Queue<Integer> queue = new ArrayDeque<>();
        queue.offer(start);
        int depth = 0;
        while (!queue.isEmpty()) {
            depth++;
            int size = queue.size();
            for (int i = 0; i < size; i++) {
                int u = queue.poll();
                for (int v : rev.get(u)) {
                    if (v != blocked) {
                        queue.offer(v);
                    }
                }
            }
        }
        return depth;
    }

    public int maximumInvitations(int[] favorite) {
        int n = favorite.length;
        List<List<Integer>> rev = new ArrayList<>(n);
        for (int i = 0; i < n; i++) {
            rev.add(new ArrayList<>());
        }
        for (int i = 0; i < n; i++) {
            rev.get(favorite[i]).add(i);
        }

        int[] visitTime = new int[n];
        int timer = 1;
        int longestCycle = 0;
        List<int[]> twoCycles = new ArrayList<>();

        for (int i = 0; i < n; i++) {
            if (visitTime[i] != 0) {
                continue;
            }
            int startTime = timer;
            int curr = i;
            while (visitTime[curr] == 0) {
                visitTime[curr] = timer++;
                curr = favorite[curr];
            }
            if (visitTime[curr] >= startTime) {
                int cycleLen = timer - visitTime[curr];
                if (cycleLen == 2) {
                    twoCycles.add(new int[]{curr, favorite[curr]});
                } else {
                    longestCycle = Math.max(longestCycle, cycleLen);
                }
            }
        }

        int twoCycleInvitations = 0;
        for (int[] pair : twoCycles) {
            twoCycleInvitations += maxChain(rev, pair[0], pair[1]) + maxChain(rev, pair[1], pair[0]);
        }

        return Math.max(longestCycle, twoCycleInvitations);
    }
}
```

```cpp
class Solution {
public:
    int maximumInvitations(vector<int>& favorite) {
        int n = favorite.size();
        vector<vector<int>> rev(n);
        for (int i = 0; i < n; i++) {
            rev[favorite[i]].push_back(i);
        }

        vector<int> visitTime(n, 0);
        int timer = 1;
        int longestCycle = 0;
        vector<pair<int, int>> twoCycles;

        for (int i = 0; i < n; i++) {
            if (visitTime[i] != 0) {
                continue;
            }
            int startTime = timer;
            int curr = i;
            while (visitTime[curr] == 0) {
                visitTime[curr] = timer++;
                curr = favorite[curr];
            }
            if (visitTime[curr] >= startTime) {
                int cycleLen = timer - visitTime[curr];
                if (cycleLen == 2) {
                    twoCycles.push_back({curr, favorite[curr]});
                } else {
                    longestCycle = max(longestCycle, cycleLen);
                }
            }
        }

        auto maxChain = [&](int start, int blocked) {
            queue<int> q;
            q.push(start);
            int depth = 0;
            while (!q.empty()) {
                depth++;
                int sz = q.size();
                while (sz--) {
                    int u = q.front();
                    q.pop();
                    for (int v : rev[u]) {
                        if (v != blocked) {
                            q.push(v);
                        }
                    }
                }
            }
            return depth;
        };

        int twoCycleInvitations = 0;
        for (auto [a, b] : twoCycles) {
            twoCycleInvitations += maxChain(a, b) + maxChain(b, a);
        }

        return max(longestCycle, twoCycleInvitations);
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[]} favorite
     * @return {number}
     */
    maximumInvitations(favorite) {
        const n = favorite.length;
        const rev = Array.from({ length: n }, () => []);
        for (let i = 0; i < n; i++) {
            rev[favorite[i]].push(i);
        }

        const visitTime = new Array(n).fill(0);
        let timer = 1;
        let longestCycle = 0;
        const twoCycles = [];

        for (let i = 0; i < n; i++) {
            if (visitTime[i] !== 0) continue;
            const startTime = timer;
            let curr = i;
            while (visitTime[curr] === 0) {
                visitTime[curr] = timer++;
                curr = favorite[curr];
            }
            if (visitTime[curr] >= startTime) {
                const cycleLen = timer - visitTime[curr];
                if (cycleLen === 2) {
                    twoCycles.push([curr, favorite[curr]]);
                } else {
                    longestCycle = Math.max(longestCycle, cycleLen);
                }
            }
        }

        const maxChain = (start, blocked) => {
            const queue = [start];
            let head = 0;
            let depth = 0;
            while (head < queue.length) {
                depth++;
                const levelEnd = queue.length;
                while (head < levelEnd) {
                    const u = queue[head++];
                    for (const v of rev[u]) {
                        if (v !== blocked) {
                            queue.push(v);
                        }
                    }
                }
            }
            return depth;
        };

        let twoCycleInvitations = 0;
        for (const [a, b] of twoCycles) {
            twoCycleInvitations += maxChain(a, b) + maxChain(b, a);
        }

        return Math.max(longestCycle, twoCycleInvitations);
    }
}
```

```csharp
public class Solution {
    public int MaximumInvitations(int[] favorite) {
        int n = favorite.Length;
        List<int>[] rev = new List<int>[n];
        for (int i = 0; i < n; i++) {
            rev[i] = new List<int>();
        }
        for (int i = 0; i < n; i++) {
            rev[favorite[i]].Add(i);
        }

        int[] visitTime = new int[n];
        int timer = 1;
        int longestCycle = 0;
        List<(int a, int b)> twoCycles = new List<(int, int)>();

        for (int i = 0; i < n; i++) {
            if (visitTime[i] != 0) {
                continue;
            }
            int startTime = timer;
            int curr = i;
            while (visitTime[curr] == 0) {
                visitTime[curr] = timer++;
                curr = favorite[curr];
            }
            if (visitTime[curr] >= startTime) {
                int cycleLen = timer - visitTime[curr];
                if (cycleLen == 2) {
                    twoCycles.Add((curr, favorite[curr]));
                } else {
                    longestCycle = Math.Max(longestCycle, cycleLen);
                }
            }
        }

        int MaxChain(int start, int blocked) {
            Queue<int> queue = new Queue<int>();
            queue.Enqueue(start);
            int depth = 0;
            while (queue.Count > 0) {
                depth++;
                int size = queue.Count;
                for (int i = 0; i < size; i++) {
                    int u = queue.Dequeue();
                    foreach (int v in rev[u]) {
                        if (v != blocked) {
                            queue.Enqueue(v);
                        }
                    }
                }
            }
            return depth;
        }

        int twoCycleInvitations = 0;
        foreach (var (a, b) in twoCycles) {
            twoCycleInvitations += MaxChain(a, b) + MaxChain(b, a);
        }

        return Math.Max(longestCycle, twoCycleInvitations);
    }
}
```

```go
func maximumInvitations(favorite []int) int {
    n := len(favorite)
    rev := make([][]int, n)
    for i, fav := range favorite {
        rev[fav] = append(rev[fav], i)
    }

    visitTime := make([]int, n)
    timer := 1
    longestCycle := 0
    var twoCycles [][2]int

    for i := 0; i < n; i++ {
        if visitTime[i] != 0 {
            continue
        }
        startTime := timer
        curr := i
        for visitTime[curr] == 0 {
            visitTime[curr] = timer
            timer++
            curr = favorite[curr]
        }
        if visitTime[curr] >= startTime {
            cycleLen := timer - visitTime[curr]
            if cycleLen == 2 {
                twoCycles = append(twoCycles, [2]int{curr, favorite[curr]})
            } else if cycleLen > longestCycle {
                longestCycle = cycleLen
            }
        }
    }

    maxChain := func(start, blocked int) int {
        queue := []int{start}
        head := 0
        depth := 0
        for head < len(queue) {
            depth++
            levelEnd := len(queue)
            for head < levelEnd {
                u := queue[head]
                head++
                for _, v := range rev[u] {
                    if v != blocked {
                        queue = append(queue, v)
                    }
                }
            }
        }
        return depth
    }

    twoCycleInvitations := 0
    for _, pair := range twoCycles {
        twoCycleInvitations += maxChain(pair[0], pair[1]) + maxChain(pair[1], pair[0])
    }

    if twoCycleInvitations > longestCycle {
        return twoCycleInvitations
    }
    return longestCycle
}
```

```kotlin
class Solution {
    fun maximumInvitations(favorite: IntArray): Int {
        val n = favorite.size
        val rev = Array(n) { ArrayList<Int>() }
        for (i in 0 until n) {
            rev[favorite[i]].add(i)
        }

        val visitTime = IntArray(n)
        var timer = 1
        var longestCycle = 0
        val twoCycles = ArrayList<IntArray>()

        for (i in 0 until n) {
            if (visitTime[i] != 0) continue
            val startTime = timer
            var curr = i
            while (visitTime[curr] == 0) {
                visitTime[curr] = timer++
                curr = favorite[curr]
            }
            if (visitTime[curr] >= startTime) {
                val cycleLen = timer - visitTime[curr]
                if (cycleLen == 2) {
                    twoCycles.add(intArrayOf(curr, favorite[curr]))
                } else {
                    longestCycle = maxOf(longestCycle, cycleLen)
                }
            }
        }

        fun maxChain(start: Int, blocked: Int): Int {
            val queue = ArrayDeque<Int>()
            queue.addLast(start)
            var depth = 0
            while (queue.isNotEmpty()) {
                depth++
                val size = queue.size
                repeat(size) {
                    val u = queue.removeFirst()
                    for (v in rev[u]) {
                        if (v != blocked) {
                            queue.addLast(v)
                        }
                    }
                }
            }
            return depth
        }

        var twoCycleInvitations = 0
        for (pair in twoCycles) {
            twoCycleInvitations += maxChain(pair[0], pair[1]) + maxChain(pair[1], pair[0])
        }

        return maxOf(longestCycle, twoCycleInvitations)
    }
}
```

```swift
class Solution {
    func maximumInvitations(_ favorite: [Int]) -> Int {
        let n = favorite.count
        var rev = Array(repeating: [Int](), count: n)
        for i in 0..<n {
            rev[favorite[i]].append(i)
        }

        var visitTime = Array(repeating: 0, count: n)
        var timer = 1
        var longestCycle = 0
        var twoCycles = [(Int, Int)]()

        for i in 0..<n {
            if visitTime[i] != 0 { continue }
            let startTime = timer
            var curr = i
            while visitTime[curr] == 0 {
                visitTime[curr] = timer
                timer += 1
                curr = favorite[curr]
            }
            if visitTime[curr] >= startTime {
                let cycleLen = timer - visitTime[curr]
                if cycleLen == 2 {
                    twoCycles.append((curr, favorite[curr]))
                } else {
                    longestCycle = max(longestCycle, cycleLen)
                }
            }
        }

        func maxChain(_ start: Int, _ blocked: Int) -> Int {
            var queue = [start]
            var head = 0
            var depth = 0
            while head < queue.count {
                depth += 1
                let levelEnd = queue.count
                while head < levelEnd {
                    let u = queue[head]
                    head += 1
                    for v in rev[u] {
                        if v != blocked {
                            queue.append(v)
                        }
                    }
                }
            }
            return depth
        }

        var twoCycleInvitations = 0
        for (a, b) in twoCycles {
            twoCycleInvitations += maxChain(a, b) + maxChain(b, a)
        }

        return max(longestCycle, twoCycleInvitations)
    }
}
```

```rust
impl Solution {
    pub fn maximum_invitations(favorite: Vec<i32>) -> i32 {
        let n = favorite.len();
        let mut rev = vec![vec![]; n];
        for (i, &fav) in favorite.iter().enumerate() {
            rev[fav as usize].push(i);
        }

        let mut visit_time = vec![0usize; n];
        let mut timer = 1usize;
        let mut longest_cycle = 0i32;
        let mut two_cycles = Vec::new();

        for i in 0..n {
            if visit_time[i] != 0 {
                continue;
            }
            let start_time = timer;
            let mut curr = i;
            while visit_time[curr] == 0 {
                visit_time[curr] = timer;
                timer += 1;
                curr = favorite[curr] as usize;
            }
            if visit_time[curr] >= start_time {
                let cycle_len = (timer - visit_time[curr]) as i32;
                if cycle_len == 2 {
                    two_cycles.push((curr, favorite[curr] as usize));
                } else {
                    longest_cycle = longest_cycle.max(cycle_len);
                }
            }
        }

        let max_chain = |start: usize, blocked: usize| -> i32 {
            let mut queue = std::collections::VecDeque::new();
            queue.push_back(start);
            let mut depth = 0;
            while !queue.is_empty() {
                depth += 1;
                for _ in 0..queue.len() {
                    let u = queue.pop_front().unwrap();
                    for &v in &rev[u] {
                        if v != blocked {
                            queue.push_back(v);
                        }
                    }
                }
            }
            depth
        };

        let mut two_cycle_invitations = 0;
        for (a, b) in two_cycles {
            two_cycle_invitations += max_chain(a, b) + max_chain(b, a);
        }

        longest_cycle.max(two_cycle_invitations)
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[]} favorite
     * @return {number}
     */
    maximumInvitations(favorite: number[]): number {
        const n = favorite.length;
        const rev: number[][] = Array.from({ length: n }, () => []);
        for (let i = 0; i < n; i++) {
            rev[favorite[i]].push(i);
        }

        const visitTime: number[] = new Array(n).fill(0);
        let timer = 1;
        let longestCycle = 0;
        const twoCycles: [number, number][] = [];

        for (let i = 0; i < n; i++) {
            if (visitTime[i] !== 0) continue;
            const startTime = timer;
            let curr = i;
            while (visitTime[curr] === 0) {
                visitTime[curr] = timer++;
                curr = favorite[curr];
            }
            if (visitTime[curr] >= startTime) {
                const cycleLen = timer - visitTime[curr];
                if (cycleLen === 2) {
                    twoCycles.push([curr, favorite[curr]]);
                } else {
                    longestCycle = Math.max(longestCycle, cycleLen);
                }
            }
        }

        const maxChain = (start: number, blocked: number): number => {
            const queue: number[] = [start];
            let head = 0;
            let depth = 0;
            while (head < queue.length) {
                depth++;
                const levelEnd = queue.length;
                while (head < levelEnd) {
                    const u = queue[head++];
                    for (const v of rev[u]) {
                        if (v !== blocked) {
                            queue.push(v);
                        }
                    }
                }
            }
            return depth;
        };

        let twoCycleInvitations = 0;
        for (const [a, b] of twoCycles) {
            twoCycleInvitations += maxChain(a, b) + maxChain(b, a);
        }

        return Math.max(longestCycle, twoCycleInvitations);
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n)$
- Space complexity: $O(n)$

> Where $n$ is the length of `favorite`.

---

## 2. Topological Sort (Kahn's Algorithm)

### Intuition

We can avoid building a reversed adjacency list altogether by peeling off all non-cycle nodes using Kahn's topological sort. Every node with `inDegree == 0` is a leaf of a tree feeding into a cycle. As we remove nodes layer by layer from `inDegree == 0` inward, we propagate `depth[v] = max(depth[v], depth[u] + 1)`, where `depth[x]` stores the length of the longest chain ending at `x` (including `x` itself).

Once the topological queue empties, **every** tree node has `inDegree == 0`, while **only** nodes on directed cycles still have `inDegree > 0`. Furthermore, for each node `u` on a 2-cycle, `depth[u]` already holds the exact length of the longest chain feeding into `u`! We can then walk each remaining cycle in one linear pass to compute both the sum of 2-cycle invitations and the longest cycle of length $\ge 3$.

### Algorithm

1. Compute `inDegree[favorite[i]]++` for every employee `i`, and initialize `depth[i] = 1` for all `i`.
2. Push all nodes `i` with `inDegree[i] == 0` into a queue.
3. While the queue is not empty:
   - Dequeue `u` and let `v = favorite[u]`.
   - Update `depth[v] = max(depth[v], depth[u] + 1)`.
   - Decrement `inDegree[v]`; if it reaches `0`, enqueue `v`.
4. Initialize `longestCycle = 0` and `twoCycleInvitations = 0`. Iterate over `i` from `0` to `n - 1`:
   - If `inDegree[i] == 0`, skip it (already processed or not in a cycle).
   - Trace the cycle starting at `i` by repeatedly setting `inDegree[curr] = 0`, incrementing `cycleLen`, and advancing `curr = favorite[curr]` until `inDegree[curr] == 0`.
   - If `cycleLen == 2`, add `depth[i] + depth[favorite[i]]` to `twoCycleInvitations`; otherwise update `longestCycle = max(longestCycle, cycleLen)`.
5. Return `max(longestCycle, twoCycleInvitations)`.

::tabs-start

```python
class Solution:
    def maximumInvitations(self, favorite: List[int]) -> int:
        n = len(favorite)
        in_degree = [0] * n
        for fav in favorite:
            in_degree[fav] += 1

        depth = [1] * n
        queue = deque(i for i in range(n) if in_degree[i] == 0)

        while queue:
            u = queue.popleft()
            v = favorite[u]
            depth[v] = max(depth[v], depth[u] + 1)
            in_degree[v] -= 1
            if in_degree[v] == 0:
                queue.append(v)

        longest_cycle = 0
        two_cycle_invitations = 0

        for i in range(n):
            if in_degree[i] == 0:
                continue
            cycle_len = 0
            curr = i
            while in_degree[curr] > 0:
                in_degree[curr] = 0
                cycle_len += 1
                curr = favorite[curr]
            if cycle_len == 2:
                two_cycle_invitations += depth[i] + depth[favorite[i]]
            else:
                longest_cycle = max(longest_cycle, cycle_len)

        return max(longest_cycle, two_cycle_invitations)
```

```java
class Solution {
    public int maximumInvitations(int[] favorite) {
        int n = favorite.length;
        int[] inDegree = new int[n];
        int[] depth = new int[n];
        Arrays.fill(depth, 1);

        for (int fav : favorite) {
            inDegree[fav]++;
        }

        Queue<Integer> queue = new ArrayDeque<>();
        for (int i = 0; i < n; i++) {
            if (inDegree[i] == 0) {
                queue.offer(i);
            }
        }

        while (!queue.isEmpty()) {
            int u = queue.poll();
            int v = favorite[u];
            depth[v] = Math.max(depth[v], depth[u] + 1);
            if (--inDegree[v] == 0) {
                queue.offer(v);
            }
        }

        int longestCycle = 0;
        int twoCycleInvitations = 0;

        for (int i = 0; i < n; i++) {
            if (inDegree[i] == 0) {
                continue;
            }
            int cycleLen = 0;
            int curr = i;
            while (inDegree[curr] > 0) {
                inDegree[curr] = 0;
                cycleLen++;
                curr = favorite[curr];
            }
            if (cycleLen == 2) {
                twoCycleInvitations += depth[i] + depth[favorite[i]];
            } else {
                longestCycle = Math.max(longestCycle, cycleLen);
            }
        }

        return Math.max(longestCycle, twoCycleInvitations);
    }
}
```

```cpp
class Solution {
public:
    int maximumInvitations(vector<int>& favorite) {
        int n = favorite.size();
        vector<int> inDegree(n, 0), depth(n, 1);
        for (int fav : favorite) {
            inDegree[fav]++;
        }

        queue<int> q;
        for (int i = 0; i < n; i++) {
            if (inDegree[i] == 0) {
                q.push(i);
            }
        }

        while (!q.empty()) {
            int u = q.front();
            q.pop();
            int v = favorite[u];
            depth[v] = max(depth[v], depth[u] + 1);
            if (--inDegree[v] == 0) {
                q.push(v);
            }
        }

        int longestCycle = 0;
        int twoCycleInvitations = 0;

        for (int i = 0; i < n; i++) {
            if (inDegree[i] == 0) {
                continue;
            }
            int cycleLen = 0;
            int curr = i;
            while (inDegree[curr] > 0) {
                inDegree[curr] = 0;
                cycleLen++;
                curr = favorite[curr];
            }
            if (cycleLen == 2) {
                twoCycleInvitations += depth[i] + depth[favorite[i]];
            } else {
                longestCycle = max(longestCycle, cycleLen);
            }
        }

        return max(longestCycle, twoCycleInvitations);
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[]} favorite
     * @return {number}
     */
    maximumInvitations(favorite) {
        const n = favorite.length;
        const inDegree = new Array(n).fill(0);
        const depth = new Array(n).fill(1);

        for (const fav of favorite) {
            inDegree[fav]++;
        }

        const queue = [];
        for (let i = 0; i < n; i++) {
            if (inDegree[i] === 0) {
                queue.push(i);
            }
        }

        for (let head = 0; head < queue.length; head++) {
            const u = queue[head];
            const v = favorite[u];
            depth[v] = Math.max(depth[v], depth[u] + 1);
            if (--inDegree[v] === 0) {
                queue.push(v);
            }
        }

        let longestCycle = 0;
        let twoCycleInvitations = 0;

        for (let i = 0; i < n; i++) {
            if (inDegree[i] === 0) continue;
            let cycleLen = 0;
            let curr = i;
            while (inDegree[curr] > 0) {
                inDegree[curr] = 0;
                cycleLen++;
                curr = favorite[curr];
            }
            if (cycleLen === 2) {
                twoCycleInvitations += depth[i] + depth[favorite[i]];
            } else {
                longestCycle = Math.max(longestCycle, cycleLen);
            }
        }

        return Math.max(longestCycle, twoCycleInvitations);
    }
}
```

```csharp
public class Solution {
    public int MaximumInvitations(int[] favorite) {
        int n = favorite.Length;
        int[] inDegree = new int[n];
        int[] depth = new int[n];
        for (int i = 0; i < n; i++) {
            depth[i] = 1;
            inDegree[favorite[i]]++;
        }

        Queue<int> queue = new Queue<int>();
        for (int i = 0; i < n; i++) {
            if (inDegree[i] == 0) {
                queue.Enqueue(i);
            }
        }

        while (queue.Count > 0) {
            int u = queue.Dequeue();
            int v = favorite[u];
            depth[v] = Math.Max(depth[v], depth[u] + 1);
            if (--inDegree[v] == 0) {
                queue.Enqueue(v);
            }
        }

        int longestCycle = 0;
        int twoCycleInvitations = 0;

        for (int i = 0; i < n; i++) {
            if (inDegree[i] == 0) {
                continue;
            }
            int cycleLen = 0;
            int curr = i;
            while (inDegree[curr] > 0) {
                inDegree[curr] = 0;
                cycleLen++;
                curr = favorite[curr];
            }
            if (cycleLen == 2) {
                twoCycleInvitations += depth[i] + depth[favorite[i]];
            } else {
                longestCycle = Math.Max(longestCycle, cycleLen);
            }
        }

        return Math.Max(longestCycle, twoCycleInvitations);
    }
}
```

```go
func maximumInvitations(favorite []int) int {
    n := len(favorite)
    inDegree := make([]int, n)
    depth := make([]int, n)
    for i, fav := range favorite {
        inDegree[fav]++
        depth[i] = 1
    }

    queue := make([]int, 0, n)
    for i, deg := range inDegree {
        if deg == 0 {
            queue = append(queue, i)
        }
    }

    for head := 0; head < len(queue); head++ {
        u := queue[head]
        v := favorite[u]
        if depth[u]+1 > depth[v] {
            depth[v] = depth[u] + 1
        }
        inDegree[v]--
        if inDegree[v] == 0 {
            queue = append(queue, v)
        }
    }

    longestCycle := 0
    twoCycleInvitations := 0

    for i := 0; i < n; i++ {
        if inDegree[i] == 0 {
            continue
        }
        cycleLen := 0
        curr := i
        for inDegree[curr] > 0 {
            inDegree[curr] = 0
            cycleLen++
            curr = favorite[curr]
        }
        if cycleLen == 2 {
            twoCycleInvitations += depth[i] + depth[favorite[i]]
        } else if cycleLen > longestCycle {
            longestCycle = cycleLen
        }
    }

    if twoCycleInvitations > longestCycle {
        return twoCycleInvitations
    }
    return longestCycle
}
```

```kotlin
class Solution {
    fun maximumInvitations(favorite: IntArray): Int {
        val n = favorite.size
        val inDegree = IntArray(n)
        val depth = IntArray(n) { 1 }

        for (fav in favorite) {
            inDegree[fav]++
        }

        val queue = ArrayDeque<Int>()
        for (i in 0 until n) {
            if (inDegree[i] == 0) {
                queue.addLast(i)
            }
        }

        while (queue.isNotEmpty()) {
            val u = queue.removeFirst()
            val v = favorite[u]
            depth[v] = maxOf(depth[v], depth[u] + 1)
            if (--inDegree[v] == 0) {
                queue.addLast(v)
            }
        }

        var longestCycle = 0
        var twoCycleInvitations = 0

        for (i in 0 until n) {
            if (inDegree[i] == 0) continue
            var cycleLen = 0
            var curr = i
            while (inDegree[curr] > 0) {
                inDegree[curr] = 0
                cycleLen++
                curr = favorite[curr]
            }
            if (cycleLen == 2) {
                twoCycleInvitations += depth[i] + depth[favorite[i]]
            } else {
                longestCycle = maxOf(longestCycle, cycleLen)
            }
        }

        return maxOf(longestCycle, twoCycleInvitations)
    }
}
```

```swift
class Solution {
    func maximumInvitations(_ favorite: [Int]) -> Int {
        let n = favorite.count
        var inDegree = Array(repeating: 0, count: n)
        var depth = Array(repeating: 1, count: n)

        for fav in favorite {
            inDegree[fav] += 1
        }

        var queue = [Int]()
        for i in 0..<n {
            if inDegree[i] == 0 {
                queue.append(i)
            }
        }

        var head = 0
        while head < queue.count {
            let u = queue[head]
            head += 1
            let v = favorite[u]
            depth[v] = max(depth[v], depth[u] + 1)
            inDegree[v] -= 1
            if inDegree[v] == 0 {
                queue.append(v)
            }
        }

        var longestCycle = 0
        var twoCycleInvitations = 0

        for i in 0..<n {
            if inDegree[i] == 0 { continue }
            var cycleLen = 0
            var curr = i
            while inDegree[curr] > 0 {
                inDegree[curr] = 0
                cycleLen += 1
                curr = favorite[curr]
            }
            if cycleLen == 2 {
                twoCycleInvitations += depth[i] + depth[favorite[i]]
            } else {
                longestCycle = max(longestCycle, cycleLen)
            }
        }

        return max(longestCycle, twoCycleInvitations)
    }
}
```

```rust
impl Solution {
    pub fn maximum_invitations(favorite: Vec<i32>) -> i32 {
        let n = favorite.len();
        let mut in_degree = vec![0usize; n];
        let mut depth = vec![1i32; n];

        for &fav in &favorite {
            in_degree[fav as usize] += 1;
        }

        let mut queue = std::collections::VecDeque::new();
        for i in 0..n {
            if in_degree[i] == 0 {
                queue.push_back(i);
            }
        }

        while let Some(u) = queue.pop_front() {
            let v = favorite[u] as usize;
            depth[v] = depth[v].max(depth[u] + 1);
            in_degree[v] -= 1;
            if in_degree[v] == 0 {
                queue.push_back(v);
            }
        }

        let mut longest_cycle = 0i32;
        let mut two_cycle_invitations = 0i32;

        for i in 0..n {
            if in_degree[i] == 0 {
                continue;
            }
            let mut cycle_len = 0;
            let mut curr = i;
            while in_degree[curr] > 0 {
                in_degree[curr] = 0;
                cycle_len += 1;
                curr = favorite[curr] as usize;
            }
            if cycle_len == 2 {
                two_cycle_invitations += depth[i] + depth[favorite[i] as usize];
            } else {
                longest_cycle = longest_cycle.max(cycle_len);
            }
        }

        longest_cycle.max(two_cycle_invitations)
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[]} favorite
     * @return {number}
     */
    maximumInvitations(favorite: number[]): number {
        const n = favorite.length;
        const inDegree: number[] = new Array(n).fill(0);
        const depth: number[] = new Array(n).fill(1);

        for (const fav of favorite) {
            inDegree[fav]++;
        }

        const queue: number[] = [];
        for (let i = 0; i < n; i++) {
            if (inDegree[i] === 0) {
                queue.push(i);
            }
        }

        for (let head = 0; head < queue.length; head++) {
            const u = queue[head];
            const v = favorite[u];
            depth[v] = Math.max(depth[v], depth[u] + 1);
            if (--inDegree[v] === 0) {
                queue.push(v);
            }
        }

        let longestCycle = 0;
        let twoCycleInvitations = 0;

        for (let i = 0; i < n; i++) {
            if (inDegree[i] === 0) continue;
            let cycleLen = 0;
            let curr = i;
            while (inDegree[curr] > 0) {
                inDegree[curr] = 0;
                cycleLen++;
                curr = favorite[curr];
            }
            if (cycleLen === 2) {
                twoCycleInvitations += depth[i] + depth[favorite[i]];
            } else {
                longestCycle = Math.max(longestCycle, cycleLen);
            }
        }

        return Math.max(longestCycle, twoCycleInvitations);
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n)$
- Space complexity: $O(n)$

> Where $n$ is the length of `favorite`.

---

## Common Pitfalls

### Taking the Maximum Instead of the Sum of 2-Cycle Components

Unlike cycles of length $\ge 3$ (which form closed rings and cannot be combined), every 2-cycle plus its two longest incoming chains forms an open linear segment whose endpoints only depend on their inner neighbors. Multiple 2-cycle components can all be seated together around the same table, so their contributions must be **summed**, not maxed.

### Attaching Chains to Cycles of Length $\ge 3$

When a cycle has length `3` or more, every employee in the cycle already needs both adjacent seats occupied by their cycle neighbors (one to sit next to their favorite, and the other for the employee whose favorite they are). Trying to add incoming chains onto a cycle of length $\ge 3$ breaks a required adjacency and yields an invalid seating.

### Counting the Same 2-Cycle Twice or Overflowing the Call Stack

In the cycle detection approach, forgetting to exclude the partner node `b` when running reverse BFS from `a` causes the search to loop through `b` and double-count `b`'s tree. Similarly, using recursive DFS on a chain or cycle of length $10^5$ can trigger a stack overflow; iterative traversal or Kahn's algorithm avoids recursion limits entirely.
