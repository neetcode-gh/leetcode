## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Intervals and Clamping** - Converting each lamp's `[position, range]` into a bounded street interval `[max(0, pos - rng), min(n - 1, pos + rng)]`
- **Prefix Sums and Difference Arrays (Line Sweep)** - Recording $O(1)$ range updates and recovering point values in a single pass
- **Sorting and Two Pointers** - Counting active overlapping intervals from sorted start and end positions
- **Heaps / Priority Queues** - Tracking active interval end points in a min-heap to discard expired intervals efficiently

---

## 1. Brute Force

### Intuition

Each lamp `[pos, rng]` illuminates every integer position from `max(0, pos - rng)` through `min(n - 1, pos + rng)` inclusive. The most direct approach is to maintain an array `bright` of length `n`, increment every covered position for each lamp, and then count how many positions satisfy `bright[i] >= requirement[i]`.

### Algorithm

1. Create an integer array `bright` of length `n` initialized to `0`.
2. For each `[pos, rng]` in `lights`:
   - Compute `left = max(0, pos - rng)` and `right = min(n - 1, pos + rng)`.
   - Increment `bright[i]` for every `i` from `left` to `right` inclusive.
3. Initialize `res = 0` and iterate `i` from `0` to `n - 1`:
   - If `bright[i] >= requirement[i]`, increment `res`.
4. Return `res`.

::tabs-start

```python
class Solution:
    def meetRequirement(self, n: int, lights: List[List[int]], requirement: List[int]) -> int:
        bright = [0] * n
        for pos, rng in lights:
            for i in range(max(0, pos - rng), min(n - 1, pos + rng) + 1):
                bright[i] += 1

        res = 0
        for i in range(n):
            if bright[i] >= requirement[i]:
                res += 1
        return res
```

```java
public class Solution {
    public int meetRequirement(int n, int[][] lights, int[] requirement) {
        int[] bright = new int[n];
        for (int[] light : lights) {
            int left = Math.max(0, light[0] - light[1]);
            int right = Math.min(n - 1, light[0] + light[1]);
            for (int i = left; i <= right; i++) {
                bright[i]++;
            }
        }

        int res = 0;
        for (int i = 0; i < n; i++) {
            if (bright[i] >= requirement[i]) {
                res++;
            }
        }
        return res;
    }
}
```

```cpp
class Solution {
public:
    int meetRequirement(int n, vector<vector<int>>& lights, vector<int>& requirement) {
        vector<int> bright(n, 0);
        for (auto& light : lights) {
            int left = max(0, light[0] - light[1]);
            int right = min(n - 1, light[0] + light[1]);
            for (int i = left; i <= right; i++) {
                bright[i]++;
            }
        }

        int res = 0;
        for (int i = 0; i < n; i++) {
            if (bright[i] >= requirement[i]) {
                res++;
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
     * @param {number[][]} lights
     * @param {number[]} requirement
     * @return {number}
     */
    meetRequirement(n, lights, requirement) {
        const bright = new Array(n).fill(0);
        for (const [pos, rng] of lights) {
            const left = Math.max(0, pos - rng);
            const right = Math.min(n - 1, pos + rng);
            for (let i = left; i <= right; i++) {
                bright[i]++;
            }
        }

        let res = 0;
        for (let i = 0; i < n; i++) {
            if (bright[i] >= requirement[i]) {
                res++;
            }
        }
        return res;
    }
}
```

```csharp
public class Solution {
    public int MeetRequirement(int n, int[][] lights, int[] requirement) {
        int[] bright = new int[n];
        foreach (int[] light in lights) {
            int left = Math.Max(0, light[0] - light[1]);
            int right = Math.Min(n - 1, light[0] + light[1]);
            for (int i = left; i <= right; i++) {
                bright[i]++;
            }
        }

        int res = 0;
        for (int i = 0; i < n; i++) {
            if (bright[i] >= requirement[i]) {
                res++;
            }
        }
        return res;
    }
}
```

```go
func meetRequirement(n int, lights [][]int, requirement []int) int {
    bright := make([]int, n)
    for _, light := range lights {
        left, right := light[0]-light[1], light[0]+light[1]
        if left < 0 {
            left = 0
        }
        if right > n-1 {
            right = n - 1
        }
        for i := left; i <= right; i++ {
            bright[i]++
        }
    }

    res := 0
    for i := 0; i < n; i++ {
        if bright[i] >= requirement[i] {
            res++
        }
    }
    return res
}
```

```kotlin
class Solution {
    fun meetRequirement(n: Int, lights: Array<IntArray>, requirement: IntArray): Int {
        val bright = IntArray(n)
        for (light in lights) {
            val left = maxOf(0, light[0] - light[1])
            val right = minOf(n - 1, light[0] + light[1])
            for (i in left..right) {
                bright[i]++
            }
        }

        var res = 0
        for (i in 0 until n) {
            if (bright[i] >= requirement[i]) {
                res++
            }
        }
        return res
    }
}
```

```swift
class Solution {
    func meetRequirement(_ n: Int, _ lights: [[Int]], _ requirement: [Int]) -> Int {
        var bright = [Int](repeating: 0, count: n)
        for light in lights {
            let left = max(0, light[0] - light[1])
            let right = min(n - 1, light[0] + light[1])
            for i in left...right {
                bright[i] += 1
            }
        }

        var res = 0
        for i in 0..<n {
            if bright[i] >= requirement[i] {
                res += 1
            }
        }
        return res
    }
}
```

```rust
impl Solution {
    pub fn meet_requirement(n: i32, lights: Vec<Vec<i32>>, requirement: Vec<i32>) -> i32 {
        let n = n as usize;
        let mut bright = vec![0; n];
        for light in &lights {
            let left = (light[0] - light[1]).max(0) as usize;
            let right = ((light[0] + light[1]) as usize).min(n - 1);
            for i in left..=right {
                bright[i] += 1;
            }
        }

        let mut res = 0;
        for i in 0..n {
            if bright[i] >= requirement[i] {
                res += 1;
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
     * @param {number[][]} lights
     * @param {number[]} requirement
     * @return {number}
     */
    meetRequirement(n: number, lights: number[][], requirement: number[]): number {
        const bright: number[] = new Array(n).fill(0);
        for (const [pos, rng] of lights) {
            const left = Math.max(0, pos - rng);
            const right = Math.min(n - 1, pos + rng);
            for (let i = left; i <= right; i++) {
                bright[i]++;
            }
        }

        let res = 0;
        for (let i = 0; i < n; i++) {
            if (bright[i] >= requirement[i]) {
                res++;
            }
        }
        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n * m)$
- Space complexity: $O(n)$

> Where $n$ is the length of the street and $m$ is the number of lights.

---

## 2. Min-Heap

### Intuition

Updating every position inside each lamp's interval takes $O(n \cdot m)$ time when ranges are large. Instead, treat each lamp as a clamped interval `[left, right]` and sweep position `i` from `0` to `n - 1`. By sorting intervals by start position and storing active intervals' right endpoints in a min-heap, we can add newly starting lamps and pop expired lamps (`end < i`) so that the heap size always equals the brightness at position `i`.

### Algorithm

1. Convert each lamp `[p, r]` into the clamped interval `(max(0, p - r), min(n - 1, p + r))` and sort the intervals by start position.
2. Initialize an empty `minHeap`, result counter `res = 0`, and interval pointer `j = 0`.
3. For each position `i` from `0` to `n - 1`:
   - While `j < len(intervals)` and `intervals[j][0] <= i`, push `intervals[j][1]` into `minHeap` and increment `j`.
   - While `minHeap` is non-empty and its minimum element is `< i`, pop it from `minHeap`.
   - If the size of `minHeap` is at least `requirement[i]`, increment `res`.
4. Return `res`.

::tabs-start

```python
class Solution:
    def meetRequirement(self, n: int, lights: List[List[int]], requirement: List[int]) -> int:
        intervals = sorted((max(0, p - r), min(n - 1, p + r)) for p, r in lights)
        minHeap = []
        res = j = 0
        for i in range(n):
            while j < len(intervals) and intervals[j][0] <= i:
                heapq.heappush(minHeap, intervals[j][1])
                j += 1
            while minHeap and minHeap[0] < i:
                heapq.heappop(minHeap)
            if len(minHeap) >= requirement[i]:
                res += 1
        return res
```

```java
public class Solution {
    public int meetRequirement(int n, int[][] lights, int[] requirement) {
        int m = lights.length;
        int[][] intervals = new int[m][];
        for (int k = 0; k < m; k++) {
            intervals[k] = new int[] {
                Math.max(0, lights[k][0] - lights[k][1]),
                Math.min(n - 1, lights[k][0] + lights[k][1])
            };
        }
        Arrays.sort(intervals, (a, b) -> a[0] - b[0]);

        PriorityQueue<Integer> minHeap = new PriorityQueue<>();
        int res = 0, j = 0;
        for (int i = 0; i < n; i++) {
            while (j < m && intervals[j][0] <= i) {
                minHeap.offer(intervals[j][1]);
                j++;
            }
            while (!minHeap.isEmpty() && minHeap.peek() < i) {
                minHeap.poll();
            }
            if (minHeap.size() >= requirement[i]) {
                res++;
            }
        }
        return res;
    }
}
```

```cpp
class Solution {
public:
    int meetRequirement(int n, vector<vector<int>>& lights, vector<int>& requirement) {
        vector<pair<int, int>> intervals;
        for (auto& light : lights) {
            intervals.push_back({max(0, light[0] - light[1]), min(n - 1, light[0] + light[1])});
        }
        sort(intervals.begin(), intervals.end());

        priority_queue<int, vector<int>, greater<int>> minHeap;
        int res = 0, j = 0, m = intervals.size();
        for (int i = 0; i < n; i++) {
            while (j < m && intervals[j].first <= i) {
                minHeap.push(intervals[j].second);
                j++;
            }
            while (!minHeap.empty() && minHeap.top() < i) {
                minHeap.pop();
            }
            if ((int) minHeap.size() >= requirement[i]) {
                res++;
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
     * @param {number[][]} lights
     * @param {number[]} requirement
     * @return {number}
     */
    meetRequirement(n, lights, requirement) {
        const intervals = lights.map(([pos, rng]) => [
            Math.max(0, pos - rng),
            Math.min(n - 1, pos + rng),
        ]);
        intervals.sort((a, b) => a[0] - b[0]);

        const minHeap = new MinPriorityQueue();
        let res = 0;
        let j = 0;
        for (let i = 0; i < n; i++) {
            while (j < intervals.length && intervals[j][0] <= i) {
                minHeap.enqueue(intervals[j][1]);
                j++;
            }
            while (!minHeap.isEmpty() && minHeap.front() < i) {
                minHeap.dequeue();
            }
            if (minHeap.size() >= requirement[i]) {
                res++;
            }
        }
        return res;
    }
}
```

```csharp
public class Solution {
    public int MeetRequirement(int n, int[][] lights, int[] requirement) {
        int m = lights.Length;
        int[][] intervals = new int[m][];
        for (int k = 0; k < m; k++) {
            intervals[k] = new int[] {
                Math.Max(0, lights[k][0] - lights[k][1]),
                Math.Min(n - 1, lights[k][0] + lights[k][1])
            };
        }
        Array.Sort(intervals, (a, b) => a[0].CompareTo(b[0]));

        var minHeap = new PriorityQueue<int, int>();
        int res = 0, j = 0;
        for (int i = 0; i < n; i++) {
            while (j < m && intervals[j][0] <= i) {
                minHeap.Enqueue(intervals[j][1], intervals[j][1]);
                j++;
            }
            while (minHeap.Count > 0 && minHeap.Peek() < i) {
                minHeap.Dequeue();
            }
            if (minHeap.Count >= requirement[i]) {
                res++;
            }
        }
        return res;
    }
}
```

```go
func meetRequirement(n int, lights [][]int, requirement []int) int {
    intervals := make([][2]int, len(lights))
    for k, light := range lights {
        left, right := light[0]-light[1], light[0]+light[1]
        if left < 0 {
            left = 0
        }
        if right > n-1 {
            right = n - 1
        }
        intervals[k] = [2]int{left, right}
    }
    sort.Slice(intervals, func(a, b int) bool {
        return intervals[a][0] < intervals[b][0]
    })

    h := &MinHeap{}
    res, j := 0, 0
    for i := 0; i < n; i++ {
        for j < len(intervals) && intervals[j][0] <= i {
            heap.Push(h, intervals[j][1])
            j++
        }
        for h.Len() > 0 && (*h)[0] < i {
            heap.Pop(h)
        }
        if h.Len() >= requirement[i] {
            res++
        }
    }
    return res
}

type MinHeap []int

func (h MinHeap) Len() int           { return len(h) }
func (h MinHeap) Less(i, j int) bool { return h[i] < h[j] }
func (h MinHeap) Swap(i, j int)      { h[i], h[j] = h[j], h[i] }
func (h *MinHeap) Push(x any)        { *h = append(*h, x.(int)) }
func (h *MinHeap) Pop() any {
    old := *h
    n := len(old)
    x := old[n-1]
    *h = old[0 : n-1]
    return x
}
```

```kotlin
class Solution {
    fun meetRequirement(n: Int, lights: Array<IntArray>, requirement: IntArray): Int {
        val intervals = lights.map {
            intArrayOf(maxOf(0, it[0] - it[1]), minOf(n - 1, it[0] + it[1]))
        }.sortedBy { it[0] }

        val minHeap = PriorityQueue<Int>()
        var res = 0
        var j = 0
        for (i in 0 until n) {
            while (j < intervals.size && intervals[j][0] <= i) {
                minHeap.offer(intervals[j][1])
                j++
            }
            while (minHeap.isNotEmpty() && minHeap.peek() < i) {
                minHeap.poll()
            }
            if (minHeap.size >= requirement[i]) {
                res++
            }
        }
        return res
    }
}
```

```swift
class Solution {
    func meetRequirement(_ n: Int, _ lights: [[Int]], _ requirement: [Int]) -> Int {
        let intervals = lights.map { (max(0, $0[0] - $0[1]), min(n - 1, $0[0] + $0[1])) }
            .sorted { $0.0 < $1.0 }

        var minHeap = Heap<Int>(comparator: { $0 < $1 })
        var res = 0
        var j = 0
        for i in 0..<n {
            while j < intervals.count && intervals[j].0 <= i {
                minHeap.insert(intervals[j].1)
                j += 1
            }
            while let top = minHeap.peek(), top < i {
                minHeap.remove()
            }
            if minHeap.count >= requirement[i] {
                res += 1
            }
        }
        return res
    }
}

struct Heap<T> {
    var elements: [T] = []
    let comparator: (T, T) -> Bool

    init(comparator: @escaping (T, T) -> Bool) {
        self.comparator = comparator
    }

    var count: Int { elements.count }

    func peek() -> T? { elements.first }

    mutating func insert(_ value: T) {
        elements.append(value)
        siftUp(from: elements.count - 1)
    }

    @discardableResult
    mutating func remove() -> T? {
        guard !elements.isEmpty else { return nil }
        elements.swapAt(0, elements.count - 1)
        let removed = elements.removeLast()
        if !elements.isEmpty { siftDown(from: 0) }
        return removed
    }

    private mutating func siftUp(from index: Int) {
        var child = index
        var parent = (child - 1) / 2
        while child > 0 && comparator(elements[child], elements[parent]) {
            elements.swapAt(child, parent)
            child = parent
            parent = (child - 1) / 2
        }
    }

    private mutating func siftDown(from index: Int) {
        var parent = index
        while true {
            let left = 2 * parent + 1
            let right = 2 * parent + 2
            var candidate = parent
            if left < elements.count && comparator(elements[left], elements[candidate]) {
                candidate = left
            }
            if right < elements.count && comparator(elements[right], elements[candidate]) {
                candidate = right
            }
            if candidate == parent { return }
            elements.swapAt(parent, candidate)
            parent = candidate
        }
    }
}
```

```rust
use std::cmp::Reverse;
use std::collections::BinaryHeap;

impl Solution {
    pub fn meet_requirement(n: i32, lights: Vec<Vec<i32>>, requirement: Vec<i32>) -> i32 {
        let mut intervals: Vec<(i32, i32)> = lights
            .iter()
            .map(|light| ((light[0] - light[1]).max(0), (light[0] + light[1]).min(n - 1)))
            .collect();
        intervals.sort();

        let mut min_heap = BinaryHeap::new();
        let mut res = 0;
        let mut j = 0;
        for i in 0..n {
            while j < intervals.len() && intervals[j].0 <= i {
                min_heap.push(Reverse(intervals[j].1));
                j += 1;
            }
            while let Some(&Reverse(end)) = min_heap.peek() {
                if end < i {
                    min_heap.pop();
                } else {
                    break;
                }
            }
            if min_heap.len() as i32 >= requirement[i as usize] {
                res += 1;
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
     * @param {number[][]} lights
     * @param {number[]} requirement
     * @return {number}
     */
    meetRequirement(n: number, lights: number[][], requirement: number[]): number {
        const intervals = lights.map(([pos, rng]) => [
            Math.max(0, pos - rng),
            Math.min(n - 1, pos + rng),
        ]);
        intervals.sort((a, b) => a[0] - b[0]);

        const minHeap = new MinPriorityQueue();
        let res = 0;
        let j = 0;
        for (let i = 0; i < n; i++) {
            while (j < intervals.length && intervals[j][0] <= i) {
                minHeap.enqueue(intervals[j][1]);
                j++;
            }
            while (!minHeap.isEmpty() && (minHeap.front() as number) < i) {
                minHeap.dequeue();
            }
            if (minHeap.size() >= requirement[i]) {
                res++;
            }
        }
        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n + m \log m)$
- Space complexity: $O(m)$

> Where $n$ is the length of the street and $m$ is the number of lights.

---

## 3. Sorting + Two Pointers

### Intuition

We do not even need to keep a lamp's start and end paired together to know how many lamps cover position `i`. The brightness at `i` is simply the number of lamps whose clamped start is `<= i` minus the number of lamps whose clamped end is `< i`. Sorting the start endpoints and end endpoints separately lets us maintain both counts with two monotonically advancing pointers.

### Algorithm

1. Build `starts` containing `max(0, p - r)` and `ends` containing `min(n - 1, p + r)` for every lamp, then sort both arrays.
2. Initialize `res = 0`, start pointer `s = 0`, and end pointer `e = 0`.
3. For each position `i` from `0` to `n - 1`:
   - Advance `s` while `s < m` and `starts[s] <= i`.
   - Advance `e` while `e < m` and `ends[e] < i`.
   - If `s - e >= requirement[i]`, increment `res`.
4. Return `res`.

::tabs-start

```python
class Solution:
    def meetRequirement(self, n: int, lights: List[List[int]], requirement: List[int]) -> int:
        starts = sorted(max(0, p - r) for p, r in lights)
        ends = sorted(min(n - 1, p + r) for p, r in lights)
        m = len(lights)
        res = s = e = 0
        for i in range(n):
            while s < m and starts[s] <= i:
                s += 1
            while e < m and ends[e] < i:
                e += 1
            if s - e >= requirement[i]:
                res += 1
        return res
```

```java
public class Solution {
    public int meetRequirement(int n, int[][] lights, int[] requirement) {
        int m = lights.length;
        int[] starts = new int[m];
        int[] ends = new int[m];
        for (int k = 0; k < m; k++) {
            starts[k] = Math.max(0, lights[k][0] - lights[k][1]);
            ends[k] = Math.min(n - 1, lights[k][0] + lights[k][1]);
        }
        Arrays.sort(starts);
        Arrays.sort(ends);

        int res = 0, s = 0, e = 0;
        for (int i = 0; i < n; i++) {
            while (s < m && starts[s] <= i) {
                s++;
            }
            while (e < m && ends[e] < i) {
                e++;
            }
            if (s - e >= requirement[i]) {
                res++;
            }
        }
        return res;
    }
}
```

```cpp
class Solution {
public:
    int meetRequirement(int n, vector<vector<int>>& lights, vector<int>& requirement) {
        int m = lights.size();
        vector<int> starts(m), ends(m);
        for (int k = 0; k < m; k++) {
            starts[k] = max(0, lights[k][0] - lights[k][1]);
            ends[k] = min(n - 1, lights[k][0] + lights[k][1]);
        }
        sort(starts.begin(), starts.end());
        sort(ends.begin(), ends.end());

        int res = 0, s = 0, e = 0;
        for (int i = 0; i < n; i++) {
            while (s < m && starts[s] <= i) {
                s++;
            }
            while (e < m && ends[e] < i) {
                e++;
            }
            if (s - e >= requirement[i]) {
                res++;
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
     * @param {number[][]} lights
     * @param {number[]} requirement
     * @return {number}
     */
    meetRequirement(n, lights, requirement) {
        const m = lights.length;
        const starts = lights.map(([pos, rng]) => Math.max(0, pos - rng));
        const ends = lights.map(([pos, rng]) => Math.min(n - 1, pos + rng));
        starts.sort((a, b) => a - b);
        ends.sort((a, b) => a - b);

        let res = 0;
        let s = 0;
        let e = 0;
        for (let i = 0; i < n; i++) {
            while (s < m && starts[s] <= i) {
                s++;
            }
            while (e < m && ends[e] < i) {
                e++;
            }
            if (s - e >= requirement[i]) {
                res++;
            }
        }
        return res;
    }
}
```

```csharp
public class Solution {
    public int MeetRequirement(int n, int[][] lights, int[] requirement) {
        int m = lights.Length;
        int[] starts = new int[m];
        int[] ends = new int[m];
        for (int k = 0; k < m; k++) {
            starts[k] = Math.Max(0, lights[k][0] - lights[k][1]);
            ends[k] = Math.Min(n - 1, lights[k][0] + lights[k][1]);
        }
        Array.Sort(starts);
        Array.Sort(ends);

        int res = 0, s = 0, e = 0;
        for (int i = 0; i < n; i++) {
            while (s < m && starts[s] <= i) {
                s++;
            }
            while (e < m && ends[e] < i) {
                e++;
            }
            if (s - e >= requirement[i]) {
                res++;
            }
        }
        return res;
    }
}
```

```go
func meetRequirement(n int, lights [][]int, requirement []int) int {
    m := len(lights)
    starts := make([]int, m)
    ends := make([]int, m)
    for k, light := range lights {
        starts[k] = light[0] - light[1]
        if starts[k] < 0 {
            starts[k] = 0
        }
        ends[k] = light[0] + light[1]
        if ends[k] > n-1 {
            ends[k] = n - 1
        }
    }
    sort.Ints(starts)
    sort.Ints(ends)

    res, s, e := 0, 0, 0
    for i := 0; i < n; i++ {
        for s < m && starts[s] <= i {
            s++
        }
        for e < m && ends[e] < i {
            e++
        }
        if s-e >= requirement[i] {
            res++
        }
    }
    return res
}
```

```kotlin
class Solution {
    fun meetRequirement(n: Int, lights: Array<IntArray>, requirement: IntArray): Int {
        val m = lights.size
        val starts = IntArray(m) { maxOf(0, lights[it][0] - lights[it][1]) }
        val ends = IntArray(m) { minOf(n - 1, lights[it][0] + lights[it][1]) }
        starts.sort()
        ends.sort()

        var res = 0
        var s = 0
        var e = 0
        for (i in 0 until n) {
            while (s < m && starts[s] <= i) {
                s++
            }
            while (e < m && ends[e] < i) {
                e++
            }
            if (s - e >= requirement[i]) {
                res++
            }
        }
        return res
    }
}
```

```swift
class Solution {
    func meetRequirement(_ n: Int, _ lights: [[Int]], _ requirement: [Int]) -> Int {
        let m = lights.count
        let starts = lights.map { max(0, $0[0] - $0[1]) }.sorted()
        let ends = lights.map { min(n - 1, $0[0] + $0[1]) }.sorted()

        var res = 0
        var s = 0
        var e = 0
        for i in 0..<n {
            while s < m && starts[s] <= i {
                s += 1
            }
            while e < m && ends[e] < i {
                e += 1
            }
            if s - e >= requirement[i] {
                res += 1
            }
        }
        return res
    }
}
```

```rust
impl Solution {
    pub fn meet_requirement(n: i32, lights: Vec<Vec<i32>>, requirement: Vec<i32>) -> i32 {
        let m = lights.len();
        let mut starts: Vec<i32> = lights.iter().map(|l| (l[0] - l[1]).max(0)).collect();
        let mut ends: Vec<i32> = lights.iter().map(|l| (l[0] + l[1]).min(n - 1)).collect();
        starts.sort();
        ends.sort();

        let mut res = 0;
        let (mut s, mut e) = (0, 0);
        for i in 0..n {
            while s < m && starts[s] <= i {
                s += 1;
            }
            while e < m && ends[e] < i {
                e += 1;
            }
            if (s - e) as i32 >= requirement[i as usize] {
                res += 1;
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
     * @param {number[][]} lights
     * @param {number[]} requirement
     * @return {number}
     */
    meetRequirement(n: number, lights: number[][], requirement: number[]): number {
        const m = lights.length;
        const starts = lights.map(([pos, rng]) => Math.max(0, pos - rng));
        const ends = lights.map(([pos, rng]) => Math.min(n - 1, pos + rng));
        starts.sort((a, b) => a - b);
        ends.sort((a, b) => a - b);

        let res = 0;
        let s = 0;
        let e = 0;
        for (let i = 0; i < n; i++) {
            while (s < m && starts[s] <= i) {
                s++;
            }
            while (e < m && ends[e] < i) {
                e++;
            }
            if (s - e >= requirement[i]) {
                res++;
            }
        }
        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n + m \log m)$
- Space complexity: $O(m)$

> Where $n$ is the length of the street and $m$ is the number of lights.

---

## 4. Line Sweep

### Intuition

Since all street positions are integers in `[0, n - 1]`, we can avoid sorting altogether by using a difference array `diff` of length `n + 1`. Adding `+1` at `left` marks where a lamp's brightness begins, and adding `-1` at `right + 1` cancels that lamp's contribution immediately after its last illuminated position. Taking the running prefix sum of `diff` from `0` to `n - 1` reconstructs the exact brightness at every position in linear time.

### Algorithm

1. Initialize a difference array `diff` of length `n + 1` filled with zeros.
2. For each `[pos, rng]` in `lights`:
   - Increment `diff[max(0, pos - rng)]` by `1`.
   - Decrement `diff[min(n - 1, pos + rng) + 1]` by `1`.
3. Initialize `res = 0` and running brightness `bright = 0`.
4. For each position `i` from `0` to `n - 1`:
   - Add `diff[i]` to `bright`.
   - If `bright >= requirement[i]`, increment `res`.
5. Return `res`.

::tabs-start

```python
class Solution:
    def meetRequirement(self, n: int, lights: List[List[int]], requirement: List[int]) -> int:
        diff = [0] * (n + 1)
        for pos, rng in lights:
            diff[max(0, pos - rng)] += 1
            diff[min(n - 1, pos + rng) + 1] -= 1

        res = bright = 0
        for i in range(n):
            bright += diff[i]
            if bright >= requirement[i]:
                res += 1
        return res
```

```java
public class Solution {
    public int meetRequirement(int n, int[][] lights, int[] requirement) {
        int[] diff = new int[n + 1];
        for (int[] light : lights) {
            diff[Math.max(0, light[0] - light[1])]++;
            diff[Math.min(n - 1, light[0] + light[1]) + 1]--;
        }

        int res = 0, bright = 0;
        for (int i = 0; i < n; i++) {
            bright += diff[i];
            if (bright >= requirement[i]) {
                res++;
            }
        }
        return res;
    }
}
```

```cpp
class Solution {
public:
    int meetRequirement(int n, vector<vector<int>>& lights, vector<int>& requirement) {
        vector<int> diff(n + 1, 0);
        for (auto& light : lights) {
            diff[max(0, light[0] - light[1])]++;
            diff[min(n - 1, light[0] + light[1]) + 1]--;
        }

        int res = 0, bright = 0;
        for (int i = 0; i < n; i++) {
            bright += diff[i];
            if (bright >= requirement[i]) {
                res++;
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
     * @param {number[][]} lights
     * @param {number[]} requirement
     * @return {number}
     */
    meetRequirement(n, lights, requirement) {
        const diff = new Array(n + 1).fill(0);
        for (const [pos, rng] of lights) {
            diff[Math.max(0, pos - rng)]++;
            diff[Math.min(n - 1, pos + rng) + 1]--;
        }

        let res = 0;
        let bright = 0;
        for (let i = 0; i < n; i++) {
            bright += diff[i];
            if (bright >= requirement[i]) {
                res++;
            }
        }
        return res;
    }
}
```

```csharp
public class Solution {
    public int MeetRequirement(int n, int[][] lights, int[] requirement) {
        int[] diff = new int[n + 1];
        foreach (int[] light in lights) {
            diff[Math.Max(0, light[0] - light[1])]++;
            diff[Math.Min(n - 1, light[0] + light[1]) + 1]--;
        }

        int res = 0, bright = 0;
        for (int i = 0; i < n; i++) {
            bright += diff[i];
            if (bright >= requirement[i]) {
                res++;
            }
        }
        return res;
    }
}
```

```go
func meetRequirement(n int, lights [][]int, requirement []int) int {
    diff := make([]int, n+1)
    for _, light := range lights {
        left, right := light[0]-light[1], light[0]+light[1]
        if left < 0 {
            left = 0
        }
        if right > n-1 {
            right = n - 1
        }
        diff[left]++
        diff[right+1]--
    }

    res, bright := 0, 0
    for i := 0; i < n; i++ {
        bright += diff[i]
        if bright >= requirement[i] {
            res++
        }
    }
    return res
}
```

```kotlin
class Solution {
    fun meetRequirement(n: Int, lights: Array<IntArray>, requirement: IntArray): Int {
        val diff = IntArray(n + 1)
        for (light in lights) {
            diff[maxOf(0, light[0] - light[1])]++
            diff[minOf(n - 1, light[0] + light[1]) + 1]--
        }

        var res = 0
        var bright = 0
        for (i in 0 until n) {
            bright += diff[i]
            if (bright >= requirement[i]) {
                res++
            }
        }
        return res
    }
}
```

```swift
class Solution {
    func meetRequirement(_ n: Int, _ lights: [[Int]], _ requirement: [Int]) -> Int {
        var diff = [Int](repeating: 0, count: n + 1)
        for light in lights {
            diff[max(0, light[0] - light[1])] += 1
            diff[min(n - 1, light[0] + light[1]) + 1] -= 1
        }

        var res = 0
        var bright = 0
        for i in 0..<n {
            bright += diff[i]
            if bright >= requirement[i] {
                res += 1
            }
        }
        return res
    }
}
```

```rust
impl Solution {
    pub fn meet_requirement(n: i32, lights: Vec<Vec<i32>>, requirement: Vec<i32>) -> i32 {
        let mut diff = vec![0; n as usize + 1];
        for light in &lights {
            diff[(light[0] - light[1]).max(0) as usize] += 1;
            diff[(light[0] + light[1]).min(n - 1) as usize + 1] -= 1;
        }

        let mut res = 0;
        let mut bright = 0;
        for i in 0..n as usize {
            bright += diff[i];
            if bright >= requirement[i] {
                res += 1;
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
     * @param {number[][]} lights
     * @param {number[]} requirement
     * @return {number}
     */
    meetRequirement(n: number, lights: number[][], requirement: number[]): number {
        const diff: number[] = new Array(n + 1).fill(0);
        for (const [pos, rng] of lights) {
            diff[Math.max(0, pos - rng)]++;
            diff[Math.min(n - 1, pos + rng) + 1]--;
        }

        let res = 0;
        let bright = 0;
        for (let i = 0; i < n; i++) {
            bright += diff[i];
            if (bright >= requirement[i]) {
                res++;
            }
        }
        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n + m)$
- Space complexity: $O(n)$

> Where $n$ is the length of the street and $m$ is the number of lights.

---

## Common Pitfalls

### Forgetting to Clamp Lamp Ranges to `[0, n - 1]`

A lamp's `radius` can be as large as $10^5$ regardless of `n`, so `pos - rng` can be negative and `pos + rng` can exceed `n - 1`. Failing to clamp both endpoints causes out-of-bounds array accesses.

### Off-by-One Error on the Difference Array End Index

Because each lamp covers its right endpoint `right` inclusively, its contribution ends at `right + 1`, not `right`. Allocate `diff` with size `n + 1` and decrement `diff[right + 1]`; decrementing `diff[right]` undercounts position `right`, while sizing `diff` to `n` crashes when `right == n - 1`.

### Expiring Active Lamps Too Early

In the min-heap and two-pointer approaches, a lamp with `end == i` still illuminates position `i`. Expire intervals only when `end < i` (never `end <= i`), otherwise positions at the right edge of a lamp's range lose brightness.
