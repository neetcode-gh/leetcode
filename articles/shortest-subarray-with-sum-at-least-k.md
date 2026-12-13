## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Prefix Sums** - Expressing any contiguous subarray sum as the difference of two prefix sums
- **Priority Queues (Min-Heap)** - Efficiently retrieving and removing the smallest element seen so far
- **Monotonic Deque** - Maintaining a double-ended queue in sorted order to support $O(1)$ amortized range queries
- **Binary Search** - Finding the rightmost element satisfying a monotonic predicate

---

## 1. Prefix Sum + Min-Heap

### Intuition

Because `nums` can contain negative numbers, a standard sliding window fails: shrinking the window from the left might actually increase the sum instead of decreasing it. Instead, we can express the sum of subarray `nums[l..r]` as `prefix[r + 1] - prefix[l] >= k`, which means we want the largest index `l` with `prefix[l] <= curSum - k`.

As we scan from left to right with a running sum `curSum`, we store previously seen `(prefixSum, index)` pairs in a min-heap ordered by `prefixSum`. Whenever the smallest prefix sum in the heap satisfies `curSum - prefixSum >= k`, we update our shortest length and pop that entry permanently — any future index `r' > r` paired with the same `index` could only produce a longer subarray.

### Algorithm

1. Initialize a min-heap with `(0, -1)` to represent an empty prefix before index `0`, set `curSum = 0`, and set `res = n + 1`.
2. Iterate `r` from `0` to `n - 1`:
   - Add `nums[r]` to `curSum`.
   - While the heap is not empty and `curSum - heap.top().sum >= k`:
     - Pop `(prefixSum, idx)` from the heap and update `res = min(res, r - idx)`.
   - Push `(curSum, r)` into the heap.
3. Return `res` if `res <= n`, otherwise return `-1`.

::tabs-start

```python
class Solution:
    def shortestSubarray(self, nums: List[int], k: int) -> int:
        n = len(nums)
        res = n + 1
        cur_sum = 0
        min_heap = [(0, -1)]  # (prefix_sum, index)

        for r, num in enumerate(nums):
            cur_sum += num
            while min_heap and cur_sum - min_heap[0][0] >= k:
                _, idx = heapq.heappop(min_heap)
                res = min(res, r - idx)
            heapq.heappush(min_heap, (cur_sum, r))

        return res if res <= n else -1
```

```java
public class Solution {
    public int shortestSubarray(int[] nums, int k) {
        int n = nums.length;
        int res = n + 1;
        long curSum = 0;
        PriorityQueue<long[]> minHeap = new PriorityQueue<>(
            (a, b) -> Long.compare(a[0], b[0])
        );
        minHeap.offer(new long[]{0L, -1L});

        for (int r = 0; r < n; r++) {
            curSum += nums[r];
            while (!minHeap.isEmpty() && curSum - minHeap.peek()[0] >= k) {
                res = Math.min(res, r - (int) minHeap.poll()[1]);
            }
            minHeap.offer(new long[]{curSum, r});
        }

        return res <= n ? res : -1;
    }
}
```

```cpp
class Solution {
public:
    int shortestSubarray(vector<int>& nums, int k) {
        int n = nums.size();
        int res = n + 1;
        long long curSum = 0;
        priority_queue<
            pair<long long, int>,
            vector<pair<long long, int>>,
            greater<pair<long long, int>>
        > minHeap;
        minHeap.push({0, -1});

        for (int r = 0; r < n; r++) {
            curSum += nums[r];
            while (!minHeap.empty() && curSum - minHeap.top().first >= k) {
                res = min(res, r - minHeap.top().second);
                minHeap.pop();
            }
            minHeap.push({curSum, r});
        }

        return res <= n ? res : -1;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[]} nums
     * @param {number} k
     * @return {number}
     */
    shortestSubarray(nums, k) {
        const n = nums.length;
        let res = n + 1;
        let curSum = 0;
        const minHeap = new MinPriorityQueue((x) => x[0]);
        minHeap.enqueue([0, -1]);

        for (let r = 0; r < n; r++) {
            curSum += nums[r];
            while (!minHeap.isEmpty() && curSum - minHeap.front()[0] >= k) {
                const [, idx] = minHeap.dequeue();
                res = Math.min(res, r - idx);
            }
            minHeap.enqueue([curSum, r]);
        }

        return res <= n ? res : -1;
    }
}
```

```csharp
public class Solution {
    public int ShortestSubarray(int[] nums, int k) {
        int n = nums.Length;
        int res = n + 1;
        long curSum = 0;
        var minHeap = new PriorityQueue<(long sum, int idx), long>();
        minHeap.Enqueue((0, -1), 0);

        for (int r = 0; r < n; r++) {
            curSum += nums[r];
            while (minHeap.Count > 0 && curSum - minHeap.Peek().sum >= k) {
                res = Math.Min(res, r - minHeap.Dequeue().idx);
            }
            minHeap.Enqueue((curSum, r), curSum);
        }

        return res <= n ? res : -1;
    }
}
```

```go
type PrefixEntry struct {
    sum int64
    idx int
}

type PrefixMinHeap []PrefixEntry

func (h PrefixMinHeap) Len() int           { return len(h) }
func (h PrefixMinHeap) Less(i, j int) bool { return h[i].sum < h[j].sum }
func (h PrefixMinHeap) Swap(i, j int)      { h[i], h[j] = h[j], h[i] }
func (h *PrefixMinHeap) Push(x interface{}) {
    *h = append(*h, x.(PrefixEntry))
}
func (h *PrefixMinHeap) Pop() interface{} {
    old := *h
    n := len(old)
    x := old[n-1]
    *h = old[:n-1]
    return x
}

func shortestSubarray(nums []int, k int) int {
    n := len(nums)
    res := n + 1
    var curSum int64 = 0
    minHeap := &PrefixMinHeap{PrefixEntry{0, -1}}
    heap.Init(minHeap)

    for r, num := range nums {
        curSum += int64(num)
        for minHeap.Len() > 0 && curSum-(*minHeap)[0].sum >= int64(k) {
            entry := heap.Pop(minHeap).(PrefixEntry)
            if r-entry.idx < res {
                res = r - entry.idx
            }
        }
        heap.Push(minHeap, PrefixEntry{curSum, r})
    }

    if res <= n {
        return res
    }
    return -1
}
```

```kotlin
class Solution {
    fun shortestSubarray(nums: IntArray, k: Int): Int {
        val n = nums.size
        var res = n + 1
        var curSum = 0L
        val minHeap = PriorityQueue<Pair<Long, Int>>(compareBy { it.first })
        minHeap.add(Pair(0L, -1))

        for (r in nums.indices) {
            curSum += nums[r]
            while (minHeap.isNotEmpty() && curSum - minHeap.peek().first >= k) {
                res = minOf(res, r - minHeap.poll().second)
            }
            minHeap.add(Pair(curSum, r))
        }

        return if (res <= n) res else -1
    }
}
```

```swift
struct PrefixEntry: Comparable {
    let sum: Int
    let idx: Int

    static func < (lhs: PrefixEntry, rhs: PrefixEntry) -> Bool {
        return lhs.sum < rhs.sum
    }
}

class Solution {
    func shortestSubarray(_ nums: [Int], _ k: Int) -> Int {
        let n = nums.count
        var res = n + 1
        var curSum = 0
        var minHeap = Heap<PrefixEntry>()
        minHeap.insert(PrefixEntry(sum: 0, idx: -1))

        for r in 0..<n {
            curSum += nums[r]
            while let top = minHeap.min, curSum - top.sum >= k {
                res = min(res, r - top.idx)
                minHeap.removeMin()
            }
            minHeap.insert(PrefixEntry(sum: curSum, idx: r))
        }

        return res <= n ? res : -1
    }
}
```

```rust
impl Solution {
    pub fn shortest_subarray(nums: Vec<i32>, k: i32) -> i32 {
        let n = nums.len() as i32;
        let mut res = n + 1;
        let mut cur_sum = 0i64;
        let mut min_heap: BinaryHeap<Reverse<(i64, i32)>> = BinaryHeap::new();
        min_heap.push(Reverse((0, -1)));

        for (r, &num) in nums.iter().enumerate() {
            cur_sum += num as i64;
            while let Some(&Reverse((prefix_sum, idx))) = min_heap.peek() {
                if cur_sum - prefix_sum >= k as i64 {
                    res = res.min(r as i32 - idx);
                    min_heap.pop();
                } else {
                    break;
                }
            }
            min_heap.push(Reverse((cur_sum, r as i32)));
        }

        if res <= n { res } else { -1 }
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[]} nums
     * @param {number} k
     * @return {number}
     */
    shortestSubarray(nums: number[], k: number): number {
        const n = nums.length;
        let res = n + 1;
        let curSum = 0;
        const minHeap = new MinPriorityQueue((x: [number, number]) => x[0]);
        minHeap.enqueue([0, -1]);

        for (let r = 0; r < n; r++) {
            curSum += nums[r];
            while (!minHeap.isEmpty() && curSum - minHeap.front()[0] >= k) {
                const [, idx] = minHeap.dequeue();
                res = Math.min(res, r - idx);
            }
            minHeap.enqueue([curSum, r]);
        }

        return res <= n ? res : -1;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n \log n)$
- Space complexity: $O(n)$

> Where $n$ is the length of `nums`. Each prefix sum is pushed and popped from the min-heap at most once.

---

## 2. Monotonic Stack + Binary Search

### Intuition

Suppose two prefix indices satisfy `i < j` and `prefix[i] >= prefix[j]`. For any future right endpoint `r > j`, starting after `j` gives both a larger (or equal) subarray sum and a strictly shorter length than starting after `i`. Therefore, `i` can never be part of an optimal answer once `j` is seen.

By popping all entries from a stack whose prefix sum is greater than or equal to the current prefix sum, we keep the stack strictly increasing in both prefix sum and index. For each right endpoint `r`, we binary search the stack for the rightmost entry with `prefixSum <= curSum - k`, which maximizes the starting index and minimizes the subarray length.

### Algorithm

1. Initialize a stack with `(0, -1)` (prefix sum `0` at index `-1`), `curSum = 0`, and `res = n + 1`.
2. For each index `r` from `0` to `n - 1`:
   - Add `nums[r]` to `curSum`.
   - Binary search `stack` for the largest position `pos` where `stack[pos].sum <= curSum - k`.
   - If such a position exists, update `res = min(res, r - stack[pos].idx)`.
   - Pop from the back of `stack` while `stack` is not empty and `stack.back().sum >= curSum`.
   - Push `(curSum, r)` onto `stack`.
3. Return `res` if `res <= n`, otherwise return `-1`.

::tabs-start

```python
class Solution:
    def shortestSubarray(self, nums: List[int], k: int) -> int:
        n = len(nums)
        res = n + 1
        cur_sum = 0
        stack = [(0, -1)]  # strictly increasing (prefix_sum, index)

        for r, num in enumerate(nums):
            cur_sum += num
            target = cur_sum - k

            lo, hi = 0, len(stack) - 1
            pos = -1
            while lo <= hi:
                mid = (lo + hi) // 2
                if stack[mid][0] <= target:
                    pos = mid
                    lo = mid + 1
                else:
                    hi = mid - 1

            if pos != -1:
                res = min(res, r - stack[pos][1])

            while stack and stack[-1][0] >= cur_sum:
                stack.pop()
            stack.append((cur_sum, r))

        return res if res <= n else -1
```

```java
public class Solution {
    public int shortestSubarray(int[] nums, int k) {
        int n = nums.length;
        int res = n + 1;
        long curSum = 0;
        long[] sumStack = new long[n + 1];
        int[] idxStack = new int[n + 1];
        int top = 0;
        sumStack[0] = 0L;
        idxStack[0] = -1;

        for (int r = 0; r < n; r++) {
            curSum += nums[r];
            long target = curSum - k;

            int lo = 0, hi = top, pos = -1;
            while (lo <= hi) {
                int mid = lo + (hi - lo) / 2;
                if (sumStack[mid] <= target) {
                    pos = mid;
                    lo = mid + 1;
                } else {
                    hi = mid - 1;
                }
            }

            if (pos != -1) {
                res = Math.min(res, r - idxStack[pos]);
            }

            while (top >= 0 && sumStack[top] >= curSum) {
                top--;
            }
            top++;
            sumStack[top] = curSum;
            idxStack[top] = r;
        }

        return res <= n ? res : -1;
    }
}
```

```cpp
class Solution {
public:
    int shortestSubarray(vector<int>& nums, int k) {
        int n = nums.size();
        int res = n + 1;
        long long curSum = 0;
        vector<pair<long long, int>> stack;
        stack.push_back({0, -1});

        for (int r = 0; r < n; r++) {
            curSum += nums[r];
            long long target = curSum - k;

            int lo = 0, hi = (int)stack.size() - 1, pos = -1;
            while (lo <= hi) {
                int mid = lo + (hi - lo) / 2;
                if (stack[mid].first <= target) {
                    pos = mid;
                    lo = mid + 1;
                } else {
                    hi = mid - 1;
                }
            }

            if (pos != -1) {
                res = min(res, r - stack[pos].second);
            }

            while (!stack.empty() && stack.back().first >= curSum) {
                stack.pop_back();
            }
            stack.push_back({curSum, r});
        }

        return res <= n ? res : -1;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[]} nums
     * @param {number} k
     * @return {number}
     */
    shortestSubarray(nums, k) {
        const n = nums.length;
        let res = n + 1;
        let curSum = 0;
        const stack = [[0, -1]];

        for (let r = 0; r < n; r++) {
            curSum += nums[r];
            const target = curSum - k;

            let lo = 0,
                hi = stack.length - 1,
                pos = -1;
            while (lo <= hi) {
                const mid = (lo + hi) >> 1;
                if (stack[mid][0] <= target) {
                    pos = mid;
                    lo = mid + 1;
                } else {
                    hi = mid - 1;
                }
            }

            if (pos !== -1) {
                res = Math.min(res, r - stack[pos][1]);
            }

            while (stack.length > 0 && stack[stack.length - 1][0] >= curSum) {
                stack.pop();
            }
            stack.push([curSum, r]);
        }

        return res <= n ? res : -1;
    }
}
```

```csharp
public class Solution {
    public int ShortestSubarray(int[] nums, int k) {
        int n = nums.Length;
        int res = n + 1;
        long curSum = 0;
        long[] sumStack = new long[n + 1];
        int[] idxStack = new int[n + 1];
        int top = 0;
        sumStack[0] = 0L;
        idxStack[0] = -1;

        for (int r = 0; r < n; r++) {
            curSum += nums[r];
            long target = curSum - k;

            int lo = 0, hi = top, pos = -1;
            while (lo <= hi) {
                int mid = lo + (hi - lo) / 2;
                if (sumStack[mid] <= target) {
                    pos = mid;
                    lo = mid + 1;
                } else {
                    hi = mid - 1;
                }
            }

            if (pos != -1) {
                res = Math.Min(res, r - idxStack[pos]);
            }

            while (top >= 0 && sumStack[top] >= curSum) {
                top--;
            }
            top++;
            sumStack[top] = curSum;
            idxStack[top] = r;
        }

        return res <= n ? res : -1;
    }
}
```

```go
func shortestSubarray(nums []int, k int) int {
    n := len(nums)
    res := n + 1
    var curSum int64 = 0
    sumStack := make([]int64, 1, n+1)
    idxStack := make([]int, 1, n+1)
    sumStack[0] = 0
    idxStack[0] = -1

    for r, num := range nums {
        curSum += int64(num)
        target := curSum - int64(k)

        lo, hi, pos := 0, len(sumStack)-1, -1
        for lo <= hi {
            mid := lo + (hi-lo)/2
            if sumStack[mid] <= target {
                pos = mid
                lo = mid + 1
            } else {
                hi = mid - 1
            }
        }

        if pos != -1 && r-idxStack[pos] < res {
            res = r - idxStack[pos]
        }

        for len(sumStack) > 0 && sumStack[len(sumStack)-1] >= curSum {
            sumStack = sumStack[:len(sumStack)-1]
            idxStack = idxStack[:len(idxStack)-1]
        }
        sumStack = append(sumStack, curSum)
        idxStack = append(idxStack, r)
    }

    if res <= n {
        return res
    }
    return -1
}
```

```kotlin
class Solution {
    fun shortestSubarray(nums: IntArray, k: Int): Int {
        val n = nums.size
        var res = n + 1
        var curSum = 0L
        val sumStack = LongArray(n + 1)
        val idxStack = IntArray(n + 1)
        var top = 0
        sumStack[0] = 0L
        idxStack[0] = -1

        for (r in nums.indices) {
            curSum += nums[r]
            val target = curSum - k

            var lo = 0
            var hi = top
            var pos = -1
            while (lo <= hi) {
                val mid = lo + (hi - lo) / 2
                if (sumStack[mid] <= target) {
                    pos = mid
                    lo = mid + 1
                } else {
                    hi = mid - 1
                }
            }

            if (pos != -1) {
                res = minOf(res, r - idxStack[pos])
            }

            while (top >= 0 && sumStack[top] >= curSum) {
                top--
            }
            top++
            sumStack[top] = curSum
            idxStack[top] = r
        }

        return if (res <= n) res else -1
    }
}
```

```swift
class Solution {
    func shortestSubarray(_ nums: [Int], _ k: Int) -> Int {
        let n = nums.count
        var res = n + 1
        var curSum = 0
        var stack: [(Int, Int)] = [(0, -1)]

        for r in 0..<n {
            curSum += nums[r]
            let target = curSum - k

            var lo = 0
            var hi = stack.count - 1
            var pos = -1
            while lo <= hi {
                let mid = lo + (hi - lo) / 2
                if stack[mid].0 <= target {
                    pos = mid
                    lo = mid + 1
                } else {
                    hi = mid - 1
                }
            }

            if pos != -1 {
                res = min(res, r - stack[pos].1)
            }

            while let last = stack.last, last.0 >= curSum {
                stack.removeLast()
            }
            stack.append((curSum, r))
        }

        return res <= n ? res : -1
    }
}
```

```rust
impl Solution {
    pub fn shortest_subarray(nums: Vec<i32>, k: i32) -> i32 {
        let n = nums.len() as i32;
        let mut res = n + 1;
        let mut cur_sum = 0i64;
        let mut stack: Vec<(i64, i32)> = vec![(0, -1)];

        for (r, &num) in nums.iter().enumerate() {
            cur_sum += num as i64;
            let target = cur_sum - k as i64;

            let mut lo = 0i32;
            let mut hi = stack.len() as i32 - 1;
            let mut pos = -1i32;
            while lo <= hi {
                let mid = lo + (hi - lo) / 2;
                if stack[mid as usize].0 <= target {
                    pos = mid;
                    lo = mid + 1;
                } else {
                    hi = mid - 1;
                }
            }

            if pos != -1 {
                res = res.min(r as i32 - stack[pos as usize].1);
            }

            while let Some(&(top_sum, _)) = stack.last() {
                if top_sum >= cur_sum {
                    stack.pop();
                } else {
                    break;
                }
            }
            stack.push((cur_sum, r as i32));
        }

        if res <= n { res } else { -1 }
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[]} nums
     * @param {number} k
     * @return {number}
     */
    shortestSubarray(nums: number[], k: number): number {
        const n = nums.length;
        let res = n + 1;
        let curSum = 0;
        const stack: [number, number][] = [[0, -1]];

        for (let r = 0; r < n; r++) {
            curSum += nums[r];
            const target = curSum - k;

            let lo = 0,
                hi = stack.length - 1,
                pos = -1;
            while (lo <= hi) {
                const mid = (lo + hi) >> 1;
                if (stack[mid][0] <= target) {
                    pos = mid;
                    lo = mid + 1;
                } else {
                    hi = mid - 1;
                }
            }

            if (pos !== -1) {
                res = Math.min(res, r - stack[pos][1]);
            }

            while (stack.length > 0 && stack[stack.length - 1][0] >= curSum) {
                stack.pop();
            }
            stack.push([curSum, r]);
        }

        return res <= n ? res : -1;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n \log n)$
- Space complexity: $O(n)$

> Where $n$ is the length of `nums`. We perform one binary search per element, and each prefix sum is pushed and popped from the stack at most once.

---

## 3. Monotonic Deque

### Intuition

We can combine the two pruning observations from the previous approaches to eliminate both the heap and binary search. Using a double-ended queue (deque) of prefix indices kept in strictly increasing order of prefix sum:

1. **Pop from the front**: While `prefix[i] - prefix[dq.front()] >= k`, record `i - dq.front()` and remove the front index permanently — any later index `j > i` would only form a longer subarray with it.
2. **Pop from the back**: While `prefix[i] <= prefix[dq.back()]`, remove the back index — `i` has both a smaller (or equal) prefix sum and a larger index, so it strictly dominates the back index for all future endpoints.

Since every index from `0` to `n` enters and leaves the deque at most once, the total runtime drops to linear time.

### Algorithm

1. Build a 64-bit `prefix` array of length `n + 1`, where `prefix[0] = 0` and `prefix[i + 1] = prefix[i] + nums[i]`.
2. Initialize an empty deque `dq` and set `res = n + 1`.
3. For each `i` from `0` to `n`:
   - While `dq` is not empty and `prefix[i] - prefix[dq.front()] >= k`:
     - Update `res = min(res, i - dq.front())` and pop from the front of `dq`.
   - While `dq` is not empty and `prefix[i] <= prefix[dq.back()]`:
     - Pop from the back of `dq`.
   - Push `i` to the back of `dq`.
4. Return `res` if `res <= n`, otherwise return `-1`.

::tabs-start

```python
class Solution:
    def shortestSubarray(self, nums: List[int], k: int) -> int:
        n = len(nums)
        prefix = [0] * (n + 1)
        for i, num in enumerate(nums):
            prefix[i + 1] = prefix[i] + num

        dq = deque()
        res = n + 1

        for i in range(n + 1):
            while dq and prefix[i] - prefix[dq[0]] >= k:
                res = min(res, i - dq.popleft())
            while dq and prefix[i] <= prefix[dq[-1]]:
                dq.pop()
            dq.append(i)

        return res if res <= n else -1
```

```java
public class Solution {
    public int shortestSubarray(int[] nums, int k) {
        int n = nums.length;
        long[] prefix = new long[n + 1];
        for (int i = 0; i < n; i++) {
            prefix[i + 1] = prefix[i] + nums[i];
        }

        Deque<Integer> dq = new ArrayDeque<>();
        int res = n + 1;

        for (int i = 0; i <= n; i++) {
            while (!dq.isEmpty() && prefix[i] - prefix[dq.peekFirst()] >= k) {
                res = Math.min(res, i - dq.pollFirst());
            }
            while (!dq.isEmpty() && prefix[i] <= prefix[dq.peekLast()]) {
                dq.pollLast();
            }
            dq.addLast(i);
        }

        return res <= n ? res : -1;
    }
}
```

```cpp
class Solution {
public:
    int shortestSubarray(vector<int>& nums, int k) {
        int n = nums.size();
        vector<long long> prefix(n + 1, 0);
        for (int i = 0; i < n; i++) {
            prefix[i + 1] = prefix[i] + nums[i];
        }

        deque<int> dq;
        int res = n + 1;

        for (int i = 0; i <= n; i++) {
            while (!dq.empty() && prefix[i] - prefix[dq.front()] >= k) {
                res = min(res, i - dq.front());
                dq.pop_front();
            }
            while (!dq.empty() && prefix[i] <= prefix[dq.back()]) {
                dq.pop_back();
            }
            dq.push_back(i);
        }

        return res <= n ? res : -1;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[]} nums
     * @param {number} k
     * @return {number}
     */
    shortestSubarray(nums, k) {
        const n = nums.length;
        const prefix = new Array(n + 1).fill(0);
        for (let i = 0; i < n; i++) {
            prefix[i + 1] = prefix[i] + nums[i];
        }

        const dq = new Deque();
        let res = n + 1;

        for (let i = 0; i <= n; i++) {
            while (dq.size() > 0 && prefix[i] - prefix[dq.front()] >= k) {
                res = Math.min(res, i - dq.popFront());
            }
            while (dq.size() > 0 && prefix[i] <= prefix[dq.back()]) {
                dq.popBack();
            }
            dq.pushBack(i);
        }

        return res <= n ? res : -1;
    }
}
```

```csharp
public class Solution {
    public int ShortestSubarray(int[] nums, int k) {
        int n = nums.Length;
        long[] prefix = new long[n + 1];
        for (int i = 0; i < n; i++) {
            prefix[i + 1] = prefix[i] + nums[i];
        }

        var dq = new LinkedList<int>();
        int res = n + 1;

        for (int i = 0; i <= n; i++) {
            while (dq.Count > 0 && prefix[i] - prefix[dq.First.Value] >= k) {
                res = Math.Min(res, i - dq.First.Value);
                dq.RemoveFirst();
            }
            while (dq.Count > 0 && prefix[i] <= prefix[dq.Last.Value]) {
                dq.RemoveLast();
            }
            dq.AddLast(i);
        }

        return res <= n ? res : -1;
    }
}
```

```go
func shortestSubarray(nums []int, k int) int {
    n := len(nums)
    prefix := make([]int64, n+1)
    for i, num := range nums {
        prefix[i+1] = prefix[i] + int64(num)
    }

    dq := make([]int, 0, n+1)
    res := n + 1

    for i := 0; i <= n; i++ {
        for len(dq) > 0 && prefix[i]-prefix[dq[0]] >= int64(k) {
            if i-dq[0] < res {
                res = i - dq[0]
            }
            dq = dq[1:]
        }
        for len(dq) > 0 && prefix[i] <= prefix[dq[len(dq)-1]] {
            dq = dq[:len(dq)-1]
        }
        dq = append(dq, i)
    }

    if res <= n {
        return res
    }
    return -1
}
```

```kotlin
class Solution {
    fun shortestSubarray(nums: IntArray, k: Int): Int {
        val n = nums.size
        val prefix = LongArray(n + 1)
        for (i in nums.indices) {
            prefix[i + 1] = prefix[i] + nums[i]
        }

        val dq = java.util.ArrayDeque<Int>()
        var res = n + 1

        for (i in 0..n) {
            while (dq.isNotEmpty() && prefix[i] - prefix[dq.peekFirst()] >= k) {
                res = minOf(res, i - dq.pollFirst())
            }
            while (dq.isNotEmpty() && prefix[i] <= prefix[dq.peekLast()]) {
                dq.pollLast()
            }
            dq.addLast(i)
        }

        return if (res <= n) res else -1
    }
}
```

```swift
class Solution {
    func shortestSubarray(_ nums: [Int], _ k: Int) -> Int {
        let n = nums.count
        var prefix = Array(repeating: 0, count: n + 1)
        for i in 0..<n {
            prefix[i + 1] = prefix[i] + nums[i]
        }

        var dq = Deque<Int>()
        var res = n + 1

        for i in 0...n {
            while let front = dq.first, prefix[i] - prefix[front] >= k {
                res = min(res, i - dq.removeFirst())
            }
            while let back = dq.last, prefix[i] <= prefix[back] {
                dq.removeLast()
            }
            dq.append(i)
        }

        return res <= n ? res : -1
    }
}
```

```rust
impl Solution {
    pub fn shortest_subarray(nums: Vec<i32>, k: i32) -> i32 {
        let n = nums.len();
        let mut prefix = vec![0i64; n + 1];
        for (i, &num) in nums.iter().enumerate() {
            prefix[i + 1] = prefix[i] + num as i64;
        }

        let mut dq = VecDeque::new();
        let mut res = n + 1;

        for i in 0..=n {
            while let Some(&front) = dq.front() {
                if prefix[i] - prefix[front] >= k as i64 {
                    res = res.min(i - front);
                    dq.pop_front();
                } else {
                    break;
                }
            }
            while let Some(&back) = dq.back() {
                if prefix[i] <= prefix[back] {
                    dq.pop_back();
                } else {
                    break;
                }
            }
            dq.push_back(i);
        }

        if res <= n { res as i32 } else { -1 }
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[]} nums
     * @param {number} k
     * @return {number}
     */
    shortestSubarray(nums: number[], k: number): number {
        const n = nums.length;
        const prefix: number[] = new Array(n + 1).fill(0);
        for (let i = 0; i < n; i++) {
            prefix[i + 1] = prefix[i] + nums[i];
        }

        const dq = new Deque();
        let res = n + 1;

        for (let i = 0; i <= n; i++) {
            while (dq.size() > 0 && prefix[i] - prefix[dq.front()] >= k) {
                res = Math.min(res, i - dq.popFront());
            }
            while (dq.size() > 0 && prefix[i] <= prefix[dq.back()]) {
                dq.popBack();
            }
            dq.pushBack(i);
        }

        return res <= n ? res : -1;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n)$
- Space complexity: $O(n)$

> Where $n$ is the length of `nums`. Each index is pushed onto and popped from the deque at most once.

---

## Common Pitfalls

### Using 32-Bit Integers for Prefix Sums

With up to $10^5$ elements each ranging from $-10^5$ to $10^5$, prefix sums can reach $\pm 10^{10}$, which overflows a 32-bit signed integer. Always use 64-bit integers (`long`, `long long`, `int64`, `i64`) for prefix sums and comparisons against `k`.

### Applying a Standard Two-Pointer Sliding Window

A classic sliding window assumes that adding elements increases the sum and removing elements decreases it. When `nums` contains negative values, shrinking the window from the left can skip over a shorter valid subarray that starts after a negative dip.

### Using $O(n)$ Front Removals on an Array

In languages like Swift or Python, calling `removeFirst()` or `pop(0)` on a plain array takes $O(n)$ time per call and degrades the deque solution to $O(n^2)$. Use a true double-ended queue (`deque`, `VecDeque`, `ArrayDeque`, `Deque`) or track a `head` index pointer.
