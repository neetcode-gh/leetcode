## 1. Brute Force

::tabs-start

```python
class Solution:
    def brightestPosition(self, lights: List[List[int]]) -> int:
        res, maxBright = 0, 0
        for pos, rng in lights:
            p = pos - rng
            bright = 0
            for pos2, rng2 in lights:
                if pos2 - rng2 <= p <= pos2 + rng2:
                    bright += 1
            if bright > maxBright or (bright == maxBright and p < res):
                res, maxBright = p, bright
        return res
```

```java
public class Solution {
    public int brightestPosition(int[][] lights) {
        int res = 0, maxBright = 0;
        for (int[] light : lights) {
            int p = light[0] - light[1];
            int bright = 0;
            for (int[] other : lights) {
                if (other[0] - other[1] <= p && p <= other[0] + other[1]) {
                    bright++;
                }
            }
            if (bright > maxBright || (bright == maxBright && p < res)) {
                res = p;
                maxBright = bright;
            }
        }
        return res;
    }
}
```

```cpp
class Solution {
public:
    int brightestPosition(vector<vector<int>>& lights) {
        int res = 0, maxBright = 0;
        for (auto& light : lights) {
            int p = light[0] - light[1];
            int bright = 0;
            for (auto& other : lights) {
                if (other[0] - other[1] <= p && p <= other[0] + other[1]) {
                    bright++;
                }
            }
            if (bright > maxBright || (bright == maxBright && p < res)) {
                res = p;
                maxBright = bright;
            }
        }
        return res;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[][]} lights
     * @return {number}
     */
    brightestPosition(lights) {
        let res = 0, maxBright = 0;
        for (const [pos, rng] of lights) {
            const p = pos - rng;
            let bright = 0;
            for (const [pos2, rng2] of lights) {
                if (pos2 - rng2 <= p && p <= pos2 + rng2) {
                    bright++;
                }
            }
            if (bright > maxBright || (bright === maxBright && p < res)) {
                res = p;
                maxBright = bright;
            }
        }
        return res;
    }
}
```

```csharp
public class Solution {
    public int BrightestPosition(int[][] lights) {
        int res = 0, maxBright = 0;
        foreach (var light in lights) {
            int p = light[0] - light[1];
            int bright = 0;
            foreach (var other in lights) {
                if (other[0] - other[1] <= p && p <= other[0] + other[1]) {
                    bright++;
                }
            }
            if (bright > maxBright || (bright == maxBright && p < res)) {
                res = p;
                maxBright = bright;
            }
        }
        return res;
    }
}
```

```go
func brightestPosition(lights [][]int) int {
    res, maxBright := 0, 0
    for _, light := range lights {
        p := light[0] - light[1]
        bright := 0
        for _, other := range lights {
            if other[0]-other[1] <= p && p <= other[0]+other[1] {
                bright++
            }
        }
        if bright > maxBright || (bright == maxBright && p < res) {
            res, maxBright = p, bright
        }
    }
    return res
}
```

```kotlin
class Solution {
    fun brightestPosition(lights: Array<IntArray>): Int {
        var res = 0
        var maxBright = 0
        for (light in lights) {
            val p = light[0] - light[1]
            var bright = 0
            for (other in lights) {
                if (other[0] - other[1] <= p && p <= other[0] + other[1]) {
                    bright++
                }
            }
            if (bright > maxBright || (bright == maxBright && p < res)) {
                res = p
                maxBright = bright
            }
        }
        return res
    }
}
```

```swift
class Solution {
    func brightestPosition(_ lights: [[Int]]) -> Int {
        var res = 0, maxBright = 0
        for light in lights {
            let p = light[0] - light[1]
            var bright = 0
            for other in lights {
                if other[0] - other[1] <= p && p <= other[0] + other[1] {
                    bright += 1
                }
            }
            if bright > maxBright || (bright == maxBright && p < res) {
                res = p
                maxBright = bright
            }
        }
        return res
    }
}
```

```rust
impl Solution {
    pub fn brightest_position(lights: Vec<Vec<i32>>) -> i32 {
        let (mut res, mut max_bright) = (0, 0);
        for light in &lights {
            let p = light[0] - light[1];
            let mut bright = 0;
            for other in &lights {
                if other[0] - other[1] <= p && p <= other[0] + other[1] {
                    bright += 1;
                }
            }
            if bright > max_bright || (bright == max_bright && p < res) {
                res = p;
                max_bright = bright;
            }
        }
        res
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[][]} lights
     * @return {number}
     */
    brightestPosition(lights: number[][]): number {
        let res = 0,
            maxBright = 0;
        for (const [pos, rng] of lights) {
            const p = pos - rng;
            let bright = 0;
            for (const [pos2, rng2] of lights) {
                if (pos2 - rng2 <= p && p <= pos2 + rng2) {
                    bright++;
                }
            }
            if (bright > maxBright || (bright === maxBright && p < res)) {
                res = p;
                maxBright = bright;
            }
        }
        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n ^ 2)$
- Space complexity: $O(1)$

---

## 2. Min-Heap

::tabs-start

```python
class Solution:
    def brightestPosition(self, lights: List[List[int]]) -> int:
        intervals = sorted((pos - rng, pos + rng) for pos, rng in lights)
        minHeap = []
        res, maxBright = 0, 0
        for left, right in intervals:
            while minHeap and minHeap[0] < left:
                heapq.heappop(minHeap)
            heapq.heappush(minHeap, right)
            if len(minHeap) > maxBright:
                res, maxBright = left, len(minHeap)
        return res
```

```java
public class Solution {
    public int brightestPosition(int[][] lights) {
        int n = lights.length;
        int[][] intervals = new int[n][2];
        for (int i = 0; i < n; i++) {
            intervals[i][0] = lights[i][0] - lights[i][1];
            intervals[i][1] = lights[i][0] + lights[i][1];
        }
        Arrays.sort(intervals, (a, b) -> Integer.compare(a[0], b[0]));

        PriorityQueue<Integer> minHeap = new PriorityQueue<>();
        int res = 0, maxBright = 0;
        for (int[] interval : intervals) {
            while (!minHeap.isEmpty() && minHeap.peek() < interval[0]) {
                minHeap.poll();
            }
            minHeap.offer(interval[1]);
            if (minHeap.size() > maxBright) {
                res = interval[0];
                maxBright = minHeap.size();
            }
        }
        return res;
    }
}
```

```cpp
class Solution {
public:
    int brightestPosition(vector<vector<int>>& lights) {
        vector<pair<int, int>> intervals;
        for (auto& light : lights) {
            intervals.emplace_back(light[0] - light[1], light[0] + light[1]);
        }
        sort(intervals.begin(), intervals.end());

        priority_queue<int, vector<int>, greater<int>> minHeap;
        int res = 0, maxBright = 0;
        for (auto& [left, right] : intervals) {
            while (!minHeap.empty() && minHeap.top() < left) {
                minHeap.pop();
            }
            minHeap.push(right);
            if ((int) minHeap.size() > maxBright) {
                res = left;
                maxBright = minHeap.size();
            }
        }
        return res;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[][]} lights
     * @return {number}
     */
    brightestPosition(lights) {
        const intervals = lights.map(([pos, rng]) => [pos - rng, pos + rng]);
        intervals.sort((a, b) => a[0] - b[0]);

        const minHeap = new MinPriorityQueue();
        let res = 0, maxBright = 0;
        for (const [left, right] of intervals) {
            while (!minHeap.isEmpty() && minHeap.front() < left) {
                minHeap.dequeue();
            }
            minHeap.enqueue(right);
            if (minHeap.size() > maxBright) {
                res = left;
                maxBright = minHeap.size();
            }
        }
        return res;
    }
}
```

```csharp
public class Solution {
    public int BrightestPosition(int[][] lights) {
        int n = lights.Length;
        int[][] intervals = new int[n][];
        for (int i = 0; i < n; i++) {
            intervals[i] = new int[] { lights[i][0] - lights[i][1], lights[i][0] + lights[i][1] };
        }
        Array.Sort(intervals, (a, b) => a[0].CompareTo(b[0]));

        var minHeap = new PriorityQueue<int, int>();
        int res = 0, maxBright = 0;
        foreach (var interval in intervals) {
            while (minHeap.Count > 0 && minHeap.Peek() < interval[0]) {
                minHeap.Dequeue();
            }
            minHeap.Enqueue(interval[1], interval[1]);
            if (minHeap.Count > maxBright) {
                res = interval[0];
                maxBright = minHeap.Count;
            }
        }
        return res;
    }
}
```

```go
func brightestPosition(lights [][]int) int {
    intervals := make([][2]int, len(lights))
    for i, light := range lights {
        intervals[i] = [2]int{light[0] - light[1], light[0] + light[1]}
    }
    sort.Slice(intervals, func(i, j int) bool {
        return intervals[i][0] < intervals[j][0]
    })

    h := &MinHeap{}
    res, maxBright := 0, 0
    for _, interval := range intervals {
        for h.Len() > 0 && (*h)[0] < interval[0] {
            heap.Pop(h)
        }
        heap.Push(h, interval[1])
        if h.Len() > maxBright {
            res, maxBright = interval[0], h.Len()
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
    fun brightestPosition(lights: Array<IntArray>): Int {
        val intervals = lights.map { intArrayOf(it[0] - it[1], it[0] + it[1]) }
            .sortedBy { it[0] }

        val minHeap = PriorityQueue<Int>()
        var res = 0
        var maxBright = 0
        for ((left, right) in intervals) {
            while (minHeap.isNotEmpty() && minHeap.peek() < left) {
                minHeap.poll()
            }
            minHeap.offer(right)
            if (minHeap.size > maxBright) {
                res = left
                maxBright = minHeap.size
            }
        }
        return res
    }
}
```

```swift
class Solution {
    func brightestPosition(_ lights: [[Int]]) -> Int {
        let intervals = lights.map { ($0[0] - $0[1], $0[0] + $0[1]) }
            .sorted { $0.0 < $1.0 }

        var minHeap = Heap<Int>(comparator: { $0 < $1 })
        var res = 0, maxBright = 0
        for (left, right) in intervals {
            while let top = minHeap.peek(), top < left {
                minHeap.remove()
            }
            minHeap.insert(right)
            if minHeap.count > maxBright {
                res = left
                maxBright = minHeap.count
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
    pub fn brightest_position(lights: Vec<Vec<i32>>) -> i32 {
        let mut intervals: Vec<(i32, i32)> = lights
            .iter()
            .map(|light| (light[0] - light[1], light[0] + light[1]))
            .collect();
        intervals.sort();

        let mut min_heap = BinaryHeap::new();
        let (mut res, mut max_bright) = (0, 0);
        for &(left, right) in &intervals {
            while let Some(&Reverse(end)) = min_heap.peek() {
                if end < left {
                    min_heap.pop();
                } else {
                    break;
                }
            }
            min_heap.push(Reverse(right));
            if min_heap.len() > max_bright {
                res = left;
                max_bright = min_heap.len();
            }
        }
        res
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[][]} lights
     * @return {number}
     */
    brightestPosition(lights: number[][]): number {
        const intervals = lights.map(([pos, rng]) => [pos - rng, pos + rng]);
        intervals.sort((a, b) => a[0] - b[0]);

        const minHeap = new MinPriorityQueue();
        let res = 0,
            maxBright = 0;
        for (const [left, right] of intervals) {
            while (!minHeap.isEmpty() && (minHeap.front() as number) < left) {
                minHeap.dequeue();
            }
            minHeap.enqueue(right);
            if (minHeap.size() > maxBright) {
                res = left;
                maxBright = minHeap.size();
            }
        }
        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n \log n)$
- Space complexity: $O(n)$

---

## 3. Sorting + Two Pointers

::tabs-start

```python
class Solution:
    def brightestPosition(self, lights: List[List[int]]) -> int:
        n = len(lights)
        starts = sorted(pos - rng for pos, rng in lights)
        ends = sorted(pos + rng for pos, rng in lights)

        res, maxBright = 0, 0
        j = 0
        for i in range(n):
            while ends[j] < starts[i]:
                j += 1
            if i + 1 - j > maxBright:
                res, maxBright = starts[i], i + 1 - j
        return res
```

```java
public class Solution {
    public int brightestPosition(int[][] lights) {
        int n = lights.length;
        int[] starts = new int[n], ends = new int[n];
        for (int i = 0; i < n; i++) {
            starts[i] = lights[i][0] - lights[i][1];
            ends[i] = lights[i][0] + lights[i][1];
        }
        Arrays.sort(starts);
        Arrays.sort(ends);

        int res = 0, maxBright = 0;
        int j = 0;
        for (int i = 0; i < n; i++) {
            while (ends[j] < starts[i]) {
                j++;
            }
            if (i + 1 - j > maxBright) {
                res = starts[i];
                maxBright = i + 1 - j;
            }
        }
        return res;
    }
}
```

```cpp
class Solution {
public:
    int brightestPosition(vector<vector<int>>& lights) {
        int n = lights.size();
        vector<int> starts(n), ends(n);
        for (int i = 0; i < n; i++) {
            starts[i] = lights[i][0] - lights[i][1];
            ends[i] = lights[i][0] + lights[i][1];
        }
        sort(starts.begin(), starts.end());
        sort(ends.begin(), ends.end());

        int res = 0, maxBright = 0;
        int j = 0;
        for (int i = 0; i < n; i++) {
            while (ends[j] < starts[i]) {
                j++;
            }
            if (i + 1 - j > maxBright) {
                res = starts[i];
                maxBright = i + 1 - j;
            }
        }
        return res;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[][]} lights
     * @return {number}
     */
    brightestPosition(lights) {
        const n = lights.length;
        const starts = lights.map(([pos, rng]) => pos - rng).sort((a, b) => a - b);
        const ends = lights.map(([pos, rng]) => pos + rng).sort((a, b) => a - b);

        let res = 0, maxBright = 0;
        let j = 0;
        for (let i = 0; i < n; i++) {
            while (ends[j] < starts[i]) {
                j++;
            }
            if (i + 1 - j > maxBright) {
                res = starts[i];
                maxBright = i + 1 - j;
            }
        }
        return res;
    }
}
```

```csharp
public class Solution {
    public int BrightestPosition(int[][] lights) {
        int n = lights.Length;
        int[] starts = new int[n], ends = new int[n];
        for (int i = 0; i < n; i++) {
            starts[i] = lights[i][0] - lights[i][1];
            ends[i] = lights[i][0] + lights[i][1];
        }
        Array.Sort(starts);
        Array.Sort(ends);

        int res = 0, maxBright = 0;
        int j = 0;
        for (int i = 0; i < n; i++) {
            while (ends[j] < starts[i]) {
                j++;
            }
            if (i + 1 - j > maxBright) {
                res = starts[i];
                maxBright = i + 1 - j;
            }
        }
        return res;
    }
}
```

```go
func brightestPosition(lights [][]int) int {
    n := len(lights)
    starts := make([]int, n)
    ends := make([]int, n)
    for i, light := range lights {
        starts[i] = light[0] - light[1]
        ends[i] = light[0] + light[1]
    }
    sort.Ints(starts)
    sort.Ints(ends)

    res, maxBright := 0, 0
    j := 0
    for i := 0; i < n; i++ {
        for ends[j] < starts[i] {
            j++
        }
        if i+1-j > maxBright {
            res, maxBright = starts[i], i+1-j
        }
    }
    return res
}
```

```kotlin
class Solution {
    fun brightestPosition(lights: Array<IntArray>): Int {
        val n = lights.size
        val starts = IntArray(n) { lights[it][0] - lights[it][1] }
        val ends = IntArray(n) { lights[it][0] + lights[it][1] }
        starts.sort()
        ends.sort()

        var res = 0
        var maxBright = 0
        var j = 0
        for (i in 0 until n) {
            while (ends[j] < starts[i]) {
                j++
            }
            if (i + 1 - j > maxBright) {
                res = starts[i]
                maxBright = i + 1 - j
            }
        }
        return res
    }
}
```

```swift
class Solution {
    func brightestPosition(_ lights: [[Int]]) -> Int {
        let n = lights.count
        let starts = lights.map { $0[0] - $0[1] }.sorted()
        let ends = lights.map { $0[0] + $0[1] }.sorted()

        var res = 0, maxBright = 0
        var j = 0
        for i in 0..<n {
            while ends[j] < starts[i] {
                j += 1
            }
            if i + 1 - j > maxBright {
                res = starts[i]
                maxBright = i + 1 - j
            }
        }
        return res
    }
}
```

```rust
impl Solution {
    pub fn brightest_position(lights: Vec<Vec<i32>>) -> i32 {
        let n = lights.len();
        let mut starts: Vec<i32> = lights.iter().map(|l| l[0] - l[1]).collect();
        let mut ends: Vec<i32> = lights.iter().map(|l| l[0] + l[1]).collect();
        starts.sort();
        ends.sort();

        let (mut res, mut max_bright) = (0, 0);
        let mut j = 0;
        for i in 0..n {
            while ends[j] < starts[i] {
                j += 1;
            }
            if i + 1 - j > max_bright {
                res = starts[i];
                max_bright = i + 1 - j;
            }
        }
        res
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[][]} lights
     * @return {number}
     */
    brightestPosition(lights: number[][]): number {
        const n = lights.length;
        const starts = lights.map(([pos, rng]) => pos - rng).sort((a, b) => a - b);
        const ends = lights.map(([pos, rng]) => pos + rng).sort((a, b) => a - b);

        let res = 0,
            maxBright = 0;
        let j = 0;
        for (let i = 0; i < n; i++) {
            while (ends[j] < starts[i]) {
                j++;
            }
            if (i + 1 - j > maxBright) {
                res = starts[i];
                maxBright = i + 1 - j;
            }
        }
        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n \log n)$
- Space complexity: $O(n)$

---

## 4. Line Sweep

::tabs-start

```python
class Solution:
    def brightestPosition(self, lights: List[List[int]]) -> int:
        diff = defaultdict(int)
        for pos, rng in lights:
            diff[pos - rng] += 1
            diff[pos + rng + 1] -= 1

        res, maxBright, cur = 0, 0, 0
        for p in sorted(diff):
            cur += diff[p]
            if cur > maxBright:
                res, maxBright = p, cur
        return res
```

```java
public class Solution {
    public int brightestPosition(int[][] lights) {
        TreeMap<Integer, Integer> diff = new TreeMap<>();
        for (int[] light : lights) {
            diff.merge(light[0] - light[1], 1, Integer::sum);
            diff.merge(light[0] + light[1] + 1, -1, Integer::sum);
        }

        int res = 0, maxBright = 0, cur = 0;
        for (Map.Entry<Integer, Integer> entry : diff.entrySet()) {
            cur += entry.getValue();
            if (cur > maxBright) {
                res = entry.getKey();
                maxBright = cur;
            }
        }
        return res;
    }
}
```

```cpp
class Solution {
public:
    int brightestPosition(vector<vector<int>>& lights) {
        map<int, int> diff;
        for (auto& light : lights) {
            diff[light[0] - light[1]]++;
            diff[light[0] + light[1] + 1]--;
        }

        int res = 0, maxBright = 0, cur = 0;
        for (auto& [p, delta] : diff) {
            cur += delta;
            if (cur > maxBright) {
                res = p;
                maxBright = cur;
            }
        }
        return res;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[][]} lights
     * @return {number}
     */
    brightestPosition(lights) {
        const diff = new Map();
        for (const [pos, rng] of lights) {
            diff.set(pos - rng, (diff.get(pos - rng) || 0) + 1);
            diff.set(pos + rng + 1, (diff.get(pos + rng + 1) || 0) - 1);
        }

        const keys = [...diff.keys()].sort((a, b) => a - b);
        let res = 0, maxBright = 0, cur = 0;
        for (const p of keys) {
            cur += diff.get(p);
            if (cur > maxBright) {
                res = p;
                maxBright = cur;
            }
        }
        return res;
    }
}
```

```csharp
public class Solution {
    public int BrightestPosition(int[][] lights) {
        var diff = new SortedDictionary<int, int>();
        foreach (var light in lights) {
            int left = light[0] - light[1], right = light[0] + light[1] + 1;
            diff[left] = diff.GetValueOrDefault(left) + 1;
            diff[right] = diff.GetValueOrDefault(right) - 1;
        }

        int res = 0, maxBright = 0, cur = 0;
        foreach (var entry in diff) {
            cur += entry.Value;
            if (cur > maxBright) {
                res = entry.Key;
                maxBright = cur;
            }
        }
        return res;
    }
}
```

```go
func brightestPosition(lights [][]int) int {
    diff := map[int]int{}
    for _, light := range lights {
        diff[light[0]-light[1]]++
        diff[light[0]+light[1]+1]--
    }

    keys := make([]int, 0, len(diff))
    for p := range diff {
        keys = append(keys, p)
    }
    sort.Ints(keys)

    res, maxBright, cur := 0, 0, 0
    for _, p := range keys {
        cur += diff[p]
        if cur > maxBright {
            res, maxBright = p, cur
        }
    }
    return res
}
```

```kotlin
class Solution {
    fun brightestPosition(lights: Array<IntArray>): Int {
        val diff = TreeMap<Int, Int>()
        for (light in lights) {
            diff.merge(light[0] - light[1], 1, Int::plus)
            diff.merge(light[0] + light[1] + 1, -1, Int::plus)
        }

        var res = 0
        var maxBright = 0
        var cur = 0
        for ((p, delta) in diff) {
            cur += delta
            if (cur > maxBright) {
                res = p
                maxBright = cur
            }
        }
        return res
    }
}
```

```swift
class Solution {
    func brightestPosition(_ lights: [[Int]]) -> Int {
        var diff = [Int: Int]()
        for light in lights {
            diff[light[0] - light[1], default: 0] += 1
            diff[light[0] + light[1] + 1, default: 0] -= 1
        }

        var res = 0, maxBright = 0, cur = 0
        for p in diff.keys.sorted() {
            cur += diff[p]!
            if cur > maxBright {
                res = p
                maxBright = cur
            }
        }
        return res
    }
}
```

```rust
use std::collections::BTreeMap;

impl Solution {
    pub fn brightest_position(lights: Vec<Vec<i32>>) -> i32 {
        let mut diff = BTreeMap::new();
        for light in &lights {
            *diff.entry(light[0] - light[1]).or_insert(0) += 1;
            *diff.entry(light[0] + light[1] + 1).or_insert(0) -= 1;
        }

        let (mut res, mut max_bright, mut cur) = (0, 0, 0);
        for (&p, &delta) in &diff {
            cur += delta;
            if cur > max_bright {
                res = p;
                max_bright = cur;
            }
        }
        res
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[][]} lights
     * @return {number}
     */
    brightestPosition(lights: number[][]): number {
        const diff = new Map<number, number>();
        for (const [pos, rng] of lights) {
            diff.set(pos - rng, (diff.get(pos - rng) || 0) + 1);
            diff.set(pos + rng + 1, (diff.get(pos + rng + 1) || 0) - 1);
        }

        const keys = [...diff.keys()].sort((a, b) => a - b);
        let res = 0,
            maxBright = 0,
            cur = 0;
        for (const p of keys) {
            cur += diff.get(p)!;
            if (cur > maxBright) {
                res = p;
                maxBright = cur;
            }
        }
        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n \log n)$
- Space complexity: $O(n)$
