## 1. Brute Force

::tabs-start

```python
class Solution:
    def minAvailableDuration(self, slots1: List[List[int]], slots2: List[List[int]], duration: int) -> List[int]:
        best = -1
        for s1, e1 in slots1:
            for s2, e2 in slots2:
                start, end = max(s1, s2), min(e1, e2)
                if end - start >= duration and (best == -1 or start < best):
                    best = start
        return [] if best == -1 else [best, best + duration]
```

```java
public class Solution {
    public List<Integer> minAvailableDuration(int[][] slots1, int[][] slots2, int duration) {
        int best = -1;
        for (int[] a : slots1) {
            for (int[] b : slots2) {
                int start = Math.max(a[0], b[0]);
                int end = Math.min(a[1], b[1]);
                if (end - start >= duration && (best == -1 || start < best)) {
                    best = start;
                }
            }
        }
        if (best == -1) {
            return new ArrayList<>();
        }
        return Arrays.asList(best, best + duration);
    }
}
```

```cpp
class Solution {
public:
    vector<int> minAvailableDuration(vector<vector<int>>& slots1, vector<vector<int>>& slots2, int duration) {
        int best = -1;
        for (auto& a : slots1) {
            for (auto& b : slots2) {
                int start = max(a[0], b[0]);
                int end = min(a[1], b[1]);
                if (end - start >= duration && (best == -1 || start < best)) {
                    best = start;
                }
            }
        }
        if (best == -1) {
            return {};
        }
        return {best, best + duration};
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[][]} slots1
     * @param {number[][]} slots2
     * @param {number} duration
     * @return {number[]}
     */
    minAvailableDuration(slots1, slots2, duration) {
        let best = -1;
        for (const [s1, e1] of slots1) {
            for (const [s2, e2] of slots2) {
                const start = Math.max(s1, s2);
                const end = Math.min(e1, e2);
                if (end - start >= duration && (best === -1 || start < best)) {
                    best = start;
                }
            }
        }
        return best === -1 ? [] : [best, best + duration];
    }
}
```

```csharp
public class Solution {
    public IList<int> MinAvailableDuration(int[][] slots1, int[][] slots2, int duration) {
        int best = -1;
        foreach (var a in slots1) {
            foreach (var b in slots2) {
                int start = Math.Max(a[0], b[0]);
                int end = Math.Min(a[1], b[1]);
                if (end - start >= duration && (best == -1 || start < best)) {
                    best = start;
                }
            }
        }
        if (best == -1) {
            return new List<int>();
        }
        return new List<int> { best, best + duration };
    }
}
```

```go
func minAvailableDuration(slots1 [][]int, slots2 [][]int, duration int) []int {
    best := -1
    for _, a := range slots1 {
        for _, b := range slots2 {
            start, end := max(a[0], b[0]), min(a[1], b[1])
            if end-start >= duration && (best == -1 || start < best) {
                best = start
            }
        }
    }
    if best == -1 {
        return []int{}
    }
    return []int{best, best + duration}
}
```

```kotlin
class Solution {
    fun minAvailableDuration(slots1: Array<IntArray>, slots2: Array<IntArray>, duration: Int): List<Int> {
        var best = -1
        for (a in slots1) {
            for (b in slots2) {
                val start = maxOf(a[0], b[0])
                val end = minOf(a[1], b[1])
                if (end - start >= duration && (best == -1 || start < best)) {
                    best = start
                }
            }
        }
        return if (best == -1) listOf() else listOf(best, best + duration)
    }
}
```

```swift
class Solution {
    func minAvailableDuration(_ slots1: [[Int]], _ slots2: [[Int]], _ duration: Int) -> [Int] {
        var best = -1
        for a in slots1 {
            for b in slots2 {
                let start = max(a[0], b[0])
                let end = min(a[1], b[1])
                if end - start >= duration && (best == -1 || start < best) {
                    best = start
                }
            }
        }
        return best == -1 ? [] : [best, best + duration]
    }
}
```

```rust
impl Solution {
    pub fn min_available_duration(slots1: Vec<Vec<i32>>, slots2: Vec<Vec<i32>>, duration: i32) -> Vec<i32> {
        let mut best = -1;
        for a in &slots1 {
            for b in &slots2 {
                let start = a[0].max(b[0]);
                let end = a[1].min(b[1]);
                if end - start >= duration && (best == -1 || start < best) {
                    best = start;
                }
            }
        }
        if best == -1 {
            return vec![];
        }
        vec![best, best + duration]
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[][]} slots1
     * @param {number[][]} slots2
     * @param {number} duration
     * @return {number[]}
     */
    minAvailableDuration(slots1: number[][], slots2: number[][], duration: number): number[] {
        let best = -1;
        for (const [s1, e1] of slots1) {
            for (const [s2, e2] of slots2) {
                const start = Math.max(s1, s2);
                const end = Math.min(e1, e2);
                if (end - start >= duration && (best === -1 || start < best)) {
                    best = start;
                }
            }
        }
        return best === -1 ? [] : [best, best + duration];
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n * m)$
- Space complexity: $O(1)$ extra space.

> Where $n$ is the length of $slots1$ and $m$ is the length of $slots2$.

---

## 2. Two Pointers

::tabs-start

```python
class Solution:
    def minAvailableDuration(self, slots1: List[List[int]], slots2: List[List[int]], duration: int) -> List[int]:
        slots1.sort()
        slots2.sort()
        i = j = 0
        while i < len(slots1) and j < len(slots2):
            start = max(slots1[i][0], slots2[j][0])
            end = min(slots1[i][1], slots2[j][1])
            if end - start >= duration:
                return [start, start + duration]
            if slots1[i][1] < slots2[j][1]:
                i += 1
            else:
                j += 1
        return []
```

```java
public class Solution {
    public List<Integer> minAvailableDuration(int[][] slots1, int[][] slots2, int duration) {
        Arrays.sort(slots1, (a, b) -> Integer.compare(a[0], b[0]));
        Arrays.sort(slots2, (a, b) -> Integer.compare(a[0], b[0]));
        int i = 0, j = 0;
        while (i < slots1.length && j < slots2.length) {
            int start = Math.max(slots1[i][0], slots2[j][0]);
            int end = Math.min(slots1[i][1], slots2[j][1]);
            if (end - start >= duration) {
                return Arrays.asList(start, start + duration);
            }
            if (slots1[i][1] < slots2[j][1]) {
                i++;
            } else {
                j++;
            }
        }
        return new ArrayList<>();
    }
}
```

```cpp
class Solution {
public:
    vector<int> minAvailableDuration(vector<vector<int>>& slots1, vector<vector<int>>& slots2, int duration) {
        sort(slots1.begin(), slots1.end());
        sort(slots2.begin(), slots2.end());
        int i = 0, j = 0;
        while (i < slots1.size() && j < slots2.size()) {
            int start = max(slots1[i][0], slots2[j][0]);
            int end = min(slots1[i][1], slots2[j][1]);
            if (end - start >= duration) {
                return {start, start + duration};
            }
            if (slots1[i][1] < slots2[j][1]) {
                i++;
            } else {
                j++;
            }
        }
        return {};
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[][]} slots1
     * @param {number[][]} slots2
     * @param {number} duration
     * @return {number[]}
     */
    minAvailableDuration(slots1, slots2, duration) {
        slots1.sort((a, b) => a[0] - b[0]);
        slots2.sort((a, b) => a[0] - b[0]);
        let i = 0, j = 0;
        while (i < slots1.length && j < slots2.length) {
            const start = Math.max(slots1[i][0], slots2[j][0]);
            const end = Math.min(slots1[i][1], slots2[j][1]);
            if (end - start >= duration) {
                return [start, start + duration];
            }
            if (slots1[i][1] < slots2[j][1]) {
                i++;
            } else {
                j++;
            }
        }
        return [];
    }
}
```

```csharp
public class Solution {
    public IList<int> MinAvailableDuration(int[][] slots1, int[][] slots2, int duration) {
        Array.Sort(slots1, (a, b) => a[0].CompareTo(b[0]));
        Array.Sort(slots2, (a, b) => a[0].CompareTo(b[0]));
        int i = 0, j = 0;
        while (i < slots1.Length && j < slots2.Length) {
            int start = Math.Max(slots1[i][0], slots2[j][0]);
            int end = Math.Min(slots1[i][1], slots2[j][1]);
            if (end - start >= duration) {
                return new List<int> { start, start + duration };
            }
            if (slots1[i][1] < slots2[j][1]) {
                i++;
            } else {
                j++;
            }
        }
        return new List<int>();
    }
}
```

```go
func minAvailableDuration(slots1 [][]int, slots2 [][]int, duration int) []int {
    sort.Slice(slots1, func(a, b int) bool { return slots1[a][0] < slots1[b][0] })
    sort.Slice(slots2, func(a, b int) bool { return slots2[a][0] < slots2[b][0] })
    i, j := 0, 0
    for i < len(slots1) && j < len(slots2) {
        start := max(slots1[i][0], slots2[j][0])
        end := min(slots1[i][1], slots2[j][1])
        if end-start >= duration {
            return []int{start, start + duration}
        }
        if slots1[i][1] < slots2[j][1] {
            i++
        } else {
            j++
        }
    }
    return []int{}
}
```

```kotlin
class Solution {
    fun minAvailableDuration(slots1: Array<IntArray>, slots2: Array<IntArray>, duration: Int): List<Int> {
        slots1.sortBy { it[0] }
        slots2.sortBy { it[0] }
        var i = 0
        var j = 0
        while (i < slots1.size && j < slots2.size) {
            val start = maxOf(slots1[i][0], slots2[j][0])
            val end = minOf(slots1[i][1], slots2[j][1])
            if (end - start >= duration) {
                return listOf(start, start + duration)
            }
            if (slots1[i][1] < slots2[j][1]) {
                i++
            } else {
                j++
            }
        }
        return listOf()
    }
}
```

```swift
class Solution {
    func minAvailableDuration(_ slots1: [[Int]], _ slots2: [[Int]], _ duration: Int) -> [Int] {
        let s1 = slots1.sorted { $0[0] < $1[0] }
        let s2 = slots2.sorted { $0[0] < $1[0] }
        var i = 0, j = 0
        while i < s1.count && j < s2.count {
            let start = max(s1[i][0], s2[j][0])
            let end = min(s1[i][1], s2[j][1])
            if end - start >= duration {
                return [start, start + duration]
            }
            if s1[i][1] < s2[j][1] {
                i += 1
            } else {
                j += 1
            }
        }
        return []
    }
}
```

```rust
impl Solution {
    pub fn min_available_duration(slots1: Vec<Vec<i32>>, slots2: Vec<Vec<i32>>, duration: i32) -> Vec<i32> {
        let mut slots1 = slots1;
        let mut slots2 = slots2;
        slots1.sort();
        slots2.sort();
        let (mut i, mut j) = (0, 0);
        while i < slots1.len() && j < slots2.len() {
            let start = slots1[i][0].max(slots2[j][0]);
            let end = slots1[i][1].min(slots2[j][1]);
            if end - start >= duration {
                return vec![start, start + duration];
            }
            if slots1[i][1] < slots2[j][1] {
                i += 1;
            } else {
                j += 1;
            }
        }
        vec![]
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[][]} slots1
     * @param {number[][]} slots2
     * @param {number} duration
     * @return {number[]}
     */
    minAvailableDuration(slots1: number[][], slots2: number[][], duration: number): number[] {
        slots1.sort((a, b) => a[0] - b[0]);
        slots2.sort((a, b) => a[0] - b[0]);
        let i = 0,
            j = 0;
        while (i < slots1.length && j < slots2.length) {
            const start = Math.max(slots1[i][0], slots2[j][0]);
            const end = Math.min(slots1[i][1], slots2[j][1]);
            if (end - start >= duration) {
                return [start, start + duration];
            }
            if (slots1[i][1] < slots2[j][1]) {
                i++;
            } else {
                j++;
            }
        }
        return [];
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n \log n + m \log m)$
- Space complexity: $O(n + m)$ for sorting.

> Where $n$ is the length of $slots1$ and $m$ is the length of $slots2$.

---

## 3. Min-Heap

::tabs-start

```python
class Solution:
    def minAvailableDuration(self, slots1: List[List[int]], slots2: List[List[int]], duration: int) -> List[int]:
        minHeap = [(s, e) for s, e in slots1 + slots2 if e - s >= duration]
        heapq.heapify(minHeap)

        while len(minHeap) > 1:
            start1, end1 = heapq.heappop(minHeap)
            start2 = minHeap[0][0]
            if end1 - start2 >= duration:
                return [start2, start2 + duration]
        return []
```

```java
public class Solution {
    public List<Integer> minAvailableDuration(int[][] slots1, int[][] slots2, int duration) {
        PriorityQueue<int[]> minHeap = new PriorityQueue<>((a, b) -> Integer.compare(a[0], b[0]));
        for (int[] slot : slots1) {
            if (slot[1] - slot[0] >= duration) {
                minHeap.offer(slot);
            }
        }
        for (int[] slot : slots2) {
            if (slot[1] - slot[0] >= duration) {
                minHeap.offer(slot);
            }
        }

        while (minHeap.size() > 1) {
            int end1 = minHeap.poll()[1];
            int start2 = minHeap.peek()[0];
            if (end1 - start2 >= duration) {
                return Arrays.asList(start2, start2 + duration);
            }
        }
        return new ArrayList<>();
    }
}
```

```cpp
class Solution {
public:
    vector<int> minAvailableDuration(vector<vector<int>>& slots1, vector<vector<int>>& slots2, int duration) {
        priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> minHeap;
        for (auto& slot : slots1) {
            if (slot[1] - slot[0] >= duration) {
                minHeap.push({slot[0], slot[1]});
            }
        }
        for (auto& slot : slots2) {
            if (slot[1] - slot[0] >= duration) {
                minHeap.push({slot[0], slot[1]});
            }
        }

        while (minHeap.size() > 1) {
            int end1 = minHeap.top().second;
            minHeap.pop();
            int start2 = minHeap.top().first;
            if (end1 - start2 >= duration) {
                return {start2, start2 + duration};
            }
        }
        return {};
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[][]} slots1
     * @param {number[][]} slots2
     * @param {number} duration
     * @return {number[]}
     */
    minAvailableDuration(slots1, slots2, duration) {
        const minHeap = new MinPriorityQueue((slot) => slot[0]);
        for (const slot of [...slots1, ...slots2]) {
            if (slot[1] - slot[0] >= duration) {
                minHeap.enqueue(slot);
            }
        }

        while (minHeap.size() > 1) {
            const end1 = minHeap.dequeue()[1];
            const start2 = minHeap.front()[0];
            if (end1 - start2 >= duration) {
                return [start2, start2 + duration];
            }
        }
        return [];
    }
}
```

```csharp
public class Solution {
    public IList<int> MinAvailableDuration(int[][] slots1, int[][] slots2, int duration) {
        var minHeap = new PriorityQueue<int[], int>();
        foreach (var slot in slots1.Concat(slots2)) {
            if (slot[1] - slot[0] >= duration) {
                minHeap.Enqueue(slot, slot[0]);
            }
        }

        while (minHeap.Count > 1) {
            int end1 = minHeap.Dequeue()[1];
            int start2 = minHeap.Peek()[0];
            if (end1 - start2 >= duration) {
                return new List<int> { start2, start2 + duration };
            }
        }
        return new List<int>();
    }
}
```

```go
func minAvailableDuration(slots1 [][]int, slots2 [][]int, duration int) []int {
    h := &MinHeap{}
    for _, slots := range [][][]int{slots1, slots2} {
        for _, slot := range slots {
            if slot[1]-slot[0] >= duration {
                heap.Push(h, [2]int{slot[0], slot[1]})
            }
        }
    }

    for h.Len() > 1 {
        end1 := heap.Pop(h).([2]int)[1]
        start2 := (*h)[0][0]
        if end1-start2 >= duration {
            return []int{start2, start2 + duration}
        }
    }
    return []int{}
}

type MinHeap [][2]int

func (h MinHeap) Len() int           { return len(h) }
func (h MinHeap) Less(i, j int) bool { return h[i][0] < h[j][0] }
func (h MinHeap) Swap(i, j int)      { h[i], h[j] = h[j], h[i] }
func (h *MinHeap) Push(x any)        { *h = append(*h, x.([2]int)) }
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
    fun minAvailableDuration(slots1: Array<IntArray>, slots2: Array<IntArray>, duration: Int): List<Int> {
        val minHeap = PriorityQueue<IntArray>(compareBy { it[0] })
        for (slot in slots1 + slots2) {
            if (slot[1] - slot[0] >= duration) {
                minHeap.offer(slot)
            }
        }

        while (minHeap.size > 1) {
            val end1 = minHeap.poll()[1]
            val start2 = minHeap.peek()[0]
            if (end1 - start2 >= duration) {
                return listOf(start2, start2 + duration)
            }
        }
        return listOf()
    }
}
```

```swift
class Solution {
    func minAvailableDuration(_ slots1: [[Int]], _ slots2: [[Int]], _ duration: Int) -> [Int] {
        var minHeap = Heap<[Int]>(comparator: { $0[0] < $1[0] })
        for slot in slots1 + slots2 where slot[1] - slot[0] >= duration {
            minHeap.insert(slot)
        }

        while minHeap.count > 1 {
            let end1 = minHeap.remove()![1]
            let start2 = minHeap.peek()![0]
            if end1 - start2 >= duration {
                return [start2, start2 + duration]
            }
        }
        return []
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
    pub fn min_available_duration(slots1: Vec<Vec<i32>>, slots2: Vec<Vec<i32>>, duration: i32) -> Vec<i32> {
        let mut min_heap = BinaryHeap::new();
        for slot in slots1.iter().chain(slots2.iter()) {
            if slot[1] - slot[0] >= duration {
                min_heap.push(Reverse((slot[0], slot[1])));
            }
        }

        while min_heap.len() > 1 {
            let Reverse((_, end1)) = min_heap.pop().unwrap();
            let Reverse((start2, _)) = *min_heap.peek().unwrap();
            if end1 - start2 >= duration {
                return vec![start2, start2 + duration];
            }
        }
        vec![]
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[][]} slots1
     * @param {number[][]} slots2
     * @param {number} duration
     * @return {number[]}
     */
    minAvailableDuration(slots1: number[][], slots2: number[][], duration: number): number[] {
        const minHeap = new MinPriorityQueue((slot: number[]) => slot[0]);
        for (const slot of [...slots1, ...slots2]) {
            if (slot[1] - slot[0] >= duration) {
                minHeap.enqueue(slot);
            }
        }

        while (minHeap.size() > 1) {
            const end1 = (minHeap.dequeue() as number[])[1];
            const start2 = (minHeap.front() as number[])[0];
            if (end1 - start2 >= duration) {
                return [start2, start2 + duration];
            }
        }
        return [];
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O((n + m) \log (n + m))$
- Space complexity: $O(n + m)$

> Where $n$ is the length of $slots1$ and $m$ is the length of $slots2$.
