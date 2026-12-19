## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Heap / Priority Queue** - Repeatedly extracting the smallest element from a changing collection in $O(\log n)$
- **Binary Search on the Answer** - Searching over a range of values instead of over indices, using a monotonic counting function
- **Two Pointers on a Sorted Matrix** - Walking a staircase path through a matrix whose rows and columns are sorted

---

## 1. Min-Heap (Merge Sorted Rows)

### Intuition

Every row of the matrix is already sorted, so the problem looks like merging `n` sorted lists and stopping at the `k`-th element. A min-heap makes that merge cheap: it always holds the next unused value from each row, so its top is the smallest value not yet taken.

Because every column is sorted too, the smallest value in a row can never be smaller than the value above it, which means we only ever need to seed the heap with the first cell of each of the first `min(n, k)` rows. Each time we pop a value `matrix[r][c]`, we push its right neighbor `matrix[r][c + 1]` from the same row. After `k` pops, the last value popped is the answer. Only `O(min(n, k))` entries are ever in the heap, so memory stays well below $n^2$.

### Algorithm

1. Create a min-heap that stores `(value, row, col)` and orders by `value`.
2. Push `(matrix[r][0], r, 0)` for each row `r` from `0` to `min(n, k) - 1`.
3. Repeat `k - 1` times:
    - Pop the smallest entry `(value, r, c)`.
    - If `c + 1 < n`, push `(matrix[r][c + 1], r, c + 1)`.
4. The top of the heap is now the `k`-th smallest value. Return it.

::tabs-start

```python
class Solution:
    def kthSmallest(self, matrix: List[List[int]], k: int) -> int:
        n = len(matrix)
        min_heap = []
        for r in range(min(n, k)):
            heapq.heappush(min_heap, (matrix[r][0], r, 0))

        for _ in range(k - 1):
            val, r, c = heapq.heappop(min_heap)
            if c + 1 < n:
                heapq.heappush(min_heap, (matrix[r][c + 1], r, c + 1))

        return min_heap[0][0]
```

```java
public class Solution {
    public int kthSmallest(int[][] matrix, int k) {
        int n = matrix.length;
        PriorityQueue<int[]> minHeap = new PriorityQueue<>((a, b) -> Integer.compare(a[0], b[0]));
        for (int r = 0; r < Math.min(n, k); r++) {
            minHeap.offer(new int[]{matrix[r][0], r, 0});
        }

        for (int i = 0; i < k - 1; i++) {
            int[] cur = minHeap.poll();
            int r = cur[1], c = cur[2];
            if (c + 1 < n) {
                minHeap.offer(new int[]{matrix[r][c + 1], r, c + 1});
            }
        }

        return minHeap.peek()[0];
    }
}
```

```cpp
class Solution {
public:
    int kthSmallest(vector<vector<int>>& matrix, int k) {
        int n = matrix.size();
        priority_queue<tuple<int, int, int>, vector<tuple<int, int, int>>, greater<>> minHeap;
        for (int r = 0; r < min(n, k); r++) {
            minHeap.push({matrix[r][0], r, 0});
        }

        for (int i = 0; i < k - 1; i++) {
            auto [val, r, c] = minHeap.top();
            minHeap.pop();
            if (c + 1 < n) {
                minHeap.push({matrix[r][c + 1], r, c + 1});
            }
        }

        return get<0>(minHeap.top());
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[][]} matrix
     * @param {number} k
     * @return {number}
     */
    kthSmallest(matrix, k) {
        const n = matrix.length;
        const minHeap = new PriorityQueue((a, b) => a[0] - b[0]);
        for (let r = 0; r < Math.min(n, k); r++) {
            minHeap.push([matrix[r][0], r, 0]);
        }

        for (let i = 0; i < k - 1; i++) {
            const [val, r, c] = minHeap.pop();
            if (c + 1 < n) {
                minHeap.push([matrix[r][c + 1], r, c + 1]);
            }
        }

        return minHeap.front()[0];
    }
}
```

```csharp
public class Solution {
    public int KthSmallest(int[][] matrix, int k) {
        int n = matrix.Length;
        var minHeap = new PriorityQueue<(int r, int c), int>();
        for (int r = 0; r < Math.Min(n, k); r++) {
            minHeap.Enqueue((r, 0), matrix[r][0]);
        }

        for (int i = 0; i < k - 1; i++) {
            var (r, c) = minHeap.Dequeue();
            if (c + 1 < n) {
                minHeap.Enqueue((r, c + 1), matrix[r][c + 1]);
            }
        }

        var (topR, topC) = minHeap.Peek();
        return matrix[topR][topC];
    }
}
```

```go
import "container/heap"

type Cell struct {
    val, r, c int
}

type MinHeap []Cell

func (h MinHeap) Len() int           { return len(h) }
func (h MinHeap) Less(i, j int) bool { return h[i].val < h[j].val }
func (h MinHeap) Swap(i, j int)      { h[i], h[j] = h[j], h[i] }
func (h *MinHeap) Push(x interface{}) { *h = append(*h, x.(Cell)) }
func (h *MinHeap) Pop() interface{} {
    old := *h
    n := len(old)
    x := old[n-1]
    *h = old[:n-1]
    return x
}

func kthSmallest(matrix [][]int, k int) int {
    n := len(matrix)
    minHeap := &MinHeap{}
    for r := 0; r < n && r < k; r++ {
        heap.Push(minHeap, Cell{matrix[r][0], r, 0})
    }

    for i := 0; i < k-1; i++ {
        cur := heap.Pop(minHeap).(Cell)
        if cur.c+1 < n {
            heap.Push(minHeap, Cell{matrix[cur.r][cur.c+1], cur.r, cur.c + 1})
        }
    }

    return (*minHeap)[0].val
}
```

```kotlin
class Solution {
    fun kthSmallest(matrix: Array<IntArray>, k: Int): Int {
        val n = matrix.size
        val minHeap = PriorityQueue<IntArray>(compareBy { it[0] })
        for (r in 0 until minOf(n, k)) {
            minHeap.offer(intArrayOf(matrix[r][0], r, 0))
        }

        repeat(k - 1) {
            val cur = minHeap.poll()
            val r = cur[1]
            val c = cur[2]
            if (c + 1 < n) {
                minHeap.offer(intArrayOf(matrix[r][c + 1], r, c + 1))
            }
        }

        return minHeap.peek()[0]
    }
}
```

```swift
class Solution {
    func kthSmallest(_ matrix: [[Int]], _ k: Int) -> Int {
        let n = matrix.count
        var heap: [(val: Int, r: Int, c: Int)] = []

        func push(_ item: (val: Int, r: Int, c: Int)) {
            heap.append(item)
            var i = heap.count - 1
            while i > 0 {
                let parent = (i - 1) / 2
                if heap[parent].val <= heap[i].val { break }
                heap.swapAt(parent, i)
                i = parent
            }
        }

        func pop() {
            heap.swapAt(0, heap.count - 1)
            heap.removeLast()
            var i = 0
            while true {
                let left = 2 * i + 1
                let right = 2 * i + 2
                var smallest = i
                if left < heap.count && heap[left].val < heap[smallest].val { smallest = left }
                if right < heap.count && heap[right].val < heap[smallest].val { smallest = right }
                if smallest == i { break }
                heap.swapAt(i, smallest)
                i = smallest
            }
        }

        for r in 0..<min(n, k) {
            push((matrix[r][0], r, 0))
        }

        for _ in 0..<(k - 1) {
            let cur = heap[0]
            pop()
            if cur.c + 1 < n {
                push((matrix[cur.r][cur.c + 1], cur.r, cur.c + 1))
            }
        }

        return heap[0].val
    }
}
```

```rust
use std::cmp::Reverse;
use std::collections::BinaryHeap;

impl Solution {
    pub fn kth_smallest(matrix: Vec<Vec<i32>>, k: i32) -> i32 {
        let n = matrix.len();
        let k = k as usize;
        let mut min_heap = BinaryHeap::new();
        for r in 0..n.min(k) {
            min_heap.push(Reverse((matrix[r][0], r, 0usize)));
        }

        for _ in 0..k - 1 {
            let Reverse((_, r, c)) = min_heap.pop().unwrap();
            if c + 1 < n {
                min_heap.push(Reverse((matrix[r][c + 1], r, c + 1)));
            }
        }

        min_heap.peek().unwrap().0 .0
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[][]} matrix
     * @param {number} k
     * @return {number}
     */
    kthSmallest(matrix: number[][], k: number): number {
        const n = matrix.length;
        const minHeap = new PriorityQueue<number[]>((a, b) => a[0] - b[0]);
        for (let r = 0; r < Math.min(n, k); r++) {
            minHeap.push([matrix[r][0], r, 0]);
        }

        for (let i = 0; i < k - 1; i++) {
            const [val, r, c] = minHeap.pop()!;
            if (c + 1 < n) {
                minHeap.push([matrix[r][c + 1], r, c + 1]);
            }
        }

        return minHeap.front()![0];
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(\min(n, k) + k \log \min(n, k))$
- Space complexity: $O(\min(n, k))$

> Where $n$ is the number of rows (and columns) of `matrix` and $k$ is the rank of the value we want.

---

## 2. Binary Search on the Value

### Intuition

Instead of searching by position, search by value. The answer lies between the smallest value `matrix[0][0]` and the largest value `matrix[n - 1][n - 1]`. For any candidate `x`, define `countAtMost(x)` as the number of cells whose value is at most `x`. This count never decreases as `x` grows, so we can binary search for the smallest `x` with `countAtMost(x) >= k`. That `x` is always a value that actually appears in the matrix, and it is the `k`-th smallest (duplicates included).

Computing `countAtMost(x)` takes only $O(n)$ because of the sorted rows and columns. Start in the bottom-left corner. If the current cell is at most `x`, then everything above it in its column is too, so add `r + 1` to the count and move right. Otherwise the cell is too large, so move up. Each step moves one cell right or up, giving at most `2n` steps. No extra array is needed, so extra memory is constant.

### Algorithm

1. Set `lo = matrix[0][0]` and `hi = matrix[n - 1][n - 1]`.
2. While `lo < hi`:
    - Let `mid = lo + (hi - lo) / 2`.
    - Compute `countAtMost(mid)` starting from the bottom-left cell: if `matrix[r][c] <= mid`, add `r + 1` and move right (`c += 1`); otherwise move up (`r -= 1`).
    - If the count is at least `k`, set `hi = mid`. Otherwise set `lo = mid + 1`.
3. Return `lo`.

::tabs-start

```python
class Solution:
    def kthSmallest(self, matrix: List[List[int]], k: int) -> int:
        n = len(matrix)

        def count_at_most(x):
            r, c, total = n - 1, 0, 0
            while r >= 0 and c < n:
                if matrix[r][c] <= x:
                    total += r + 1
                    c += 1
                else:
                    r -= 1
            return total

        lo, hi = matrix[0][0], matrix[n - 1][n - 1]
        while lo < hi:
            mid = lo + (hi - lo) // 2
            if count_at_most(mid) >= k:
                hi = mid
            else:
                lo = mid + 1
        return lo
```

```java
public class Solution {
    public int kthSmallest(int[][] matrix, int k) {
        int n = matrix.length;
        int lo = matrix[0][0], hi = matrix[n - 1][n - 1];

        while (lo < hi) {
            int mid = lo + (hi - lo) / 2;
            if (countAtMost(matrix, mid) >= k) {
                hi = mid;
            } else {
                lo = mid + 1;
            }
        }

        return lo;
    }

    private int countAtMost(int[][] matrix, int x) {
        int n = matrix.length;
        int r = n - 1, c = 0, total = 0;
        while (r >= 0 && c < n) {
            if (matrix[r][c] <= x) {
                total += r + 1;
                c++;
            } else {
                r--;
            }
        }
        return total;
    }
}
```

```cpp
class Solution {
public:
    int kthSmallest(vector<vector<int>>& matrix, int k) {
        int n = matrix.size();
        int lo = matrix[0][0], hi = matrix[n - 1][n - 1];

        while (lo < hi) {
            int mid = lo + (hi - lo) / 2;
            if (countAtMost(matrix, mid) >= k) {
                hi = mid;
            } else {
                lo = mid + 1;
            }
        }

        return lo;
    }

private:
    int countAtMost(vector<vector<int>>& matrix, int x) {
        int n = matrix.size();
        int r = n - 1, c = 0, total = 0;
        while (r >= 0 && c < n) {
            if (matrix[r][c] <= x) {
                total += r + 1;
                c++;
            } else {
                r--;
            }
        }
        return total;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[][]} matrix
     * @param {number} k
     * @return {number}
     */
    kthSmallest(matrix, k) {
        const n = matrix.length;

        const countAtMost = (x) => {
            let r = n - 1, c = 0, total = 0;
            while (r >= 0 && c < n) {
                if (matrix[r][c] <= x) {
                    total += r + 1;
                    c++;
                } else {
                    r--;
                }
            }
            return total;
        };

        let lo = matrix[0][0], hi = matrix[n - 1][n - 1];
        while (lo < hi) {
            const mid = lo + Math.floor((hi - lo) / 2);
            if (countAtMost(mid) >= k) {
                hi = mid;
            } else {
                lo = mid + 1;
            }
        }
        return lo;
    }
}
```

```csharp
public class Solution {
    public int KthSmallest(int[][] matrix, int k) {
        int n = matrix.Length;
        int lo = matrix[0][0], hi = matrix[n - 1][n - 1];

        while (lo < hi) {
            int mid = lo + (hi - lo) / 2;
            if (CountAtMost(matrix, mid) >= k) {
                hi = mid;
            } else {
                lo = mid + 1;
            }
        }

        return lo;
    }

    private int CountAtMost(int[][] matrix, int x) {
        int n = matrix.Length;
        int r = n - 1, c = 0, total = 0;
        while (r >= 0 && c < n) {
            if (matrix[r][c] <= x) {
                total += r + 1;
                c++;
            } else {
                r--;
            }
        }
        return total;
    }
}
```

```go
func kthSmallest(matrix [][]int, k int) int {
    n := len(matrix)

    countAtMost := func(x int) int {
        r, c, total := n-1, 0, 0
        for r >= 0 && c < n {
            if matrix[r][c] <= x {
                total += r + 1
                c++
            } else {
                r--
            }
        }
        return total
    }

    lo, hi := matrix[0][0], matrix[n-1][n-1]
    for lo < hi {
        mid := lo + (hi-lo)/2
        if countAtMost(mid) >= k {
            hi = mid
        } else {
            lo = mid + 1
        }
    }
    return lo
}
```

```kotlin
class Solution {
    fun kthSmallest(matrix: Array<IntArray>, k: Int): Int {
        val n = matrix.size

        fun countAtMost(x: Int): Int {
            var r = n - 1
            var c = 0
            var total = 0
            while (r >= 0 && c < n) {
                if (matrix[r][c] <= x) {
                    total += r + 1
                    c++
                } else {
                    r--
                }
            }
            return total
        }

        var lo = matrix[0][0]
        var hi = matrix[n - 1][n - 1]
        while (lo < hi) {
            val mid = lo + (hi - lo) / 2
            if (countAtMost(mid) >= k) {
                hi = mid
            } else {
                lo = mid + 1
            }
        }
        return lo
    }
}
```

```swift
class Solution {
    func kthSmallest(_ matrix: [[Int]], _ k: Int) -> Int {
        let n = matrix.count

        func countAtMost(_ x: Int) -> Int {
            var r = n - 1
            var c = 0
            var total = 0
            while r >= 0 && c < n {
                if matrix[r][c] <= x {
                    total += r + 1
                    c += 1
                } else {
                    r -= 1
                }
            }
            return total
        }

        var lo = matrix[0][0]
        var hi = matrix[n - 1][n - 1]
        while lo < hi {
            let mid = lo + (hi - lo) / 2
            if countAtMost(mid) >= k {
                hi = mid
            } else {
                lo = mid + 1
            }
        }
        return lo
    }
}
```

```rust
impl Solution {
    pub fn kth_smallest(matrix: Vec<Vec<i32>>, k: i32) -> i32 {
        let n = matrix.len();
        let count_at_most = |x: i32| -> i32 {
            let mut r = n as i32 - 1;
            let mut c = 0usize;
            let mut total = 0;
            while r >= 0 && c < n {
                if matrix[r as usize][c] <= x {
                    total += r + 1;
                    c += 1;
                } else {
                    r -= 1;
                }
            }
            total
        };

        let mut lo = matrix[0][0];
        let mut hi = matrix[n - 1][n - 1];
        while lo < hi {
            let mid = lo + (hi - lo) / 2;
            if count_at_most(mid) >= k {
                hi = mid;
            } else {
                lo = mid + 1;
            }
        }
        lo
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[][]} matrix
     * @param {number} k
     * @return {number}
     */
    kthSmallest(matrix: number[][], k: number): number {
        const n = matrix.length;

        const countAtMost = (x: number): number => {
            let r = n - 1, c = 0, total = 0;
            while (r >= 0 && c < n) {
                if (matrix[r][c] <= x) {
                    total += r + 1;
                    c++;
                } else {
                    r--;
                }
            }
            return total;
        };

        let lo = matrix[0][0], hi = matrix[n - 1][n - 1];
        while (lo < hi) {
            const mid = lo + Math.floor((hi - lo) / 2);
            if (countAtMost(mid) >= k) {
                hi = mid;
            } else {
                lo = mid + 1;
            }
        }
        return lo;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n \log m)$
- Space complexity: $O(1)$

> Where $n$ is the number of rows (and columns) of `matrix` and $m$ is the difference between the largest and smallest values in `matrix`.

---

## Common Pitfalls

### Counting Distinct Values Instead of Positions

The `k`-th smallest value is defined by position in the sorted list of all `n^2` values, duplicates included. In the first example the sorted values are `[1,5,9,10,11,12,13,13,15]`, so the 8th value is `13`, not `15`. Deduplicating values before counting gives wrong answers.

### Returning `mid` When the Count Equals `k`

In binary search on the value, `countAtMost(mid) == k` does not mean `mid` is the answer, since `mid` might not even appear in the matrix. Keep shrinking with `hi = mid` until `lo == hi`. The loop then ends on the smallest value whose count reaches `k`, which is guaranteed to be a real matrix entry.

### Seeding the Heap With Every Cell

Pushing all `n^2` cells into the heap and popping `k` times works but breaks the memory limit of less than $O(n^2)$ extra space. Seed the heap with only the first cell of each row and push a row's next cell after popping the previous one.
