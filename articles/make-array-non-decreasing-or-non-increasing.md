## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Dynamic Programming (1D / Prefix Optimization)** - Maintaining a running prefix minimum to optimize state transitions from $O(M)$ to $O(1)$
- **Coordinate Compression** - Restricting DP states to the distinct values present in the input array
- **Priority Queue (Max-Heap) & Slope Trick** - Tracking breakpoints of a convex piecewise-linear cost function to achieve $O(n \log n)$ time

---

## 1. Dynamic Programming (Value Range)

### Intuition

Notice the symmetry between the two target orderings: turning `nums` into a non-increasing array takes the exact same minimum number of operations as turning `reversed(nums)` into a non-decreasing array. Thus, we only need a helper function `minCost(arr)` that computes the minimum operations to make an array non-decreasing, and return `min(minCost(nums), minCost(reversed(nums)))`.

Since every element satisfies `0 <= nums[i] <= 1000`, every element in an optimal non-decreasing array also stays within `[0, maxVal]`. Let `dp[v]` be the minimum cost to make the processed prefix non-decreasing such that the current element ends at value `v`. To transition when processing element `x`, the previous element can end at any value `u <= v`, so $dp_{\text{new}}[v] = \min_{0 \le u \le v} dp[u] + |x - v|$.

Sweeping `v` from `0` to `maxVal` while maintaining a running prefix minimum `best = min(best, dp[v])` lets us update `dp[v]` in place in $O(1)$ time per value.

### Algorithm

1. Find `maxVal = max(nums)` (at most `1000`).
2. Define a helper `minCost(arr)`:
   - Initialize `dp` of size `maxVal + 1` to all `0`s.
   - For each value `x` in `arr`:
     - Set `best = INF`.
     - For `v` from `0` to `maxVal`:
       - Update `best = min(best, dp[v])`.
       - Set `dp[v] = best + abs(x - v)`.
   - Return `min(dp)`.
3. Return `min(minCost(nums), minCost(reversed(nums)))`.

::tabs-start

```python
class Solution:
    def convertArray(self, nums: List[int]) -> int:
        max_val = max(nums)

        def min_cost(arr) -> int:
            dp = [0] * (max_val + 1)
            for x in arr:
                best = 10**9
                for v in range(max_val + 1):
                    if dp[v] < best:
                        best = dp[v]
                    dp[v] = best + abs(x - v)
            return min(dp)

        return min(min_cost(nums), min_cost(reversed(nums)))
```

```java
class Solution {
    public int convertArray(int[] nums) {
        int maxVal = 0;
        for (int x : nums) {
            maxVal = Math.max(maxVal, x);
        }

        int n = nums.length;
        int ans = Integer.MAX_VALUE;
        for (int dir = 0; dir < 2; dir++) {
            int[] dp = new int[maxVal + 1];
            for (int i = 0; i < n; i++) {
                int x = nums[dir == 0 ? i : n - 1 - i];
                int best = Integer.MAX_VALUE;
                for (int v = 0; v <= maxVal; v++) {
                    best = Math.min(best, dp[v]);
                    dp[v] = best + Math.abs(x - v);
                }
            }
            for (int cost : dp) {
                ans = Math.min(ans, cost);
            }
        }
        return ans;
    }
}
```

```cpp
class Solution {
public:
    int convertArray(vector<int>& nums) {
        int maxVal = *max_element(nums.begin(), nums.end());
        int n = nums.size();
        int ans = INT_MAX;

        for (int dir = 0; dir < 2; dir++) {
            vector<int> dp(maxVal + 1, 0);
            for (int i = 0; i < n; i++) {
                int x = nums[dir == 0 ? i : n - 1 - i];
                int best = INT_MAX;
                for (int v = 0; v <= maxVal; v++) {
                    best = min(best, dp[v]);
                    dp[v] = best + abs(x - v);
                }
            }
            ans = min(ans, *min_element(dp.begin(), dp.end()));
        }
        return ans;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[]} nums
     * @return {number}
     */
    convertArray(nums) {
        const maxVal = Math.max(...nums);

        const minCost = (arr) => {
            const dp = new Array(maxVal + 1).fill(0);
            for (const x of arr) {
                let best = Infinity;
                for (let v = 0; v <= maxVal; v++) {
                    if (dp[v] < best) best = dp[v];
                    dp[v] = best + Math.abs(x - v);
                }
            }
            return Math.min(...dp);
        };

        return Math.min(minCost(nums), minCost([...nums].reverse()));
    }
}
```

```csharp
public class Solution {
    public int ConvertArray(int[] nums) {
        int maxVal = 0;
        foreach (int x in nums) {
            if (x > maxVal) maxVal = x;
        }

        int n = nums.Length;
        int ans = int.MaxValue;
        for (int dir = 0; dir < 2; dir++) {
            int[] dp = new int[maxVal + 1];
            for (int i = 0; i < n; i++) {
                int x = nums[dir == 0 ? i : n - 1 - i];
                int best = int.MaxValue;
                for (int v = 0; v <= maxVal; v++) {
                    best = Math.Min(best, dp[v]);
                    dp[v] = best + Math.Abs(x - v);
                }
            }
            foreach (int cost in dp) {
                ans = Math.Min(ans, cost);
            }
        }
        return ans;
    }
}
```

```go
func convertArray(nums []int) int {
    maxVal := 0
    for _, x := range nums {
        if x > maxVal {
            maxVal = x
        }
    }

    n := len(nums)
    ans := 1_000_000_000
    for dir := 0; dir < 2; dir++ {
        dp := make([]int, maxVal+1)
        for i := 0; i < n; i++ {
            idx := i
            if dir == 1 {
                idx = n - 1 - i
            }
            x := nums[idx]
            best := 1_000_000_000
            for v := 0; v <= maxVal; v++ {
                if dp[v] < best {
                    best = dp[v]
                }
                diff := x - v
                if diff < 0 {
                    diff = -diff
                }
                dp[v] = best + diff
            }
        }
        for _, cost := range dp {
            if cost < ans {
                ans = cost
            }
        }
    }
    return ans
}
```

```kotlin
class Solution {
    fun convertArray(nums: IntArray): Int {
        val maxVal = nums.maxOrNull() ?: 0
        val n = nums.size
        var ans = Int.MAX_VALUE

        for (dir in 0..1) {
            val dp = IntArray(maxVal + 1)
            for (i in 0 until n) {
                val x = nums[if (dir == 0) i else n - 1 - i]
                var best = Int.MAX_VALUE
                for (v in 0..maxVal) {
                    best = minOf(best, dp[v])
                    dp[v] = best + kotlin.math.abs(x - v)
                }
            }
            ans = minOf(ans, dp.minOrNull()!!)
        }
        return ans
    }
}
```

```swift
class Solution {
    func convertArray(_ nums: [Int]) -> Int {
        let maxVal = nums.max() ?? 0
        let n = nums.count
        var ans = Int.max

        for dir in 0..<2 {
            var dp = Array(repeating: 0, count: maxVal + 1)
            for i in 0..<n {
                let x = nums[dir == 0 ? i : n - 1 - i]
                var best = Int.max
                for v in 0...maxVal {
                    best = min(best, dp[v])
                    dp[v] = best + abs(x - v)
                }
            }
            ans = min(ans, dp.min()!)
        }
        return ans
    }
}
```

```rust
impl Solution {
    pub fn convert_array(nums: Vec<i32>) -> i32 {
        let max_val = *nums.iter().max().unwrap_or(&0) as usize;
        let n = nums.len();
        let mut ans = i32::MAX;

        for dir in 0..2 {
            let mut dp = vec![0i32; max_val + 1];
            for i in 0..n {
                let x = nums[if dir == 0 { i } else { n - 1 - i }];
                let mut best = i32::MAX;
                for v in 0..=max_val {
                    best = best.min(dp[v]);
                    dp[v] = best + (x - v as i32).abs();
                }
            }
            ans = ans.min(*dp.iter().min().unwrap());
        }
        ans
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[]} nums
     * @return {number}
     */
    convertArray(nums: number[]): number {
        const maxVal = Math.max(...nums);

        const minCost = (arr: number[]): number => {
            const dp: number[] = new Array(maxVal + 1).fill(0);
            for (const x of arr) {
                let best = Infinity;
                for (let v = 0; v <= maxVal; v++) {
                    if (dp[v] < best) best = dp[v];
                    dp[v] = best + Math.abs(x - v);
                }
            }
            return Math.min(...dp);
        };

        return Math.min(minCost(nums), minCost([...nums].reverse()));
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n \cdot M)$
- Space complexity: $O(M)$

> Where $n$ is the length of `nums` and $M = \max(\text{nums})$.

---

## 2. Dynamic Programming (Coordinate Compression)

### Intuition

An important property of minimizing the $L_1$ cost $\sum |a_i - b_i|$ subject to $b_0 \le b_1 \le \dots \le b_{n-1}$ is that there always exists an optimal array `b` whose values are a subset of the original values in `nums`. Intuitively, every maximal block of equal values in `b` minimizes the sum of absolute distances to its corresponding elements in `nums` at their median, which can always be chosen to be one of the elements in `nums`.

Instead of iterating over every integer in `[0, maxVal]`, we sort the unique values of `nums` into `vals` (at most $n$ values) and run the same prefix-minimum DP over `vals`. This removes the dependence on the value range $M$ and also speeds up inputs with many duplicate values.

### Algorithm

1. Extract and sort the distinct values of `nums` into an array `vals` of length `k`.
2. For both directions (forward on `nums` for non-decreasing, backward on `nums` for non-increasing):
   - Initialize `dp` of size `k` to all `0`s.
   - For each element `x` in the current traversal order:
     - Maintain a running prefix minimum `best = INF`.
     - For `j` from `0` to `k - 1`:
       - Update `best = min(best, dp[j])`.
       - Set `dp[j] = best + abs(x - vals[j])`.
   - Update `ans = min(ans, min(dp))`.
3. Return `ans`.

::tabs-start

```python
class Solution:
    def convertArray(self, nums: List[int]) -> int:
        vals = sorted(set(nums))
        k = len(vals)

        def min_cost(arr) -> int:
            dp = [0] * k
            for x in arr:
                best = 10**9
                for j in range(k):
                    if dp[j] < best:
                        best = dp[j]
                    dp[j] = best + abs(x - vals[j])
            return min(dp)

        return min(min_cost(nums), min_cost(reversed(nums)))
```

```java
class Solution {
    public int convertArray(int[] nums) {
        int n = nums.length;
        int[] sorted = nums.clone();
        Arrays.sort(sorted);
        int k = 0;
        for (int i = 0; i < n; i++) {
            if (i == 0 || sorted[i] != sorted[i - 1]) {
                sorted[k++] = sorted[i];
            }
        }

        int ans = Integer.MAX_VALUE;
        for (int dir = 0; dir < 2; dir++) {
            int[] dp = new int[k];
            for (int i = 0; i < n; i++) {
                int x = nums[dir == 0 ? i : n - 1 - i];
                int best = Integer.MAX_VALUE;
                for (int j = 0; j < k; j++) {
                    best = Math.min(best, dp[j]);
                    dp[j] = best + Math.abs(x - sorted[j]);
                }
            }
            for (int cost : dp) {
                ans = Math.min(ans, cost);
            }
        }
        return ans;
    }
}
```

```cpp
class Solution {
public:
    int convertArray(vector<int>& nums) {
        vector<int> vals = nums;
        sort(vals.begin(), vals.end());
        vals.erase(unique(vals.begin(), vals.end()), vals.end());

        int n = nums.size(), k = vals.size();
        int ans = INT_MAX;

        for (int dir = 0; dir < 2; dir++) {
            vector<int> dp(k, 0);
            for (int i = 0; i < n; i++) {
                int x = nums[dir == 0 ? i : n - 1 - i];
                int best = INT_MAX;
                for (int j = 0; j < k; j++) {
                    best = min(best, dp[j]);
                    dp[j] = best + abs(x - vals[j]);
                }
            }
            ans = min(ans, *min_element(dp.begin(), dp.end()));
        }
        return ans;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[]} nums
     * @return {number}
     */
    convertArray(nums) {
        const vals = Array.from(new Set(nums)).sort((a, b) => a - b);
        const k = vals.length;

        const minCost = (arr) => {
            const dp = new Array(k).fill(0);
            for (const x of arr) {
                let best = Infinity;
                for (let j = 0; j < k; j++) {
                    if (dp[j] < best) best = dp[j];
                    dp[j] = best + Math.abs(x - vals[j]);
                }
            }
            return Math.min(...dp);
        };

        return Math.min(minCost(nums), minCost([...nums].reverse()));
    }
}
```

```csharp
public class Solution {
    public int ConvertArray(int[] nums) {
        int n = nums.Length;
        int[] sorted = (int[])nums.Clone();
        Array.Sort(sorted);
        int k = 0;
        for (int i = 0; i < n; i++) {
            if (i == 0 || sorted[i] != sorted[i - 1]) {
                sorted[k++] = sorted[i];
            }
        }

        int ans = int.MaxValue;
        for (int dir = 0; dir < 2; dir++) {
            int[] dp = new int[k];
            for (int i = 0; i < n; i++) {
                int x = nums[dir == 0 ? i : n - 1 - i];
                int best = int.MaxValue;
                for (int j = 0; j < k; j++) {
                    best = Math.Min(best, dp[j]);
                    dp[j] = best + Math.Abs(x - sorted[j]);
                }
            }
            foreach (int cost in dp) {
                ans = Math.Min(ans, cost);
            }
        }
        return ans;
    }
}
```

```go
func convertArray(nums []int) int {
    sorted := make([]int, len(nums))
    copy(sorted, nums)
    sort.Ints(sorted)
    vals := sorted[:0]
    for i, v := range sorted {
        if i == 0 || v != sorted[i-1] {
            vals = append(vals, v)
        }
    }

    n, k := len(nums), len(vals)
    ans := 1_000_000_000
    for dir := 0; dir < 2; dir++ {
        dp := make([]int, k)
        for i := 0; i < n; i++ {
            idx := i
            if dir == 1 {
                idx = n - 1 - i
            }
            x := nums[idx]
            best := 1_000_000_000
            for j := 0; j < k; j++ {
                if dp[j] < best {
                    best = dp[j]
                }
                diff := x - vals[j]
                if diff < 0 {
                    diff = -diff
                }
                dp[j] = best + diff
            }
        }
        for _, cost := range dp {
            if cost < ans {
                ans = cost
            }
        }
    }
    return ans
}
```

```kotlin
class Solution {
    fun convertArray(nums: IntArray): Int {
        val vals = nums.distinct().sorted()
        val n = nums.size
        val k = vals.size
        var ans = Int.MAX_VALUE

        for (dir in 0..1) {
            val dp = IntArray(k)
            for (i in 0 until n) {
                val x = nums[if (dir == 0) i else n - 1 - i]
                var best = Int.MAX_VALUE
                for (j in 0 until k) {
                    best = minOf(best, dp[j])
                    dp[j] = best + kotlin.math.abs(x - vals[j])
                }
            }
            ans = minOf(ans, dp.minOrNull()!!)
        }
        return ans
    }
}
```

```swift
class Solution {
    func convertArray(_ nums: [Int]) -> Int {
        let vals = Array(Set(nums)).sorted()
        let n = nums.count
        let k = vals.count
        var ans = Int.max

        for dir in 0..<2 {
            var dp = Array(repeating: 0, count: k)
            for i in 0..<n {
                let x = nums[dir == 0 ? i : n - 1 - i]
                var best = Int.max
                for j in 0..<k {
                    best = min(best, dp[j])
                    dp[j] = best + abs(x - vals[j])
                }
            }
            ans = min(ans, dp.min()!)
        }
        return ans
    }
}
```

```rust
impl Solution {
    pub fn convert_array(nums: Vec<i32>) -> i32 {
        let mut vals = nums.clone();
        vals.sort_unstable();
        vals.dedup();

        let n = nums.len();
        let k = vals.len();
        let mut ans = i32::MAX;

        for dir in 0..2 {
            let mut dp = vec![0i32; k];
            for i in 0..n {
                let x = nums[if dir == 0 { i } else { n - 1 - i }];
                let mut best = i32::MAX;
                for j in 0..k {
                    best = best.min(dp[j]);
                    dp[j] = best + (x - vals[j]).abs();
                }
            }
            ans = ans.min(*dp.iter().min().unwrap());
        }
        ans
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[]} nums
     * @return {number}
     */
    convertArray(nums: number[]): number {
        const vals: number[] = Array.from(new Set(nums)).sort((a, b) => a - b);
        const k = vals.length;

        const minCost = (arr: number[]): number => {
            const dp: number[] = new Array(k).fill(0);
            for (const x of arr) {
                let best = Infinity;
                for (let j = 0; j < k; j++) {
                    if (dp[j] < best) best = dp[j];
                    dp[j] = best + Math.abs(x - vals[j]);
                }
            }
            return Math.min(...dp);
        };

        return Math.min(minCost(nums), minCost([...nums].reverse()));
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n^2)$
- Space complexity: $O(n)$

> Where $n$ is the length of `nums`. Sorting takes $O(n \log n)$ time and the DP processes $n$ elements against at most $n$ distinct values.

---

## 3. Greedy + Max-Heap (Slope Trick)

### Intuition

To solve the follow-up in $O(n \log n)$ time, look at the shape of the prefix-minimum DP function $g_i(v) = \min_{u \le v} dp_i(u)$. Because each step takes a prefix minimum and adds the convex V-shaped function $|v - x|$, $g_i(v)$ is always a **piecewise-linear convex non-increasing function** whose slope is $0$ for all $v$ at or above its rightmost breakpoint (its optimal ending value).

We can represent $g_i(v)$ purely by storing its slope-change points in a **max-heap**:

- Adding $|v - x|$ decreases the slope by $1$ for $v < x$ and increases it by $1$ for $v > x$, which adds a slope jump of $+2$ at $x$ — equivalent to pushing $x$ into the max-heap **twice**.
- Taking the prefix minimum flattens the rightmost $+1$ slope back to $0$, which simply **pops the maximum element** `top` from the max-heap.
- If `top > x`, the minimum cost increases by exactly `top - x` (intuitively, we pay `top - x` to bring a previous peak `top` and the current dip `x` together into a non-decreasing pair, while keeping an extra copy of `x` in the heap so future elements can still adjust that meeting point).

### Algorithm

1. Define a helper `minCost(arr)` for making `arr` non-decreasing:
   - Initialize `cost = 0` and an empty max-heap `pq`.
   - For each element `x` in `arr`:
     - If `pq` is non-empty and `pq.top() > x`:
       - Add `pq.top() - x` to `cost`.
       - Pop `pq.top()` and push `x` into `pq`.
     - Push `x` into `pq`.
   - Return `cost`.
2. Return `min(minCost(nums), minCost(reversed(nums)))`.

::tabs-start

```python
class Solution:
    def convertArray(self, nums: List[int]) -> int:
        def min_cost(arr) -> int:
            cost = 0
            max_heap = []
            for x in arr:
                if max_heap and -max_heap[0] > x:
                    cost += -max_heap[0] - x
                    heapq.heapreplace(max_heap, -x)
                heapq.heappush(max_heap, -x)
            return cost

        return min(min_cost(nums), min_cost(reversed(nums)))
```

```java
class Solution {
    public int convertArray(int[] nums) {
        int n = nums.length;
        int ans = Integer.MAX_VALUE;

        for (int dir = 0; dir < 2; dir++) {
            PriorityQueue<Integer> pq = new PriorityQueue<>(Collections.reverseOrder());
            int cost = 0;
            for (int i = 0; i < n; i++) {
                int x = nums[dir == 0 ? i : n - 1 - i];
                if (!pq.isEmpty() && pq.peek() > x) {
                    cost += pq.poll() - x;
                    pq.offer(x);
                }
                pq.offer(x);
            }
            ans = Math.min(ans, cost);
        }
        return ans;
    }
}
```

```cpp
class Solution {
public:
    int convertArray(vector<int>& nums) {
        int n = nums.size();
        int ans = INT_MAX;

        for (int dir = 0; dir < 2; dir++) {
            priority_queue<int> pq;
            int cost = 0;
            for (int i = 0; i < n; i++) {
                int x = nums[dir == 0 ? i : n - 1 - i];
                if (!pq.empty() && pq.top() > x) {
                    cost += pq.top() - x;
                    pq.pop();
                    pq.push(x);
                }
                pq.push(x);
            }
            ans = min(ans, cost);
        }
        return ans;
    }
};
```

```javascript
/**
 * const { PriorityQueue } = require('@datastructures-js/priority-queue');
 */
class Solution {
    /**
     * @param {number[]} nums
     * @return {number}
     */
    convertArray(nums) {
        const minCost = (arr) => {
            const pq = new PriorityQueue((a, b) => b - a);
            let cost = 0;
            for (const x of arr) {
                if (!pq.isEmpty() && pq.front() > x) {
                    cost += pq.dequeue() - x;
                    pq.enqueue(x);
                }
                pq.enqueue(x);
            }
            return cost;
        };

        return Math.min(minCost(nums), minCost([...nums].reverse()));
    }
}
```

```csharp
public class Solution {
    public int ConvertArray(int[] nums) {
        int n = nums.Length;
        int ans = int.MaxValue;
        var maxComp = Comparer<int>.Create((a, b) => b.CompareTo(a));

        for (int dir = 0; dir < 2; dir++) {
            var pq = new PriorityQueue<int, int>(maxComp);
            int cost = 0;
            for (int i = 0; i < n; i++) {
                int x = nums[dir == 0 ? i : n - 1 - i];
                if (pq.Count > 0 && pq.Peek() > x) {
                    cost += pq.Dequeue() - x;
                    pq.Enqueue(x, x);
                }
                pq.Enqueue(x, x);
            }
            ans = Math.Min(ans, cost);
        }
        return ans;
    }
}
```

```go
type MaxHeap []int

func (h MaxHeap) Len() int            { return len(h) }
func (h MaxHeap) Less(i, j int) bool  { return h[i] > h[j] }
func (h MaxHeap) Swap(i, j int)       { h[i], h[j] = h[j], h[i] }
func (h *MaxHeap) Push(x interface{}) { *h = append(*h, x.(int)) }
func (h *MaxHeap) Pop() interface{} {
    old := *h
    n := len(old)
    x := old[n-1]
    *h = old[:n-1]
    return x
}

func convertArray(nums []int) int {
    n := len(nums)
    ans := 1_000_000_000

    for dir := 0; dir < 2; dir++ {
        pq := &MaxHeap{}
        heap.Init(pq)
        cost := 0
        for i := 0; i < n; i++ {
            idx := i
            if dir == 1 {
                idx = n - 1 - i
            }
            x := nums[idx]
            if pq.Len() > 0 && (*pq)[0] > x {
                cost += (*pq)[0] - x
                heap.Pop(pq)
                heap.Push(pq, x)
            }
            heap.Push(pq, x)
        }
        if cost < ans {
            ans = cost
        }
    }
    return ans
}
```

```kotlin
class Solution {
    fun convertArray(nums: IntArray): Int {
        val n = nums.size
        var ans = Int.MAX_VALUE

        for (dir in 0..1) {
            val pq = PriorityQueue<Int>(compareByDescending { it })
            var cost = 0
            for (i in 0 until n) {
                val x = nums[if (dir == 0) i else n - 1 - i]
                if (pq.isNotEmpty() && pq.peek() > x) {
                    cost += pq.poll() - x
                    pq.offer(x)
                }
                pq.offer(x)
            }
            ans = minOf(ans, cost)
        }
        return ans
    }
}
```

```swift
class Solution {
    func convertArray(_ nums: [Int]) -> Int {
        let n = nums.count
        var ans = Int.max

        func push(_ heap: inout [Int], _ val: Int) {
            heap.append(val)
            var idx = heap.count - 1
            while idx > 0 {
                let parent = (idx - 1) / 2
                if heap[parent] < heap[idx] {
                    heap.swapAt(parent, idx)
                    idx = parent
                } else {
                    break
                }
            }
        }

        func pop(_ heap: inout [Int]) -> Int {
            let top = heap[0]
            let last = heap.removeLast()
            if !heap.isEmpty {
                heap[0] = last
                var idx = 0
                while true {
                    let left = 2 * idx + 1
                    let right = left + 1
                    var largest = idx
                    if left < heap.count && heap[left] > heap[largest] {
                        largest = left
                    }
                    if right < heap.count && heap[right] > heap[largest] {
                        largest = right
                    }
                    if largest == idx { break }
                    heap.swapAt(idx, largest)
                    idx = largest
                }
            }
            return top
        }

        for dir in 0..<2 {
            var heap: [Int] = []
            var cost = 0
            for i in 0..<n {
                let x = nums[dir == 0 ? i : n - 1 - i]
                if !heap.isEmpty && heap[0] > x {
                    cost += pop(&heap) - x
                    push(&heap, x)
                }
                push(&heap, x)
            }
            ans = min(ans, cost)
        }
        return ans
    }
}
```

```rust
impl Solution {
    pub fn convert_array(nums: Vec<i32>) -> i32 {
        let n = nums.len();
        let mut ans = i32::MAX;

        for dir in 0..2 {
            let mut pq = std::collections::BinaryHeap::new();
            let mut cost = 0;
            for i in 0..n {
                let x = nums[if dir == 0 { i } else { n - 1 - i }];
                if let Some(&top) = pq.peek() {
                    if top > x {
                        cost += top - x;
                        pq.pop();
                        pq.push(x);
                    }
                }
                pq.push(x);
            }
            ans = ans.min(cost);
        }
        ans
    }
}
```

```typescript
/**
 * const { PriorityQueue } = require('@datastructures-js/priority-queue');
 */
class Solution {
    /**
     * @param {number[]} nums
     * @return {number}
     */
    convertArray(nums: number[]): number {
        const minCost = (arr: number[]): number => {
            const pq = new PriorityQueue((a: number, b: number) => b - a);
            let cost = 0;
            for (const x of arr) {
                if (!pq.isEmpty() && pq.front() > x) {
                    cost += pq.dequeue() - x;
                    pq.enqueue(x);
                }
                pq.enqueue(x);
            }
            return cost;
        };

        return Math.min(minCost(nums), minCost([...nums].reverse()));
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n \log n)$
- Space complexity: $O(n)$

> Where $n$ is the length of `nums`. Each element performs at most two heap pushes and one heap pop, giving $O(\log n)$ amortized work per element.

---

## Common Pitfalls

### Pushing `x` Only Once When Fixing an Inversion in the Slope Trick

When `pq.top() > x` in the max-heap approach, popping `pq.top()` and pushing `x` only once loses a breakpoint and fails on inputs like `[5, 2, 1]`. Adding `|v - x|` changes the slope by `+2` at `x`, so `x` must be pushed **twice** whenever `pq.top() > x` (one replaces the popped `top`, and one is the regular push for `x`).

### Checking Only Non-Decreasing Order

The array may be much cheaper to make non-increasing than non-decreasing (for example, `[8, 6, 6, 1]` needs `0` operations as non-increasing). Always evaluate both directions — running the non-decreasing solver on `nums` and on `reversed(nums)` — and return the smaller cost.

### Mutating `nums` In Place Before Checking the Second Direction

Reversing `nums` in place or modifying elements while computing the first direction can corrupt the input if you expect the original order later. Either iterate backward by index (`n - 1 - i`) or pass a shallow reversed copy.
