## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Heaps / Priority Queues** - Repeatedly extracting the two smallest elements in $O(\log n)$ time
- **Greedy Algorithms (Huffman Coding)** - Merging the two smallest subproblems bottom-up to minimize maximum weighted depth
- **Dynamic Programming** - Modeling state transitions over remaining blocks and available workers
- **Binary Search on Answer** - Testing whether a candidate total time is achievable

---

## 1. Bottom-Up Dynamic Programming (Space-Optimized)

### Intuition

It is always optimal to assign larger blocks to workers earlier (with fewer prior splits), so we first sort `blocks` in descending order. Suppose we still need to build `blocks[i..n-1]` (there are `rem = n - i` blocks left) and currently have `w` workers available.

- If `w >= rem`, every remaining block can be started immediately in parallel, taking `blocks[i]` time (the largest remaining block).
- If `w == 0`, we cannot finish the remaining blocks (`INF`).
- Otherwise (`1 <= w < rem`), we have two choices:
    1. **Build `blocks[i]` now** with one worker, leaving `w - 1` workers to handle `blocks[i + 1..n - 1]` simultaneously: total time `max(blocks[i], dp[i + 1][w - 1])`.
    2. **Split all `w` workers**, paying `split` time and reaching `min(2 * w, rem)` workers for the same suffix `blocks[i..n - 1]`: total time `split + dp[i][min(2 * w, rem)]`.

Because assigning a worker in choice 1 does not advance the start time for the remaining `w - 1` workers, mixed schedules (where some workers build and others split at the same time) are automatically covered by taking choice 1 followed by choice 2. Notice also that row `i` only depends on larger worker counts in row `i` (`min(2 * w, rem)`) and smaller worker counts in row `i + 1` (`w - 1`), so iterating `w` downward lets us compress the DP table to a single 1D array.

### Algorithm

1. Copy and sort `blocks` in descending order. Let `n = len(blocks)`.
2. Create a 1D array `dp` of size `n + 1` where `dp[0] = INF` (impossible with `0` workers).
3. Iterate `i` from `n - 1` down to `0`:
    - Let `rem = n - i`.
    - Set `dp[rem] = blocks[i]` (with `rem` workers, all remaining blocks run in parallel).
    - For `w` from `rem - 1` down to `1`:
        - `work = max(blocks[i], dp[w - 1])`
        - `splitTime = split + dp[min(2 * w, rem)]`
        - `dp[w] = min(work, splitTime)`
4. Return `dp[1]` (starting with `1` worker for all `n` blocks).

::tabs-start

```python
class Solution:
    def minBuildTime(self, blocks: List[int], split: int) -> int:
        sorted_blocks = sorted(blocks, reverse=True)
        n = len(sorted_blocks)
        INF = 10**9
        dp = [0] * (n + 1)
        dp[0] = INF

        for i in range(n - 1, -1, -1):
            rem = n - i
            dp[rem] = sorted_blocks[i]
            for w in range(rem - 1, 0, -1):
                work = max(sorted_blocks[i], dp[w - 1])
                split_time = split + dp[min(2 * w, rem)]
                dp[w] = min(work, split_time)

        return dp[1]
```

```java
class Solution {
    public int minBuildTime(int[] blocks, int split) {
        int n = blocks.length;
        int[] sorted = blocks.clone();
        Arrays.sort(sorted);
        for (int l = 0, r = n - 1; l < r; l++, r--) {
            int tmp = sorted[l];
            sorted[l] = sorted[r];
            sorted[r] = tmp;
        }

        int INF = 1_000_000_000;
        int[] dp = new int[n + 1];
        dp[0] = INF;

        for (int i = n - 1; i >= 0; i--) {
            int rem = n - i;
            dp[rem] = sorted[i];
            for (int w = rem - 1; w >= 1; w--) {
                int work = Math.max(sorted[i], dp[w - 1]);
                int splitTime = split + dp[Math.min(2 * w, rem)];
                dp[w] = Math.min(work, splitTime);
            }
        }

        return dp[1];
    }
}
```

```cpp
class Solution {
public:
    int minBuildTime(vector<int>& blocks, int split) {
        vector<int> sorted = blocks;
        sort(sorted.begin(), sorted.end(), greater<int>());
        int n = sorted.size();
        const int INF = 1e9;
        vector<int> dp(n + 1, 0);
        dp[0] = INF;

        for (int i = n - 1; i >= 0; i--) {
            int rem = n - i;
            dp[rem] = sorted[i];
            for (int w = rem - 1; w >= 1; w--) {
                int work = max(sorted[i], dp[w - 1]);
                int splitTime = split + dp[min(2 * w, rem)];
                dp[w] = min(work, splitTime);
            }
        }

        return dp[1];
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[]} blocks
     * @param {number} split
     * @return {number}
     */
    minBuildTime(blocks, split) {
        const sorted = [...blocks].sort((a, b) => b - a);
        const n = sorted.length;
        const INF = 1e9;
        const dp = new Int32Array(n + 1);
        dp[0] = INF;

        for (let i = n - 1; i >= 0; i--) {
            const rem = n - i;
            dp[rem] = sorted[i];
            for (let w = rem - 1; w >= 1; w--) {
                const work = Math.max(sorted[i], dp[w - 1]);
                const splitTime = split + dp[Math.min(2 * w, rem)];
                dp[w] = Math.min(work, splitTime);
            }
        }

        return dp[1];
    }
}
```

```csharp
public class Solution {
    public int MinBuildTime(int[] blocks, int split) {
        int n = blocks.Length;
        int[] sorted = (int[])blocks.Clone();
        Array.Sort(sorted, (a, b) => b.CompareTo(a));

        const int INF = 1_000_000_000;
        int[] dp = new int[n + 1];
        dp[0] = INF;

        for (int i = n - 1; i >= 0; i--) {
            int rem = n - i;
            dp[rem] = sorted[i];
            for (int w = rem - 1; w >= 1; w--) {
                int work = Math.Max(sorted[i], dp[w - 1]);
                int splitTime = split + dp[Math.Min(2 * w, rem)];
                dp[w] = Math.Min(work, splitTime);
            }
        }

        return dp[1];
    }
}
```

```go
func minBuildTime(blocks []int, split int) int {
    n := len(blocks)
    sorted := append([]int(nil), blocks...)
    sort.Slice(sorted, func(i, j int) bool {
        return sorted[i] > sorted[j]
    })

    const inf = 1_000_000_000
    dp := make([]int, n+1)
    dp[0] = inf

    for i := n - 1; i >= 0; i-- {
        rem := n - i
        dp[rem] = sorted[i]
        for w := rem - 1; w >= 1; w-- {
            work := sorted[i]
            if dp[w-1] > work {
                work = dp[w-1]
            }
            nextW := 2 * w
            if nextW > rem {
                nextW = rem
            }
            splitTime := split + dp[nextW]
            if work < splitTime {
                dp[w] = work
            } else {
                dp[w] = splitTime
            }
        }
    }

    return dp[1]
}
```

```kotlin
class Solution {
    fun minBuildTime(blocks: IntArray, split: Int): Int {
        val sorted = blocks.sortedArrayDescending()
        val n = sorted.size
        val inf = 1_000_000_000
        val dp = IntArray(n + 1)
        dp[0] = inf

        for (i in n - 1 downTo 0) {
            val rem = n - i
            dp[rem] = sorted[i]
            for (w in rem - 1 downTo 1) {
                val work = maxOf(sorted[i], dp[w - 1])
                val splitTime = split + dp[minOf(2 * w, rem)]
                dp[w] = minOf(work, splitTime)
            }
        }

        return dp[1]
    }
}
```

```swift
class Solution {
    func minBuildTime(_ blocks: [Int], _ split: Int) -> Int {
        let sorted = blocks.sorted(by: >)
        let n = sorted.count
        let inf = 1_000_000_000
        var dp = Array(repeating: 0, count: n + 1)
        dp[0] = inf

        for i in stride(from: n - 1, through: 0, by: -1) {
            let rem = n - i
            dp[rem] = sorted[i]
            if rem > 1 {
                for w in stride(from: rem - 1, through: 1, by: -1) {
                    let work = max(sorted[i], dp[w - 1])
                    let splitTime = split + dp[min(2 * w, rem)]
                    dp[w] = min(work, splitTime)
                }
            }
        }

        return dp[1]
    }
}
```

```rust
impl Solution {
    pub fn min_build_time(blocks: Vec<i32>, split: i32) -> i32 {
        let mut sorted = blocks;
        sorted.sort_unstable_by(|a, b| b.cmp(a));
        let n = sorted.len();
        let inf = 1_000_000_000;
        let mut dp = vec![0; n + 1];
        dp[0] = inf;

        for i in (0..n).rev() {
            let rem = n - i;
            dp[rem] = sorted[i];
            for w in (1..rem).rev() {
                let work = sorted[i].max(dp[w - 1]);
                let split_time = split + dp[(2 * w).min(rem)];
                dp[w] = work.min(split_time);
            }
        }

        dp[1]
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[]} blocks
     * @param {number} split
     * @return {number}
     */
    minBuildTime(blocks: number[], split: number): number {
        const sorted = [...blocks].sort((a, b) => b - a);
        const n = sorted.length;
        const INF = 1e9;
        const dp = new Int32Array(n + 1);
        dp[0] = INF;

        for (let i = n - 1; i >= 0; i--) {
            const rem = n - i;
            dp[rem] = sorted[i];
            for (let w = rem - 1; w >= 1; w--) {
                const work = Math.max(sorted[i], dp[w - 1]);
                const splitTime = split + dp[Math.min(2 * w, rem)];
                dp[w] = Math.min(work, splitTime);
            }
        }

        return dp[1];
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n^2)$
- Space complexity: $O(n)$

> Where $n$ is the number of blocks.

---

## 2. Binary Search on Answer

### Intuition

If all blocks can be built within total time $T$, then they can also be built within any time $T' > T$, so the feasibility predicate is monotonic. For a fixed deadline $T$, a block of duration $b$ must begin after at most $d = \lfloor (T - b) / \text{split} \rfloor$ splits.

Sorting `blocks` in descending order puts the strictest (smallest) allowed split depth first. Starting with `1` worker at split depth `0`, we advance the split depth greedily up to the current block's limit `d` (doubling the available workers on each split, stopping once `workers >= remaining`), then assign one worker to that block. If we ever run out of workers before assigning all blocks, $T$ is infeasible.

### Algorithm

1. Sort `blocks` in descending order.
2. Compute the search range:
    - `lo = blocks[0]` (we need at least as long as the largest block).
    - Find the smallest `maxSplits` such that `2^maxSplits >= n`, and set `hi = blocks[0] + split * maxSplits`.
3. Define `canFinish(limit)`:
    - Start with `workers = 1`, `depth = 0`, and `rem = n`.
    - For each block duration `b` in descending order:
        - Let `maxDepth = (limit - b) / split`.
        - While `depth < maxDepth` and `workers < rem`, double `workers` and increment `depth`.
        - If `workers == 0`, return `false`.
        - Decrement `workers` and `rem` by `1`.
    - Return `true`.
4. Binary search `[lo, hi]` for the smallest `limit` where `canFinish(limit)` is `true`, and return `lo`.

::tabs-start

```python
class Solution:
    def minBuildTime(self, blocks: List[int], split: int) -> int:
        sorted_blocks = sorted(blocks, reverse=True)
        n = len(sorted_blocks)

        max_splits = 0
        while (1 << max_splits) < n:
            max_splits += 1

        lo = sorted_blocks[0]
        hi = sorted_blocks[0] + split * max_splits

        def can_finish(limit: int) -> bool:
            workers = 1
            depth = 0
            rem = n
            for b in sorted_blocks:
                max_depth = (limit - b) // split
                while depth < max_depth and workers < rem:
                    workers *= 2
                    depth += 1
                if workers == 0:
                    return False
                workers -= 1
                rem -= 1
            return True

        while lo < hi:
            mid = (lo + hi) // 2
            if can_finish(mid):
                hi = mid
            else:
                lo = mid + 1

        return lo
```

```java
class Solution {
    public int minBuildTime(int[] blocks, int split) {
        int n = blocks.length;
        int[] sorted = blocks.clone();
        Arrays.sort(sorted);
        for (int l = 0, r = n - 1; l < r; l++, r--) {
            int tmp = sorted[l];
            sorted[l] = sorted[r];
            sorted[r] = tmp;
        }

        int maxSplits = 0;
        while ((1 << maxSplits) < n) {
            maxSplits++;
        }

        int lo = sorted[0];
        int hi = sorted[0] + split * maxSplits;

        while (lo < hi) {
            int mid = lo + (hi - lo) / 2;
            if (canFinish(sorted, split, mid)) {
                hi = mid;
            } else {
                lo = mid + 1;
            }
        }

        return lo;
    }

    private boolean canFinish(int[] sorted, int split, int limit) {
        int workers = 1;
        int depth = 0;
        int rem = sorted.length;
        for (int b : sorted) {
            int maxDepth = (limit - b) / split;
            while (depth < maxDepth && workers < rem) {
                workers *= 2;
                depth++;
            }
            if (workers == 0) {
                return false;
            }
            workers--;
            rem--;
        }
        return true;
    }
}
```

```cpp
class Solution {
public:
    int minBuildTime(vector<int>& blocks, int split) {
        vector<int> sorted = blocks;
        sort(sorted.begin(), sorted.end(), greater<int>());
        int n = sorted.size();

        int maxSplits = 0;
        while ((1 << maxSplits) < n) {
            maxSplits++;
        }

        int lo = sorted[0];
        int hi = sorted[0] + split * maxSplits;

        auto canFinish = [&](int limit) -> bool {
            int workers = 1;
            int depth = 0;
            int rem = n;
            for (int b : sorted) {
                int maxDepth = (limit - b) / split;
                while (depth < maxDepth && workers < rem) {
                    workers *= 2;
                    depth++;
                }
                if (workers == 0) {
                    return false;
                }
                workers--;
                rem--;
            }
            return true;
        };

        while (lo < hi) {
            int mid = lo + (hi - lo) / 2;
            if (canFinish(mid)) {
                hi = mid;
            } else {
                lo = mid + 1;
            }
        }

        return lo;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[]} blocks
     * @param {number} split
     * @return {number}
     */
    minBuildTime(blocks, split) {
        const sorted = [...blocks].sort((a, b) => b - a);
        const n = sorted.length;

        let maxSplits = 0;
        while (1 << maxSplits < n) {
            maxSplits++;
        }

        let lo = sorted[0];
        let hi = sorted[0] + split * maxSplits;

        const canFinish = limit => {
            let workers = 1;
            let depth = 0;
            let rem = n;
            for (const b of sorted) {
                const maxDepth = Math.floor((limit - b) / split);
                while (depth < maxDepth && workers < rem) {
                    workers *= 2;
                    depth++;
                }
                if (workers === 0) return false;
                workers--;
                rem--;
            }
            return true;
        };

        while (lo < hi) {
            const mid = Math.floor((lo + hi) / 2);
            if (canFinish(mid)) {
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
    public int MinBuildTime(int[] blocks, int split) {
        int n = blocks.Length;
        int[] sorted = (int[])blocks.Clone();
        Array.Sort(sorted, (a, b) => b.CompareTo(a));

        int maxSplits = 0;
        while ((1 << maxSplits) < n) {
            maxSplits++;
        }

        int lo = sorted[0];
        int hi = sorted[0] + split * maxSplits;

        while (lo < hi) {
            int mid = lo + (hi - lo) / 2;
            if (CanFinish(sorted, split, mid)) {
                hi = mid;
            } else {
                lo = mid + 1;
            }
        }

        return lo;
    }

    private bool CanFinish(int[] sorted, int split, int limit) {
        int workers = 1;
        int depth = 0;
        int rem = sorted.Length;
        foreach (int b in sorted) {
            int maxDepth = (limit - b) / split;
            while (depth < maxDepth && workers < rem) {
                workers *= 2;
                depth++;
            }
            if (workers == 0) {
                return false;
            }
            workers--;
            rem--;
        }
        return true;
    }
}
```

```go
func minBuildTime(blocks []int, split int) int {
    n := len(blocks)
    sorted := append([]int(nil), blocks...)
    sort.Slice(sorted, func(i, j int) bool {
        return sorted[i] > sorted[j]
    })

    maxSplits := 0
    for (1 << maxSplits) < n {
        maxSplits++
    }

    lo := sorted[0]
    hi := sorted[0] + split*maxSplits

    canFinish := func(limit int) bool {
        workers := 1
        depth := 0
        rem := n
        for _, b := range sorted {
            maxDepth := (limit - b) / split
            for depth < maxDepth && workers < rem {
                workers *= 2
                depth++
            }
            if workers == 0 {
                return false
            }
            workers--
            rem--
        }
        return true
    }

    for lo < hi {
        mid := lo + (hi-lo)/2
        if canFinish(mid) {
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
    fun minBuildTime(blocks: IntArray, split: Int): Int {
        val sorted = blocks.sortedArrayDescending()
        val n = sorted.size

        var maxSplits = 0
        while ((1 shl maxSplits) < n) {
            maxSplits++
        }

        var lo = sorted[0]
        var hi = sorted[0] + split * maxSplits

        fun canFinish(limit: Int): Boolean {
            var workers = 1
            var depth = 0
            var rem = n
            for (b in sorted) {
                val maxDepth = (limit - b) / split
                while (depth < maxDepth && workers < rem) {
                    workers *= 2
                    depth++
                }
                if (workers == 0) return false
                workers--
                rem--
            }
            return true
        }

        while (lo < hi) {
            val mid = lo + (hi - lo) / 2
            if (canFinish(mid)) {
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
    func minBuildTime(_ blocks: [Int], _ split: Int) -> Int {
        let sorted = blocks.sorted(by: >)
        let n = sorted.count

        var maxSplits = 0
        while (1 << maxSplits) < n {
            maxSplits += 1
        }

        var lo = sorted[0]
        var hi = sorted[0] + split * maxSplits

        func canFinish(_ limit: Int) -> Bool {
            var workers = 1
            var depth = 0
            var rem = n
            for b in sorted {
                let maxDepth = (limit - b) / split
                while depth < maxDepth && workers < rem {
                    workers *= 2
                    depth += 1
                }
                if workers == 0 {
                    return false
                }
                workers -= 1
                rem -= 1
            }
            return true
        }

        while lo < hi {
            let mid = lo + (hi - lo) / 2
            if canFinish(mid) {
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
    pub fn min_build_time(blocks: Vec<i32>, split: i32) -> i32 {
        let mut sorted = blocks;
        sorted.sort_unstable_by(|a, b| b.cmp(a));
        let n = sorted.len();

        let mut max_splits = 0;
        while (1usize << max_splits) < n {
            max_splits += 1;
        }

        let mut lo = sorted[0];
        let mut hi = sorted[0] + split * max_splits as i32;

        let can_finish = |limit: i32| -> bool {
            let mut workers = 1usize;
            let mut depth = 0;
            let mut rem = n;
            for &b in &sorted {
                let max_depth = (limit - b) / split;
                while depth < max_depth && workers < rem {
                    workers *= 2;
                    depth += 1;
                }
                if workers == 0 {
                    return false;
                }
                workers -= 1;
                rem -= 1;
            }
            true
        };

        while lo < hi {
            let mid = lo + (hi - lo) / 2;
            if can_finish(mid) {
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
     * @param {number[]} blocks
     * @param {number} split
     * @return {number}
     */
    minBuildTime(blocks: number[], split: number): number {
        const sorted = [...blocks].sort((a, b) => b - a);
        const n = sorted.length;

        let maxSplits = 0;
        while (1 << maxSplits < n) {
            maxSplits++;
        }

        let lo = sorted[0];
        let hi = sorted[0] + split * maxSplits;

        const canFinish = (limit: number): boolean => {
            let workers = 1;
            let depth = 0;
            let rem = n;
            for (const b of sorted) {
                const maxDepth = Math.floor((limit - b) / split);
                while (depth < maxDepth && workers < rem) {
                    workers *= 2;
                    depth++;
                }
                if (workers === 0) return false;
                workers--;
                rem--;
            }
            return true;
        };

        while (lo < hi) {
            const mid = Math.floor((lo + hi) / 2);
            if (canFinish(mid)) {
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

- Time complexity: $O(n \log n + n \log(\text{split} \cdot \log n))$
- Space complexity: $O(n)$

> Where $n$ is the number of blocks. Sorting takes $O(n \log n)$ time, and the binary search range has width $\text{split} \cdot \lceil \log_2 n \rceil$.

---

## 3. Greedy + Min-Heap (Huffman's Algorithm)

### Intuition

Any valid schedule corresponds to a full binary tree with `n` leaves (one per block), where each internal node represents a worker splitting into two at cost `split`. The total time of the schedule is the maximum root-to-leaf cost `blocks[i] + depth[i] * split` over all leaves.

Think bottom-up instead of top-down: if we merge two subtrees taking times `x` and `y` (`x <= y`) under a single parent split, the combined subtree requires `max(x, y) + split = y + split` time and uses one worker instead of two. Just like Huffman coding, greedily pairing the two smallest subtrees at every step minimizes the final root cost — pairing any larger subtree deeper in the tree can only increase or preserve the maximum cost.

### Algorithm

1. Push all values from `blocks` into a min-heap.
2. While the min-heap contains more than one element:
    - Pop the smallest element `x` (discarded, since `max(x, y) = y`).
    - Pop the second smallest element `y`.
    - Push `y + split` back into the min-heap.
3. Return the single remaining element in the min-heap.

::tabs-start

```python
class Solution:
    def minBuildTime(self, blocks: List[int], split: int) -> int:
        min_heap = blocks[:]
        heapq.heapify(min_heap)

        while len(min_heap) > 1:
            heapq.heappop(min_heap)
            second = heapq.heappop(min_heap)
            heapq.heappush(min_heap, second + split)

        return min_heap[0]
```

```java
class Solution {
    public int minBuildTime(int[] blocks, int split) {
        PriorityQueue<Integer> minHeap = new PriorityQueue<>();
        for (int b : blocks) {
            minHeap.offer(b);
        }

        while (minHeap.size() > 1) {
            minHeap.poll();
            int second = minHeap.poll();
            minHeap.offer(second + split);
        }

        return minHeap.peek();
    }
}
```

```cpp
class Solution {
public:
    int minBuildTime(vector<int>& blocks, int split) {
        priority_queue<int, vector<int>, greater<int>> minHeap(
            blocks.begin(), blocks.end()
        );

        while (minHeap.size() > 1) {
            minHeap.pop();
            int second = minHeap.top();
            minHeap.pop();
            minHeap.push(second + split);
        }

        return minHeap.top();
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[]} blocks
     * @param {number} split
     * @return {number}
     */
    minBuildTime(blocks, split) {
        const minHeap = new MinPriorityQueue();
        for (const b of blocks) {
            minHeap.enqueue(b);
        }

        while (minHeap.size() > 1) {
            minHeap.dequeue();
            const second = minHeap.dequeue();
            minHeap.enqueue(second + split);
        }

        return minHeap.front();
    }
}
```

```csharp
public class Solution {
    public int MinBuildTime(int[] blocks, int split) {
        var minHeap = new PriorityQueue<int, int>();
        foreach (int b in blocks) {
            minHeap.Enqueue(b, b);
        }

        while (minHeap.Count > 1) {
            minHeap.Dequeue();
            int second = minHeap.Dequeue();
            int merged = second + split;
            minHeap.Enqueue(merged, merged);
        }

        return minHeap.Peek();
    }
}
```

```go
type intMinHeap []int

func (h intMinHeap) Len() int           { return len(h) }
func (h intMinHeap) Less(i, j int) bool { return h[i] < h[j] }
func (h intMinHeap) Swap(i, j int)      { h[i], h[j] = h[j], h[i] }
func (h *intMinHeap) Push(x any)        { *h = append(*h, x.(int)) }
func (h *intMinHeap) Pop() any {
    old := *h
    n := len(old)
    x := old[n-1]
    *h = old[:n-1]
    return x
}

func minBuildTime(blocks []int, split int) int {
    h := make(intMinHeap, len(blocks))
    copy(h, blocks)
    heap.Init(&h)

    for h.Len() > 1 {
        heap.Pop(&h)
        second := heap.Pop(&h).(int)
        heap.Push(&h, second+split)
    }

    return h[0]
}
```

```kotlin
class Solution {
    fun minBuildTime(blocks: IntArray, split: Int): Int {
        val minHeap = PriorityQueue<Int>()
        for (b in blocks) {
            minHeap.offer(b)
        }

        while (minHeap.size > 1) {
            minHeap.poll()
            val second = minHeap.poll()
            minHeap.offer(second + split)
        }

        return minHeap.peek()
    }
}
```

```swift
class Solution {
    private struct MinHeap {
        var data = [Int]()

        var count: Int { data.count }
        var peek: Int { data[0] }

        mutating func push(_ val: Int) {
            data.append(val)
            var i = data.count - 1
            while i > 0 {
                let p = (i - 1) / 2
                if data[p] <= data[i] { break }
                data.swapAt(p, i)
                i = p
            }
        }

        mutating func pop() -> Int {
            let top = data[0]
            let last = data.removeLast()
            if !data.isEmpty {
                data[0] = last
                var i = 0
                while i * 2 + 1 < data.count {
                    var j = i * 2 + 1
                    if j + 1 < data.count && data[j + 1] < data[j] {
                        j += 1
                    }
                    if data[i] <= data[j] { break }
                    data.swapAt(i, j)
                    i = j
                }
            }
            return top
        }
    }

    func minBuildTime(_ blocks: [Int], _ split: Int) -> Int {
        var minHeap = MinHeap()
        for b in blocks {
            minHeap.push(b)
        }

        while minHeap.count > 1 {
            _ = minHeap.pop()
            let second = minHeap.pop()
            minHeap.push(second + split)
        }

        return minHeap.peek
    }
}
```

```rust
impl Solution {
    pub fn min_build_time(blocks: Vec<i32>, split: i32) -> i32 {
        let mut min_heap: BinaryHeap<Reverse<i32>> =
            blocks.into_iter().map(Reverse).collect();

        while min_heap.len() > 1 {
            min_heap.pop();
            let Reverse(second) = min_heap.pop().unwrap();
            min_heap.push(Reverse(second + split));
        }

        min_heap.pop().unwrap().0
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[]} blocks
     * @param {number} split
     * @return {number}
     */
    minBuildTime(blocks: number[], split: number): number {
        const minHeap = new MinPriorityQueue();
        for (const b of blocks) {
            minHeap.enqueue(b);
        }

        while (minHeap.size() > 1) {
            minHeap.dequeue();
            const second = minHeap.dequeue();
            minHeap.enqueue(second + split);
        }

        return minHeap.front();
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n \log n)$
- Space complexity: $O(n)$

> Where $n$ is the number of blocks. The loop runs $n - 1$ times, each performing $O(\log n)$ heap operations.

---

## Common Pitfalls

### Summing Instead of Taking the Maximum When Merging

In standard Huffman coding, merging two subtrees produces `x + y`. Here, two workers build the two subtrees in parallel after splitting, so the combined subtree takes `max(x, y) + split`, not `x + y + split`.

### Splitting Before Checking Single-Block Base Case

When `blocks` has length `1`, the initial worker builds that block immediately without ever splitting, so the answer is simply `blocks[0]`. Always ensure the heap loop condition is `size > 1` (and the DP/binary search handles `n == 1` with zero splits).

### Iterating Worker Count Upward in Space-Optimized DP

In the 1D DP approach, `dp[w]` reads `dp[w - 1]` from the previous row (`i + 1`) and `dp[min(2 * w, rem)]` from the current row (`i`). Iterating `w` from `1` up to `rem - 1` overwrites `dp[w - 1]` too early and uses stale values for `dp[min(2 * w, rem)]` — always iterate `w` downward from `rem - 1` to `1`.
