## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Sorting** - Ordering the logs by time and the queries by value so each can be processed in a single sweep
- **Sliding Window** - Maintaining the set of logs inside a time interval while both ends only move forward
- **Hash Maps / Frequency Arrays** - Tracking how many requests each server has inside the current window
- **Offline Queries** - Answering queries in a different order than given, then placing each answer at its original index

---

## 1. Brute Force

### Intuition

For one query `q`, a server is busy if any log of that server has a time in `[q - x, q]`. To count the idle servers, we mark every server that has such a log and subtract the number of marked servers from `n`.

Doing this independently for every query is the most direct solution: scan all logs, mark the servers whose time is inside the interval, then count the unmarked ones. It works, but each query rescans all logs.

### Algorithm

1. Create the result array `res` with one entry per query.
2. For each query `q`:
    - Start with no server marked busy (a set, or a boolean array of size `n + 1` with a counter).
    - For each log `[server, time]` with `q - x <= time <= q`, mark the server as busy if it is not already.
    - Store `n` minus the number of busy servers in `res`.
3. Return `res`.

::tabs-start

```python
class Solution:
    def countServers(self, n: int, logs: List[List[int]], x: int, queries: List[int]) -> List[int]:
        res = []
        for q in queries:
            busy = set()
            for server, time in logs:
                if q - x <= time <= q:
                    busy.add(server)
            res.append(n - len(busy))
        return res
```

```java
public class Solution {
    public int[] countServers(int n, int[][] logs, int x, int[] queries) {
        int[] res = new int[queries.length];

        for (int i = 0; i < queries.length; i++) {
            boolean[] busy = new boolean[n + 1];
            int count = 0;
            for (int[] log : logs) {
                if (queries[i] - x <= log[1] && log[1] <= queries[i] && !busy[log[0]]) {
                    busy[log[0]] = true;
                    count++;
                }
            }
            res[i] = n - count;
        }

        return res;
    }
}
```

```cpp
class Solution {
public:
    vector<int> countServers(int n, vector<vector<int>>& logs, int x, vector<int>& queries) {
        vector<int> res(queries.size());

        for (int i = 0; i < queries.size(); i++) {
            vector<bool> busy(n + 1, false);
            int count = 0;
            for (auto& log : logs) {
                if (queries[i] - x <= log[1] && log[1] <= queries[i] && !busy[log[0]]) {
                    busy[log[0]] = true;
                    count++;
                }
            }
            res[i] = n - count;
        }

        return res;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number} n
     * @param {number[][]} logs
     * @param {number} x
     * @param {number[]} queries
     * @return {number[]}
     */
    countServers(n, logs, x, queries) {
        const res = [];

        for (const q of queries) {
            const busy = new Set();
            for (const [server, time] of logs) {
                if (q - x <= time && time <= q) {
                    busy.add(server);
                }
            }
            res.push(n - busy.size);
        }

        return res;
    }
}
```

```csharp
public class Solution {
    public int[] CountServers(int n, int[][] logs, int x, int[] queries) {
        int[] res = new int[queries.Length];

        for (int i = 0; i < queries.Length; i++) {
            bool[] busy = new bool[n + 1];
            int count = 0;
            foreach (int[] log in logs) {
                if (queries[i] - x <= log[1] && log[1] <= queries[i] && !busy[log[0]]) {
                    busy[log[0]] = true;
                    count++;
                }
            }
            res[i] = n - count;
        }

        return res;
    }
}
```

```go
func countServers(n int, logs [][]int, x int, queries []int) []int {
    res := make([]int, len(queries))

    for i, q := range queries {
        busy := make([]bool, n+1)
        count := 0
        for _, log := range logs {
            if q-x <= log[1] && log[1] <= q && !busy[log[0]] {
                busy[log[0]] = true
                count++
            }
        }
        res[i] = n - count
    }

    return res
}
```

```kotlin
class Solution {
    fun countServers(n: Int, logs: Array<IntArray>, x: Int, queries: IntArray): IntArray {
        val res = IntArray(queries.size)

        for (i in queries.indices) {
            val busy = BooleanArray(n + 1)
            var count = 0
            for (log in logs) {
                if (queries[i] - x <= log[1] && log[1] <= queries[i] && !busy[log[0]]) {
                    busy[log[0]] = true
                    count++
                }
            }
            res[i] = n - count
        }

        return res
    }
}
```

```swift
class Solution {
    func countServers(_ n: Int, _ logs: [[Int]], _ x: Int, _ queries: [Int]) -> [Int] {
        var res = [Int]()

        for q in queries {
            var busy = Array(repeating: false, count: n + 1)
            var count = 0
            for log in logs {
                if q - x <= log[1] && log[1] <= q && !busy[log[0]] {
                    busy[log[0]] = true
                    count += 1
                }
            }
            res.append(n - count)
        }

        return res
    }
}
```

```rust
impl Solution {
    pub fn count_servers(n: i32, logs: Vec<Vec<i32>>, x: i32, queries: Vec<i32>) -> Vec<i32> {
        let mut res = Vec::with_capacity(queries.len());

        for &q in &queries {
            let mut busy = vec![false; n as usize + 1];
            let mut count = 0;
            for log in &logs {
                if q - x <= log[1] && log[1] <= q && !busy[log[0] as usize] {
                    busy[log[0] as usize] = true;
                    count += 1;
                }
            }
            res.push(n - count);
        }

        res
    }
}
```

```typescript
class Solution {
    /**
     * @param {number} n
     * @param {number[][]} logs
     * @param {number} x
     * @param {number[]} queries
     * @return {number[]}
     */
    countServers(
        n: number,
        logs: number[][],
        x: number,
        queries: number[],
    ): number[] {
        const res: number[] = [];

        for (const q of queries) {
            const busy = new Set<number>();
            for (const [server, time] of logs) {
                if (q - x <= time && time <= q) {
                    busy.add(server);
                }
            }
            res.push(n - busy.size);
        }

        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(q * (l + n))$
- Space complexity: $O(n)$ extra space, ignoring the output array.

> Where $n$ is the number of servers, $l$ is the length of `logs` and $q$ is the length of `queries`. The array versions initialize $n + 1$ entries for each query. The hash set versions take $O(q \cdot l)$ expected time and use $O(\min(n, l))$ extra space.

---

## 2. Sorting + Sliding Window

### Intuition

Consecutive queries have intervals `[q - x, q]` of the same length, so if we process the queries in increasing order, both ends of the interval only move to the right. That is exactly what a sliding window over the logs sorted by time needs.

We sort the logs by time and the queries by value, but remember each query's original position so its answer lands at the right index. We keep two pointers into the sorted logs: `r` points past the last log with time `<= q`, and `l` points at the first log with time `>= q - x`. The logs between `l` and `r` form the window.

A per-server counter `requests[s]` stores how many logs of server `s` are in the window. When a log enters the window and its server's counter becomes `1`, one more server is active. When a log leaves and the counter drops to `0`, one server becomes idle again. The answer for the query is `n - active`.

### Algorithm

1. Sort `logs` by time and sort the query indices by query value.
2. Set `requests = [0] * (n + 1)`, `active = 0`, and pointers `l = r = 0`.
3. For each query index `i` in sorted order, with `q = queries[i]`:
    - While `r < len(logs)` and `logs[r].time <= q`, increment `requests[logs[r].server]`, increase `active` if it became `1`, and advance `r`.
    - While `l < r` and `logs[l].time < q - x`, decrement `requests[logs[l].server]`, decrease `active` if it became `0`, and advance `l`.
    - Set `res[i] = n - active`.
4. Return `res`.

::tabs-start

```python
class Solution:
    def countServers(self, n: int, logs: List[List[int]], x: int, queries: List[int]) -> List[int]:
        logs.sort(key=lambda log: log[1])
        res = [0] * len(queries)
        requests = [0] * (n + 1)
        active = l = r = 0

        for i in sorted(range(len(queries)), key=lambda i: queries[i]):
            q = queries[i]
            while r < len(logs) and logs[r][1] <= q:
                requests[logs[r][0]] += 1
                if requests[logs[r][0]] == 1:
                    active += 1
                r += 1
            while l < r and logs[l][1] < q - x:
                requests[logs[l][0]] -= 1
                if requests[logs[l][0]] == 0:
                    active -= 1
                l += 1
            res[i] = n - active

        return res
```

```java
public class Solution {
    public int[] countServers(int n, int[][] logs, int x, int[] queries) {
        Arrays.sort(logs, (a, b) -> Integer.compare(a[1], b[1]));
        Integer[] order = new Integer[queries.length];
        for (int i = 0; i < order.length; i++) {
            order[i] = i;
        }
        Arrays.sort(order, (a, b) -> Integer.compare(queries[a], queries[b]));

        int[] res = new int[queries.length];
        int[] requests = new int[n + 1];
        int active = 0, l = 0, r = 0;

        for (int i : order) {
            int q = queries[i];
            while (r < logs.length && logs[r][1] <= q) {
                if (++requests[logs[r][0]] == 1) {
                    active++;
                }
                r++;
            }
            while (l < r && logs[l][1] < q - x) {
                if (--requests[logs[l][0]] == 0) {
                    active--;
                }
                l++;
            }
            res[i] = n - active;
        }

        return res;
    }
}
```

```cpp
class Solution {
public:
    vector<int> countServers(int n, vector<vector<int>>& logs, int x, vector<int>& queries) {
        sort(logs.begin(), logs.end(), [](auto& a, auto& b) {
            return a[1] < b[1];
        });
        vector<int> order(queries.size());
        iota(order.begin(), order.end(), 0);
        sort(order.begin(), order.end(), [&](int a, int b) {
            return queries[a] < queries[b];
        });

        vector<int> res(queries.size());
        vector<int> requests(n + 1, 0);
        int active = 0, l = 0, r = 0;

        for (int i : order) {
            int q = queries[i];
            while (r < logs.size() && logs[r][1] <= q) {
                if (++requests[logs[r][0]] == 1) {
                    active++;
                }
                r++;
            }
            while (l < r && logs[l][1] < q - x) {
                if (--requests[logs[l][0]] == 0) {
                    active--;
                }
                l++;
            }
            res[i] = n - active;
        }

        return res;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number} n
     * @param {number[][]} logs
     * @param {number} x
     * @param {number[]} queries
     * @return {number[]}
     */
    countServers(n, logs, x, queries) {
        logs.sort((a, b) => a[1] - b[1]);
        const order = queries.map((_, i) => i).sort((a, b) => queries[a] - queries[b]);

        const res = new Array(queries.length).fill(0);
        const requests = new Array(n + 1).fill(0);
        let active = 0, l = 0, r = 0;

        for (const i of order) {
            const q = queries[i];
            while (r < logs.length && logs[r][1] <= q) {
                if (++requests[logs[r][0]] === 1) {
                    active++;
                }
                r++;
            }
            while (l < r && logs[l][1] < q - x) {
                if (--requests[logs[l][0]] === 0) {
                    active--;
                }
                l++;
            }
            res[i] = n - active;
        }

        return res;
    }
}
```

```csharp
public class Solution {
    public int[] CountServers(int n, int[][] logs, int x, int[] queries) {
        Array.Sort(logs, (a, b) => a[1].CompareTo(b[1]));
        int[] order = new int[queries.Length];
        for (int i = 0; i < order.Length; i++) {
            order[i] = i;
        }
        Array.Sort(order, (a, b) => queries[a].CompareTo(queries[b]));

        int[] res = new int[queries.Length];
        int[] requests = new int[n + 1];
        int active = 0, l = 0, r = 0;

        foreach (int i in order) {
            int q = queries[i];
            while (r < logs.Length && logs[r][1] <= q) {
                if (++requests[logs[r][0]] == 1) {
                    active++;
                }
                r++;
            }
            while (l < r && logs[l][1] < q - x) {
                if (--requests[logs[l][0]] == 0) {
                    active--;
                }
                l++;
            }
            res[i] = n - active;
        }

        return res;
    }
}
```

```go
func countServers(n int, logs [][]int, x int, queries []int) []int {
    sort.Slice(logs, func(a, b int) bool {
        return logs[a][1] < logs[b][1]
    })
    order := make([]int, len(queries))
    for i := range order {
        order[i] = i
    }
    sort.Slice(order, func(a, b int) bool {
        return queries[order[a]] < queries[order[b]]
    })

    res := make([]int, len(queries))
    requests := make([]int, n+1)
    active, l, r := 0, 0, 0

    for _, i := range order {
        q := queries[i]
        for r < len(logs) && logs[r][1] <= q {
            requests[logs[r][0]]++
            if requests[logs[r][0]] == 1 {
                active++
            }
            r++
        }
        for l < r && logs[l][1] < q-x {
            requests[logs[l][0]]--
            if requests[logs[l][0]] == 0 {
                active--
            }
            l++
        }
        res[i] = n - active
    }

    return res
}
```

```kotlin
class Solution {
    fun countServers(n: Int, logs: Array<IntArray>, x: Int, queries: IntArray): IntArray {
        logs.sortBy { it[1] }
        val order = queries.indices.sortedBy { queries[it] }

        val res = IntArray(queries.size)
        val requests = IntArray(n + 1)
        var active = 0
        var l = 0
        var r = 0

        for (i in order) {
            val q = queries[i]
            while (r < logs.size && logs[r][1] <= q) {
                requests[logs[r][0]]++
                if (requests[logs[r][0]] == 1) {
                    active++
                }
                r++
            }
            while (l < r && logs[l][1] < q - x) {
                requests[logs[l][0]]--
                if (requests[logs[l][0]] == 0) {
                    active--
                }
                l++
            }
            res[i] = n - active
        }

        return res
    }
}
```

```swift
class Solution {
    func countServers(_ n: Int, _ logs: [[Int]], _ x: Int, _ queries: [Int]) -> [Int] {
        let sortedLogs = logs.sorted { $0[1] < $1[1] }
        let order = (0..<queries.count).sorted { queries[$0] < queries[$1] }

        var res = [Int](repeating: 0, count: queries.count)
        var requests = [Int](repeating: 0, count: n + 1)
        var active = 0
        var l = 0
        var r = 0

        for i in order {
            let q = queries[i]
            while r < sortedLogs.count && sortedLogs[r][1] <= q {
                requests[sortedLogs[r][0]] += 1
                if requests[sortedLogs[r][0]] == 1 {
                    active += 1
                }
                r += 1
            }
            while l < r && sortedLogs[l][1] < q - x {
                requests[sortedLogs[l][0]] -= 1
                if requests[sortedLogs[l][0]] == 0 {
                    active -= 1
                }
                l += 1
            }
            res[i] = n - active
        }

        return res
    }
}
```

```rust
impl Solution {
    pub fn count_servers(n: i32, mut logs: Vec<Vec<i32>>, x: i32, queries: Vec<i32>) -> Vec<i32> {
        logs.sort_by_key(|log| log[1]);
        let mut order: Vec<usize> = (0..queries.len()).collect();
        order.sort_by_key(|&i| queries[i]);

        let mut res = vec![0; queries.len()];
        let mut requests = vec![0; n as usize + 1];
        let mut active = 0;
        let (mut l, mut r) = (0, 0);

        for i in order {
            let q = queries[i];
            while r < logs.len() && logs[r][1] <= q {
                let server = logs[r][0] as usize;
                requests[server] += 1;
                if requests[server] == 1 {
                    active += 1;
                }
                r += 1;
            }
            while l < r && logs[l][1] < q - x {
                let server = logs[l][0] as usize;
                requests[server] -= 1;
                if requests[server] == 0 {
                    active -= 1;
                }
                l += 1;
            }
            res[i] = n - active;
        }

        res
    }
}
```

```typescript
class Solution {
    /**
     * @param {number} n
     * @param {number[][]} logs
     * @param {number} x
     * @param {number[]} queries
     * @return {number[]}
     */
    countServers(
        n: number,
        logs: number[][],
        x: number,
        queries: number[],
    ): number[] {
        logs.sort((a, b) => a[1] - b[1]);
        const order = queries.map((_, i) => i).sort((a, b) => queries[a] - queries[b]);

        const res: number[] = new Array(queries.length).fill(0);
        const requests: number[] = new Array(n + 1).fill(0);
        let active = 0, l = 0, r = 0;

        for (const i of order) {
            const q = queries[i];
            while (r < logs.length && logs[r][1] <= q) {
                if (++requests[logs[r][0]] === 1) {
                    active++;
                }
                r++;
            }
            while (l < r && logs[l][1] < q - x) {
                if (--requests[logs[l][0]] === 0) {
                    active--;
                }
                l++;
            }
            res[i] = n - active;
        }

        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n + l \log l + q \log q)$
- Space complexity: $O(n + q + l)$

> Where $n$ is the number of servers, $l$ is the length of `logs` and $q$ is the length of `queries`. Initializing the request counters takes $O(n)$ time. After sorting, each log enters and leaves the window at most once.

---

## Common Pitfalls

### Treating the Interval as Half-Open

Both ends of `[q - x, q]` are included. Add logs with `time <= q` and remove only logs with `time < q - x`. For example, when `q = 15` and `x = 5`, logs at both `10` and `15` count. Using `time < q` to add logs would miss the one at `15`. Using `time <= q - x` to remove logs would discard the one at `10`.

### Answering Queries in the Given Order

The sliding window only works if the left and right ends move forward, which requires the queries to be in increasing order. Sort the query indices instead of the queries themselves, so each answer can be written to `res[i]` at its original position.

### Counting Logs Instead of Distinct Servers

A server may have many logs inside the window, but it counts as busy only once. Keep a per-server request count and change `active` only when a count goes from `0` to `1` or from `1` to `0`. Increasing `active` for every log overcounts, and decreasing it for every removed log can mark a server idle while it still has other requests in the window.

### Removing Logs That Never Entered the Window

If the left pointer moves before the new logs for `q` are added, it can pass `r` and decrement counters for logs that were never added. Add every log with `time <= q` first, then remove old ones, and keep the condition `l < r` while removing.
