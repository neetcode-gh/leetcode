## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Directed Graphs** - Representing ordering constraints between elements as directed edges
- **Topological Sort (Kahn's Algorithm)** - Computing a linear ordering of vertices using in-degrees and a BFS queue
- **Subsequences & Supersequences** - Understanding how relative order constraints determine whether a unique shortest supersequence exists

---

## 1. Topological Sort (Kahn's Algorithm)

### Intuition

Every adjacent pair `(u, v)` inside a subsequence in `sequences` enforces the ordering constraint that `u` must appear before `v` in any valid supersequence. If we model each constraint as a directed edge `u -> v`, then finding a shortest supersequence of length `n` corresponds to finding a valid topological ordering of the integers `1` through `n`.

For `nums` to be the **only** shortest supersequence, the topological sort must be completely deterministic at every step. In Kahn's algorithm, that means the queue of zero-in-degree nodes must contain **at most one** node at every iteration, each popped node must match the corresponding element of `nums`, and all `n` nodes must be processed.

### Algorithm

1. Initialize an adjacency set array `graph` and an `inDegree` array of size `n + 1` (since values are in `[1, n]`).
2. For each sequence in `sequences`, iterate over consecutive elements `(u, v)`. If edge `u -> v` is not already in `graph[u]`, add it and increment `inDegree[v]`.
3. Enqueue every node `i` in `1..n` with `inDegree[i] == 0`.
4. Maintain an index `idx = 0`. While the queue is not empty:
   - If the queue has more than `1` element, multiple valid orderings exist, so return `false`.
   - Dequeue `curr`. If `idx >= n` or `nums[idx] != curr`, return `false`.
   - Increment `idx`. For each neighbor `nxt` of `curr`, decrement `inDegree[nxt]` and enqueue `nxt` if its in-degree reaches `0`.
5. Return `idx == n` to confirm all `n` elements were uniquely ordered without cycles.

::tabs-start

```python
class Solution:
    def sequenceReconstruction(self, nums: List[int], sequences: List[List[int]]) -> bool:
        n = len(nums)
        in_degree = [0] * (n + 1)
        graph = [set() for _ in range(n + 1)]

        for seq in sequences:
            for i in range(1, len(seq)):
                u, v = seq[i - 1], seq[i]
                if v not in graph[u]:
                    graph[u].add(v)
                    in_degree[v] += 1

        queue = deque(i for i in range(1, n + 1) if in_degree[i] == 0)
        idx = 0

        while queue:
            if len(queue) > 1:
                return False
            curr = queue.popleft()
            if idx >= n or nums[idx] != curr:
                return False
            idx += 1
            for nxt in graph[curr]:
                in_degree[nxt] -= 1
                if in_degree[nxt] == 0:
                    queue.append(nxt)

        return idx == n
```

```java
class Solution {
    public boolean sequenceReconstruction(int[] nums, List<List<Integer>> sequences) {
        int n = nums.length;
        int[] inDegree = new int[n + 1];
        List<Set<Integer>> graph = new ArrayList<>(n + 1);
        for (int i = 0; i <= n; i++) {
            graph.add(new HashSet<>());
        }

        for (List<Integer> seq : sequences) {
            for (int i = 1; i < seq.size(); i++) {
                int u = seq.get(i - 1);
                int v = seq.get(i);
                if (graph.get(u).add(v)) {
                    inDegree[v]++;
                }
            }
        }

        Queue<Integer> queue = new ArrayDeque<>();
        for (int i = 1; i <= n; i++) {
            if (inDegree[i] == 0) {
                queue.offer(i);
            }
        }

        int idx = 0;
        while (!queue.isEmpty()) {
            if (queue.size() > 1) {
                return false;
            }
            int curr = queue.poll();
            if (idx >= n || nums[idx] != curr) {
                return false;
            }
            idx++;
            for (int nxt : graph.get(curr)) {
                if (--inDegree[nxt] == 0) {
                    queue.offer(nxt);
                }
            }
        }

        return idx == n;
    }
}
```

```cpp
class Solution {
public:
    bool sequenceReconstruction(vector<int>& nums, vector<vector<int>>& sequences) {
        int n = nums.size();
        vector<int> inDegree(n + 1, 0);
        vector<unordered_set<int>> graph(n + 1);

        for (const auto& seq : sequences) {
            for (int i = 1; i < (int)seq.size(); i++) {
                int u = seq[i - 1], v = seq[i];
                if (graph[u].insert(v).second) {
                    inDegree[v]++;
                }
            }
        }

        queue<int> q;
        for (int i = 1; i <= n; i++) {
            if (inDegree[i] == 0) {
                q.push(i);
            }
        }

        int idx = 0;
        while (!q.empty()) {
            if (q.size() > 1) {
                return false;
            }
            int curr = q.front();
            q.pop();
            if (idx >= n || nums[idx] != curr) {
                return false;
            }
            idx++;
            for (int nxt : graph[curr]) {
                if (--inDegree[nxt] == 0) {
                    q.push(nxt);
                }
            }
        }

        return idx == n;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[]} nums
     * @param {number[][]} sequences
     * @return {boolean}
     */
    sequenceReconstruction(nums, sequences) {
        const n = nums.length;
        const inDegree = new Array(n + 1).fill(0);
        const graph = Array.from({ length: n + 1 }, () => new Set());

        for (const seq of sequences) {
            for (let i = 1; i < seq.length; i++) {
                const u = seq[i - 1];
                const v = seq[i];
                if (!graph[u].has(v)) {
                    graph[u].add(v);
                    inDegree[v]++;
                }
            }
        }

        const queue = [];
        for (let i = 1; i <= n; i++) {
            if (inDegree[i] === 0) {
                queue.push(i);
            }
        }

        let head = 0;
        let idx = 0;
        while (head < queue.length) {
            if (queue.length - head > 1) {
                return false;
            }
            const curr = queue[head++];
            if (idx >= n || nums[idx] !== curr) {
                return false;
            }
            idx++;
            for (const nxt of graph[curr]) {
                if (--inDegree[nxt] === 0) {
                    queue.push(nxt);
                }
            }
        }

        return idx === n;
    }
}
```

```csharp
public class Solution {
    public bool SequenceReconstruction(int[] nums, int[][] sequences) {
        int n = nums.Length;
        int[] inDegree = new int[n + 1];
        HashSet<int>[] graph = new HashSet<int>[n + 1];
        for (int i = 0; i <= n; i++) {
            graph[i] = new HashSet<int>();
        }

        foreach (int[] seq in sequences) {
            for (int i = 1; i < seq.Length; i++) {
                int u = seq[i - 1], v = seq[i];
                if (graph[u].Add(v)) {
                    inDegree[v]++;
                }
            }
        }

        Queue<int> queue = new Queue<int>();
        for (int i = 1; i <= n; i++) {
            if (inDegree[i] == 0) {
                queue.Enqueue(i);
            }
        }

        int idx = 0;
        while (queue.Count > 0) {
            if (queue.Count > 1) {
                return false;
            }
            int curr = queue.Dequeue();
            if (idx >= n || nums[idx] != curr) {
                return false;
            }
            idx++;
            foreach (int nxt in graph[curr]) {
                if (--inDegree[nxt] == 0) {
                    queue.Enqueue(nxt);
                }
            }
        }

        return idx == n;
    }
}
```

```go
func sequenceReconstruction(nums []int, sequences [][]int) bool {
    n := len(nums)
    inDegree := make([]int, n+1)
    graph := make([]map[int]bool, n+1)
    for i := 1; i <= n; i++ {
        graph[i] = make(map[int]bool)
    }

    for _, seq := range sequences {
        for i := 1; i < len(seq); i++ {
            u, v := seq[i-1], seq[i]
            if !graph[u][v] {
                graph[u][v] = true
                inDegree[v]++
            }
        }
    }

    queue := make([]int, 0, n)
    for i := 1; i <= n; i++ {
        if inDegree[i] == 0 {
            queue = append(queue, i)
        }
    }

    head, idx := 0, 0
    for head < len(queue) {
        if len(queue)-head > 1 {
            return false
        }
        curr := queue[head]
        head++
        if idx >= n || nums[idx] != curr {
            return false
        }
        idx++
        for nxt := range graph[curr] {
            inDegree[nxt]--
            if inDegree[nxt] == 0 {
                queue = append(queue, nxt)
            }
        }
    }

    return idx == n
}
```

```kotlin
class Solution {
    fun sequenceReconstruction(nums: IntArray, sequences: List<List<Int>>): Boolean {
        val n = nums.size
        val inDegree = IntArray(n + 1)
        val graph = Array(n + 1) { HashSet<Int>() }

        for (seq in sequences) {
            for (i in 1 until seq.size) {
                val u = seq[i - 1]
                val v = seq[i]
                if (graph[u].add(v)) {
                    inDegree[v]++
                }
            }
        }

        val queue = ArrayDeque<Int>()
        for (i in 1..n) {
            if (inDegree[i] == 0) {
                queue.addLast(i)
            }
        }

        var idx = 0
        while (queue.isNotEmpty()) {
            if (queue.size > 1) {
                return false
            }
            val curr = queue.removeFirst()
            if (idx >= n || nums[idx] != curr) {
                return false
            }
            idx++
            for (nxt in graph[curr]) {
                if (--inDegree[nxt] == 0) {
                    queue.addLast(nxt)
                }
            }
        }

        return idx == n
    }
}
```

```swift
class Solution {
    func sequenceReconstruction(_ nums: [Int], _ sequences: [[Int]]) -> Bool {
        let n = nums.count
        var inDegree = Array(repeating: 0, count: n + 1)
        var graph = Array(repeating: Set<Int>(), count: n + 1)

        for seq in sequences {
            if seq.count < 2 { continue }
            for i in 1..<seq.count {
                let u = seq[i - 1]
                let v = seq[i]
                if graph[u].insert(v).inserted {
                    inDegree[v] += 1
                }
            }
        }

        var queue = [Int]()
        for i in 1...n {
            if inDegree[i] == 0 {
                queue.append(i)
            }
        }

        var head = 0
        var idx = 0
        while head < queue.count {
            if queue.count - head > 1 {
                return false
            }
            let curr = queue[head]
            head += 1
            if idx >= n || nums[idx] != curr {
                return false
            }
            idx += 1
            for nxt in graph[curr] {
                inDegree[nxt] -= 1
                if inDegree[nxt] == 0 {
                    queue.append(nxt)
                }
            }
        }

        return idx == n
    }
}
```

```rust
impl Solution {
    pub fn sequence_reconstruction(nums: Vec<i32>, sequences: Vec<Vec<i32>>) -> bool {
        let n = nums.len();
        let mut in_degree = vec![0usize; n + 1];
        let mut graph = vec![std::collections::HashSet::new(); n + 1];

        for seq in &sequences {
            for w in seq.windows(2) {
                let u = w[0] as usize;
                let v = w[1] as usize;
                if graph[u].insert(v) {
                    in_degree[v] += 1;
                }
            }
        }

        let mut queue = std::collections::VecDeque::new();
        for i in 1..=n {
            if in_degree[i] == 0 {
                queue.push_back(i);
            }
        }

        let mut idx = 0;
        while let Some(curr) = queue.pop_front() {
            if !queue.is_empty() {
                return false;
            }
            if idx >= n || nums[idx] as usize != curr {
                return false;
            }
            idx += 1;
            for &nxt in &graph[curr] {
                in_degree[nxt] -= 1;
                if in_degree[nxt] == 0 {
                    queue.push_back(nxt);
                }
            }
        }

        idx == n
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[]} nums
     * @param {number[][]} sequences
     * @return {boolean}
     */
    sequenceReconstruction(nums: number[], sequences: number[][]): boolean {
        const n = nums.length;
        const inDegree: number[] = new Array(n + 1).fill(0);
        const graph: Set<number>[] = Array.from(
            { length: n + 1 },
            () => new Set<number>(),
        );

        for (const seq of sequences) {
            for (let i = 1; i < seq.length; i++) {
                const u = seq[i - 1];
                const v = seq[i];
                if (!graph[u].has(v)) {
                    graph[u].add(v);
                    inDegree[v]++;
                }
            }
        }

        const queue: number[] = [];
        for (let i = 1; i <= n; i++) {
            if (inDegree[i] === 0) {
                queue.push(i);
            }
        }

        let head = 0;
        let idx = 0;
        while (head < queue.length) {
            if (queue.length - head > 1) {
                return false;
            }
            const curr = queue[head++];
            if (idx >= n || nums[idx] !== curr) {
                return false;
            }
            idx++;
            for (const nxt of graph[curr]) {
                if (--inDegree[nxt] === 0) {
                    queue.push(nxt);
                }
            }
        }

        return idx === n;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n + m)$
- Space complexity: $O(n + m)$

> Where $n$ is the length of `nums` and $m$ is the total number of elements across all arrays in `sequences`.

---

## 2. Position Mapping (Consecutive Pair Verification)

### Intuition

We do not need to explicitly construct the full graph or run topological sort. A DAG whose vertices are ordered as `nums[0], nums[1], ..., nums[n - 1]` has a **unique** topological ordering if and only if every consecutive pair `(nums[i], nums[i + 1])` is directly connected by an edge `nums[i] -> nums[i + 1]`.

Why? Because if some consecutive pair `(nums[i], nums[i + 1])` never appears adjacently in any sequence, no indirect path can force `nums[i]` before `nums[i + 1]` (there are no intermediate positions between `i` and `i + 1`), so swapping `nums[i]` and `nums[i + 1]` would produce a second valid supersequence of length `n`. Conversely, if every sequence respects the order in `nums` (`pos[u] < pos[v]`) and all `n - 1` consecutive pairs of `nums` appear directly, `nums` is guaranteed to be the unique shortest supersequence.

### Algorithm

1. Build an array `pos` of size `n + 1` mapping each value `nums[i]` to its index `i`.
2. Create a boolean array `matched` of size `n - 1` (or `n`) and a counter `matchedCount = 0` to track which consecutive pairs `(nums[i], nums[i + 1])` have been directly observed.
3. For each sequence in `sequences`, iterate over each adjacent pair `(u, v)`:
   - If `pos[u] >= pos[v]`, the sequence contradicts the order of `nums`, so return `false`.
   - If `pos[u] + 1 == pos[v]` and `!matched[pos[u]]`, mark `matched[pos[u]] = true` and increment `matchedCount`.
4. Return `matchedCount == n - 1`.

::tabs-start

```python
class Solution:
    def sequenceReconstruction(self, nums: List[int], sequences: List[List[int]]) -> bool:
        n = len(nums)
        pos = [0] * (n + 1)
        for i, num in enumerate(nums):
            pos[num] = i

        matched = [False] * n
        matched_count = 0

        for seq in sequences:
            for i in range(1, len(seq)):
                u, v = seq[i - 1], seq[i]
                if pos[u] >= pos[v]:
                    return False
                if pos[u] + 1 == pos[v] and not matched[pos[u]]:
                    matched[pos[u]] = True
                    matched_count += 1

        return matched_count == n - 1
```

```java
class Solution {
    public boolean sequenceReconstruction(int[] nums, List<List<Integer>> sequences) {
        int n = nums.length;
        int[] pos = new int[n + 1];
        for (int i = 0; i < n; i++) {
            pos[nums[i]] = i;
        }

        boolean[] matched = new boolean[n];
        int matchedCount = 0;

        for (List<Integer> seq : sequences) {
            for (int i = 1; i < seq.size(); i++) {
                int u = seq.get(i - 1);
                int v = seq.get(i);
                if (pos[u] >= pos[v]) {
                    return false;
                }
                if (pos[u] + 1 == pos[v] && !matched[pos[u]]) {
                    matched[pos[u]] = true;
                    matchedCount++;
                }
            }
        }

        return matchedCount == n - 1;
    }
}
```

```cpp
class Solution {
public:
    bool sequenceReconstruction(vector<int>& nums, vector<vector<int>>& sequences) {
        int n = nums.size();
        vector<int> pos(n + 1);
        for (int i = 0; i < n; i++) {
            pos[nums[i]] = i;
        }

        vector<bool> matched(n, false);
        int matchedCount = 0;

        for (const auto& seq : sequences) {
            for (int i = 1; i < (int)seq.size(); i++) {
                int u = seq[i - 1], v = seq[i];
                if (pos[u] >= pos[v]) {
                    return false;
                }
                if (pos[u] + 1 == pos[v] && !matched[pos[u]]) {
                    matched[pos[u]] = true;
                    matchedCount++;
                }
            }
        }

        return matchedCount == n - 1;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[]} nums
     * @param {number[][]} sequences
     * @return {boolean}
     */
    sequenceReconstruction(nums, sequences) {
        const n = nums.length;
        const pos = new Array(n + 1);
        for (let i = 0; i < n; i++) {
            pos[nums[i]] = i;
        }

        const matched = new Array(n).fill(false);
        let matchedCount = 0;

        for (const seq of sequences) {
            for (let i = 1; i < seq.length; i++) {
                const u = seq[i - 1];
                const v = seq[i];
                if (pos[u] >= pos[v]) {
                    return false;
                }
                if (pos[u] + 1 === pos[v] && !matched[pos[u]]) {
                    matched[pos[u]] = true;
                    matchedCount++;
                }
            }
        }

        return matchedCount === n - 1;
    }
}
```

```csharp
public class Solution {
    public bool SequenceReconstruction(int[] nums, int[][] sequences) {
        int n = nums.Length;
        int[] pos = new int[n + 1];
        for (int i = 0; i < n; i++) {
            pos[nums[i]] = i;
        }

        bool[] matched = new bool[n];
        int matchedCount = 0;

        foreach (int[] seq in sequences) {
            for (int i = 1; i < seq.Length; i++) {
                int u = seq[i - 1], v = seq[i];
                if (pos[u] >= pos[v]) {
                    return false;
                }
                if (pos[u] + 1 == pos[v] && !matched[pos[u]]) {
                    matched[pos[u]] = true;
                    matchedCount++;
                }
            }
        }

        return matchedCount == n - 1;
    }
}
```

```go
func sequenceReconstruction(nums []int, sequences [][]int) bool {
    n := len(nums)
    pos := make([]int, n+1)
    for i, num := range nums {
        pos[num] = i
    }

    matched := make([]bool, n)
    matchedCount := 0

    for _, seq := range sequences {
        for i := 1; i < len(seq); i++ {
            u, v := seq[i-1], seq[i]
            if pos[u] >= pos[v] {
                return false
            }
            if pos[u]+1 == pos[v] && !matched[pos[u]] {
                matched[pos[u]] = true
                matchedCount++
            }
        }
    }

    return matchedCount == n-1
}
```

```kotlin
class Solution {
    fun sequenceReconstruction(nums: IntArray, sequences: List<List<Int>>): Boolean {
        val n = nums.size
        val pos = IntArray(n + 1)
        for (i in nums.indices) {
            pos[nums[i]] = i
        }

        val matched = BooleanArray(n)
        var matchedCount = 0

        for (seq in sequences) {
            for (i in 1 until seq.size) {
                val u = seq[i - 1]
                val v = seq[i]
                if (pos[u] >= pos[v]) {
                    return false
                }
                if (pos[u] + 1 == pos[v] && !matched[pos[u]]) {
                    matched[pos[u]] = true
                    matchedCount++
                }
            }
        }

        return matchedCount == n - 1
    }
}
```

```swift
class Solution {
    func sequenceReconstruction(_ nums: [Int], _ sequences: [[Int]]) -> Bool {
        let n = nums.count
        var pos = Array(repeating: 0, count: n + 1)
        for i in 0..<n {
            pos[nums[i]] = i
        }

        var matched = Array(repeating: false, count: n)
        var matchedCount = 0

        for seq in sequences {
            if seq.count < 2 { continue }
            for i in 1..<seq.count {
                let u = seq[i - 1]
                let v = seq[i]
                if pos[u] >= pos[v] {
                    return false
                }
                if pos[u] + 1 == pos[v] && !matched[pos[u]] {
                    matched[pos[u]] = true
                    matchedCount += 1
                }
            }
        }

        return matchedCount == n - 1
    }
}
```

```rust
impl Solution {
    pub fn sequence_reconstruction(nums: Vec<i32>, sequences: Vec<Vec<i32>>) -> bool {
        let n = nums.len();
        let mut pos = vec![0usize; n + 1];
        for (i, &num) in nums.iter().enumerate() {
            pos[num as usize] = i;
        }

        let mut matched = vec![false; n];
        let mut matched_count = 0;

        for seq in &sequences {
            for w in seq.windows(2) {
                let u = w[0] as usize;
                let v = w[1] as usize;
                if pos[u] >= pos[v] {
                    return false;
                }
                if pos[u] + 1 == pos[v] && !matched[pos[u]] {
                    matched[pos[u]] = true;
                    matched_count += 1;
                }
            }
        }

        matched_count == n - 1
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[]} nums
     * @param {number[][]} sequences
     * @return {boolean}
     */
    sequenceReconstruction(nums: number[], sequences: number[][]): boolean {
        const n = nums.length;
        const pos: number[] = new Array(n + 1);
        for (let i = 0; i < n; i++) {
            pos[nums[i]] = i;
        }

        const matched: boolean[] = new Array(n).fill(false);
        let matchedCount = 0;

        for (const seq of sequences) {
            for (let i = 1; i < seq.length; i++) {
                const u = seq[i - 1];
                const v = seq[i];
                if (pos[u] >= pos[v]) {
                    return false;
                }
                if (pos[u] + 1 === pos[v] && !matched[pos[u]]) {
                    matched[pos[u]] = true;
                    matchedCount++;
                }
            }
        }

        return matchedCount === n - 1;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n + m)$
- Space complexity: $O(n)$

> Where $n$ is the length of `nums` and $m$ is the total number of elements across all arrays in `sequences`.

---

## Common Pitfalls

### Forgetting to Deduplicate Directed Edges

In Kahn's algorithm, the same pair `(u, v)` can appear in multiple arrays inside `sequences` (for example, `[1, 2]` and `[1, 2, 3]`). If you increment `inDegree[v]` every time without deduplicating edges in a set, `inDegree[v]` will stay positive when `u` is processed, causing false negatives.

### Checking Only Whether a Topological Sort Exists

A valid topological order matching `nums` is not enough by itself—it must also be **unique**. Forgetting to check `queue.size() > 1` in Kahn's algorithm (or forgetting to check all `n - 1` adjacent pairs in the position mapping approach) will wrongly accept ambiguous graphs such as `sequences = [[1, 2], [1, 3]]`.

### Assuming Every Sequence Already Respects `nums` Without Verification

In the position mapping approach, checking only `pos[u] + 1 == pos[v]` is insufficient if a sequence contains a pair in reverse order relative to `nums`. Always verify `pos[u] < pos[v]` (or check `nums[idx] == curr` during topological sort) so reversed ordering constraints are immediately rejected.
