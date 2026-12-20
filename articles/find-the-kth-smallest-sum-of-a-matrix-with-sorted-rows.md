## Prerequisites

- **Min-Heaps** - Merge several sorted lists by taking the smallest available entry.
- **Dynamic Programming** - Reuse the best partial sums from previously processed rows.

---

## 1. Merge the Smallest Sums With a Min-Heap

### Intuition

After processing some rows, let `sums` hold the smallest $k$ totals we can make so far, including ties. If fewer than $k$ selections exist, keep them all.

Why can we discard the rest? Take any discarded total and fix the choices in all remaining rows. We can add those same choices to each of the $k$ retained totals. That gives $k$ complete selections whose totals are at most the discarded one. Even in a tie, the discarded total cannot change the value at rank $k$.

Now consider a new row. Choosing its element `row[j]` produces a sorted list of totals by adding it to every entry in `sums`. We can merge these lists with a min-heap, keeping just the first unused total from each list. Since the row itself is sorted, its first $k$ columns also suffice. Every later column has at least $k$ earlier alternatives with an equal or smaller value.

For `mat = [[2,5],[1,4]]` and `k = 3`, the first row gives `sums = [2,5]`. Choosing `1` from the second row produces `[3,6]`, while choosing `4` produces `[6,9]`. The heap starts with `3` and `6`. Removing `3` reveals the other `6`. The first three totals are `[3,6,6]`, so the answer is `6`.

### Algorithm

1. Initialize `sums = [0]`. There is one way to choose from zero rows, with total zero.
2. For each row, create a min-heap containing `(row[j] + sums[0], j, 0)` for its first $\min(n,k)$ columns.
3. Pop the smallest entry `(total, j, i)` and append `total` to a new list. If `i + 1` is a valid index, push `(row[j] + sums[i + 1], j, i + 1)`.
4. Repeat step 3 until we have collected $k$ totals or the heap is empty. Replace `sums` with the new list and continue with the next row.
5. Return `sums[k - 1]` after the last row.

NeetCode provides Swift’s `Heap` through Swift Collections and loads `MinPriorityQueue` for JavaScript and TypeScript. In a standalone TypeScript project using the queue package’s generic types, declare `new MinPriorityQueue<number[]>(x => x[0])` and use `heap.dequeue()!` after checking the queue is nonempty.

::tabs-start

```python
class Solution:
    def kthSmallest(self, mat: List[List[int]], k: int) -> int:
        sums = [0]
        for row in mat:
            heap = [(x + sums[0], j, 0) for j, x in enumerate(row[:k])]
            heapq.heapify(heap)
            merged = []
            while heap and len(merged) < k:
                total, j, i = heapq.heappop(heap)
                merged.append(total)
                if i + 1 < len(sums):
                    heapq.heappush(heap, (row[j] + sums[i + 1], j, i + 1))
            sums = merged
        return sums[k - 1]
```

```java
class Solution {
    public int kthSmallest(int[][] mat, int k) {
        int[] sums = {0};
        for (int[] row : mat) {
            PriorityQueue<int[]> heap = new PriorityQueue<>((a, b) -> Integer.compare(a[0], b[0]));
            for (int j = 0; j < Math.min(k, row.length); j++) {
                heap.offer(new int[]{row[j] + sums[0], j, 0});
            }
            int[] merged = new int[Math.min(k, sums.length * row.length)];
            for (int p = 0; p < merged.length; p++) {
                int[] entry = heap.remove();
                merged[p] = entry[0];
                int j = entry[1], i = entry[2] + 1;
                if (i < sums.length) heap.offer(new int[]{row[j] + sums[i], j, i});
            }
            sums = merged;
        }
        return sums[k - 1];
    }
}
```

```cpp
class Solution {
public:
    int kthSmallest(vector<vector<int>>& mat, int k) {
        using Entry = array<int, 3>;
        vector<int> sums{0};
        for (const auto& row : mat) {
            priority_queue<Entry, vector<Entry>, greater<Entry>> heap;
            for (int j = 0; j < min(k, (int)row.size()); ++j) {
                heap.push({row[j] + sums[0], j, 0});
            }
            vector<int> merged;
            while (!heap.empty() && merged.size() < k) {
                auto [total, j, i] = heap.top();
                heap.pop();
                merged.push_back(total);
                if (i + 1 < sums.size()) {
                    heap.push({row[j] + sums[i + 1], j, i + 1});
                }
            }
            sums.swap(merged);
        }
        return sums[k - 1];
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[][]} mat
     * @param {number} k
     * @return {number}
     */
    kthSmallest(mat, k) {
        let sums = [0];
        for (const row of mat) {
            const heap = new MinPriorityQueue(x => x[0]);
            for (let j = 0; j < Math.min(k, row.length); j++) {
                heap.enqueue([row[j] + sums[0], j, 0]);
            }
            const merged = [];
            while (!heap.isEmpty() && merged.length < k) {
                const [total, j, i] = heap.dequeue();
                merged.push(total);
                if (i + 1 < sums.length) {
                    heap.enqueue([row[j] + sums[i + 1], j, i + 1]);
                }
            }
            sums = merged;
        }
        return sums[k - 1];
    }
}
```

```csharp
public class Solution {
    public int KthSmallest(int[][] mat, int k) {
        int[] sums = {0};
        foreach (int[] row in mat) {
            var heap = new PriorityQueue<(int, int), int>();
            for (int j = 0; j < Math.Min(k, row.Length); j++) {
                heap.Enqueue((j, 0), row[j] + sums[0]);
            }
            int[] merged = new int[Math.Min(k, sums.Length * row.Length)];
            for (int p = 0; p < merged.Length; p++) {
                var (j, i) = heap.Dequeue();
                merged[p] = row[j] + sums[i];
                if (i + 1 < sums.Length) heap.Enqueue((j, i + 1), row[j] + sums[i + 1]);
            }
            sums = merged;
        }
        return sums[k - 1];
    }
}
```

```go
type sumHeap [][3]int

func (h sumHeap) Len() int { return len(h) }
func (h sumHeap) Less(i, j int) bool { return h[i][0] < h[j][0] }
func (h sumHeap) Swap(i, j int) { h[i], h[j] = h[j], h[i] }

func (h *sumHeap) Push(value interface{}) {
    *h = append(*h, value.([3]int))
}

func (h *sumHeap) Pop() interface{} {
    last := len(*h) - 1
    value := (*h)[last]
    *h = (*h)[:last]
    return value
}

func kthSmallest(mat [][]int, k int) int {
    sums := []int{0}
    for _, row := range mat {
        h := &sumHeap{}
        for j := 0; j < len(row) && j < k; j++ {
            heap.Push(h, [3]int{row[j]+sums[0], j, 0})
        }
        merged := []int{}
        for h.Len() > 0 && len(merged) < k {
            entry := heap.Pop(h).([3]int)
            merged = append(merged, entry[0])
            j, i := entry[1], entry[2]+1
            if i < len(sums) {
                heap.Push(h, [3]int{row[j]+sums[i], j, i})
            }
        }
        sums = merged
    }
    return sums[k-1]
}
```

```kotlin
class Solution {
    fun kthSmallest(mat: Array<IntArray>, k: Int): Int {
        var sums = intArrayOf(0)
        for (row in mat) {
            val heap = PriorityQueue<IntArray>(compareBy { it[0] })
            for (j in 0 until minOf(k, row.size)) {
                heap.offer(intArrayOf(row[j] + sums[0], j, 0))
            }
            val merged = IntArray(minOf(k, row.size * sums.size))
            for (p in merged.indices) {
                val (total, j, i) = heap.remove()
                merged[p] = total
                if (i + 1 < sums.size) {
                    heap.offer(intArrayOf(row[j] + sums[i + 1], j, i + 1))
                }
            }
            sums = merged
        }
        return sums[k - 1]
    }
}
```

```swift
class Solution {
    func kthSmallest(_ mat: [[Int]], _ k: Int) -> Int {
        struct Entry: Comparable {
            let sum: Int
            let j: Int
            let i: Int

            static func < (a: Entry, b: Entry) -> Bool {
                (a.sum, a.j, a.i) < (b.sum, b.j, b.i)
            }
        }
        var sums = [0]
        for row in mat {
            var heap = Heap<Entry>()
            for j in 0..<min(k, row.count) {
                heap.insert(Entry(sum: row[j] + sums[0], j: j, i: 0))
            }
            var merged = [Int]()
            while !heap.isEmpty && merged.count < k {
                let entry = heap.removeMin()
                merged.append(entry.sum)
                let j = entry.j, i = entry.i + 1
                if i < sums.count {
                    heap.insert(Entry(sum: row[j] + sums[i], j: j, i: i))
                }
            }
            sums = merged
        }
        return sums[k - 1]
    }
}
```

```rust
impl Solution {
    pub fn kth_smallest(mat: Vec<Vec<i32>>, k: i32) -> i32 {
        use std::cmp::Reverse;
        let k = k as usize;
        let mut sums = vec![0];
        for row in mat {
            let mut heap = BinaryHeap::new();
            for (j, &x) in row.iter().take(k).enumerate() {
                heap.push(Reverse((x + sums[0], j, 0usize)));
            }
            let mut merged = Vec::new();
            while merged.len() < k {
                let Some(Reverse((total, j, i))) = heap.pop() else { break };
                merged.push(total);
                if i + 1 < sums.len() {
                    heap.push(Reverse((row[j] + sums[i + 1], j, i + 1)));
                }
            }
            sums = merged;
        }
        sums[k - 1]
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[][]} mat
     * @param {number} k
     * @return {number}
     */
    kthSmallest(mat: number[][], k: number): number {
        let sums = [0];
        for (const row of mat) {
            const heap = new MinPriorityQueue(x => x[0]);
            for (let j = 0; j < Math.min(k, row.length); j++) {
                heap.enqueue([row[j] + sums[0], j, 0]);
            }
            const merged = [];
            while (!heap.isEmpty() && merged.length < k) {
                const [total, j, i] = heap.dequeue();
                merged.push(total);
                if (i + 1 < sums.length) {
                    heap.enqueue([row[j] + sums[i + 1], j, i + 1]);
                }
            }
            sums = merged;
        }
        return sums[k - 1];
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity is $O(mk \log(1+\min(n,k)))$. Each row requires at most $k$ removals and $2k$ insertions into a heap of size at most $\min(n,k)$.
- Space complexity is $O(k)$ for the heap and the two lists of partial sums.

> Here $m$ is the number of rows, $n$ is the number of columns, and $k$ is the requested rank.

---

## Common Pitfalls

### Removing Duplicate Totals

In the example, `2 + 4` and `5 + 1` are different selections. Removing one copy of `6` would incorrectly move `9` to rank three.

### Assuming Every Merge Produces k Totals

Early rows may offer very few selections. Stop when the heap empties and use the actual length of `sums` when advancing each list.
