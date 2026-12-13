## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Heaps / Priority Queues** - Maintaining pending queries ordered by a minimum threshold value
- **Monotonic Stacks** - Tracking candidate taller buildings to the right in decreasing height order
- **Binary Search** - Searching over a monotonic stack to find the leftmost valid building
- **Segment Trees** - Answering leftmost range-maximum threshold queries in logarithmic time

---

## 1. Min-Heap (Offline Queries)

### Intuition

For any query `[a, b]`, first normalize the endpoints so that `a <= b`. If `a == b`, Alice and Bob are already together at building `b`. If `heights[a] < heights[b]`, the person at `a` can jump straight to `b`, so the answer is again `b`.

Otherwise, `a < b` and `heights[a] >= heights[b]`, meaning both people must move to the smallest index `j > b` with `heights[j] > heights[a]`. Rather than scanning rightward for every query independently, we can bucket each deferred query at index `b` and sweep from left to right. A min-heap keyed by the required height `heights[a]` lets us immediately resolve all waiting queries whose height requirement is strictly smaller than `heights[i]` as soon as we reach building `i`.

### Algorithm

1. Initialize an answer array `res` of size `q` filled with `-1`, and create `deferred` buckets of size `n` where `deferred[b]` stores `(heights[a], queryIndex)`.
2. For each query `(a, b)` at index `qi`:
    - Swap so `a <= b`.
    - If `a == b` or `heights[a] < heights[b]`, set `res[qi] = b`.
    - Otherwise, append `(heights[a], qi)` to `deferred[b]`.
3. Create an empty min-heap ordered by required height.
4. Sweep `i` from `0` to `n - 1`:
    - While the heap is non-empty and the smallest required height is strictly less than `heights[i]`, pop `(reqHeight, qi)` and set `res[qi] = i`.
    - Push every `(reqHeight, qi)` in `deferred[i]` into the min-heap so they become eligible for future indices `j > i`.
5. Return `res`.

::tabs-start

```python
class Solution:
    def leftmostBuildingQueries(
        self, heights: List[int], queries: List[List[int]]
    ) -> List[int]:
        n, q = len(heights), len(queries)
        res = [-1] * q
        deferred = [[] for _ in range(n)]

        for qi, (a, b) in enumerate(queries):
            if a > b:
                a, b = b, a
            if a == b or heights[a] < heights[b]:
                res[qi] = b
            else:
                deferred[b].append((heights[a], qi))

        min_heap = []
        for i, h in enumerate(heights):
            while min_heap and min_heap[0][0] < h:
                _, qi = heapq.heappop(min_heap)
                res[qi] = i
            for entry in deferred[i]:
                heapq.heappush(min_heap, entry)

        return res
```

```java
class Solution {
    public int[] leftmostBuildingQueries(int[] heights, int[][] queries) {
        int n = heights.length;
        int q = queries.length;
        int[] res = new int[q];
        Arrays.fill(res, -1);

        List<List<int[]>> deferred = new ArrayList<>(n);
        for (int i = 0; i < n; i++) {
            deferred.add(new ArrayList<>());
        }

        for (int qi = 0; qi < q; qi++) {
            int a = queries[qi][0];
            int b = queries[qi][1];
            if (a > b) {
                int tmp = a;
                a = b;
                b = tmp;
            }
            if (a == b || heights[a] < heights[b]) {
                res[qi] = b;
            } else {
                deferred.get(b).add(new int[]{heights[a], qi});
            }
        }

        PriorityQueue<int[]> minHeap = new PriorityQueue<>(
            (x, y) -> Integer.compare(x[0], y[0])
        );

        for (int i = 0; i < n; i++) {
            while (!minHeap.isEmpty() && minHeap.peek()[0] < heights[i]) {
                res[minHeap.poll()[1]] = i;
            }
            for (int[] entry : deferred.get(i)) {
                minHeap.offer(entry);
            }
        }

        return res;
    }
}
```

```cpp
class Solution {
public:
    vector<int> leftmostBuildingQueries(vector<int>& heights, vector<vector<int>>& queries) {
        int n = heights.size();
        int q = queries.size();
        vector<int> res(q, -1);
        vector<vector<pair<int, int>>> deferred(n);

        for (int qi = 0; qi < q; qi++) {
            int a = queries[qi][0];
            int b = queries[qi][1];
            if (a > b) {
                swap(a, b);
            }
            if (a == b || heights[a] < heights[b]) {
                res[qi] = b;
            } else {
                deferred[b].push_back({heights[a], qi});
            }
        }

        priority_queue<pair<int, int>, vector<pair<int, int>>, greater<>> minHeap;
        for (int i = 0; i < n; i++) {
            while (!minHeap.empty() && minHeap.top().first < heights[i]) {
                res[minHeap.top().second] = i;
                minHeap.pop();
            }
            for (const auto& entry : deferred[i]) {
                minHeap.push(entry);
            }
        }

        return res;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[]} heights
     * @param {number[][]} queries
     * @return {number[]}
     */
    leftmostBuildingQueries(heights, queries) {
        const n = heights.length;
        const q = queries.length;
        const res = new Array(q).fill(-1);
        const deferred = Array.from({ length: n }, () => []);

        for (let qi = 0; qi < q; qi++) {
            let [a, b] = queries[qi];
            if (a > b) [a, b] = [b, a];
            if (a === b || heights[a] < heights[b]) {
                res[qi] = b;
            } else {
                deferred[b].push([heights[a], qi]);
            }
        }

        const minHeap = new PriorityQueue((x, y) => x[0] - y[0]);
        for (let i = 0; i < n; i++) {
            while (!minHeap.isEmpty() && minHeap.front()[0] < heights[i]) {
                res[minHeap.dequeue()[1]] = i;
            }
            for (const entry of deferred[i]) {
                minHeap.enqueue(entry);
            }
        }

        return res;
    }
}
```

```csharp
public class Solution {
    public int[] LeftmostBuildingQueries(int[] heights, int[][] queries) {
        int n = heights.Length;
        int q = queries.Length;
        int[] res = new int[q];
        for (int i = 0; i < q; i++) {
            res[i] = -1;
        }

        var deferred = new List<(int height, int qi)>[n];
        for (int i = 0; i < n; i++) {
            deferred[i] = new List<(int, int)>();
        }

        for (int qi = 0; qi < q; qi++) {
            int a = queries[qi][0];
            int b = queries[qi][1];
            if (a > b) {
                (a, b) = (b, a);
            }
            if (a == b || heights[a] < heights[b]) {
                res[qi] = b;
            } else {
                deferred[b].Add((heights[a], qi));
            }
        }

        var minHeap = new PriorityQueue<int, int>();
        for (int i = 0; i < n; i++) {
            while (minHeap.TryPeek(out int qi, out int reqHeight) && reqHeight < heights[i]) {
                minHeap.Dequeue();
                res[qi] = i;
            }
            foreach (var (reqHeight, qi) in deferred[i]) {
                minHeap.Enqueue(qi, reqHeight);
            }
        }

        return res;
    }
}
```

```go
type buildingQuery struct {
    height int
    idx    int
}

type queryMinHeap []buildingQuery

func (h queryMinHeap) Len() int           { return len(h) }
func (h queryMinHeap) Less(i, j int) bool { return h[i].height < h[j].height }
func (h queryMinHeap) Swap(i, j int)      { h[i], h[j] = h[j], h[i] }
func (h *queryMinHeap) Push(x any)        { *h = append(*h, x.(buildingQuery)) }
func (h *queryMinHeap) Pop() any {
    old := *h
    n := len(old)
    item := old[n-1]
    *h = old[:n-1]
    return item
}

func leftmostBuildingQueries(heights []int, queries [][]int) []int {
    n, q := len(heights), len(queries)
    res := make([]int, q)
    for i := range res {
        res[i] = -1
    }

    deferred := make([][]buildingQuery, n)
    for qi, qr := range queries {
        a, b := qr[0], qr[1]
        if a > b {
            a, b = b, a
        }
        if a == b || heights[a] < heights[b] {
            res[qi] = b
        } else {
            deferred[b] = append(deferred[b], buildingQuery{heights[a], qi})
        }
    }

    minHeap := &queryMinHeap{}
    heap.Init(minHeap)
    for i, h := range heights {
        for minHeap.Len() > 0 && (*minHeap)[0].height < h {
            item := heap.Pop(minHeap).(buildingQuery)
            res[item.idx] = i
        }
        for _, entry := range deferred[i] {
            heap.Push(minHeap, entry)
        }
    }

    return res
}
```

```kotlin
class Solution {
    fun leftmostBuildingQueries(heights: IntArray, queries: Array<IntArray>): IntArray {
        val n = heights.size
        val q = queries.size
        val res = IntArray(q) { -1 }
        val deferred = Array(n) { mutableListOf<IntArray>() }

        for (qi in queries.indices) {
            var a = queries[qi][0]
            var b = queries[qi][1]
            if (a > b) {
                val tmp = a
                a = b
                b = tmp
            }
            if (a == b || heights[a] < heights[b]) {
                res[qi] = b
            } else {
                deferred[b].add(intArrayOf(heights[a], qi))
            }
        }

        val minHeap = PriorityQueue<IntArray>(compareBy { it[0] })
        for (i in 0 until n) {
            while (minHeap.isNotEmpty() && minHeap.peek()[0] < heights[i]) {
                res[minHeap.poll()[1]] = i
            }
            for (entry in deferred[i]) {
                minHeap.offer(entry)
            }
        }

        return res
    }
}
```

```swift
class Solution {
    private struct QueryMinHeap {
        var data = [(height: Int, qi: Int)]()

        var isEmpty: Bool { data.isEmpty }
        var peek: (height: Int, qi: Int) { data[0] }

        mutating func push(_ val: (height: Int, qi: Int)) {
            data.append(val)
            var i = data.count - 1
            while i > 0 {
                let p = (i - 1) / 2
                if data[p].height <= data[i].height { break }
                data.swapAt(p, i)
                i = p
            }
        }

        mutating func pop() -> (height: Int, qi: Int) {
            let top = data[0]
            let last = data.removeLast()
            if !data.isEmpty {
                data[0] = last
                var i = 0
                while i * 2 + 1 < data.count {
                    var j = i * 2 + 1
                    if j + 1 < data.count && data[j + 1].height < data[j].height {
                        j += 1
                    }
                    if data[i].height <= data[j].height { break }
                    data.swapAt(i, j)
                    i = j
                }
            }
            return top
        }
    }

    func leftmostBuildingQueries(_ heights: [Int], _ queries: [[Int]]) -> [Int] {
        let n = heights.count
        let q = queries.count
        var res = Array(repeating: -1, count: q)
        var deferred = Array(repeating: [(Int, Int)](), count: n)

        for qi in 0..<q {
            var a = queries[qi][0]
            var b = queries[qi][1]
            if a > b { swap(&a, &b) }
            if a == b || heights[a] < heights[b] {
                res[qi] = b
            } else {
                deferred[b].append((heights[a], qi))
            }
        }

        var minHeap = QueryMinHeap()
        for i in 0..<n {
            while !minHeap.isEmpty && minHeap.peek.height < heights[i] {
                let item = minHeap.pop()
                res[item.qi] = i
            }
            for entry in deferred[i] {
                minHeap.push(entry)
            }
        }

        return res
    }
}
```

```rust
impl Solution {
    pub fn leftmost_building_queries(heights: Vec<i32>, queries: Vec<Vec<i32>>) -> Vec<i32> {
        let n = heights.len();
        let q = queries.len();
        let mut res = vec![-1; q];
        let mut deferred: Vec<Vec<(i32, usize)>> = vec![Vec::new(); n];

        for (qi, qr) in queries.iter().enumerate() {
            let (mut a, mut b) = (qr[0] as usize, qr[1] as usize);
            if a > b {
                std::mem::swap(&mut a, &mut b);
            }
            if a == b || heights[a] < heights[b] {
                res[qi] = b as i32;
            } else {
                deferred[b].push((heights[a], qi));
            }
        }

        let mut min_heap: BinaryHeap<Reverse<(i32, usize)>> = BinaryHeap::new();
        for i in 0..n {
            while let Some(&Reverse((req, qi))) = min_heap.peek() {
                if req < heights[i] {
                    min_heap.pop();
                    res[qi] = i as i32;
                } else {
                    break;
                }
            }
            for &entry in &deferred[i] {
                min_heap.push(Reverse(entry));
            }
        }

        res
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[]} heights
     * @param {number[][]} queries
     * @return {number[]}
     */
    leftmostBuildingQueries(heights: number[], queries: number[][]): number[] {
        const n = heights.length;
        const q = queries.length;
        const res = new Array<number>(q).fill(-1);
        const deferred: [number, number][][] = Array.from({ length: n }, () => []);

        for (let qi = 0; qi < q; qi++) {
            let [a, b] = queries[qi];
            if (a > b) [a, b] = [b, a];
            if (a === b || heights[a] < heights[b]) {
                res[qi] = b;
            } else {
                deferred[b].push([heights[a], qi]);
            }
        }

        const minHeap = new PriorityQueue((x: [number, number], y: [number, number]) => x[0] - y[0]);
        for (let i = 0; i < n; i++) {
            while (!minHeap.isEmpty() && minHeap.front()[0] < heights[i]) {
                res[minHeap.dequeue()[1]] = i;
            }
            for (const entry of deferred[i]) {
                minHeap.enqueue(entry);
            }
        }

        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n + q \log q)$
- Space complexity: $O(n + q)$

> Where $n$ is the number of buildings and $q$ is the number of queries. Each query is pushed into and popped from the min-heap at most once.

---

## 2. Monotonic Stack + Binary Search (Offline Queries)

### Intuition

If we process buildings from right to left instead of left to right, we can maintain a monotonic stack of candidate meeting buildings strictly to the right of the current index `i`. Whenever a closer building `i` is at least as tall as a building further right, the further building can never be the leftmost valid meeting point for any query starting at or before `i`, so we pop it.

After popping, the stack stores building indices in decreasing order from bottom to top while their heights are also strictly decreasing from bottom to top. Because heights are sorted along the stack, we can binary search for the last (topmost) position in the stack whose height exceeds `heights[a]` — that position corresponds to the smallest building index greater than `b` that is tall enough.

### Algorithm

1. Initialize `res` of size `q` with `-1` and `deferred` buckets of size `n`.
2. For each query `(a, b)` at index `qi`:
    - Swap so `a <= b`.
    - If `a == b` or `heights[a] < heights[b]`, set `res[qi] = b`.
    - Otherwise, append `(heights[a], qi)` to `deferred[b]`.
3. Maintain an empty monotonic stack `stack` of building indices.
4. Iterate `i` from `n - 1` down to `0`:
    - For each `(reqHeight, qi)` in `deferred[i]`:
        - Binary search `stack` for the largest position `mid` such that `heights[stack[mid]] > reqHeight`.
        - If found, set `res[qi] = stack[mid]`.
    - Pop from `stack` while `stack` is non-empty and `heights[stack.back()] <= heights[i]`.
    - Push `i` onto `stack`.
5. Return `res`.

::tabs-start

```python
class Solution:
    def leftmostBuildingQueries(
        self, heights: List[int], queries: List[List[int]]
    ) -> List[int]:
        n, q = len(heights), len(queries)
        res = [-1] * q
        deferred = [[] for _ in range(n)]

        for qi, (a, b) in enumerate(queries):
            if a > b:
                a, b = b, a
            if a == b or heights[a] < heights[b]:
                res[qi] = b
            else:
                deferred[b].append((heights[a], qi))

        stack = []
        for i in range(n - 1, -1, -1):
            for req_height, qi in deferred[i]:
                lo, hi = 0, len(stack) - 1
                ans = -1
                while lo <= hi:
                    mid = (lo + hi) // 2
                    if heights[stack[mid]] > req_height:
                        ans = stack[mid]
                        lo = mid + 1
                    else:
                        hi = mid - 1
                res[qi] = ans

            while stack and heights[stack[-1]] <= heights[i]:
                stack.pop()
            stack.append(i)

        return res
```

```java
class Solution {
    public int[] leftmostBuildingQueries(int[] heights, int[][] queries) {
        int n = heights.length;
        int q = queries.length;
        int[] res = new int[q];
        Arrays.fill(res, -1);

        List<List<int[]>> deferred = new ArrayList<>(n);
        for (int i = 0; i < n; i++) {
            deferred.add(new ArrayList<>());
        }

        for (int qi = 0; qi < q; qi++) {
            int a = queries[qi][0];
            int b = queries[qi][1];
            if (a > b) {
                int tmp = a;
                a = b;
                b = tmp;
            }
            if (a == b || heights[a] < heights[b]) {
                res[qi] = b;
            } else {
                deferred.get(b).add(new int[]{heights[a], qi});
            }
        }

        int[] stack = new int[n];
        int size = 0;
        for (int i = n - 1; i >= 0; i--) {
            for (int[] entry : deferred.get(i)) {
                int reqHeight = entry[0];
                int qi = entry[1];
                int lo = 0, hi = size - 1, ans = -1;
                while (lo <= hi) {
                    int mid = lo + (hi - lo) / 2;
                    if (heights[stack[mid]] > reqHeight) {
                        ans = stack[mid];
                        lo = mid + 1;
                    } else {
                        hi = mid - 1;
                    }
                }
                res[qi] = ans;
            }

            while (size > 0 && heights[stack[size - 1]] <= heights[i]) {
                size--;
            }
            stack[size++] = i;
        }

        return res;
    }
}
```

```cpp
class Solution {
public:
    vector<int> leftmostBuildingQueries(vector<int>& heights, vector<vector<int>>& queries) {
        int n = heights.size();
        int q = queries.size();
        vector<int> res(q, -1);
        vector<vector<pair<int, int>>> deferred(n);

        for (int qi = 0; qi < q; qi++) {
            int a = queries[qi][0];
            int b = queries[qi][1];
            if (a > b) {
                swap(a, b);
            }
            if (a == b || heights[a] < heights[b]) {
                res[qi] = b;
            } else {
                deferred[b].push_back({heights[a], qi});
            }
        }

        vector<int> stack;
        for (int i = n - 1; i >= 0; i--) {
            for (const auto& [reqHeight, qi] : deferred[i]) {
                int lo = 0, hi = (int)stack.size() - 1, ans = -1;
                while (lo <= hi) {
                    int mid = lo + (hi - lo) / 2;
                    if (heights[stack[mid]] > reqHeight) {
                        ans = stack[mid];
                        lo = mid + 1;
                    } else {
                        hi = mid - 1;
                    }
                }
                res[qi] = ans;
            }

            while (!stack.empty() && heights[stack.back()] <= heights[i]) {
                stack.pop_back();
            }
            stack.push_back(i);
        }

        return res;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[]} heights
     * @param {number[][]} queries
     * @return {number[]}
     */
    leftmostBuildingQueries(heights, queries) {
        const n = heights.length;
        const q = queries.length;
        const res = new Array(q).fill(-1);
        const deferred = Array.from({ length: n }, () => []);

        for (let qi = 0; qi < q; qi++) {
            let [a, b] = queries[qi];
            if (a > b) [a, b] = [b, a];
            if (a === b || heights[a] < heights[b]) {
                res[qi] = b;
            } else {
                deferred[b].push([heights[a], qi]);
            }
        }

        const stack = [];
        for (let i = n - 1; i >= 0; i--) {
            for (const [reqHeight, qi] of deferred[i]) {
                let lo = 0;
                let hi = stack.length - 1;
                let ans = -1;
                while (lo <= hi) {
                    const mid = (lo + hi) >> 1;
                    if (heights[stack[mid]] > reqHeight) {
                        ans = stack[mid];
                        lo = mid + 1;
                    } else {
                        hi = mid - 1;
                    }
                }
                res[qi] = ans;
            }

            while (stack.length > 0 && heights[stack[stack.length - 1]] <= heights[i]) {
                stack.pop();
            }
            stack.push(i);
        }

        return res;
    }
}
```

```csharp
public class Solution {
    public int[] LeftmostBuildingQueries(int[] heights, int[][] queries) {
        int n = heights.Length;
        int q = queries.Length;
        int[] res = new int[q];
        for (int i = 0; i < q; i++) {
            res[i] = -1;
        }

        var deferred = new List<(int height, int qi)>[n];
        for (int i = 0; i < n; i++) {
            deferred[i] = new List<(int, int)>();
        }

        for (int qi = 0; qi < q; qi++) {
            int a = queries[qi][0];
            int b = queries[qi][1];
            if (a > b) {
                (a, b) = (b, a);
            }
            if (a == b || heights[a] < heights[b]) {
                res[qi] = b;
            } else {
                deferred[b].Add((heights[a], qi));
            }
        }

        int[] stack = new int[n];
        int size = 0;
        for (int i = n - 1; i >= 0; i--) {
            foreach (var (reqHeight, qi) in deferred[i]) {
                int lo = 0, hi = size - 1, ans = -1;
                while (lo <= hi) {
                    int mid = lo + (hi - lo) / 2;
                    if (heights[stack[mid]] > reqHeight) {
                        ans = stack[mid];
                        lo = mid + 1;
                    } else {
                        hi = mid - 1;
                    }
                }
                res[qi] = ans;
            }

            while (size > 0 && heights[stack[size - 1]] <= heights[i]) {
                size--;
            }
            stack[size++] = i;
        }

        return res;
    }
}
```

```go
func leftmostBuildingQueries(heights []int, queries [][]int) []int {
    n, q := len(heights), len(queries)
    res := make([]int, q)
    for i := range res {
        res[i] = -1
    }

    type query struct {
        reqHeight int
        idx       int
    }
    deferred := make([][]query, n)
    for qi, qr := range queries {
        a, b := qr[0], qr[1]
        if a > b {
            a, b = b, a
        }
        if a == b || heights[a] < heights[b] {
            res[qi] = b
        } else {
            deferred[b] = append(deferred[b], query{heights[a], qi})
        }
    }

    stack := make([]int, 0, n)
    for i := n - 1; i >= 0; i-- {
        for _, qr := range deferred[i] {
            lo, hi, ans := 0, len(stack)-1, -1
            for lo <= hi {
                mid := lo + (hi-lo)/2
                if heights[stack[mid]] > qr.reqHeight {
                    ans = stack[mid]
                    lo = mid + 1
                } else {
                    hi = mid - 1
                }
            }
            res[qr.idx] = ans
        }

        for len(stack) > 0 && heights[stack[len(stack)-1]] <= heights[i] {
            stack = stack[:len(stack)-1]
        }
        stack = append(stack, i)
    }

    return res
}
```

```kotlin
class Solution {
    fun leftmostBuildingQueries(heights: IntArray, queries: Array<IntArray>): IntArray {
        val n = heights.size
        val q = queries.size
        val res = IntArray(q) { -1 }
        val deferred = Array(n) { mutableListOf<IntArray>() }

        for (qi in queries.indices) {
            var a = queries[qi][0]
            var b = queries[qi][1]
            if (a > b) {
                val tmp = a
                a = b
                b = tmp
            }
            if (a == b || heights[a] < heights[b]) {
                res[qi] = b
            } else {
                deferred[b].add(intArrayOf(heights[a], qi))
            }
        }

        val stack = IntArray(n)
        var size = 0
        for (i in n - 1 downTo 0) {
            for (entry in deferred[i]) {
                val reqHeight = entry[0]
                val qi = entry[1]
                var lo = 0
                var hi = size - 1
                var ans = -1
                while (lo <= hi) {
                    val mid = lo + (hi - lo) / 2
                    if (heights[stack[mid]] > reqHeight) {
                        ans = stack[mid]
                        lo = mid + 1
                    } else {
                        hi = mid - 1
                    }
                }
                res[qi] = ans
            }

            while (size > 0 && heights[stack[size - 1]] <= heights[i]) {
                size--
            }
            stack[size++] = i
        }

        return res
    }
}
```

```swift
class Solution {
    func leftmostBuildingQueries(_ heights: [Int], _ queries: [[Int]]) -> [Int] {
        let n = heights.count
        let q = queries.count
        var res = Array(repeating: -1, count: q)
        var deferred = Array(repeating: [(Int, Int)](), count: n)

        for qi in 0..<q {
            var a = queries[qi][0]
            var b = queries[qi][1]
            if a > b { swap(&a, &b) }
            if a == b || heights[a] < heights[b] {
                res[qi] = b
            } else {
                deferred[b].append((heights[a], qi))
            }
        }

        var stack = [Int]()
        for i in stride(from: n - 1, through: 0, by: -1) {
            for (reqHeight, qi) in deferred[i] {
                var lo = 0
                var hi = stack.count - 1
                var ans = -1
                while lo <= hi {
                    let mid = lo + (hi - lo) / 2
                    if heights[stack[mid]] > reqHeight {
                        ans = stack[mid]
                        lo = mid + 1
                    } else {
                        hi = mid - 1
                    }
                }
                res[qi] = ans
            }

            while let last = stack.last, heights[last] <= heights[i] {
                stack.removeLast()
            }
            stack.append(i)
        }

        return res
    }
}
```

```rust
impl Solution {
    pub fn leftmost_building_queries(heights: Vec<i32>, queries: Vec<Vec<i32>>) -> Vec<i32> {
        let n = heights.len();
        let q = queries.len();
        let mut res = vec![-1; q];
        let mut deferred: Vec<Vec<(i32, usize)>> = vec![Vec::new(); n];

        for (qi, qr) in queries.iter().enumerate() {
            let (mut a, mut b) = (qr[0] as usize, qr[1] as usize);
            if a > b {
                std::mem::swap(&mut a, &mut b);
            }
            if a == b || heights[a] < heights[b] {
                res[qi] = b as i32;
            } else {
                deferred[b].push((heights[a], qi));
            }
        }

        let mut stack: Vec<usize> = Vec::with_capacity(n);
        for i in (0..n).rev() {
            for &(req_height, qi) in &deferred[i] {
                let (mut lo, mut hi) = (0usize, stack.len());
                while lo < hi {
                    let mid = lo + (hi - lo) / 2;
                    if heights[stack[mid]] > req_height {
                        lo = mid + 1;
                    } else {
                        hi = mid;
                    }
                }
                if lo > 0 {
                    res[qi] = stack[lo - 1] as i32;
                }
            }

            while let Some(&top) = stack.last() {
                if heights[top] <= heights[i] {
                    stack.pop();
                } else {
                    break;
                }
            }
            stack.push(i);
        }

        res
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[]} heights
     * @param {number[][]} queries
     * @return {number[]}
     */
    leftmostBuildingQueries(heights: number[], queries: number[][]): number[] {
        const n = heights.length;
        const q = queries.length;
        const res = new Array<number>(q).fill(-1);
        const deferred: [number, number][][] = Array.from({ length: n }, () => []);

        for (let qi = 0; qi < q; qi++) {
            let [a, b] = queries[qi];
            if (a > b) [a, b] = [b, a];
            if (a === b || heights[a] < heights[b]) {
                res[qi] = b;
            } else {
                deferred[b].push([heights[a], qi]);
            }
        }

        const stack: number[] = [];
        for (let i = n - 1; i >= 0; i--) {
            for (const [reqHeight, qi] of deferred[i]) {
                let lo = 0;
                let hi = stack.length - 1;
                let ans = -1;
                while (lo <= hi) {
                    const mid = (lo + hi) >> 1;
                    if (heights[stack[mid]] > reqHeight) {
                        ans = stack[mid];
                        lo = mid + 1;
                    } else {
                        hi = mid - 1;
                    }
                }
                res[qi] = ans;
            }

            while (stack.length > 0 && heights[stack[stack.length - 1]] <= heights[i]) {
                stack.pop();
            }
            stack.push(i);
        }

        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n + q \log n)$
- Space complexity: $O(n + q)$

> Where $n$ is the number of buildings and $q$ is the number of queries. Each building is pushed and popped from the stack once, and each deferred query performs one binary search of at most $O(\log n)$ steps.

---

## 3. Segment Tree (Online Queries)

### Intuition

Both offline approaches require seeing all queries upfront. If queries must be answered online one at a time, we can build a range-maximum segment tree over `heights`.

To find the leftmost index `j > b` with `heights[j] > heights[a]`, we descend the segment tree while pruning any subtree that ends at or before `b` or whose maximum height is at most `heights[a]`. Always exploring the left child before the right child guarantees that the first leaf we reach is the smallest valid building index, visiting at most $O(\log n)$ nodes per query.

### Algorithm

1. Build a max segment tree `tree` of size `4 * n` where each node stores the maximum height in its interval `[l, r]`.
2. Define `query(node, l, r, minIdx, target)`:
    - If `r < minIdx` or `tree[node] <= target`, return `-1`.
    - If `l == r`, return `l`.
    - Compute `mid = (l + r) / 2` and search the left child `query(2 * node, l, mid, minIdx, target)`.
    - If the left child returns a valid index (`!= -1`), return it immediately; otherwise return `query(2 * node + 1, mid + 1, r, minIdx, target)`.
3. For each query `(a, b)`:
    - Swap so `a <= b`.
    - If `a == b` or `heights[a] < heights[b]`, record `b`.
    - Otherwise, record `query(1, 0, n - 1, b + 1, heights[a])`.
4. Return the result array.

::tabs-start

```python
class Solution:
    def leftmostBuildingQueries(
        self, heights: List[int], queries: List[List[int]]
    ) -> List[int]:
        n = len(heights)
        tree = [0] * (4 * n)

        def build(node: int, l: int, r: int) -> None:
            if l == r:
                tree[node] = heights[l]
                return
            mid = (l + r) // 2
            build(2 * node, l, mid)
            build(2 * node + 1, mid + 1, r)
            tree[node] = max(tree[2 * node], tree[2 * node + 1])

        def query(node: int, l: int, r: int, min_idx: int, target: int) -> int:
            if r < min_idx or tree[node] <= target:
                return -1
            if l == r:
                return l
            mid = (l + r) // 2
            left_ans = query(2 * node, l, mid, min_idx, target)
            if left_ans != -1:
                return left_ans
            return query(2 * node + 1, mid + 1, r, min_idx, target)

        build(1, 0, n - 1)
        res = []
        for a, b in queries:
            if a > b:
                a, b = b, a
            if a == b or heights[a] < heights[b]:
                res.append(b)
            else:
                res.append(query(1, 0, n - 1, b + 1, heights[a]))
        return res
```

```java
class Solution {
    public int[] leftmostBuildingQueries(int[] heights, int[][] queries) {
        int n = heights.length;
        int[] tree = new int[4 * n];
        build(tree, heights, 1, 0, n - 1);

        int[] res = new int[queries.length];
        for (int qi = 0; qi < queries.length; qi++) {
            int a = queries[qi][0];
            int b = queries[qi][1];
            if (a > b) {
                int tmp = a;
                a = b;
                b = tmp;
            }
            if (a == b || heights[a] < heights[b]) {
                res[qi] = b;
            } else {
                res[qi] = query(tree, 1, 0, n - 1, b + 1, heights[a]);
            }
        }
        return res;
    }

    private void build(int[] tree, int[] heights, int node, int l, int r) {
        if (l == r) {
            tree[node] = heights[l];
            return;
        }
        int mid = l + (r - l) / 2;
        build(tree, heights, 2 * node, l, mid);
        build(tree, heights, 2 * node + 1, mid + 1, r);
        tree[node] = Math.max(tree[2 * node], tree[2 * node + 1]);
    }

    private int query(int[] tree, int node, int l, int r, int minIdx, int target) {
        if (r < minIdx || tree[node] <= target) {
            return -1;
        }
        if (l == r) {
            return l;
        }
        int mid = l + (r - l) / 2;
        int leftAns = query(tree, 2 * node, l, mid, minIdx, target);
        if (leftAns != -1) {
            return leftAns;
        }
        return query(tree, 2 * node + 1, mid + 1, r, minIdx, target);
    }
}
```

```cpp
class Solution {
public:
    vector<int> leftmostBuildingQueries(vector<int>& heights, vector<vector<int>>& queries) {
        int n = heights.size();
        vector<int> tree(4 * n);

        auto build = [&](auto&& self, int node, int l, int r) -> void {
            if (l == r) {
                tree[node] = heights[l];
                return;
            }
            int mid = l + (r - l) / 2;
            self(self, 2 * node, l, mid);
            self(self, 2 * node + 1, mid + 1, r);
            tree[node] = max(tree[2 * node], tree[2 * node + 1]);
        };

        auto query = [&](auto&& self, int node, int l, int r, int minIdx, int target) -> int {
            if (r < minIdx || tree[node] <= target) {
                return -1;
            }
            if (l == r) {
                return l;
            }
            int mid = l + (r - l) / 2;
            int leftAns = self(self, 2 * node, l, mid, minIdx, target);
            if (leftAns != -1) {
                return leftAns;
            }
            return self(self, 2 * node + 1, mid + 1, r, minIdx, target);
        };

        build(build, 1, 0, n - 1);
        vector<int> res(queries.size());
        for (int qi = 0; qi < (int)queries.size(); qi++) {
            int a = queries[qi][0];
            int b = queries[qi][1];
            if (a > b) {
                swap(a, b);
            }
            if (a == b || heights[a] < heights[b]) {
                res[qi] = b;
            } else {
                res[qi] = query(query, 1, 0, n - 1, b + 1, heights[a]);
            }
        }
        return res;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[]} heights
     * @param {number[][]} queries
     * @return {number[]}
     */
    leftmostBuildingQueries(heights, queries) {
        const n = heights.length;
        const tree = new Int32Array(4 * n);

        const build = (node, l, r) => {
            if (l === r) {
                tree[node] = heights[l];
                return;
            }
            const mid = (l + r) >> 1;
            build(2 * node, l, mid);
            build(2 * node + 1, mid + 1, r);
            tree[node] = Math.max(tree[2 * node], tree[2 * node + 1]);
        };

        const query = (node, l, r, minIdx, target) => {
            if (r < minIdx || tree[node] <= target) {
                return -1;
            }
            if (l === r) {
                return l;
            }
            const mid = (l + r) >> 1;
            const leftAns = query(2 * node, l, mid, minIdx, target);
            if (leftAns !== -1) {
                return leftAns;
            }
            return query(2 * node + 1, mid + 1, r, minIdx, target);
        };

        build(1, 0, n - 1);
        const res = new Array(queries.length);
        for (let qi = 0; qi < queries.length; qi++) {
            let [a, b] = queries[qi];
            if (a > b) [a, b] = [b, a];
            if (a === b || heights[a] < heights[b]) {
                res[qi] = b;
            } else {
                res[qi] = query(1, 0, n - 1, b + 1, heights[a]);
            }
        }
        return res;
    }
}
```

```csharp
public class Solution {
    public int[] LeftmostBuildingQueries(int[] heights, int[][] queries) {
        int n = heights.Length;
        int[] tree = new int[4 * n];
        Build(tree, heights, 1, 0, n - 1);

        int[] res = new int[queries.Length];
        for (int qi = 0; qi < queries.Length; qi++) {
            int a = queries[qi][0];
            int b = queries[qi][1];
            if (a > b) {
                (a, b) = (b, a);
            }
            if (a == b || heights[a] < heights[b]) {
                res[qi] = b;
            } else {
                res[qi] = Query(tree, 1, 0, n - 1, b + 1, heights[a]);
            }
        }
        return res;
    }

    private void Build(int[] tree, int[] heights, int node, int l, int r) {
        if (l == r) {
            tree[node] = heights[l];
            return;
        }
        int mid = l + (r - l) / 2;
        Build(tree, heights, 2 * node, l, mid);
        Build(tree, heights, 2 * node + 1, mid + 1, r);
        tree[node] = Math.Max(tree[2 * node], tree[2 * node + 1]);
    }

    private int Query(int[] tree, int node, int l, int r, int minIdx, int target) {
        if (r < minIdx || tree[node] <= target) {
            return -1;
        }
        if (l == r) {
            return l;
        }
        int mid = l + (r - l) / 2;
        int leftAns = Query(tree, 2 * node, l, mid, minIdx, target);
        if (leftAns != -1) {
            return leftAns;
        }
        return Query(tree, 2 * node + 1, mid + 1, r, minIdx, target);
    }
}
```

```go
func leftmostBuildingQueries(heights []int, queries [][]int) []int {
    n := len(heights)
    tree := make([]int, 4*n)

    var build func(node, l, r int)
    build = func(node, l, r int) {
        if l == r {
            tree[node] = heights[l]
            return
        }
        mid := l + (r-l)/2
        build(2*node, l, mid)
        build(2*node+1, mid+1, r)
        if tree[2*node] > tree[2*node+1] {
            tree[node] = tree[2*node]
        } else {
            tree[node] = tree[2*node+1]
        }
    }

    var query func(node, l, r, minIdx, target int) int
    query = func(node, l, r, minIdx, target int) int {
        if r < minIdx || tree[node] <= target {
            return -1
        }
        if l == r {
            return l
        }
        mid := l + (r-l)/2
        leftAns := query(2*node, l, mid, minIdx, target)
        if leftAns != -1 {
            return leftAns
        }
        return query(2*node+1, mid+1, r, minIdx, target)
    }

    build(1, 0, n-1)
    res := make([]int, len(queries))
    for qi, qr := range queries {
        a, b := qr[0], qr[1]
        if a > b {
            a, b = b, a
        }
        if a == b || heights[a] < heights[b] {
            res[qi] = b
        } else {
            res[qi] = query(1, 0, n-1, b+1, heights[a])
        }
    }
    return res
}
```

```kotlin
class Solution {
    fun leftmostBuildingQueries(heights: IntArray, queries: Array<IntArray>): IntArray {
        val n = heights.size
        val tree = IntArray(4 * n)

        fun build(node: Int, l: Int, r: Int) {
            if (l == r) {
                tree[node] = heights[l]
                return
            }
            val mid = l + (r - l) / 2
            build(2 * node, l, mid)
            build(2 * node + 1, mid + 1, r)
            tree[node] = maxOf(tree[2 * node], tree[2 * node + 1])
        }

        fun query(node: Int, l: Int, r: Int, minIdx: Int, target: Int): Int {
            if (r < minIdx || tree[node] <= target) return -1
            if (l == r) return l
            val mid = l + (r - l) / 2
            val leftAns = query(2 * node, l, mid, minIdx, target)
            if (leftAns != -1) return leftAns
            return query(2 * node + 1, mid + 1, r, minIdx, target)
        }

        build(1, 0, n - 1)
        val res = IntArray(queries.size)
        for (qi in queries.indices) {
            var a = queries[qi][0]
            var b = queries[qi][1]
            if (a > b) {
                val tmp = a
                a = b
                b = tmp
            }
            res[qi] = if (a == b || heights[a] < heights[b]) {
                b
            } else {
                query(1, 0, n - 1, b + 1, heights[a])
            }
        }
        return res
    }
}
```

```swift
class Solution {
    func leftmostBuildingQueries(_ heights: [Int], _ queries: [[Int]]) -> [Int] {
        let n = heights.count
        var tree = Array(repeating: 0, count: 4 * n)

        func build(_ node: Int, _ l: Int, _ r: Int) {
            if l == r {
                tree[node] = heights[l]
                return
            }
            let mid = l + (r - l) / 2
            build(2 * node, l, mid)
            build(2 * node + 1, mid + 1, r)
            tree[node] = max(tree[2 * node], tree[2 * node + 1])
        }

        func query(_ node: Int, _ l: Int, _ r: Int, _ minIdx: Int, _ target: Int) -> Int {
            if r < minIdx || tree[node] <= target {
                return -1
            }
            if l == r {
                return l
            }
            let mid = l + (r - l) / 2
            let leftAns = query(2 * node, l, mid, minIdx, target)
            if leftAns != -1 {
                return leftAns
            }
            return query(2 * node + 1, mid + 1, r, minIdx, target)
        }

        build(1, 0, n - 1)
        var res = Array(repeating: 0, count: queries.count)
        for qi in 0..<queries.count {
            var a = queries[qi][0]
            var b = queries[qi][1]
            if a > b { swap(&a, &b) }
            if a == b || heights[a] < heights[b] {
                res[qi] = b
            } else {
                res[qi] = query(1, 0, n - 1, b + 1, heights[a])
            }
        }
        return res
    }
}
```

```rust
impl Solution {
    pub fn leftmost_building_queries(heights: Vec<i32>, queries: Vec<Vec<i32>>) -> Vec<i32> {
        let n = heights.len();
        let mut tree = vec![0; 4 * n];

        fn build(tree: &mut [i32], heights: &[i32], node: usize, l: usize, r: usize) {
            if l == r {
                tree[node] = heights[l];
                return;
            }
            let mid = l + (r - l) / 2;
            build(tree, heights, 2 * node, l, mid);
            build(tree, heights, 2 * node + 1, mid + 1, r);
            tree[node] = tree[2 * node].max(tree[2 * node + 1]);
        }

        fn query(
            tree: &[i32],
            node: usize,
            l: usize,
            r: usize,
            min_idx: usize,
            target: i32,
        ) -> i32 {
            if r < min_idx || tree[node] <= target {
                return -1;
            }
            if l == r {
                return l as i32;
            }
            let mid = l + (r - l) / 2;
            let left_ans = query(tree, 2 * node, l, mid, min_idx, target);
            if left_ans != -1 {
                return left_ans;
            }
            query(tree, 2 * node + 1, mid + 1, r, min_idx, target)
        }

        build(&mut tree, &heights, 1, 0, n - 1);
        let mut res = Vec::with_capacity(queries.len());
        for qr in queries {
            let (mut a, mut b) = (qr[0] as usize, qr[1] as usize);
            if a > b {
                std::mem::swap(&mut a, &mut b);
            }
            if a == b || heights[a] < heights[b] {
                res.push(b as i32);
            } else {
                res.push(query(&tree, 1, 0, n - 1, b + 1, heights[a]));
            }
        }
        res
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[]} heights
     * @param {number[][]} queries
     * @return {number[]}
     */
    leftmostBuildingQueries(heights: number[], queries: number[][]): number[] {
        const n = heights.length;
        const tree = new Int32Array(4 * n);

        const build = (node: number, l: number, r: number): void => {
            if (l === r) {
                tree[node] = heights[l];
                return;
            }
            const mid = (l + r) >> 1;
            build(2 * node, l, mid);
            build(2 * node + 1, mid + 1, r);
            tree[node] = Math.max(tree[2 * node], tree[2 * node + 1]);
        };

        const query = (
            node: number,
            l: number,
            r: number,
            minIdx: number,
            target: number,
        ): number => {
            if (r < minIdx || tree[node] <= target) {
                return -1;
            }
            if (l === r) {
                return l;
            }
            const mid = (l + r) >> 1;
            const leftAns = query(2 * node, l, mid, minIdx, target);
            if (leftAns !== -1) {
                return leftAns;
            }
            return query(2 * node + 1, mid + 1, r, minIdx, target);
        };

        build(1, 0, n - 1);
        const res = new Array<number>(queries.length);
        for (let qi = 0; qi < queries.length; qi++) {
            let [a, b] = queries[qi];
            if (a > b) [a, b] = [b, a];
            if (a === b || heights[a] < heights[b]) {
                res[qi] = b;
            } else {
                res[qi] = query(1, 0, n - 1, b + 1, heights[a]);
            }
        }
        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n + q \log n)$
- Space complexity: $O(n)$

> Where $n$ is the number of buildings and $q$ is the number of queries. Building the segment tree takes $O(n)$ time and each query descends at most $O(\log n)$ nodes.

---

## Common Pitfalls

### Allowing Equal Heights for Movement

A person can move from building `i` to building `j > i` only when `heights[j] > heights[i]` strictly. When `a < b` and `heights[a] == heights[b]`, Alice cannot jump to `b`, so you must defer the query instead of returning `b`.

### Forgetting to Normalize Query Order

Queries can arrive with `a > b` (Bob starts to the left of Alice). Always swap so `a <= b` before checking `heights[a] < heights[b]` or bucketing at the rightmost starting index `b`.

### Pushing Queries into the Min-Heap Before Resolving Building `i`

In the offline min-heap sweep, queries bucketed at `b = i` require a meeting index strictly greater than `i`. Always resolve waiting heap queries against `heights[i]` first, and only afterward push `deferred[i]` into the heap.
