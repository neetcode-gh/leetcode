## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Heap / Priority Queue** - Keeping the smallest or largest candidates ready and updating them in logarithmic time
- **Sorted Arrays** - Using the fact that moving right in a sorted array can only increase the value
- **Merging Sorted Lists** - Treating several sorted sequences as one stream of values pulled from the smallest front

---

## 1. Max-Heap of Size K

### Intuition

Since both arrays are sorted, only the first `k` elements of each can appear among the `k` smallest sums. An element at index `k` or beyond already has `k` elements before it in its own array that are no larger, and each of them gives a sum that is no larger with the same partner.

So we can try every pair of the first `min(n, k)` elements of `nums1` and the first `min(m, k)` elements of `nums2`, while keeping a max-heap that holds the `k` smallest sums seen so far. The top of the heap is the largest of those, so a new pair only matters if its sum is smaller than the top. Because `nums2` is sorted, once a sum is too large for the current `i`, every later `j` is also too large, and we can stop that inner loop early.

### Algorithm

1. Create an empty max-heap ordered by sum.
2. For each `i` from `0` to `min(n, k) - 1`:
    - For each `j` from `0` to `min(m, k) - 1`:
        - Let `sum = nums1[i] + nums2[j]`.
        - If the heap holds fewer than `k` pairs, push the pair.
        - Otherwise, if `sum` is smaller than the sum at the top of the heap, pop the top and push the new pair.
        - Otherwise, break out of the inner loop.
3. Return the pairs left in the heap.

::tabs-start

```python
class Solution:
    def kSmallestPairs(self, nums1: List[int], nums2: List[int], k: int) -> List[List[int]]:
        max_heap = []

        for i in range(min(len(nums1), k)):
            for j in range(min(len(nums2), k)):
                total = nums1[i] + nums2[j]
                if len(max_heap) < k:
                    heapq.heappush(max_heap, (-total, nums1[i], nums2[j]))
                elif total < -max_heap[0][0]:
                    heapq.heapreplace(max_heap, (-total, nums1[i], nums2[j]))
                else:
                    break

        return [[u, v] for _, u, v in max_heap]
```

```java
public class Solution {
    public List<List<Integer>> kSmallestPairs(int[] nums1, int[] nums2, int k) {
        PriorityQueue<int[]> maxHeap = new PriorityQueue<>(
            (a, b) -> Long.compare((long) b[0] + b[1], (long) a[0] + a[1])
        );

        for (int i = 0; i < Math.min(nums1.length, k); i++) {
            for (int j = 0; j < Math.min(nums2.length, k); j++) {
                long sum = (long) nums1[i] + nums2[j];
                if (maxHeap.size() < k) {
                    maxHeap.offer(new int[]{nums1[i], nums2[j]});
                } else if (sum < (long) maxHeap.peek()[0] + maxHeap.peek()[1]) {
                    maxHeap.poll();
                    maxHeap.offer(new int[]{nums1[i], nums2[j]});
                } else {
                    break;
                }
            }
        }

        List<List<Integer>> res = new ArrayList<>();
        for (int[] pair : maxHeap) {
            res.add(Arrays.asList(pair[0], pair[1]));
        }
        return res;
    }
}
```

```cpp
class Solution {
public:
    vector<vector<int>> kSmallestPairs(vector<int>& nums1, vector<int>& nums2, int k) {
        priority_queue<tuple<long long, int, int>> maxHeap;

        for (int i = 0; i < min((int) nums1.size(), k); i++) {
            for (int j = 0; j < min((int) nums2.size(), k); j++) {
                long long sum = (long long) nums1[i] + nums2[j];
                if ((int) maxHeap.size() < k) {
                    maxHeap.push({sum, nums1[i], nums2[j]});
                } else if (sum < get<0>(maxHeap.top())) {
                    maxHeap.pop();
                    maxHeap.push({sum, nums1[i], nums2[j]});
                } else {
                    break;
                }
            }
        }

        vector<vector<int>> res;
        while (!maxHeap.empty()) {
            auto [sum, u, v] = maxHeap.top();
            maxHeap.pop();
            res.push_back({u, v});
        }
        return res;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[]} nums1
     * @param {number[]} nums2
     * @param {number} k
     * @return {number[][]}
     */
    kSmallestPairs(nums1, nums2, k) {
        const maxHeap = new PriorityQueue((a, b) => b[0] - a[0]);

        for (let i = 0; i < Math.min(nums1.length, k); i++) {
            for (let j = 0; j < Math.min(nums2.length, k); j++) {
                const sum = nums1[i] + nums2[j];
                if (maxHeap.size() < k) {
                    maxHeap.push([sum, nums1[i], nums2[j]]);
                } else if (sum < maxHeap.front()[0]) {
                    maxHeap.pop();
                    maxHeap.push([sum, nums1[i], nums2[j]]);
                } else {
                    break;
                }
            }
        }

        const res = [];
        while (maxHeap.size() > 0) {
            const [, u, v] = maxHeap.pop();
            res.push([u, v]);
        }
        return res;
    }
}
```

```csharp
public class Solution {
    public IList<IList<int>> KSmallestPairs(int[] nums1, int[] nums2, int k) {
        PriorityQueue<(int, int), long> maxHeap = new PriorityQueue<(int, int), long>();

        for (int i = 0; i < Math.Min(nums1.Length, k); i++) {
            for (int j = 0; j < Math.Min(nums2.Length, k); j++) {
                long sum = (long) nums1[i] + nums2[j];
                if (maxHeap.Count < k) {
                    maxHeap.Enqueue((nums1[i], nums2[j]), -sum);
                } else {
                    maxHeap.TryPeek(out _, out long top);
                    if (sum < -top) {
                        maxHeap.Dequeue();
                        maxHeap.Enqueue((nums1[i], nums2[j]), -sum);
                    } else {
                        break;
                    }
                }
            }
        }

        IList<IList<int>> res = new List<IList<int>>();
        while (maxHeap.Count > 0) {
            var (u, v) = maxHeap.Dequeue();
            res.Add(new List<int> { u, v });
        }
        return res;
    }
}
```

```go
type MaxHeap [][]int

func (h MaxHeap) Len() int            { return len(h) }
func (h MaxHeap) Less(i, j int) bool  { return h[i][0] > h[j][0] }
func (h MaxHeap) Swap(i, j int)       { h[i], h[j] = h[j], h[i] }
func (h *MaxHeap) Push(x interface{}) { *h = append(*h, x.([]int)) }
func (h *MaxHeap) Pop() interface{} {
    old := *h
    n := len(old)
    x := old[n-1]
    *h = old[:n-1]
    return x
}

func kSmallestPairs(nums1 []int, nums2 []int, k int) [][]int {
    maxHeap := &MaxHeap{}

    for i := 0; i < min(len(nums1), k); i++ {
        for j := 0; j < min(len(nums2), k); j++ {
            sum := nums1[i] + nums2[j]
            if maxHeap.Len() < k {
                heap.Push(maxHeap, []int{sum, nums1[i], nums2[j]})
            } else if sum < (*maxHeap)[0][0] {
                heap.Pop(maxHeap)
                heap.Push(maxHeap, []int{sum, nums1[i], nums2[j]})
            } else {
                break
            }
        }
    }

    res := [][]int{}
    for _, item := range *maxHeap {
        res = append(res, []int{item[1], item[2]})
    }
    return res
}
```

```kotlin
class Solution {
    fun kSmallestPairs(nums1: IntArray, nums2: IntArray, k: Int): List<List<Int>> {
        val maxHeap = PriorityQueue<LongArray> { a, b -> b[0].compareTo(a[0]) }

        for (i in 0 until minOf(nums1.size, k)) {
            for (j in 0 until minOf(nums2.size, k)) {
                val sum = nums1[i].toLong() + nums2[j]
                if (maxHeap.size < k) {
                    maxHeap.offer(longArrayOf(sum, nums1[i].toLong(), nums2[j].toLong()))
                } else if (sum < maxHeap.peek()[0]) {
                    maxHeap.poll()
                    maxHeap.offer(longArrayOf(sum, nums1[i].toLong(), nums2[j].toLong()))
                } else {
                    break
                }
            }
        }

        return maxHeap.map { listOf(it[1].toInt(), it[2].toInt()) }
    }
}
```

```swift
struct Pair: Comparable {
    let sum: Int
    let u: Int
    let v: Int

    static func < (lhs: Pair, rhs: Pair) -> Bool {
        return lhs.sum < rhs.sum
    }
}

class Solution {
    func kSmallestPairs(_ nums1: [Int], _ nums2: [Int], _ k: Int) -> [[Int]] {
        var maxHeap = Heap<Pair>()

        for i in 0..<min(nums1.count, k) {
            for j in 0..<min(nums2.count, k) {
                let sum = nums1[i] + nums2[j]
                if maxHeap.count < k {
                    maxHeap.insert(Pair(sum: sum, u: nums1[i], v: nums2[j]))
                } else if sum < maxHeap.max!.sum {
                    _ = maxHeap.popMax()
                    maxHeap.insert(Pair(sum: sum, u: nums1[i], v: nums2[j]))
                } else {
                    break
                }
            }
        }

        var res = [[Int]]()
        while let pair = maxHeap.popMax() {
            res.append([pair.u, pair.v])
        }
        return res
    }
}
```

```rust
impl Solution {
    pub fn k_smallest_pairs(nums1: Vec<i32>, nums2: Vec<i32>, k: i32) -> Vec<Vec<i32>> {
        let k = k as usize;
        let mut max_heap = BinaryHeap::new();

        for i in 0..nums1.len().min(k) {
            for j in 0..nums2.len().min(k) {
                let sum = nums1[i] as i64 + nums2[j] as i64;
                if max_heap.len() < k {
                    max_heap.push((sum, nums1[i], nums2[j]));
                } else if sum < max_heap.peek().unwrap().0 {
                    max_heap.pop();
                    max_heap.push((sum, nums1[i], nums2[j]));
                } else {
                    break;
                }
            }
        }

        max_heap.into_iter().map(|(_, u, v)| vec![u, v]).collect()
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[]} nums1
     * @param {number[]} nums2
     * @param {number} k
     * @return {number[][]}
     */
    kSmallestPairs(nums1: number[], nums2: number[], k: number): number[][] {
        const maxHeap = new PriorityQueue((a: number[], b: number[]) => b[0] - a[0]);

        for (let i = 0; i < Math.min(nums1.length, k); i++) {
            for (let j = 0; j < Math.min(nums2.length, k); j++) {
                const sum = nums1[i] + nums2[j];
                if (maxHeap.size() < k) {
                    maxHeap.push([sum, nums1[i], nums2[j]]);
                } else if (sum < maxHeap.front()[0]) {
                    maxHeap.pop();
                    maxHeap.push([sum, nums1[i], nums2[j]]);
                } else {
                    break;
                }
            }
        }

        const res: number[][] = [];
        while (maxHeap.size() > 0) {
            const [, u, v] = maxHeap.pop();
            res.push([u, v]);
        }
        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(\min(n, k) \cdot \min(m, k) \cdot \log k)$
- Space complexity: $O(k)$

> Where $n$ is the length of `nums1`, $m$ is the length of `nums2`, and $k$ is the number of pairs requested. Space counts the output.

---

## 2. Min-Heap (Frontier Expansion)

### Intuition

Picture a grid where cell `(i, j)` holds the sum `nums1[i] + nums2[j]`. Because both arrays are sorted, every row increases from left to right. This is the same situation as merging several sorted lists, where row `i` is the list of sums `nums1[i] + nums2[0]`, `nums1[i] + nums2[1]`, and so on.

We start with the first cell of each row in a min-heap, since the first cell is the smallest in its row. The top of the heap is the smallest sum not yet taken. Each time we pop a cell `(i, j)`, we record the pair and push its right neighbor `(i, j + 1)`, which is the next smallest sum in that row. After `k` pops, we have the `k` smallest sums. Only the first `k` rows are needed, because row `k` or later has `k` smaller rows above it.

### Algorithm

1. Push `(nums1[i] + nums2[0], i, 0)` into a min-heap for each `i` from `0` to `min(n, k) - 1`.
2. While fewer than `k` pairs have been collected and the heap is not empty:
    - Pop the entry with the smallest sum and read its `i` and `j`.
    - Add `[nums1[i], nums2[j]]` to the result.
    - If `j + 1 < m`, push `(nums1[i] + nums2[j + 1], i, j + 1)`.
3. Return the result.

::tabs-start

```python
class Solution:
    def kSmallestPairs(self, nums1: List[int], nums2: List[int], k: int) -> List[List[int]]:
        min_heap = [(nums1[i] + nums2[0], i, 0) for i in range(min(len(nums1), k))]
        heapq.heapify(min_heap)
        res = []

        while min_heap and len(res) < k:
            _, i, j = heapq.heappop(min_heap)
            res.append([nums1[i], nums2[j]])
            if j + 1 < len(nums2):
                heapq.heappush(min_heap, (nums1[i] + nums2[j + 1], i, j + 1))

        return res
```

```java
public class Solution {
    public List<List<Integer>> kSmallestPairs(int[] nums1, int[] nums2, int k) {
        PriorityQueue<long[]> minHeap = new PriorityQueue<>(
            (a, b) -> Long.compare(a[0], b[0])
        );
        for (int i = 0; i < Math.min(nums1.length, k); i++) {
            minHeap.offer(new long[]{(long) nums1[i] + nums2[0], i, 0});
        }

        List<List<Integer>> res = new ArrayList<>();
        while (!minHeap.isEmpty() && res.size() < k) {
            long[] cur = minHeap.poll();
            int i = (int) cur[1], j = (int) cur[2];
            res.add(Arrays.asList(nums1[i], nums2[j]));
            if (j + 1 < nums2.length) {
                minHeap.offer(new long[]{(long) nums1[i] + nums2[j + 1], i, j + 1});
            }
        }

        return res;
    }
}
```

```cpp
class Solution {
public:
    vector<vector<int>> kSmallestPairs(vector<int>& nums1, vector<int>& nums2, int k) {
        priority_queue<tuple<long long, int, int>, vector<tuple<long long, int, int>>, greater<>> minHeap;
        for (int i = 0; i < min((int) nums1.size(), k); i++) {
            minHeap.push({(long long) nums1[i] + nums2[0], i, 0});
        }

        vector<vector<int>> res;
        while (!minHeap.empty() && (int) res.size() < k) {
            auto [sum, i, j] = minHeap.top();
            minHeap.pop();
            res.push_back({nums1[i], nums2[j]});
            if (j + 1 < (int) nums2.size()) {
                minHeap.push({(long long) nums1[i] + nums2[j + 1], i, j + 1});
            }
        }

        return res;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[]} nums1
     * @param {number[]} nums2
     * @param {number} k
     * @return {number[][]}
     */
    kSmallestPairs(nums1, nums2, k) {
        const minHeap = new PriorityQueue((a, b) => a[0] - b[0]);
        for (let i = 0; i < Math.min(nums1.length, k); i++) {
            minHeap.push([nums1[i] + nums2[0], i, 0]);
        }

        const res = [];
        while (minHeap.size() > 0 && res.length < k) {
            const [, i, j] = minHeap.pop();
            res.push([nums1[i], nums2[j]]);
            if (j + 1 < nums2.length) {
                minHeap.push([nums1[i] + nums2[j + 1], i, j + 1]);
            }
        }

        return res;
    }
}
```

```csharp
public class Solution {
    public IList<IList<int>> KSmallestPairs(int[] nums1, int[] nums2, int k) {
        PriorityQueue<(int, int), long> minHeap = new PriorityQueue<(int, int), long>();
        for (int i = 0; i < Math.Min(nums1.Length, k); i++) {
            minHeap.Enqueue((i, 0), (long) nums1[i] + nums2[0]);
        }

        IList<IList<int>> res = new List<IList<int>>();
        while (minHeap.Count > 0 && res.Count < k) {
            var (i, j) = minHeap.Dequeue();
            res.Add(new List<int> { nums1[i], nums2[j] });
            if (j + 1 < nums2.Length) {
                minHeap.Enqueue((i, j + 1), (long) nums1[i] + nums2[j + 1]);
            }
        }

        return res;
    }
}
```

```go
type MinHeap [][]int

func (h MinHeap) Len() int            { return len(h) }
func (h MinHeap) Less(i, j int) bool  { return h[i][0] < h[j][0] }
func (h MinHeap) Swap(i, j int)       { h[i], h[j] = h[j], h[i] }
func (h *MinHeap) Push(x interface{}) { *h = append(*h, x.([]int)) }
func (h *MinHeap) Pop() interface{} {
    old := *h
    n := len(old)
    x := old[n-1]
    *h = old[:n-1]
    return x
}

func kSmallestPairs(nums1 []int, nums2 []int, k int) [][]int {
    minHeap := &MinHeap{}
    for i := 0; i < min(len(nums1), k); i++ {
        *minHeap = append(*minHeap, []int{nums1[i] + nums2[0], i, 0})
    }
    heap.Init(minHeap)

    res := [][]int{}
    for minHeap.Len() > 0 && len(res) < k {
        cur := heap.Pop(minHeap).([]int)
        i, j := cur[1], cur[2]
        res = append(res, []int{nums1[i], nums2[j]})
        if j+1 < len(nums2) {
            heap.Push(minHeap, []int{nums1[i] + nums2[j+1], i, j + 1})
        }
    }

    return res
}
```

```kotlin
class Solution {
    fun kSmallestPairs(nums1: IntArray, nums2: IntArray, k: Int): List<List<Int>> {
        val minHeap = PriorityQueue<LongArray> { a, b -> a[0].compareTo(b[0]) }
        for (i in 0 until minOf(nums1.size, k)) {
            minHeap.offer(longArrayOf(nums1[i].toLong() + nums2[0], i.toLong(), 0L))
        }

        val res = mutableListOf<List<Int>>()
        while (minHeap.isNotEmpty() && res.size < k) {
            val cur = minHeap.poll()
            val i = cur[1].toInt()
            val j = cur[2].toInt()
            res.add(listOf(nums1[i], nums2[j]))
            if (j + 1 < nums2.size) {
                minHeap.offer(longArrayOf(nums1[i].toLong() + nums2[j + 1], i.toLong(), (j + 1).toLong()))
            }
        }

        return res
    }
}
```

```swift
struct Cell: Comparable {
    let sum: Int
    let i: Int
    let j: Int

    static func < (lhs: Cell, rhs: Cell) -> Bool {
        return lhs.sum < rhs.sum
    }
}

class Solution {
    func kSmallestPairs(_ nums1: [Int], _ nums2: [Int], _ k: Int) -> [[Int]] {
        var minHeap = Heap<Cell>()
        for i in 0..<min(nums1.count, k) {
            minHeap.insert(Cell(sum: nums1[i] + nums2[0], i: i, j: 0))
        }

        var res = [[Int]]()
        while res.count < k, let cur = minHeap.popMin() {
            res.append([nums1[cur.i], nums2[cur.j]])
            if cur.j + 1 < nums2.count {
                minHeap.insert(Cell(sum: nums1[cur.i] + nums2[cur.j + 1], i: cur.i, j: cur.j + 1))
            }
        }

        return res
    }
}
```

```rust
impl Solution {
    pub fn k_smallest_pairs(nums1: Vec<i32>, nums2: Vec<i32>, k: i32) -> Vec<Vec<i32>> {
        let k = k as usize;
        let mut min_heap = BinaryHeap::new();
        for i in 0..nums1.len().min(k) {
            min_heap.push(Reverse((nums1[i] as i64 + nums2[0] as i64, i, 0usize)));
        }

        let mut res = Vec::new();
        while res.len() < k {
            let Some(Reverse((_, i, j))) = min_heap.pop() else {
                break;
            };
            res.push(vec![nums1[i], nums2[j]]);
            if j + 1 < nums2.len() {
                min_heap.push(Reverse((nums1[i] as i64 + nums2[j + 1] as i64, i, j + 1)));
            }
        }

        res
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[]} nums1
     * @param {number[]} nums2
     * @param {number} k
     * @return {number[][]}
     */
    kSmallestPairs(nums1: number[], nums2: number[], k: number): number[][] {
        const minHeap = new PriorityQueue((a: number[], b: number[]) => a[0] - b[0]);
        for (let i = 0; i < Math.min(nums1.length, k); i++) {
            minHeap.push([nums1[i] + nums2[0], i, 0]);
        }

        const res: number[][] = [];
        while (minHeap.size() > 0 && res.length < k) {
            const [, i, j] = minHeap.pop();
            res.push([nums1[i], nums2[j]]);
            if (j + 1 < nums2.length) {
                minHeap.push([nums1[i] + nums2[j + 1], i, j + 1]);
            }
        }

        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(\min(n, k) + k \log \min(n, k))$
- Space complexity: $O(\min(n, k))$

> Where $n$ is the length of `nums1` and $k$ is the number of pairs requested. The heap never holds more than one cell per row. The output is not counted.

---

## Common Pitfalls

### Overflowing the Sum

Each value can be as large as $10^9$ in magnitude, so a sum can reach $2 \cdot 10^9$, and the difference of two sums (used by comparators that subtract) can overflow a 32-bit integer. Use a 64-bit type for sums, or compare with `Long.compare` or an equivalent instead of subtracting.

### Pushing Both Neighbors of a Cell

When a cell `(i, j)` is popped, pushing both `(i, j + 1)` and `(i + 1, j)` produces the same cell from two different parents and returns duplicates unless a visited set is kept. Seeding the heap with the first cell of every row and only moving right avoids duplicates without extra bookkeeping.

### Assuming Each Array Has at Least `k` Elements

The first array may have fewer than `k` elements, and the second array may be shorter than `k` too. Limit the number of rows to `min(n, k)`, and stop when the heap is empty or `k` pairs have been collected so the loop does not run past the available pairs.
