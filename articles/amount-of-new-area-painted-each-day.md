## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Intervals & Line Sweep** - Sweeping across coordinates while maintaining active intervals
- **Heap / Priority Queue** - Efficiently retrieving the earliest active day covering a coordinate
- **Segment Tree** - Performing range updates and tracking covered subranges in logarithmic time
- **Union-Find (Disjoint Set Union)** - Using path compression to skip over already-painted contiguous blocks

---

## 1. Line Sweep + Min-Heap

### Intuition

A unit segment `[x, x + 1)` on the number line is painted at most once, and specifically on the **earliest day `i`** whose interval covers `x` (that is, `start <= x < end`).

Instead of processing one day at a time, we can flip the perspective and sweep across each integer coordinate `x` from `0` to `maxEnd - 1`. At coordinate `x`, we add all days that start at `x` into a min-heap (ordered by day index), lazily discard any days at the top of the heap that have already ended (`paint[day][1] <= x`), and credit the unit segment `[x, x + 1)` to the smallest remaining day in the heap.

### Algorithm

1. Find `maxEnd`, the maximum ending coordinate across all intervals in `paint`.
2. Group each day index `i` into a bucket `starts[paint[i][0]]`.
3. Initialize `res` of length `n` with zeros and an empty min-heap `minHeap`.
4. Sweep `x` from `0` to `maxEnd - 1`:
    - Push every day index in `starts[x]` into `minHeap`.
    - While `minHeap` is non-empty and `paint[minHeap.top()][1] <= x`, pop the expired day.
    - If `minHeap` is non-empty, increment `res[minHeap.top()]` by `1`.
5. Return `res`.

::tabs-start

```python
class Solution:
    def amountPainted(self, paint: List[List[int]]) -> List[int]:
        maxEnd = max(end for _, end in paint)
        starts = [[] for _ in range(maxEnd)]
        for day, (start, _) in enumerate(paint):
            starts[start].append(day)

        res = [0] * len(paint)
        minHeap = []
        for x in range(maxEnd):
            for day in starts[x]:
                heapq.heappush(minHeap, day)
            while minHeap and paint[minHeap[0]][1] <= x:
                heapq.heappop(minHeap)
            if minHeap:
                res[minHeap[0]] += 1

        return res
```

```java
class Solution {
    public int[] amountPainted(int[][] paint) {
        int n = paint.length;
        int maxEnd = 0;
        for (int[] p : paint) {
            maxEnd = Math.max(maxEnd, p[1]);
        }

        List<Integer>[] starts = new ArrayList[maxEnd];
        for (int i = 0; i < n; i++) {
            int start = paint[i][0];
            if (starts[start] == null) {
                starts[start] = new ArrayList<>();
            }
            starts[start].add(i);
        }

        int[] res = new int[n];
        PriorityQueue<Integer> minHeap = new PriorityQueue<>();
        for (int x = 0; x < maxEnd; x++) {
            if (starts[x] != null) {
                for (int day : starts[x]) {
                    minHeap.offer(day);
                }
            }
            while (!minHeap.isEmpty() && paint[minHeap.peek()][1] <= x) {
                minHeap.poll();
            }
            if (!minHeap.isEmpty()) {
                res[minHeap.peek()]++;
            }
        }

        return res;
    }
}
```

```cpp
class Solution {
public:
    vector<int> amountPainted(vector<vector<int>>& paint) {
        int n = paint.size();
        int maxEnd = 0;
        for (const auto& p : paint) {
            maxEnd = max(maxEnd, p[1]);
        }

        vector<vector<int>> starts(maxEnd);
        for (int i = 0; i < n; i++) {
            starts[paint[i][0]].push_back(i);
        }

        vector<int> res(n, 0);
        priority_queue<int, vector<int>, greater<int>> minHeap;
        for (int x = 0; x < maxEnd; x++) {
            for (int day : starts[x]) {
                minHeap.push(day);
            }
            while (!minHeap.empty() && paint[minHeap.top()][1] <= x) {
                minHeap.pop();
            }
            if (!minHeap.empty()) {
                res[minHeap.top()]++;
            }
        }

        return res;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[][]} paint
     * @return {number[]}
     */
    amountPainted(paint) {
        const n = paint.length;
        let maxEnd = 0;
        for (const [, end] of paint) {
            if (end > maxEnd) maxEnd = end;
        }

        const starts = Array.from({ length: maxEnd }, () => []);
        for (let i = 0; i < n; i++) {
            starts[paint[i][0]].push(i);
        }

        const res = new Array(n).fill(0);
        const minHeap = new MinPriorityQueue();
        for (let x = 0; x < maxEnd; x++) {
            for (const day of starts[x]) {
                minHeap.enqueue(day);
            }
            while (!minHeap.isEmpty() && paint[minHeap.front()][1] <= x) {
                minHeap.dequeue();
            }
            if (!minHeap.isEmpty()) {
                res[minHeap.front()]++;
            }
        }

        return res;
    }
}
```

```csharp
public class Solution {
    public int[] AmountPainted(int[][] paint) {
        int n = paint.Length;
        int maxEnd = 0;
        foreach (int[] p in paint) {
            if (p[1] > maxEnd) maxEnd = p[1];
        }

        List<int>[] starts = new List<int>[maxEnd];
        for (int i = 0; i < n; i++) {
            int start = paint[i][0];
            if (starts[start] == null) {
                starts[start] = new List<int>();
            }
            starts[start].Add(i);
        }

        int[] res = new int[n];
        PriorityQueue<int, int> minHeap = new PriorityQueue<int, int>();
        for (int x = 0; x < maxEnd; x++) {
            if (starts[x] != null) {
                foreach (int day in starts[x]) {
                    minHeap.Enqueue(day, day);
                }
            }
            while (minHeap.Count > 0 && paint[minHeap.Peek()][1] <= x) {
                minHeap.Dequeue();
            }
            if (minHeap.Count > 0) {
                res[minHeap.Peek()]++;
            }
        }

        return res;
    }
}
```

```go
type dayMinHeap []int

func (h dayMinHeap) Len() int           { return len(h) }
func (h dayMinHeap) Less(i, j int) bool { return h[i] < h[j] }
func (h dayMinHeap) Swap(i, j int)      { h[i], h[j] = h[j], h[i] }
func (h *dayMinHeap) Push(x interface{}) {
    *h = append(*h, x.(int))
}
func (h *dayMinHeap) Pop() interface{} {
    old := *h
    n := len(old)
    item := old[n-1]
    *h = old[:n-1]
    return item
}

func amountPainted(paint [][]int) []int {
    n := len(paint)
    maxEnd := 0
    for _, p := range paint {
        if p[1] > maxEnd {
            maxEnd = p[1]
        }
    }

    starts := make([][]int, maxEnd)
    for i, p := range paint {
        starts[p[0]] = append(starts[p[0]], i)
    }

    res := make([]int, n)
    h := &dayMinHeap{}
    for x := 0; x < maxEnd; x++ {
        for _, day := range starts[x] {
            heap.Push(h, day)
        }
        for h.Len() > 0 && paint[(*h)[0]][1] <= x {
            heap.Pop(h)
        }
        if h.Len() > 0 {
            res[(*h)[0]]++
        }
    }

    return res
}
```

```kotlin
class Solution {
    fun amountPainted(paint: Array<IntArray>): IntArray {
        val n = paint.size
        var maxEnd = 0
        for (p in paint) {
            if (p[1] > maxEnd) maxEnd = p[1]
        }

        val starts = Array<MutableList<Int>?>(maxEnd) { null }
        for (i in 0 until n) {
            val start = paint[i][0]
            if (starts[start] == null) {
                starts[start] = mutableListOf()
            }
            starts[start]!!.add(i)
        }

        val res = IntArray(n)
        val minHeap = PriorityQueue<Int>()
        for (x in 0 until maxEnd) {
            starts[x]?.let { list ->
                for (day in list) {
                    minHeap.offer(day)
                }
            }
            while (minHeap.isNotEmpty() && paint[minHeap.peek()][1] <= x) {
                minHeap.poll()
            }
            if (minHeap.isNotEmpty()) {
                res[minHeap.peek()]++
            }
        }

        return res
    }
}
```

```swift
class Solution {
    func amountPainted(_ paint: [[Int]]) -> [Int] {
        let n = paint.count
        var maxEnd = 0
        for p in paint {
            if p[1] > maxEnd { maxEnd = p[1] }
        }

        var starts = Array(repeating: [Int](), count: maxEnd)
        for i in 0..<n {
            starts[paint[i][0]].append(i)
        }

        var heap: [Int] = []
        func push(_ val: Int) {
            heap.append(val)
            var i = heap.count - 1
            while i > 0 {
                let p = (i - 1) / 2
                if heap[i] < heap[p] {
                    heap.swapAt(i, p)
                    i = p
                } else {
                    break
                }
            }
        }

        func pop() {
            let last = heap.removeLast()
            if !heap.isEmpty {
                heap[0] = last
                var i = 0
                let count = heap.count
                while true {
                    let l = 2 * i + 1
                    let r = 2 * i + 2
                    var smallest = i
                    if l < count && heap[l] < heap[smallest] { smallest = l }
                    if r < count && heap[r] < heap[smallest] { smallest = r }
                    if smallest == i { break }
                    heap.swapAt(i, smallest)
                    i = smallest
                }
            }
        }

        var res = Array(repeating: 0, count: n)
        for x in 0..<maxEnd {
            for day in starts[x] {
                push(day)
            }
            while !heap.isEmpty && paint[heap[0]][1] <= x {
                pop()
            }
            if !heap.isEmpty {
                res[heap[0]] += 1
            }
        }

        return res
    }
}
```

```rust
use std::cmp::Reverse;
use std::collections::BinaryHeap;

impl Solution {
    pub fn amount_painted(paint: Vec<Vec<i32>>) -> Vec<i32> {
        let n = paint.len();
        let max_end = paint.iter().map(|p| p[1] as usize).max().unwrap_or(0);

        let mut starts = vec![Vec::new(); max_end];
        for (day, p) in paint.iter().enumerate() {
            starts[p[0] as usize].push(day);
        }

        let mut res = vec![0; n];
        let mut min_heap: BinaryHeap<Reverse<usize>> = BinaryHeap::new();
        for x in 0..max_end {
            for &day in &starts[x] {
                min_heap.push(Reverse(day));
            }
            while let Some(&Reverse(day)) = min_heap.peek() {
                if (paint[day][1] as usize) <= x {
                    min_heap.pop();
                } else {
                    break;
                }
            }
            if let Some(&Reverse(day)) = min_heap.peek() {
                res[day] += 1;
            }
        }

        res
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[][]} paint
     * @return {number[]}
     */
    amountPainted(paint: number[][]): number[] {
        const n = paint.length;
        let maxEnd = 0;
        for (const [, end] of paint) {
            if (end > maxEnd) maxEnd = end;
        }

        const starts: number[][] = Array.from({ length: maxEnd }, () => []);
        for (let i = 0; i < n; i++) {
            starts[paint[i][0]].push(i);
        }

        const res = new Array<number>(n).fill(0);
        const minHeap = new MinPriorityQueue();
        for (let x = 0; x < maxEnd; x++) {
            for (const day of starts[x]) {
                minHeap.enqueue(day);
            }
            while (!minHeap.isEmpty() && paint[minHeap.front()][1] <= x) {
                minHeap.dequeue();
            }
            if (!minHeap.isEmpty()) {
                res[minHeap.front()]++;
            }
        }

        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(M + n \log n)$
- Space complexity: $O(M + n)$

> Where $n$ is the number of days (`paint.length`) and $M$ is the maximum ending coordinate (`max(end)`).

---

## 2. Segment Tree

### Intuition

We can process the painting operations online (one day at a time) using a segment tree over the unit segments `[0, maxEnd - 1]`. Each node stores `tree[node]`, the total number of already-painted unit segments inside its range `[l, r]`.

Because painted segments are never unpainted, a node is completely painted as soon as `tree[node] == r - l + 1`. Whenever an update encounters a fully painted node, it returns `0` immediately without descending further. Whenever the update range completely covers a partially painted node `[l, r]`, all remaining unpainted units `(r - l + 1) - tree[node]` become painted at once, and we set `tree[node] = r - l + 1` without needing to push updates down to its children (since no future call will ever descend past a full node).

### Algorithm

1. Find `maxEnd`, the maximum ending coordinate in `paint`.
2. Allocate a segment tree array `tree` of size `4 * maxEnd` initialized to `0`.
3. Define `update(node, l, r, ql, qr)` to paint `[ql, qr]` and return the newly painted length:
    - If `tree[node] == r - l + 1`, return `0`.
    - If `ql <= l` and `r <= qr`:
        - Compute `added = (r - l + 1) - tree[node]`.
        - Set `tree[node] = r - l + 1` and return `added`.
    - Split at `mid = l + (r - l) // 2`, recurse on whichever child overlaps `[ql, qr]`, add the returned `added` to `tree[node]`, and return `added`.
4. For each day `i` with interval `[start, end]`, set `res[i] = update(1, 0, maxEnd - 1, start, end - 1)`.
5. Return `res`.

::tabs-start

```python
class Solution:
    def amountPainted(self, paint: List[List[int]]) -> List[int]:
        maxEnd = max(end for _, end in paint)
        tree = [0] * (4 * maxEnd)

        def update(node: int, l: int, r: int, ql: int, qr: int) -> int:
            if tree[node] == r - l + 1:
                return 0
            if ql <= l and r <= qr:
                added = (r - l + 1) - tree[node]
                tree[node] = r - l + 1
                return added

            mid = (l + r) // 2
            added = 0
            if ql <= mid:
                added += update(2 * node, l, mid, ql, qr)
            if qr > mid:
                added += update(2 * node + 1, mid + 1, r, ql, qr)
            tree[node] += added
            return added

        return [update(1, 0, maxEnd - 1, start, end - 1) for start, end in paint]
```

```java
class Solution {
    private int update(int[] tree, int node, int l, int r, int ql, int qr) {
        if (tree[node] == r - l + 1) {
            return 0;
        }
        if (ql <= l && r <= qr) {
            int added = (r - l + 1) - tree[node];
            tree[node] = r - l + 1;
            return added;
        }

        int mid = l + (r - l) / 2;
        int added = 0;
        if (ql <= mid) {
            added += update(tree, 2 * node, l, mid, ql, qr);
        }
        if (qr > mid) {
            added += update(tree, 2 * node + 1, mid + 1, r, ql, qr);
        }
        tree[node] += added;
        return added;
    }

    public int[] amountPainted(int[][] paint) {
        int n = paint.length;
        int maxEnd = 0;
        for (int[] p : paint) {
            maxEnd = Math.max(maxEnd, p[1]);
        }

        int[] tree = new int[4 * maxEnd];
        int[] res = new int[n];
        for (int i = 0; i < n; i++) {
            res[i] = update(tree, 1, 0, maxEnd - 1, paint[i][0], paint[i][1] - 1);
        }
        return res;
    }
}
```

```cpp
class Solution {
private:
    int update(vector<int>& tree, int node, int l, int r, int ql, int qr) {
        if (tree[node] == r - l + 1) {
            return 0;
        }
        if (ql <= l && r <= qr) {
            int added = (r - l + 1) - tree[node];
            tree[node] = r - l + 1;
            return added;
        }

        int mid = l + (r - l) / 2;
        int added = 0;
        if (ql <= mid) {
            added += update(tree, 2 * node, l, mid, ql, qr);
        }
        if (qr > mid) {
            added += update(tree, 2 * node + 1, mid + 1, r, ql, qr);
        }
        tree[node] += added;
        return added;
    }

public:
    vector<int> amountPainted(vector<vector<int>>& paint) {
        int n = paint.size();
        int maxEnd = 0;
        for (const auto& p : paint) {
            maxEnd = max(maxEnd, p[1]);
        }

        vector<int> tree(4 * maxEnd, 0);
        vector<int> res(n);
        for (int i = 0; i < n; i++) {
            res[i] = update(tree, 1, 0, maxEnd - 1, paint[i][0], paint[i][1] - 1);
        }
        return res;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[][]} paint
     * @return {number[]}
     */
    amountPainted(paint) {
        let maxEnd = 0;
        for (const [, end] of paint) {
            if (end > maxEnd) maxEnd = end;
        }

        const tree = new Int32Array(4 * maxEnd);
        const update = (node, l, r, ql, qr) => {
            if (tree[node] === r - l + 1) {
                return 0;
            }
            if (ql <= l && r <= qr) {
                const added = r - l + 1 - tree[node];
                tree[node] = r - l + 1;
                return added;
            }

            const mid = (l + r) >> 1;
            let added = 0;
            if (ql <= mid) {
                added += update(node * 2, l, mid, ql, qr);
            }
            if (qr > mid) {
                added += update(node * 2 + 1, mid + 1, r, ql, qr);
            }
            tree[node] += added;
            return added;
        };

        const res = new Array(paint.length);
        for (let i = 0; i < paint.length; i++) {
            res[i] = update(1, 0, maxEnd - 1, paint[i][0], paint[i][1] - 1);
        }
        return res;
    }
}
```

```csharp
public class Solution {
    public int[] AmountPainted(int[][] paint) {
        int n = paint.Length;
        int maxEnd = 0;
        foreach (int[] p in paint) {
            if (p[1] > maxEnd) maxEnd = p[1];
        }

        int[] tree = new int[4 * maxEnd];
        int Update(int node, int l, int r, int ql, int qr) {
            if (tree[node] == r - l + 1) {
                return 0;
            }
            if (ql <= l && r <= qr) {
                int newlyPainted = (r - l + 1) - tree[node];
                tree[node] = r - l + 1;
                return newlyPainted;
            }

            int mid = l + (r - l) / 2;
            int added = 0;
            if (ql <= mid) {
                added += Update(2 * node, l, mid, ql, qr);
            }
            if (qr > mid) {
                added += Update(2 * node + 1, mid + 1, r, ql, qr);
            }
            tree[node] += added;
            return added;
        }

        int[] res = new int[n];
        for (int i = 0; i < n; i++) {
            res[i] = Update(1, 0, maxEnd - 1, paint[i][0], paint[i][1] - 1);
        }
        return res;
    }
}
```

```go
func amountPainted(paint [][]int) []int {
    maxEnd := 0
    for _, p := range paint {
        if p[1] > maxEnd {
            maxEnd = p[1]
        }
    }

    tree := make([]int, 4*maxEnd)
    var update func(node, l, r, ql, qr int) int
    update = func(node, l, r, ql, qr int) int {
        if tree[node] == r-l+1 {
            return 0
        }
        if ql <= l && r <= qr {
            added := (r - l + 1) - tree[node]
            tree[node] = r - l + 1
            return added
        }

        mid := l + (r-l)/2
        added := 0
        if ql <= mid {
            added += update(2*node, l, mid, ql, qr)
        }
        if qr > mid {
            added += update(2*node+1, mid+1, r, ql, qr)
        }
        tree[node] += added
        return added
    }

    res := make([]int, len(paint))
    for i, p := range paint {
        res[i] = update(1, 0, maxEnd-1, p[0], p[1]-1)
    }
    return res
}
```

```kotlin
class Solution {
    fun amountPainted(paint: Array<IntArray>): IntArray {
        var maxEnd = 0
        for (p in paint) {
            if (p[1] > maxEnd) maxEnd = p[1]
        }

        val tree = IntArray(4 * maxEnd)
        fun update(node: Int, l: Int, r: Int, ql: Int, qr: Int): Int {
            if (tree[node] == r - l + 1) {
                return 0
            }
            if (ql <= l && r <= qr) {
                val added = (r - l + 1) - tree[node]
                tree[node] = r - l + 1
                return added
            }

            val mid = l + (r - l) / 2
            var added = 0
            if (ql <= mid) {
                added += update(2 * node, l, mid, ql, qr)
            }
            if (qr > mid) {
                added += update(2 * node + 1, mid + 1, r, ql, qr)
            }
            tree[node] += added
            return added
        }

        val res = IntArray(paint.size)
        for (i in paint.indices) {
            res[i] = update(1, 0, maxEnd - 1, paint[i][0], paint[i][1] - 1)
        }
        return res
    }
}
```

```swift
class Solution {
    func amountPainted(_ paint: [[Int]]) -> [Int] {
        var maxEnd = 0
        for p in paint {
            if p[1] > maxEnd { maxEnd = p[1] }
        }

        var tree = Array(repeating: 0, count: 4 * maxEnd)
        func update(_ node: Int, _ l: Int, _ r: Int, _ ql: Int, _ qr: Int) -> Int {
            if tree[node] == r - l + 1 {
                return 0
            }
            if ql <= l && r <= qr {
                let added = (r - l + 1) - tree[node]
                tree[node] = r - l + 1
                return added
            }

            let mid = l + (r - l) / 2
            var added = 0
            if ql <= mid {
                added += update(2 * node, l, mid, ql, qr)
            }
            if qr > mid {
                added += update(2 * node + 1, mid + 1, r, ql, qr)
            }
            tree[node] += added
            return added
        }

        var res = Array(repeating: 0, count: paint.count)
        for i in 0..<paint.count {
            res[i] = update(1, 0, maxEnd - 1, paint[i][0], paint[i][1] - 1)
        }
        return res
    }
}
```

```rust
impl Solution {
    pub fn amount_painted(paint: Vec<Vec<i32>>) -> Vec<i32> {
        let max_end = paint.iter().map(|p| p[1] as usize).max().unwrap_or(0);
        let mut tree = vec![0i32; 4 * max_end];

        fn update(tree: &mut [i32], node: usize, l: usize, r: usize, ql: usize, qr: usize) -> i32 {
            let len = (r - l + 1) as i32;
            if tree[node] == len {
                return 0;
            }
            if ql <= l && r <= qr {
                let added = len - tree[node];
                tree[node] = len;
                return added;
            }

            let mid = l + (r - l) / 2;
            let mut added = 0;
            if ql <= mid {
                added += update(tree, 2 * node, l, mid, ql, qr);
            }
            if qr > mid {
                added += update(tree, 2 * node + 1, mid + 1, r, ql, qr);
            }
            tree[node] += added;
            added
        }

        paint
            .iter()
            .map(|p| update(&mut tree, 1, 0, max_end - 1, p[0] as usize, (p[1] - 1) as usize))
            .collect()
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[][]} paint
     * @return {number[]}
     */
    amountPainted(paint: number[][]): number[] {
        let maxEnd = 0;
        for (const [, end] of paint) {
            if (end > maxEnd) maxEnd = end;
        }

        const tree = new Int32Array(4 * maxEnd);
        const update = (
            node: number,
            l: number,
            r: number,
            ql: number,
            qr: number,
        ): number => {
            if (tree[node] === r - l + 1) {
                return 0;
            }
            if (ql <= l && r <= qr) {
                const added = r - l + 1 - tree[node];
                tree[node] = r - l + 1;
                return added;
            }

            const mid = (l + r) >> 1;
            let added = 0;
            if (ql <= mid) {
                added += update(node * 2, l, mid, ql, qr);
            }
            if (qr > mid) {
                added += update(node * 2 + 1, mid + 1, r, ql, qr);
            }
            tree[node] += added;
            return added;
        };

        const res: number[] = new Array(paint.length);
        for (let i = 0; i < paint.length; i++) {
            res[i] = update(1, 0, maxEnd - 1, paint[i][0], paint[i][1] - 1);
        }
        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(M + n \log M)$
- Space complexity: $O(M)$

> Where $n$ is the number of days (`paint.length`) and $M$ is the maximum ending coordinate (`max(end)`).

---

## 3. Union-Find (Path Compression)

### Intuition

Notice that once a unit segment `[x, x + 1)` is painted, we never want to visit `x` again on any later day; instead, we want to jump directly to the next unpainted coordinate to the right of `x`.

We can represent this "next unpainted coordinate" pointer using a Disjoint Set Union (Union-Find) array `parent` of size `maxEnd + 1`, initialized with `parent[x] = x`. On day `i` for interval `[start, end]`, we call `find(start)` to jump straight to the first unpainted unit `x >= start`. While `x < end`, we count `x` as newly painted, link `parent[x] = find(x + 1)`, and advance `x` to `parent[x]`. With path compression, future visits leap over entire painted blocks in near-constant time, and each coordinate `0..maxEnd - 1` is painted at most once.

### Algorithm

1. Find `maxEnd`, the maximum ending coordinate across all intervals in `paint`.
2. Initialize `parent[x] = x` for every `x` from `0` through `maxEnd`.
3. Define `find(x)` with path halving: while `parent[x] != x`, set `parent[x] = parent[parent[x]]` and `x = parent[x]`, then return `x`.
4. For each interval `[start, end]` in `paint`:
    - Set `x = find(start)` and `count = 0`.
    - While `x < end`:
        - Increment `count`.
        - Set `parent[x] = find(x + 1)` and `x = parent[x]`.
    - Record `count` in `res`.
5. Return `res`.

::tabs-start

```python
class Solution:
    def amountPainted(self, paint: List[List[int]]) -> List[int]:
        maxEnd = max(end for _, end in paint)
        parent = list(range(maxEnd + 1))

        def find(x: int) -> int:
            while parent[x] != x:
                parent[x] = parent[parent[x]]
                x = parent[x]
            return x

        res = []
        for start, end in paint:
            x = find(start)
            count = 0
            while x < end:
                count += 1
                parent[x] = find(x + 1)
                x = parent[x]
            res.append(count)

        return res
```

```java
class Solution {
    private int find(int[] parent, int x) {
        while (parent[x] != x) {
            parent[x] = parent[parent[x]];
            x = parent[x];
        }
        return x;
    }

    public int[] amountPainted(int[][] paint) {
        int maxEnd = 0;
        for (int[] p : paint) {
            maxEnd = Math.max(maxEnd, p[1]);
        }

        int[] parent = new int[maxEnd + 1];
        for (int i = 0; i <= maxEnd; i++) {
            parent[i] = i;
        }

        int[] res = new int[paint.length];
        for (int i = 0; i < paint.length; i++) {
            int x = find(parent, paint[i][0]);
            while (x < paint[i][1]) {
                res[i]++;
                parent[x] = find(parent, x + 1);
                x = parent[x];
            }
        }

        return res;
    }
}
```

```cpp
class Solution {
public:
    vector<int> amountPainted(vector<vector<int>>& paint) {
        int maxEnd = 0;
        for (const auto& p : paint) {
            maxEnd = max(maxEnd, p[1]);
        }

        vector<int> parent(maxEnd + 1);
        iota(parent.begin(), parent.end(), 0);

        auto find = [&](int x) {
            while (parent[x] != x) {
                parent[x] = parent[parent[x]];
                x = parent[x];
            }
            return x;
        };

        vector<int> res;
        res.reserve(paint.size());
        for (const auto& p : paint) {
            int x = find(p[0]);
            int count = 0;
            while (x < p[1]) {
                count++;
                parent[x] = find(x + 1);
                x = parent[x];
            }
            res.push_back(count);
        }

        return res;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[][]} paint
     * @return {number[]}
     */
    amountPainted(paint) {
        let maxEnd = 0;
        for (const [, end] of paint) {
            if (end > maxEnd) maxEnd = end;
        }

        const parent = new Int32Array(maxEnd + 1);
        for (let i = 0; i <= maxEnd; i++) {
            parent[i] = i;
        }

        const find = (x) => {
            while (parent[x] !== x) {
                parent[x] = parent[parent[x]];
                x = parent[x];
            }
            return x;
        };

        const res = new Array(paint.length);
        for (let i = 0; i < paint.length; i++) {
            let x = find(paint[i][0]);
            let count = 0;
            while (x < paint[i][1]) {
                count++;
                parent[x] = find(x + 1);
                x = parent[x];
            }
            res[i] = count;
        }

        return res;
    }
}
```

```csharp
public class Solution {
    public int[] AmountPainted(int[][] paint) {
        int maxEnd = 0;
        foreach (int[] p in paint) {
            if (p[1] > maxEnd) maxEnd = p[1];
        }

        int[] parent = new int[maxEnd + 1];
        for (int i = 0; i <= maxEnd; i++) {
            parent[i] = i;
        }

        int Find(int x) {
            while (parent[x] != x) {
                parent[x] = parent[parent[x]];
                x = parent[x];
            }
            return x;
        }

        int[] res = new int[paint.Length];
        for (int i = 0; i < paint.Length; i++) {
            int x = Find(paint[i][0]);
            while (x < paint[i][1]) {
                res[i]++;
                parent[x] = Find(x + 1);
                x = parent[x];
            }
        }

        return res;
    }
}
```

```go
func amountPainted(paint [][]int) []int {
    maxEnd := 0
    for _, p := range paint {
        if p[1] > maxEnd {
            maxEnd = p[1]
        }
    }

    parent := make([]int, maxEnd+1)
    for i := range parent {
        parent[i] = i
    }

    find := func(x int) int {
        for parent[x] != x {
            parent[x] = parent[parent[x]]
            x = parent[x]
        }
        return x
    }

    res := make([]int, len(paint))
    for i, p := range paint {
        x := find(p[0])
        for x < p[1] {
            res[i]++
            parent[x] = find(x + 1)
            x = parent[x]
        }
    }

    return res
}
```

```kotlin
class Solution {
    fun amountPainted(paint: Array<IntArray>): IntArray {
        var maxEnd = 0
        for (p in paint) {
            if (p[1] > maxEnd) maxEnd = p[1]
        }

        val parent = IntArray(maxEnd + 1) { it }
        fun find(value: Int): Int {
            var x = value
            while (parent[x] != x) {
                parent[x] = parent[parent[x]]
                x = parent[x]
            }
            return x
        }

        val res = IntArray(paint.size)
        for (i in paint.indices) {
            var x = find(paint[i][0])
            while (x < paint[i][1]) {
                res[i]++
                parent[x] = find(x + 1)
                x = parent[x]
            }
        }

        return res
    }
}
```

```swift
class Solution {
    func amountPainted(_ paint: [[Int]]) -> [Int] {
        var maxEnd = 0
        for p in paint {
            if p[1] > maxEnd { maxEnd = p[1] }
        }

        var parent = Array(0...maxEnd)
        func find(_ value: Int) -> Int {
            var x = value
            while parent[x] != x {
                parent[x] = parent[parent[x]]
                x = parent[x]
            }
            return x
        }

        var res = Array(repeating: 0, count: paint.count)
        for i in 0..<paint.count {
            var x = find(paint[i][0])
            while x < paint[i][1] {
                res[i] += 1
                parent[x] = find(x + 1)
                x = parent[x]
            }
        }

        return res
    }
}
```

```rust
impl Solution {
    pub fn amount_painted(paint: Vec<Vec<i32>>) -> Vec<i32> {
        let max_end = paint.iter().map(|p| p[1] as usize).max().unwrap_or(0);
        let mut parent: Vec<usize> = (0..=max_end).collect();

        fn find(parent: &mut [usize], mut x: usize) -> usize {
            while parent[x] != x {
                parent[x] = parent[parent[x]];
                x = parent[x];
            }
            x
        }

        let mut res = Vec::with_capacity(paint.len());
        for p in paint {
            let mut x = find(&mut parent, p[0] as usize);
            let end = p[1] as usize;
            let mut count = 0;
            while x < end {
                count += 1;
                let next = find(&mut parent, x + 1);
                parent[x] = next;
                x = next;
            }
            res.push(count);
        }

        res
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[][]} paint
     * @return {number[]}
     */
    amountPainted(paint: number[][]): number[] {
        let maxEnd = 0;
        for (const [, end] of paint) {
            if (end > maxEnd) maxEnd = end;
        }

        const parent = new Int32Array(maxEnd + 1);
        for (let i = 0; i <= maxEnd; i++) {
            parent[i] = i;
        }

        const find = (x: number): number => {
            while (parent[x] !== x) {
                parent[x] = parent[parent[x]];
                x = parent[x];
            }
            return x;
        };

        const res: number[] = new Array(paint.length);
        for (let i = 0; i < paint.length; i++) {
            let x = find(paint[i][0]);
            let count = 0;
            while (x < paint[i][1]) {
                count++;
                parent[x] = find(x + 1);
                x = parent[x];
            }
            res[i] = count;
        }

        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O((n + M) \log M)$
- Space complexity: $O(M)$

> Where $n$ is the number of days (`paint.length`) and $M$ is the maximum ending coordinate (`max(end)`). With path compression, the runtime is nearly $O(n + M)$ in practice.

---

## Common Pitfalls

### Treating Intervals as Closed Instead of Half-Open

Each interval `[start, end]` represents a continuous length of `end - start`, corresponding to the discrete unit segments `start, start + 1, ..., end - 1`. Including `end` as a painted unit (e.g. looping `x <= end` or updating `[start, end]` in a segment tree) double-counts touching endpoints like `[0, 3]` and `[3, 6]`.

### Out-of-Bounds `parent` Array in Union-Find

When painting the final unit segment `[maxEnd - 1, maxEnd)`, linking `parent[maxEnd - 1] = find(maxEnd)` accesses index `maxEnd`. Allocating `parent` with length `maxEnd` instead of `maxEnd + 1` causes an index-out-of-bounds error.

### Linear Scanning Without Skipping Painted Regions

Simply maintaining a boolean `painted` array and iterating `for x in range(start, end)` on every day takes $O(n \cdot M)$ time in the worst case (up to $5 \times 10^9$ iterations when $n = 10^5$ and $M = 5 \times 10^4$), which exceeds the time limit. Path compression, a segment tree, or a line sweep avoids repeatedly scanning already-painted intervals.
