## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Breadth-First Search (BFS)** - Finding the minimum number of moves in an unweighted graph by exploring it level by level
- **Hash Maps** - Grouping the indices of an array by their value
- **Graph Modeling** - Treating array indices as nodes and each allowed move as an edge

---

## 1. Breadth First Search (Groups of Equal Values)

### Intuition

Think of every index as a node. From index `i` we can reach `i - 1`, `i + 1`, and every other index holding the same value as `arr[i]`. Each move costs one step, so the fewest steps to the last index is a shortest-path question on an unweighted graph, which BFS answers.

To find the "same value" neighbors quickly, we first group indices by value: `groups[v]` lists every index where `arr[i] == v`. During the BFS we mark indices as visited so none is queued twice.

This works, but it has a weak spot. If many indices share one value, then every one of them scans the whole group when it is processed, even though all of its members were already queued the first time. In the worst case, such as an array where all values are equal, that is quadratic.

### Algorithm

1. Build `groups`, mapping each value to the list of indices holding it.
2. Mark index `0` as visited, set `frontier = [0]` and `steps = 0`.
3. While `frontier` is not empty:
    - For each index `i` in it, if `i` is the last index, return `steps`.
    - Otherwise look at `i - 1`, `i + 1` and every index in `groups[arr[i]]`. Each one that is in range and not visited gets marked visited and added to the next frontier.
    - Replace `frontier` with the next frontier and increase `steps`.
4. Return `-1` if the loop ends (this cannot happen, since stepping right always reaches the last index).

::tabs-start

```python
class Solution:
    def minJumps(self, arr: List[int]) -> int:
        n = len(arr)
        groups = defaultdict(list)
        for i, value in enumerate(arr):
            groups[value].append(i)

        visited = [False] * n
        visited[0] = True
        frontier = [0]
        steps = 0

        while frontier:
            nxt = []
            for i in frontier:
                if i == n - 1:
                    return steps
                for j in [i - 1, i + 1] + groups[arr[i]]:
                    if 0 <= j < n and not visited[j]:
                        visited[j] = True
                        nxt.append(j)
            frontier = nxt
            steps += 1

        return -1
```

```java
public class Solution {
    public int minJumps(int[] arr) {
        int n = arr.length;
        Map<Integer, List<Integer>> groups = new HashMap<>();
        for (int i = 0; i < n; i++) {
            groups.computeIfAbsent(arr[i], k -> new ArrayList<>()).add(i);
        }

        boolean[] visited = new boolean[n];
        visited[0] = true;
        Queue<Integer> q = new LinkedList<>();
        q.add(0);
        int steps = 0;

        while (!q.isEmpty()) {
            for (int size = q.size(); size > 0; size--) {
                int i = q.poll();
                if (i == n - 1) {
                    return steps;
                }
                List<Integer> candidates = new ArrayList<>(groups.get(arr[i]));
                candidates.add(i - 1);
                candidates.add(i + 1);
                for (int j : candidates) {
                    if (j >= 0 && j < n && !visited[j]) {
                        visited[j] = true;
                        q.add(j);
                    }
                }
            }
            steps++;
        }

        return -1;
    }
}
```

```cpp
class Solution {
public:
    int minJumps(vector<int>& arr) {
        int n = arr.size();
        unordered_map<int, vector<int>> groups;
        for (int i = 0; i < n; i++) {
            groups[arr[i]].push_back(i);
        }

        vector<bool> visited(n, false);
        visited[0] = true;
        queue<int> q;
        q.push(0);
        int steps = 0;

        while (!q.empty()) {
            for (int size = q.size(); size > 0; size--) {
                int i = q.front();
                q.pop();
                if (i == n - 1) {
                    return steps;
                }
                vector<int> candidates = groups[arr[i]];
                candidates.push_back(i - 1);
                candidates.push_back(i + 1);
                for (int j : candidates) {
                    if (j >= 0 && j < n && !visited[j]) {
                        visited[j] = true;
                        q.push(j);
                    }
                }
            }
            steps++;
        }

        return -1;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[]} arr
     * @return {number}
     */
    minJumps(arr) {
        const n = arr.length;
        const groups = new Map();
        for (let i = 0; i < n; i++) {
            if (!groups.has(arr[i])) {
                groups.set(arr[i], []);
            }
            groups.get(arr[i]).push(i);
        }

        const visited = new Array(n).fill(false);
        visited[0] = true;
        let frontier = [0];
        let steps = 0;

        while (frontier.length > 0) {
            const next = [];
            for (const i of frontier) {
                if (i === n - 1) {
                    return steps;
                }
                for (const j of [i - 1, i + 1, ...groups.get(arr[i])]) {
                    if (j >= 0 && j < n && !visited[j]) {
                        visited[j] = true;
                        next.push(j);
                    }
                }
            }
            frontier = next;
            steps++;
        }

        return -1;
    }
}
```

```csharp
public class Solution {
    public int MinJumps(int[] arr) {
        int n = arr.Length;
        Dictionary<int, List<int>> groups = new Dictionary<int, List<int>>();
        for (int i = 0; i < n; i++) {
            if (!groups.ContainsKey(arr[i])) {
                groups[arr[i]] = new List<int>();
            }
            groups[arr[i]].Add(i);
        }

        bool[] visited = new bool[n];
        visited[0] = true;
        Queue<int> q = new Queue<int>();
        q.Enqueue(0);
        int steps = 0;

        while (q.Count > 0) {
            for (int size = q.Count; size > 0; size--) {
                int i = q.Dequeue();
                if (i == n - 1) {
                    return steps;
                }
                List<int> candidates = new List<int>(groups[arr[i]]);
                candidates.Add(i - 1);
                candidates.Add(i + 1);
                foreach (int j in candidates) {
                    if (j >= 0 && j < n && !visited[j]) {
                        visited[j] = true;
                        q.Enqueue(j);
                    }
                }
            }
            steps++;
        }

        return -1;
    }
}
```

```go
func minJumps(arr []int) int {
    n := len(arr)
    groups := make(map[int][]int)
    for i, v := range arr {
        groups[v] = append(groups[v], i)
    }

    visited := make([]bool, n)
    visited[0] = true
    frontier := []int{0}
    steps := 0

    for len(frontier) > 0 {
        next := []int{}
        for _, i := range frontier {
            if i == n-1 {
                return steps
            }
            candidates := append([]int{i - 1, i + 1}, groups[arr[i]]...)
            for _, j := range candidates {
                if j >= 0 && j < n && !visited[j] {
                    visited[j] = true
                    next = append(next, j)
                }
            }
        }
        frontier = next
        steps++
    }

    return -1
}
```

```kotlin
class Solution {
    fun minJumps(arr: IntArray): Int {
        val n = arr.size
        val groups = HashMap<Int, MutableList<Int>>()
        for (i in 0 until n) {
            groups.getOrPut(arr[i]) { mutableListOf() }.add(i)
        }

        val visited = BooleanArray(n)
        visited[0] = true
        val q = ArrayDeque<Int>()
        q.add(0)
        var steps = 0

        while (q.isNotEmpty()) {
            repeat(q.size) {
                val i = q.removeFirst()
                if (i == n - 1) {
                    return steps
                }
                for (j in listOf(i - 1, i + 1) + groups[arr[i]]!!) {
                    if (j in 0 until n && !visited[j]) {
                        visited[j] = true
                        q.add(j)
                    }
                }
            }
            steps++
        }

        return -1
    }
}
```

```swift
class Solution {
    func minJumps(_ arr: [Int]) -> Int {
        let n = arr.count
        var groups = [Int: [Int]]()
        for i in 0..<n {
            groups[arr[i], default: []].append(i)
        }

        var visited = [Bool](repeating: false, count: n)
        visited[0] = true
        var frontier = [0]
        var steps = 0

        while !frontier.isEmpty {
            var next = [Int]()
            for i in frontier {
                if i == n - 1 {
                    return steps
                }
                for j in [i - 1, i + 1] + groups[arr[i]]! {
                    if j >= 0 && j < n && !visited[j] {
                        visited[j] = true
                        next.append(j)
                    }
                }
            }
            frontier = next
            steps += 1
        }

        return -1
    }
}
```

```rust
impl Solution {
    pub fn min_jumps(arr: Vec<i32>) -> i32 {
        let n = arr.len();
        let mut groups: HashMap<i32, Vec<usize>> = HashMap::new();
        for (i, &value) in arr.iter().enumerate() {
            groups.entry(value).or_default().push(i);
        }

        let mut visited = vec![false; n];
        visited[0] = true;
        let mut frontier: Vec<usize> = vec![0];
        let mut steps = 0;

        while !frontier.is_empty() {
            let mut next = Vec::new();
            for &i in &frontier {
                if i == n - 1 {
                    return steps;
                }
                let mut candidates = groups[&arr[i]].clone();
                candidates.push(i + 1);
                if i > 0 {
                    candidates.push(i - 1);
                }
                for j in candidates {
                    if j < n && !visited[j] {
                        visited[j] = true;
                        next.push(j);
                    }
                }
            }
            frontier = next;
            steps += 1;
        }

        -1
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[]} arr
     * @return {number}
     */
    minJumps(arr: number[]): number {
        const n = arr.length;
        const groups = new Map<number, number[]>();
        for (let i = 0; i < n; i++) {
            if (!groups.has(arr[i])) {
                groups.set(arr[i], []);
            }
            groups.get(arr[i])!.push(i);
        }

        const visited: boolean[] = new Array(n).fill(false);
        visited[0] = true;
        let frontier: number[] = [0];
        let steps = 0;

        while (frontier.length > 0) {
            const next: number[] = [];
            for (const i of frontier) {
                if (i === n - 1) {
                    return steps;
                }
                for (const j of [i - 1, i + 1, ...groups.get(arr[i])!]) {
                    if (j >= 0 && j < n && !visited[j]) {
                        visited[j] = true;
                        next.push(j);
                    }
                }
            }
            frontier = next;
            steps++;
        }

        return -1;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n^2)$
- Space complexity: $O(n)$

> Where $n$ is the length of the array `arr`. In the worst case, such as when every value is equal, each index scans a group of size $n$.

---

## 2. BFS Clearing Each Group After Its First Use

### Intuition

The slowdown in the first approach comes from rescanning a group that has already done its job. The first time BFS reaches any index with value `v`, it processes the entire group `groups[v]` and queues every unvisited member. Every later index with the same value would find those members already visited, so scanning the group again can never add anything.

The fix is to discard the group after its first use. Once we take `groups[arr[i]]` out of the map, each group is scanned exactly once overall, and each index is queued at most once. The BFS then costs $O(n)$ edge checks (the two neighbors per index plus the group scans).

### Algorithm

1. Build `groups`, mapping each value to the list of indices holding it.
2. Mark index `0` as visited, put it in a queue `q` (some languages keep a list per level instead) and set `steps = 0`.
3. While `q` is not empty, process the indices currently in it (one BFS level):
    - For each index `i`, if `i` is the last index, return `steps`.
    - Remove `groups[arr[i]]` from the map, or clear its list (use an empty list if it was already removed).
    - Look at `i - 1`, `i + 1` and every index from the removed group. Each one that is in range and not visited gets marked visited and added to `q`.
    - After the level, increase `steps`.
4. Return `-1` if the loop ends.

::tabs-start

```python
class Solution:
    def minJumps(self, arr: List[int]) -> int:
        n = len(arr)
        groups = defaultdict(list)
        for i, value in enumerate(arr):
            groups[value].append(i)

        visited = [False] * n
        visited[0] = True
        q = deque([0])
        steps = 0
        while q:
            for _ in range(len(q)):
                i = q.popleft()
                if i == n - 1:
                    return steps
                for j in [i - 1, i + 1] + groups.pop(arr[i], []):
                    if 0 <= j < n and not visited[j]:
                        visited[j] = True
                        q.append(j)
            steps += 1
        return -1
```

```java
public class Solution {
    public int minJumps(int[] arr) {
        int n = arr.length;
        Map<Integer, List<Integer>> groups = new HashMap<>();
        for (int i = 0; i < n; i++) {
            groups.computeIfAbsent(arr[i], k -> new ArrayList<>()).add(i);
        }

        boolean[] visited = new boolean[n];
        visited[0] = true;
        Queue<Integer> q = new LinkedList<>();
        q.add(0);
        int steps = 0;

        while (!q.isEmpty()) {
            for (int size = q.size(); size > 0; size--) {
                int i = q.poll();
                if (i == n - 1) {
                    return steps;
                }
                List<Integer> candidates = new ArrayList<>();
                candidates.add(i - 1);
                candidates.add(i + 1);
                List<Integer> same = groups.remove(arr[i]);
                if (same != null) {
                    candidates.addAll(same);
                }
                for (int j : candidates) {
                    if (j >= 0 && j < n && !visited[j]) {
                        visited[j] = true;
                        q.add(j);
                    }
                }
            }
            steps++;
        }

        return -1;
    }
}
```

```cpp
class Solution {
public:
    int minJumps(vector<int>& arr) {
        int n = arr.size();
        unordered_map<int, vector<int>> groups;
        for (int i = 0; i < n; i++) {
            groups[arr[i]].push_back(i);
        }

        vector<bool> visited(n, false);
        visited[0] = true;
        queue<int> q;
        q.push(0);
        int steps = 0;

        while (!q.empty()) {
            for (int size = q.size(); size > 0; size--) {
                int i = q.front();
                q.pop();
                if (i == n - 1) {
                    return steps;
                }
                vector<int> candidates = {i - 1, i + 1};
                candidates.insert(candidates.end(), groups[arr[i]].begin(), groups[arr[i]].end());
                groups[arr[i]].clear();
                for (int j : candidates) {
                    if (j >= 0 && j < n && !visited[j]) {
                        visited[j] = true;
                        q.push(j);
                    }
                }
            }
            steps++;
        }

        return -1;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[]} arr
     * @return {number}
     */
    minJumps(arr) {
        const n = arr.length;
        const groups = new Map();
        for (let i = 0; i < n; i++) {
            if (!groups.has(arr[i])) {
                groups.set(arr[i], []);
            }
            groups.get(arr[i]).push(i);
        }

        const visited = new Array(n).fill(false);
        visited[0] = true;
        let frontier = [0];
        let steps = 0;

        while (frontier.length > 0) {
            const next = [];
            for (const i of frontier) {
                if (i === n - 1) {
                    return steps;
                }
                const same = groups.get(arr[i]) || [];
                groups.delete(arr[i]);
                for (const j of [i - 1, i + 1, ...same]) {
                    if (j >= 0 && j < n && !visited[j]) {
                        visited[j] = true;
                        next.push(j);
                    }
                }
            }
            frontier = next;
            steps++;
        }

        return -1;
    }
}
```

```csharp
public class Solution {
    public int MinJumps(int[] arr) {
        int n = arr.Length;
        Dictionary<int, List<int>> groups = new Dictionary<int, List<int>>();
        for (int i = 0; i < n; i++) {
            if (!groups.ContainsKey(arr[i])) {
                groups[arr[i]] = new List<int>();
            }
            groups[arr[i]].Add(i);
        }

        bool[] visited = new bool[n];
        visited[0] = true;
        Queue<int> q = new Queue<int>();
        q.Enqueue(0);
        int steps = 0;

        while (q.Count > 0) {
            for (int size = q.Count; size > 0; size--) {
                int i = q.Dequeue();
                if (i == n - 1) {
                    return steps;
                }
                List<int> candidates = new List<int> { i - 1, i + 1 };
                if (groups.TryGetValue(arr[i], out List<int> same)) {
                    candidates.AddRange(same);
                    groups.Remove(arr[i]);
                }
                foreach (int j in candidates) {
                    if (j >= 0 && j < n && !visited[j]) {
                        visited[j] = true;
                        q.Enqueue(j);
                    }
                }
            }
            steps++;
        }

        return -1;
    }
}
```

```go
func minJumps(arr []int) int {
    n := len(arr)
    groups := make(map[int][]int)
    for i, v := range arr {
        groups[v] = append(groups[v], i)
    }

    visited := make([]bool, n)
    visited[0] = true
    frontier := []int{0}
    steps := 0

    for len(frontier) > 0 {
        next := []int{}
        for _, i := range frontier {
            if i == n-1 {
                return steps
            }
            candidates := append([]int{i - 1, i + 1}, groups[arr[i]]...)
            delete(groups, arr[i])
            for _, j := range candidates {
                if j >= 0 && j < n && !visited[j] {
                    visited[j] = true
                    next = append(next, j)
                }
            }
        }
        frontier = next
        steps++
    }

    return -1
}
```

```kotlin
class Solution {
    fun minJumps(arr: IntArray): Int {
        val n = arr.size
        val groups = HashMap<Int, MutableList<Int>>()
        for (i in 0 until n) {
            groups.getOrPut(arr[i]) { mutableListOf() }.add(i)
        }

        val visited = BooleanArray(n)
        visited[0] = true
        val q = ArrayDeque<Int>()
        q.add(0)
        var steps = 0

        while (q.isNotEmpty()) {
            repeat(q.size) {
                val i = q.removeFirst()
                if (i == n - 1) {
                    return steps
                }
                val same = groups.remove(arr[i]) ?: emptyList<Int>()
                for (j in listOf(i - 1, i + 1) + same) {
                    if (j in 0 until n && !visited[j]) {
                        visited[j] = true
                        q.add(j)
                    }
                }
            }
            steps++
        }

        return -1
    }
}
```

```swift
class Solution {
    func minJumps(_ arr: [Int]) -> Int {
        let n = arr.count
        var groups = [Int: [Int]]()
        for i in 0..<n {
            groups[arr[i], default: []].append(i)
        }

        var visited = [Bool](repeating: false, count: n)
        visited[0] = true
        var frontier = [0]
        var steps = 0

        while !frontier.isEmpty {
            var next = [Int]()
            for i in frontier {
                if i == n - 1 {
                    return steps
                }
                let same = groups.removeValue(forKey: arr[i]) ?? []
                for j in [i - 1, i + 1] + same {
                    if j >= 0 && j < n && !visited[j] {
                        visited[j] = true
                        next.append(j)
                    }
                }
            }
            frontier = next
            steps += 1
        }

        return -1
    }
}
```

```rust
impl Solution {
    pub fn min_jumps(arr: Vec<i32>) -> i32 {
        let n = arr.len();
        let mut groups: HashMap<i32, Vec<usize>> = HashMap::new();
        for (i, &value) in arr.iter().enumerate() {
            groups.entry(value).or_default().push(i);
        }

        let mut visited = vec![false; n];
        visited[0] = true;
        let mut frontier: Vec<usize> = vec![0];
        let mut steps = 0;

        while !frontier.is_empty() {
            let mut next = Vec::new();
            for &i in &frontier {
                if i == n - 1 {
                    return steps;
                }
                let mut candidates = groups.remove(&arr[i]).unwrap_or_default();
                candidates.push(i + 1);
                if i > 0 {
                    candidates.push(i - 1);
                }
                for j in candidates {
                    if j < n && !visited[j] {
                        visited[j] = true;
                        next.push(j);
                    }
                }
            }
            frontier = next;
            steps += 1;
        }

        -1
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[]} arr
     * @return {number}
     */
    minJumps(arr: number[]): number {
        const n = arr.length;
        const groups = new Map<number, number[]>();
        for (let i = 0; i < n; i++) {
            if (!groups.has(arr[i])) {
                groups.set(arr[i], []);
            }
            groups.get(arr[i])!.push(i);
        }

        const visited: boolean[] = new Array(n).fill(false);
        visited[0] = true;
        let frontier: number[] = [0];
        let steps = 0;

        while (frontier.length > 0) {
            const next: number[] = [];
            for (const i of frontier) {
                if (i === n - 1) {
                    return steps;
                }
                const same = groups.get(arr[i]) || [];
                groups.delete(arr[i]);
                for (const j of [i - 1, i + 1, ...same]) {
                    if (j >= 0 && j < n && !visited[j]) {
                        visited[j] = true;
                        next.push(j);
                    }
                }
            }
            frontier = next;
            steps++;
        }

        return -1;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n)$
- Space complexity: $O(n)$

> Where $n$ is the length of the array `arr`.

---

## Common Pitfalls

### Rescanning the Same Value Group

Visiting every index of a value and re-scanning all its equal-valued neighbors turns an array of repeated values into an $O(n^2)$ search. After the first index of a value is processed, the whole group is already queued, so remove it from the map (or clear its list) and never scan it again.

### Marking Visited Too Late

Mark an index as visited when it is added to the queue, not when it is popped. Otherwise the same index can be queued many times from different neighbors, which wastes work and can inflate the queue.

### Stepping Out of Bounds

The moves `i - 1` and `i + 1` can leave the array at the ends. Check `0 <= j < n` before using an index. In Rust, where indices are unsigned, avoid computing `i - 1` when `i` is `0`.
