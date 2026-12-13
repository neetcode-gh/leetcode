## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Prefix Sums & Subarrays** - Computing contiguous subarray sums efficiently
- **Heaps / Priority Queues** - Merging $n$ sorted sequences of subarray sums without storing all of them
- **Binary Search & Sliding Window** - Counting and summing subarrays with sum at most a threshold in linear time

---

## 1. Brute Force + Sorting

### Intuition

With $n \le 1000$, there are at most $\frac{n(n + 1)}{2} \approx 5 \times 10^5$ nonempty contiguous subarrays. Generating every subarray sum explicitly, sorting the resulting list, and summing the 1-indexed range `[left, right]` modulo $10^9 + 7$ is fast enough to pass all test cases and gives a clear baseline.

### Algorithm

1. Initialize a list `sums` to hold all $\frac{n(n + 1)}{2}$ subarray sums.
2. For each starting index `i` from `0` to `n - 1`:
   - Maintain a running `total = 0`.
   - For each ending index `j` from `i` to `n - 1`, add `nums[j]` to `total` and append `total` to `sums`.
3. Sort `sums` in nondecreasing order.
4. Sum `sums[left - 1]` through `sums[right - 1]`, taking modulo $10^9 + 7$ at each step, and return the result.

::tabs-start

```python
class Solution:
    def rangeSum(self, nums: List[int], n: int, left: int, right: int) -> int:
        MOD = 10**9 + 7
        sums = []
        for i in range(n):
            total = 0
            for j in range(i, n):
                total += nums[j]
                sums.append(total)

        sums.sort()
        return sum(sums[left - 1 : right]) % MOD
```

```java
class Solution {
    public int rangeSum(int[] nums, int n, int left, int right) {
        int MOD = 1_000_000_007;
        int[] sums = new int[n * (n + 1) / 2];
        int pos = 0;

        for (int i = 0; i < n; i++) {
            int total = 0;
            for (int j = i; j < n; j++) {
                total += nums[j];
                sums[pos++] = total;
            }
        }

        Arrays.sort(sums);
        int ans = 0;
        for (int i = left - 1; i < right; i++) {
            ans = (ans + sums[i]) % MOD;
        }
        return ans;
    }
}
```

```cpp
class Solution {
public:
    int rangeSum(vector<int>& nums, int n, int left, int right) {
        const int MOD = 1e9 + 7;
        vector<int> sums;
        sums.reserve(n * (n + 1) / 2);

        for (int i = 0; i < n; i++) {
            int total = 0;
            for (int j = i; j < n; j++) {
                total += nums[j];
                sums.push_back(total);
            }
        }

        sort(sums.begin(), sums.end());
        int ans = 0;
        for (int i = left - 1; i < right; i++) {
            ans = (ans + sums[i]) % MOD;
        }
        return ans;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[]} nums
     * @param {number} n
     * @param {number} left
     * @param {number} right
     * @return {number}
     */
    rangeSum(nums, n, left, right) {
        const MOD = 1e9 + 7;
        const sums = [];

        for (let i = 0; i < n; i++) {
            let total = 0;
            for (let j = i; j < n; j++) {
                total += nums[j];
                sums.push(total);
            }
        }

        sums.sort((a, b) => a - b);
        let ans = 0;
        for (let i = left - 1; i < right; i++) {
            ans = (ans + sums[i]) % MOD;
        }
        return ans;
    }
}
```

```csharp
public class Solution {
    public int RangeSum(int[] nums, int n, int left, int right) {
        const int MOD = 1_000_000_007;
        int[] sums = new int[n * (n + 1) / 2];
        int pos = 0;

        for (int i = 0; i < n; i++) {
            int total = 0;
            for (int j = i; j < n; j++) {
                total += nums[j];
                sums[pos++] = total;
            }
        }

        Array.Sort(sums);
        int ans = 0;
        for (int i = left - 1; i < right; i++) {
            ans = (ans + sums[i]) % MOD;
        }
        return ans;
    }
}
```

```go
func rangeSum(nums []int, n int, left int, right int) int {
    const mod = 1000000007
    sums := make([]int, 0, n*(n+1)/2)

    for i := 0; i < n; i++ {
        total := 0
        for j := i; j < n; j++ {
            total += nums[j]
            sums = append(sums, total)
        }
    }

    sort.Ints(sums)
    ans := 0
    for i := left - 1; i < right; i++ {
        ans = (ans + sums[i]) % mod
    }
    return ans
}
```

```kotlin
class Solution {
    fun rangeSum(nums: IntArray, n: Int, left: Int, right: Int): Int {
        val mod = 1_000_000_007
        val sums = IntArray(n * (n + 1) / 2)
        var pos = 0

        for (i in 0 until n) {
            var total = 0
            for (j in i until n) {
                total += nums[j]
                sums[pos++] = total
            }
        }

        sums.sort()
        var ans = 0
        for (i in left - 1 until right) {
            ans = (ans + sums[i]) % mod
        }
        return ans
    }
}
```

```swift
class Solution {
    func rangeSum(_ nums: [Int], _ n: Int, _ left: Int, _ right: Int) -> Int {
        let mod = 1_000_000_007
        var sums = [Int]()
        sums.reserveCapacity(n * (n + 1) / 2)

        for i in 0..<n {
            var total = 0
            for j in i..<n {
                total += nums[j]
                sums.append(total)
            }
        }

        sums.sort()
        var ans = 0
        for i in (left - 1)..<right {
            ans = (ans + sums[i]) % mod
        }
        return ans
    }
}
```

```rust
impl Solution {
    pub fn range_sum(nums: Vec<i32>, n: i32, left: i32, right: i32) -> i32 {
        const MOD: i32 = 1_000_000_007;
        let n = n as usize;
        let mut sums = Vec::with_capacity(n * (n + 1) / 2);

        for i in 0..n {
            let mut total = 0;
            for j in i..n {
                total += nums[j];
                sums.push(total);
            }
        }

        sums.sort_unstable();
        let mut ans = 0;
        for i in (left - 1) as usize..right as usize {
            ans = (ans + sums[i]) % MOD;
        }
        ans
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[]} nums
     * @param {number} n
     * @param {number} left
     * @param {number} right
     * @return {number}
     */
    rangeSum(nums: number[], n: number, left: number, right: number): number {
        const MOD = 1e9 + 7;
        const sums: number[] = [];

        for (let i = 0; i < n; i++) {
            let total = 0;
            for (let j = i; j < n; j++) {
                total += nums[j];
                sums.push(total);
            }
        }

        sums.sort((a, b) => a - b);
        let ans = 0;
        for (let i = left - 1; i < right; i++) {
            ans = (ans + sums[i]) % MOD;
        }
        return ans;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n^2 \log n)$
- Space complexity: $O(n^2)$

> Where $n$ is the length of `nums`. Generating all $\frac{n(n + 1)}{2}$ sums takes $O(n^2)$ time and sorting them takes $O(n^2 \log(n^2)) = O(n^2 \log n)$ time.

---

## 2. Min-Heap (K-Way Merge)

### Intuition

Because every element in `nums` is strictly positive, the subarray sums starting at any fixed index `i` form a strictly increasing sequence: `nums[i]`, `nums[i] + nums[i + 1]`, and so on. That means all subarray sums can be viewed as $n$ already-sorted lists.

Instead of materializing all $O(n^2)$ sums in memory, we can perform a $k$-way merge using a min-heap of size at most $n$. We seed the heap with each single-element subarray `(nums[i], i)` and repeatedly pop the smallest sum; whenever we pop `(currSum, idx)`, we extend that subarray by one element if `idx + 1 < n`. Stopping after `right` pops reduces space complexity to $O(n)$.

### Algorithm

1. Initialize a min-heap containing `(nums[i], i)` for every `0 <= i < n`, where each pair stores `(subarraySum, endIndex)`.
2. Initialize `ans = 0`.
3. For `step` from `1` to `right`:
   - Pop `(currSum, idx)` from the min-heap.
   - If `step >= left`, update `ans = (ans + currSum) % MOD`.
   - If `idx + 1 < n`, push `(currSum + nums[idx + 1], idx + 1)` into the min-heap.
4. Return `ans`.

::tabs-start

```python
class Solution:
    def rangeSum(self, nums: List[int], n: int, left: int, right: int) -> int:
        MOD = 10**9 + 7
        min_heap = [(nums[i], i) for i in range(n)]
        heapq.heapify(min_heap)

        ans = 0
        for step in range(1, right + 1):
            curr_sum, idx = heapq.heappop(min_heap)
            if step >= left:
                ans = (ans + curr_sum) % MOD
            if idx + 1 < n:
                heapq.heappush(min_heap, (curr_sum + nums[idx + 1], idx + 1))

        return ans
```

```java
class Solution {
    public int rangeSum(int[] nums, int n, int left, int right) {
        int MOD = 1_000_000_007;
        PriorityQueue<int[]> minHeap = new PriorityQueue<>((a, b) -> a[0] - b[0]);

        for (int i = 0; i < n; i++) {
            minHeap.offer(new int[] { nums[i], i });
        }

        int ans = 0;
        for (int step = 1; step <= right; step++) {
            int[] curr = minHeap.poll();
            int currSum = curr[0], idx = curr[1];
            if (step >= left) {
                ans = (ans + currSum) % MOD;
            }
            if (idx + 1 < n) {
                minHeap.offer(new int[] { currSum + nums[idx + 1], idx + 1 });
            }
        }
        return ans;
    }
}
```

```cpp
class Solution {
public:
    int rangeSum(vector<int>& nums, int n, int left, int right) {
        const int MOD = 1e9 + 7;
        priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> minHeap;

        for (int i = 0; i < n; i++) {
            minHeap.push({nums[i], i});
        }

        int ans = 0;
        for (int step = 1; step <= right; step++) {
            auto [currSum, idx] = minHeap.top();
            minHeap.pop();
            if (step >= left) {
                ans = (ans + currSum) % MOD;
            }
            if (idx + 1 < n) {
                minHeap.push({currSum + nums[idx + 1], idx + 1});
            }
        }
        return ans;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[]} nums
     * @param {number} n
     * @param {number} left
     * @param {number} right
     * @return {number}
     */
    rangeSum(nums, n, left, right) {
        const MOD = 1e9 + 7;
        const minHeap = new MinPriorityQueue((a) => a[0]);

        for (let i = 0; i < n; i++) {
            minHeap.enqueue([nums[i], i]);
        }

        let ans = 0;
        for (let step = 1; step <= right; step++) {
            const [currSum, idx] = minHeap.dequeue();
            if (step >= left) {
                ans = (ans + currSum) % MOD;
            }
            if (idx + 1 < n) {
                minHeap.enqueue([currSum + nums[idx + 1], idx + 1]);
            }
        }
        return ans;
    }
}
```

```csharp
public class Solution {
    public int RangeSum(int[] nums, int n, int left, int right) {
        const int MOD = 1_000_000_007;
        var minHeap = new PriorityQueue<(int sum, int idx), int>();

        for (int i = 0; i < n; i++) {
            minHeap.Enqueue((nums[i], i), nums[i]);
        }

        int ans = 0;
        for (int step = 1; step <= right; step++) {
            var (currSum, idx) = minHeap.Dequeue();
            if (step >= left) {
                ans = (ans + currSum) % MOD;
            }
            if (idx + 1 < n) {
                int nextSum = currSum + nums[idx + 1];
                minHeap.Enqueue((nextSum, idx + 1), nextSum);
            }
        }
        return ans;
    }
}
```

```go
type SubarrayEntry struct {
    sum int
    idx int
}

type SubarrayMinHeap []SubarrayEntry

func (h SubarrayMinHeap) Len() int           { return len(h) }
func (h SubarrayMinHeap) Less(i, j int) bool { return h[i].sum < h[j].sum }
func (h SubarrayMinHeap) Swap(i, j int)      { h[i], h[j] = h[j], h[i] }
func (h *SubarrayMinHeap) Push(x interface{}) {
    *h = append(*h, x.(SubarrayEntry))
}
func (h *SubarrayMinHeap) Pop() interface{} {
    old := *h
    n := len(old)
    item := old[n-1]
    *h = old[:n-1]
    return item
}

func rangeSum(nums []int, n int, left int, right int) int {
    const mod = 1000000007
    h := &SubarrayMinHeap{}
    for i := 0; i < n; i++ {
        *h = append(*h, SubarrayEntry{nums[i], i})
    }
    heap.Init(h)

    ans := 0
    for step := 1; step <= right; step++ {
        curr := heap.Pop(h).(SubarrayEntry)
        if step >= left {
            ans = (ans + curr.sum) % mod
        }
        if curr.idx+1 < n {
            heap.Push(h, SubarrayEntry{curr.sum + nums[curr.idx+1], curr.idx + 1})
        }
    }
    return ans
}
```

```kotlin
class Solution {
    fun rangeSum(nums: IntArray, n: Int, left: Int, right: Int): Int {
        val mod = 1_000_000_007
        val minHeap = PriorityQueue<IntArray>(compareBy { it[0] })

        for (i in 0 until n) {
            minHeap.offer(intArrayOf(nums[i], i))
        }

        var ans = 0
        for (step in 1..right) {
            val curr = minHeap.poll()
            val currSum = curr[0]
            val idx = curr[1]
            if (step >= left) {
                ans = (ans + currSum) % mod
            }
            if (idx + 1 < n) {
                minHeap.offer(intArrayOf(currSum + nums[idx + 1], idx + 1))
            }
        }
        return ans
    }
}
```

```swift
class Solution {
    func rangeSum(_ nums: [Int], _ n: Int, _ left: Int, _ right: Int) -> Int {
        let mod = 1_000_000_007
        var heap = [(Int, Int)]()

        func push(_ item: (Int, Int)) {
            heap.append(item)
            var i = heap.count - 1
            while i > 0 {
                let p = (i - 1) / 2
                if heap[p].0 <= heap[i].0 { break }
                heap.swapAt(p, i)
                i = p
            }
        }

        func pop() -> (Int, Int) {
            let top = heap[0]
            let last = heap.removeLast()
            if !heap.isEmpty {
                heap[0] = last
                var i = 0
                while 2 * i + 1 < heap.count {
                    var j = 2 * i + 1
                    if j + 1 < heap.count && heap[j + 1].0 < heap[j].0 {
                        j += 1
                    }
                    if heap[i].0 <= heap[j].0 { break }
                    heap.swapAt(i, j)
                    i = j
                }
            }
            return top
        }

        for i in 0..<n {
            push((nums[i], i))
        }

        var ans = 0
        for step in 1...right {
            let (currSum, idx) = pop()
            if step >= left {
                ans = (ans + currSum) % mod
            }
            if idx + 1 < n {
                push((currSum + nums[idx + 1], idx + 1))
            }
        }
        return ans
    }
}
```

```rust
impl Solution {
    pub fn range_sum(nums: Vec<i32>, n: i32, left: i32, right: i32) -> i32 {
        const MOD: i32 = 1_000_000_007;
        let n = n as usize;
        let mut min_heap = BinaryHeap::new();

        for i in 0..n {
            min_heap.push(Reverse((nums[i], i)));
        }

        let mut ans = 0;
        for step in 1..=right {
            if let Some(Reverse((curr_sum, idx))) = min_heap.pop() {
                if step >= left {
                    ans = (ans + curr_sum) % MOD;
                }
                if idx + 1 < n {
                    min_heap.push(Reverse((curr_sum + nums[idx + 1], idx + 1)));
                }
            }
        }
        ans
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[]} nums
     * @param {number} n
     * @param {number} left
     * @param {number} right
     * @return {number}
     */
    rangeSum(nums: number[], n: number, left: number, right: number): number {
        const MOD = 1e9 + 7;
        const minHeap = new MinPriorityQueue((a: number[]) => a[0]);

        for (let i = 0; i < n; i++) {
            minHeap.enqueue([nums[i], i]);
        }

        let ans = 0;
        for (let step = 1; step <= right; step++) {
            const [currSum, idx]: number[] = minHeap.dequeue();
            if (step >= left) {
                ans = (ans + currSum) % MOD;
            }
            if (idx + 1 < n) {
                minHeap.enqueue([currSum + nums[idx + 1], idx + 1]);
            }
        }
        return ans;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(\text{right} \cdot \log n)$, which is $O(n^2 \log n)$ in the worst case
- Space complexity: $O(n)$

> Where $n$ is the length of `nums`. The heap holds at most $n$ active subarrays at any time.

---

## 3. Binary Search + Sliding Window

### Intuition

Let `sumOfFirstK(k)` be the sum of the `k` smallest subarray sums. Our answer is simply `(sumOfFirstK(right) - sumOfFirstK(left - 1)) % MOD`.

Because all elements of `nums` are positive, for any candidate threshold `maxSum`, a single two-pointer sliding window pass computes both the number of subarrays with sum at most `maxSum` and the sum of all such subarrays in $O(n)$ time. Binary searching for the smallest threshold `target` whose count is at least `k` lets us compute `sumOfFirstK(k)` directly: any excess subarrays beyond `k` must all have sum equal to `target`, so we subtract `(count - k) * target` from the total sum.

### Algorithm

1. Define helper `countAndSum(maxSum)` using a sliding window `[l, r]`:
   - Maintain `windowSum` (sum of `nums[l..r]`) and `currSum` (sum of all subarrays ending at `r` and starting in `[l..r]`).
   - For each `r` from `0` to `n - 1`:
     - Add `nums[r] * (r - l + 1)` to `currSum` and `nums[r]` to `windowSum`.
     - While `windowSum > maxSum`, subtract `windowSum` from `currSum`, subtract `nums[l]` from `windowSum`, and increment `l`.
     - Add `r - l + 1` to `count` and `currSum` to `totalSum`.
   - Return `(count, totalSum)`.
2. Define helper `sumOfFirstK(k)`:
   - If `k == 0`, return `0`.
   - Binary search `target` in `[min(nums), sum(nums)]` for the smallest value such that `countAndSum(target).count >= k`.
   - Compute `(count, totalSum) = countAndSum(target)` and return `totalSum - (count - k) * target`.
3. Return `(sumOfFirstK(right) - sumOfFirstK(left - 1)) % MOD` using 64-bit integers to avoid overflow before taking the final modulo.

::tabs-start

```python
class Solution:
    def rangeSum(self, nums: List[int], n: int, left: int, right: int) -> int:
        MOD = 10**9 + 7
        min_val = min(nums)
        max_val = sum(nums)

        def count_and_sum(max_sum: int):
            count = 0
            total_sum = 0
            window_sum = 0
            curr_sum = 0
            l = 0

            for r in range(n):
                curr_sum += nums[r] * (r - l + 1)
                window_sum += nums[r]
                while window_sum > max_sum:
                    curr_sum -= window_sum
                    window_sum -= nums[l]
                    l += 1
                count += r - l + 1
                total_sum += curr_sum
            return count, total_sum

        def sum_of_first_k(k: int) -> int:
            if k == 0:
                return 0
            lo, hi = min_val, max_val
            while lo < hi:
                mid = (lo + hi) // 2
                if count_and_sum(mid)[0] >= k:
                    hi = mid
                else:
                    lo = mid + 1
            count, total_sum = count_and_sum(lo)
            return total_sum - (count - k) * lo

        return (sum_of_first_k(right) - sum_of_first_k(left - 1)) % MOD
```

```java
class Solution {
    public int rangeSum(int[] nums, int n, int left, int right) {
        long MOD = 1_000_000_007L;
        int minVal = nums[0], maxVal = 0;
        for (int num : nums) {
            minVal = Math.min(minVal, num);
            maxVal += num;
        }

        long res = sumOfFirstK(nums, n, right, minVal, maxVal)
                 - sumOfFirstK(nums, n, left - 1, minVal, maxVal);
        return (int) (res % MOD);
    }

    private long[] countAndSum(int[] nums, int n, int maxSum) {
        long count = 0, totalSum = 0;
        long windowSum = 0, currSum = 0;
        int l = 0;

        for (int r = 0; r < n; r++) {
            currSum += (long) nums[r] * (r - l + 1);
            windowSum += nums[r];
            while (windowSum > maxSum) {
                currSum -= windowSum;
                windowSum -= nums[l++];
            }
            count += r - l + 1;
            totalSum += currSum;
        }
        return new long[] { count, totalSum };
    }

    private long sumOfFirstK(int[] nums, int n, int k, int minVal, int maxVal) {
        if (k == 0) return 0;
        int lo = minVal, hi = maxVal;
        while (lo < hi) {
            int mid = lo + (hi - lo) / 2;
            if (countAndSum(nums, n, mid)[0] >= k) {
                hi = mid;
            } else {
                lo = mid + 1;
            }
        }
        long[] res = countAndSum(nums, n, lo);
        return res[1] - (res[0] - k) * lo;
    }
}
```

```cpp
class Solution {
public:
    int rangeSum(vector<int>& nums, int n, int left, int right) {
        const long long MOD = 1e9 + 7;
        int minVal = *min_element(nums.begin(), nums.end());
        int maxVal = accumulate(nums.begin(), nums.end(), 0);

        auto countAndSum = [&](int maxSum) -> pair<long long, long long> {
            long long count = 0, totalSum = 0;
            long long windowSum = 0, currSum = 0;
            int l = 0;

            for (int r = 0; r < n; r++) {
                currSum += 1LL * nums[r] * (r - l + 1);
                windowSum += nums[r];
                while (windowSum > maxSum) {
                    currSum -= windowSum;
                    windowSum -= nums[l++];
                }
                count += r - l + 1;
                totalSum += currSum;
            }
            return {count, totalSum};
        };

        auto sumOfFirstK = [&](int k) -> long long {
            if (k == 0) return 0;
            int lo = minVal, hi = maxVal;
            while (lo < hi) {
                int mid = lo + (hi - lo) / 2;
                if (countAndSum(mid).first >= k) {
                    hi = mid;
                } else {
                    lo = mid + 1;
                }
            }
            auto [count, totalSum] = countAndSum(lo);
            return totalSum - (count - k) * lo;
        };

        return (sumOfFirstK(right) - sumOfFirstK(left - 1)) % MOD;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[]} nums
     * @param {number} n
     * @param {number} left
     * @param {number} right
     * @return {number}
     */
    rangeSum(nums, n, left, right) {
        const MOD = 1e9 + 7;
        let minVal = nums[0];
        let maxVal = 0;
        for (const num of nums) {
            if (num < minVal) minVal = num;
            maxVal += num;
        }

        const countAndSum = (maxSum) => {
            let count = 0;
            let totalSum = 0;
            let windowSum = 0;
            let currSum = 0;
            let l = 0;

            for (let r = 0; r < n; r++) {
                currSum += nums[r] * (r - l + 1);
                windowSum += nums[r];
                while (windowSum > maxSum) {
                    currSum -= windowSum;
                    windowSum -= nums[l++];
                }
                count += r - l + 1;
                totalSum += currSum;
            }
            return [count, totalSum];
        };

        const sumOfFirstK = (k) => {
            if (k === 0) return 0;
            let lo = minVal;
            let hi = maxVal;
            while (lo < hi) {
                const mid = (lo + hi) >> 1;
                if (countAndSum(mid)[0] >= k) {
                    hi = mid;
                } else {
                    lo = mid + 1;
                }
            }
            const [count, totalSum] = countAndSum(lo);
            return totalSum - (count - k) * lo;
        };

        return (sumOfFirstK(right) - sumOfFirstK(left - 1)) % MOD;
    }
}
```

```csharp
public class Solution {
    public int RangeSum(int[] nums, int n, int left, int right) {
        const long MOD = 1_000_000_007L;
        int minVal = nums[0], maxVal = 0;
        foreach (int num in nums) {
            if (num < minVal) minVal = num;
            maxVal += num;
        }

        long res = SumOfFirstK(nums, n, right, minVal, maxVal)
                 - SumOfFirstK(nums, n, left - 1, minVal, maxVal);
        return (int)(res % MOD);
    }

    private (long count, long totalSum) CountAndSum(int[] nums, int n, int maxSum) {
        long count = 0, totalSum = 0;
        long windowSum = 0, currSum = 0;
        int l = 0;

        for (int r = 0; r < n; r++) {
            currSum += (long)nums[r] * (r - l + 1);
            windowSum += nums[r];
            while (windowSum > maxSum) {
                currSum -= windowSum;
                windowSum -= nums[l++];
            }
            count += r - l + 1;
            totalSum += currSum;
        }
        return (count, totalSum);
    }

    private long SumOfFirstK(int[] nums, int n, int k, int minVal, int maxVal) {
        if (k == 0) return 0;
        int lo = minVal, hi = maxVal;
        while (lo < hi) {
            int mid = lo + (hi - lo) / 2;
            if (CountAndSum(nums, n, mid).count >= k) {
                hi = mid;
            } else {
                lo = mid + 1;
            }
        }
        var (count, totalSum) = CountAndSum(nums, n, lo);
        return totalSum - (count - k) * lo;
    }
}
```

```go
func rangeSum(nums []int, n int, left int, right int) int {
    const mod int64 = 1000000007
    minVal, maxVal := nums[0], 0
    for _, num := range nums {
        if num < minVal {
            minVal = num
        }
        maxVal += num
    }

    countAndSum := func(maxSum int) (int64, int64) {
        var count, totalSum, windowSum, currSum int64
        l := 0
        for r := 0; r < n; r++ {
            currSum += int64(nums[r]) * int64(r-l+1)
            windowSum += int64(nums[r])
            for windowSum > int64(maxSum) {
                currSum -= windowSum
                windowSum -= int64(nums[l])
                l++
            }
            count += int64(r - l + 1)
            totalSum += currSum
        }
        return count, totalSum
    }

    sumOfFirstK := func(k int) int64 {
        if k == 0 {
            return 0
        }
        lo, hi := minVal, maxVal
        for lo < hi {
            mid := lo + (hi-lo)/2
            cnt, _ := countAndSum(mid)
            if cnt >= int64(k) {
                hi = mid
            } else {
                lo = mid + 1
            }
        }
        cnt, totalSum := countAndSum(lo)
        return totalSum - (cnt-int64(k))*int64(lo)
    }

    return int((sumOfFirstK(right) - sumOfFirstK(left-1)) % mod)
}
```

```kotlin
class Solution {
    fun rangeSum(nums: IntArray, n: Int, left: Int, right: Int): Int {
        val mod = 1_000_000_007L
        var minVal = nums[0]
        var maxVal = 0
        for (num in nums) {
            if (num < minVal) minVal = num
            maxVal += num
        }

        fun countAndSum(maxSum: Int): Pair<Long, Long> {
            var count = 0L
            var totalSum = 0L
            var windowSum = 0L
            var currSum = 0L
            var l = 0

            for (r in 0 until n) {
                currSum += nums[r].toLong() * (r - l + 1)
                windowSum += nums[r]
                while (windowSum > maxSum) {
                    currSum -= windowSum
                    windowSum -= nums[l++]
                }
                count += r - l + 1
                totalSum += currSum
            }
            return Pair(count, totalSum)
        }

        fun sumOfFirstK(k: Int): Long {
            if (k == 0) return 0L
            var lo = minVal
            var hi = maxVal
            while (lo < hi) {
                val mid = lo + (hi - lo) / 2
                if (countAndSum(mid).first >= k) {
                    hi = mid
                } else {
                    lo = mid + 1
                }
            }
            val (count, totalSum) = countAndSum(lo)
            return totalSum - (count - k) * lo.toLong()
        }

        return ((sumOfFirstK(right) - sumOfFirstK(left - 1)) % mod).toInt()
    }
}
```

```swift
class Solution {
    func rangeSum(_ nums: [Int], _ n: Int, _ left: Int, _ right: Int) -> Int {
        let mod = 1_000_000_007
        var minVal = nums[0]
        var maxVal = 0
        for num in nums {
            if num < minVal { minVal = num }
            maxVal += num
        }

        func countAndSum(_ maxSum: Int) -> (Int, Int) {
            var count = 0
            var totalSum = 0
            var windowSum = 0
            var currSum = 0
            var l = 0

            for r in 0..<n {
                currSum += nums[r] * (r - l + 1)
                windowSum += nums[r]
                while windowSum > maxSum {
                    currSum -= windowSum
                    windowSum -= nums[l]
                    l += 1
                }
                count += r - l + 1
                totalSum += currSum
            }
            return (count, totalSum)
        }

        func sumOfFirstK(_ k: Int) -> Int {
            if k == 0 { return 0 }
            var lo = minVal
            var hi = maxVal
            while lo < hi {
                let mid = lo + (hi - lo) / 2
                if countAndSum(mid).0 >= k {
                    hi = mid
                } else {
                    lo = mid + 1
                }
            }
            let (count, totalSum) = countAndSum(lo)
            return totalSum - (count - k) * lo
        }

        return (sumOfFirstK(right) - sumOfFirstK(left - 1)) % mod
    }
}
```

```rust
impl Solution {
    pub fn range_sum(nums: Vec<i32>, n: i32, left: i32, right: i32) -> i32 {
        const MOD: i64 = 1_000_000_007;
        let n = n as usize;
        let min_val = *nums.iter().min().unwrap();
        let max_val: i32 = nums.iter().sum();

        let count_and_sum = |max_sum: i32| -> (i64, i64) {
            let mut count = 0i64;
            let mut total_sum = 0i64;
            let mut window_sum = 0i64;
            let mut curr_sum = 0i64;
            let mut l = 0usize;

            for r in 0..n {
                curr_sum += nums[r] as i64 * (r - l + 1) as i64;
                window_sum += nums[r] as i64;
                while window_sum > max_sum as i64 {
                    curr_sum -= window_sum;
                    window_sum -= nums[l] as i64;
                    l += 1;
                }
                count += (r - l + 1) as i64;
                total_sum += curr_sum;
            }
            (count, total_sum)
        };

        let sum_of_first_k = |k: i64| -> i64 {
            if k == 0 {
                return 0;
            }
            let (mut lo, mut hi) = (min_val, max_val);
            while lo < hi {
                let mid = lo + (hi - lo) / 2;
                if count_and_sum(mid).0 >= k {
                    hi = mid;
                } else {
                    lo = mid + 1;
                }
            }
            let (count, total_sum) = count_and_sum(lo);
            total_sum - (count - k) * lo as i64
        };

        ((sum_of_first_k(right as i64) - sum_of_first_k((left - 1) as i64)) % MOD) as i32
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[]} nums
     * @param {number} n
     * @param {number} left
     * @param {number} right
     * @return {number}
     */
    rangeSum(nums: number[], n: number, left: number, right: number): number {
        const MOD = 1e9 + 7;
        let minVal = nums[0];
        let maxVal = 0;
        for (const num of nums) {
            if (num < minVal) minVal = num;
            maxVal += num;
        }

        const countAndSum = (maxSum: number): [number, number] => {
            let count = 0;
            let totalSum = 0;
            let windowSum = 0;
            let currSum = 0;
            let l = 0;

            for (let r = 0; r < n; r++) {
                currSum += nums[r] * (r - l + 1);
                windowSum += nums[r];
                while (windowSum > maxSum) {
                    currSum -= windowSum;
                    windowSum -= nums[l++];
                }
                count += r - l + 1;
                totalSum += currSum;
            }
            return [count, totalSum];
        };

        const sumOfFirstK = (k: number): number => {
            if (k === 0) return 0;
            let lo = minVal;
            let hi = maxVal;
            while (lo < hi) {
                const mid = (lo + hi) >> 1;
                if (countAndSum(mid)[0] >= k) {
                    hi = mid;
                } else {
                    lo = mid + 1;
                }
            }
            const [count, totalSum] = countAndSum(lo);
            return totalSum - (count - k) * lo;
        };

        return (sumOfFirstK(right) - sumOfFirstK(left - 1)) % MOD;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n \log S)$
- Space complexity: $O(1)$

> Where $n$ is the length of `nums` and $S$ is the total sum of all elements in `nums`.

---

## Common Pitfalls

### Off-by-One Indexing for `left` and `right`

The problem defines `left` and `right` as **1-indexed** inclusive bounds. In 0-indexed arrays, this corresponds to indices `left - 1` through `right - 1` inclusive, and in the binary search approach, the prefix difference is `sumOfFirstK(right) - sumOfFirstK(left - 1)`.

### Integer Overflow Before Applying Modulo

With $n = 1000$ and $\text{nums}[i] = 100$, the sum of all subarray sums can reach roughly $1.67 \times 10^{10}$, which overflows a 32-bit signed integer. Always apply modulo $10^9 + 7$ incrementally during summation (or use 64-bit integers in the binary search approach before taking the final modulo).

### Forgetting Duplicate Sums at the Binary Search Boundary

Multiple distinct subarrays can share the exact same sum `target`. In the binary search approach, `countAndSum(target)` may count more than `k` subarrays because of ties at `target`. Every excess subarray has sum exactly `target`, so you must subtract `(count - k) * target` from `totalSum`.
