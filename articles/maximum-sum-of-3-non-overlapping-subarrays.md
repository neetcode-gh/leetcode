## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Sliding Window** - Computing fixed-length subarray sums in $O(n)$ time without recomputing overlapping elements
- **Dynamic Programming (1D/2D)** - Formulating take-or-skip transitions and reconstructing the optimal choices
- **Prefix and Suffix Precomputation** - Tracking the best index to the left and right of every position in linear time

---

## 1. Dynamic Programming (Bottom-Up with Path Reconstruction)

### Intuition

Every candidate subarray has a fixed length `k`, so we can first compute an array `windowSum` of length `m = n - k + 1`, where `windowSum[i]` is the sum of `nums[i .. i + k - 1]`. Now the problem becomes choosing `3` indices from `windowSum` spaced at least `k` apart to maximize their sum, breaking ties by preferring smaller indices.

Define `dp[c][i]` as the maximum sum we can obtain by choosing `c` non-overlapping subarrays starting at or after index `i`. At each index `i`, we either take the subarray starting at `i` (gaining `windowSum[i] + dp[c - 1][i + k]`) or skip `i` (moving to `dp[c][i + 1]`). Once the table is filled from right to left, reconstructing the indices from left to right naturally breaks ties in favor of the lexicographically smallest answer: whenever taking `i` achieves at least the same total sum as skipping `i`, we pick `i` and jump forward by `k`.

### Algorithm

1. Compute `windowSum` of size `m = n - k + 1` using a sliding window of length `k`.
2. Allocate a `4 x (m + 1)` DP table `dp` initialized to `-1`, with row `dp[0]` filled with `0`.
3. For `c` from `1` to `3`, iterate `i` from `m - 1 - (c - 1) * k` down to `0`:
   - `take = windowSum[i] + (0 if c == 1 else dp[c - 1][i + k])`
   - `skip = dp[c][i + 1]`
   - `dp[c][i] = max(take, skip)`
4. Reconstruct the `3` starting indices starting from `i = 0` and `c = 3`:
   - While `c > 0`, compute `take = windowSum[i] + (0 if c == 1 else dp[c - 1][i + k])`.
   - If `take >= dp[c][i + 1]`, record `i`, set `i += k`, and decrement `c`; otherwise increment `i`.
5. Return the recorded indices.

::tabs-start

```python
class Solution:
    def maxSumOfThreeSubarrays(self, nums: List[int], k: int) -> List[int]:
        n = len(nums)
        m = n - k + 1
        window_sum = [0] * m
        cur = sum(nums[:k])
        window_sum[0] = cur
        for i in range(1, m):
            cur += nums[i + k - 1] - nums[i - 1]
            window_sum[i] = cur

        dp = [[-1] * (m + 1) for _ in range(4)]
        for i in range(m + 1):
            dp[0][i] = 0

        for c in range(1, 4):
            limit = m - 1 - (c - 1) * k
            for i in range(limit, -1, -1):
                take = window_sum[i] + (0 if c == 1 else dp[c - 1][i + k])
                skip = dp[c][i + 1]
                dp[c][i] = max(take, skip)

        res = []
        i, c = 0, 3
        while c > 0:
            take = window_sum[i] + (0 if c == 1 else dp[c - 1][i + k])
            if take >= dp[c][i + 1]:
                res.append(i)
                i += k
                c -= 1
            else:
                i += 1

        return res
```

```java
class Solution {
    public int[] maxSumOfThreeSubarrays(int[] nums, int k) {
        int n = nums.length;
        int m = n - k + 1;
        int[] windowSum = new int[m];
        int cur = 0;
        for (int i = 0; i < k; i++) {
            cur += nums[i];
        }
        windowSum[0] = cur;
        for (int i = 1; i < m; i++) {
            cur += nums[i + k - 1] - nums[i - 1];
            windowSum[i] = cur;
        }

        int[][] dp = new int[4][m + 1];
        for (int c = 1; c <= 3; c++) {
            Arrays.fill(dp[c], -1);
            int limit = m - 1 - (c - 1) * k;
            for (int i = limit; i >= 0; i--) {
                int take = windowSum[i] + (c == 1 ? 0 : dp[c - 1][i + k]);
                int skip = dp[c][i + 1];
                dp[c][i] = Math.max(take, skip);
            }
        }

        int[] res = new int[3];
        int idx = 0, i = 0, c = 3;
        while (c > 0) {
            int take = windowSum[i] + (c == 1 ? 0 : dp[c - 1][i + k]);
            if (take >= dp[c][i + 1]) {
                res[idx++] = i;
                i += k;
                c--;
            } else {
                i++;
            }
        }

        return res;
    }
}
```

```cpp
class Solution {
public:
    vector<int> maxSumOfThreeSubarrays(vector<int>& nums, int k) {
        int n = nums.size();
        int m = n - k + 1;
        vector<int> windowSum(m, 0);
        int cur = 0;
        for (int i = 0; i < k; i++) {
            cur += nums[i];
        }
        windowSum[0] = cur;
        for (int i = 1; i < m; i++) {
            cur += nums[i + k - 1] - nums[i - 1];
            windowSum[i] = cur;
        }

        vector<vector<int>> dp(4, vector<int>(m + 1, -1));
        fill(dp[0].begin(), dp[0].end(), 0);

        for (int c = 1; c <= 3; c++) {
            int limit = m - 1 - (c - 1) * k;
            for (int i = limit; i >= 0; i--) {
                int take = windowSum[i] + (c == 1 ? 0 : dp[c - 1][i + k]);
                int skip = dp[c][i + 1];
                dp[c][i] = max(take, skip);
            }
        }

        vector<int> res;
        int i = 0, c = 3;
        while (c > 0) {
            int take = windowSum[i] + (c == 1 ? 0 : dp[c - 1][i + k]);
            if (take >= dp[c][i + 1]) {
                res.push_back(i);
                i += k;
                c--;
            } else {
                i++;
            }
        }

        return res;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[]} nums
     * @param {number} k
     * @return {number[]}
     */
    maxSumOfThreeSubarrays(nums, k) {
        const n = nums.length;
        const m = n - k + 1;
        const windowSum = new Array(m).fill(0);
        let cur = 0;
        for (let i = 0; i < k; i++) {
            cur += nums[i];
        }
        windowSum[0] = cur;
        for (let i = 1; i < m; i++) {
            cur += nums[i + k - 1] - nums[i - 1];
            windowSum[i] = cur;
        }

        const dp = Array.from({ length: 4 }, () => new Array(m + 1).fill(-1));
        dp[0].fill(0);

        for (let c = 1; c <= 3; c++) {
            const limit = m - 1 - (c - 1) * k;
            for (let i = limit; i >= 0; i--) {
                const take = windowSum[i] + (c === 1 ? 0 : dp[c - 1][i + k]);
                const skip = dp[c][i + 1];
                dp[c][i] = Math.max(take, skip);
            }
        }

        const res = [];
        let i = 0,
            c = 3;
        while (c > 0) {
            const take = windowSum[i] + (c === 1 ? 0 : dp[c - 1][i + k]);
            if (take >= dp[c][i + 1]) {
                res.push(i);
                i += k;
                c--;
            } else {
                i++;
            }
        }

        return res;
    }
}
```

```csharp
public class Solution {
    public int[] MaxSumOfThreeSubarrays(int[] nums, int k) {
        int n = nums.Length;
        int m = n - k + 1;
        int[] windowSum = new int[m];
        int cur = 0;
        for (int i = 0; i < k; i++) {
            cur += nums[i];
        }
        windowSum[0] = cur;
        for (int i = 1; i < m; i++) {
            cur += nums[i + k - 1] - nums[i - 1];
            windowSum[i] = cur;
        }

        int[][] dp = new int[4][];
        dp[0] = new int[m + 1];
        for (int c = 1; c <= 3; c++) {
            dp[c] = new int[m + 1];
            Array.Fill(dp[c], -1);
            int limit = m - 1 - (c - 1) * k;
            for (int i = limit; i >= 0; i--) {
                int take = windowSum[i] + (c == 1 ? 0 : dp[c - 1][i + k]);
                int skip = dp[c][i + 1];
                dp[c][i] = Math.Max(take, skip);
            }
        }

        int[] res = new int[3];
        int idx = 0, iPos = 0, count = 3;
        while (count > 0) {
            int take = windowSum[iPos] + (count == 1 ? 0 : dp[count - 1][iPos + k]);
            if (take >= dp[count][iPos + 1]) {
                res[idx++] = iPos;
                iPos += k;
                count--;
            } else {
                iPos++;
            }
        }

        return res;
    }
}
```

```go
func maxSumOfThreeSubarrays(nums []int, k int) []int {
    n := len(nums)
    m := n - k + 1
    windowSum := make([]int, m)
    cur := 0
    for i := 0; i < k; i++ {
        cur += nums[i]
    }
    windowSum[0] = cur
    for i := 1; i < m; i++ {
        cur += nums[i+k-1] - nums[i-1]
        windowSum[i] = cur
    }

    dp := make([][]int, 4)
    dp[0] = make([]int, m+1)
    for c := 1; c <= 3; c++ {
        dp[c] = make([]int, m+1)
        for i := range dp[c] {
            dp[c][i] = -1
        }
        limit := m - 1 - (c-1)*k
        for i := limit; i >= 0; i-- {
            take := windowSum[i]
            if c > 1 {
                take += dp[c-1][i+k]
            }
            skip := dp[c][i+1]
            if take >= skip {
                dp[c][i] = take
            } else {
                dp[c][i] = skip
            }
        }
    }

    res := make([]int, 0, 3)
    i, c := 0, 3
    for c > 0 {
        take := windowSum[i]
        if c > 1 {
            take += dp[c-1][i+k]
        }
        if take >= dp[c][i+1] {
            res = append(res, i)
            i += k
            c--
        } else {
            i++
        }
    }

    return res
}
```

```kotlin
class Solution {
    fun maxSumOfThreeSubarrays(nums: IntArray, k: Int): IntArray {
        val n = nums.size
        val m = n - k + 1
        val windowSum = IntArray(m)
        var cur = 0
        for (i in 0 until k) {
            cur += nums[i]
        }
        windowSum[0] = cur
        for (i in 1 until m) {
            cur += nums[i + k - 1] - nums[i - 1]
            windowSum[i] = cur
        }

        val dp = Array(4) { IntArray(m + 1) { -1 } }
        dp[0].fill(0)

        for (c in 1..3) {
            val limit = m - 1 - (c - 1) * k
            for (i in limit downTo 0) {
                val take = windowSum[i] + if (c == 1) 0 else dp[c - 1][i + k]
                val skip = dp[c][i + 1]
                dp[c][i] = maxOf(take, skip)
            }
        }

        val res = IntArray(3)
        var idx = 0
        var i = 0
        var c = 3
        while (c > 0) {
            val take = windowSum[i] + if (c == 1) 0 else dp[c - 1][i + k]
            if (take >= dp[c][i + 1]) {
                res[idx++] = i
                i += k
                c--
            } else {
                i++
            }
        }

        return res
    }
}
```

```swift
class Solution {
    func maxSumOfThreeSubarrays(_ nums: [Int], _ k: Int) -> [Int] {
        let n = nums.count
        let m = n - k + 1
        var windowSum = Array(repeating: 0, count: m)
        var cur = 0
        for i in 0..<k {
            cur += nums[i]
        }
        windowSum[0] = cur
        for i in 1..<m {
            cur += nums[i + k - 1] - nums[i - 1]
            windowSum[i] = cur
        }

        var dp = Array(repeating: Array(repeating: -1, count: m + 1), count: 4)
        dp[0] = Array(repeating: 0, count: m + 1)

        for c in 1...3 {
            let limit = m - 1 - (c - 1) * k
            for i in stride(from: limit, through: 0, by: -1) {
                let take = windowSum[i] + (c == 1 ? 0 : dp[c - 1][i + k])
                let skip = dp[c][i + 1]
                dp[c][i] = max(take, skip)
            }
        }

        var res: [Int] = []
        var i = 0
        var c = 3
        while c > 0 {
            let take = windowSum[i] + (c == 1 ? 0 : dp[c - 1][i + k])
            if take >= dp[c][i + 1] {
                res.append(i)
                i += k
                c -= 1
            } else {
                i += 1
            }
        }

        return res
    }
}
```

```rust
impl Solution {
    pub fn max_sum_of_three_subarrays(nums: Vec<i32>, k: i32) -> Vec<i32> {
        let k = k as usize;
        let n = nums.len();
        let m = n - k + 1;
        let mut window_sum = vec![0; m];
        let mut cur: i32 = nums[..k].iter().sum();
        window_sum[0] = cur;
        for i in 1..m {
            cur += nums[i + k - 1] - nums[i - 1];
            window_sum[i] = cur;
        }

        let mut dp = vec![vec![-1; m + 1]; 4];
        dp[0].fill(0);

        for c in 1..=3 {
            let limit = m - 1 - (c - 1) * k;
            for i in (0..=limit).rev() {
                let take = window_sum[i] + if c == 1 { 0 } else { dp[c - 1][i + k] };
                let skip = dp[c][i + 1];
                dp[c][i] = take.max(skip);
            }
        }

        let mut res = Vec::with_capacity(3);
        let mut i = 0;
        let mut c = 3;
        while c > 0 {
            let take = window_sum[i] + if c == 1 { 0 } else { dp[c - 1][i + k] };
            if take >= dp[c][i + 1] {
                res.push(i as i32);
                i += k;
                c -= 1;
            } else {
                i += 1;
            }
        }

        res
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[]} nums
     * @param {number} k
     * @return {number[]}
     */
    maxSumOfThreeSubarrays(nums: number[], k: number): number[] {
        const n = nums.length;
        const m = n - k + 1;
        const windowSum: number[] = new Array(m).fill(0);
        let cur = 0;
        for (let i = 0; i < k; i++) {
            cur += nums[i];
        }
        windowSum[0] = cur;
        for (let i = 1; i < m; i++) {
            cur += nums[i + k - 1] - nums[i - 1];
            windowSum[i] = cur;
        }

        const dp: number[][] = Array.from({ length: 4 }, () =>
            new Array(m + 1).fill(-1),
        );
        dp[0].fill(0);

        for (let c = 1; c <= 3; c++) {
            const limit = m - 1 - (c - 1) * k;
            for (let i = limit; i >= 0; i--) {
                const take = windowSum[i] + (c === 1 ? 0 : dp[c - 1][i + k]);
                const skip = dp[c][i + 1];
                dp[c][i] = Math.max(take, skip);
            }
        }

        const res: number[] = [];
        let i = 0;
        let c = 3;
        while (c > 0) {
            const take = windowSum[i] + (c === 1 ? 0 : dp[c - 1][i + k]);
            if (take >= dp[c][i + 1]) {
                res.push(i);
                i += k;
                c--;
            } else {
                i++;
            }
        }

        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n)$
- Space complexity: $O(n)$

> Where $n$ is the length of `nums`.

---

## 2. Prefix and Suffix Maximums

### Intuition

Once we fix the starting index `mid` of the middle subarray, the left and right subarrays become completely independent: the left subarray must start at some index `<= mid - k`, and the right subarray must start at some index `>= mid + k`.

We can precompute `left[i]` as the earliest starting index in `[0, i]` with the largest subarray sum, and `right[i]` as the earliest starting index in `[i, m - 1]` with the largest subarray sum. To ensure lexicographically smallest ties, `left` updates only on strict inequality (`>`), while `right` scans backwards and updates on non-strict inequality (`>=`). Then a single pass over every valid `mid` finds the optimal triple `[left[mid - k], mid, right[mid + k]]`.

### Algorithm

1. Compute `windowSum` of length `m = n - k + 1` using a sliding window of size `k`.
2. Build `left` from `0` to `m - 1`: keep `best = 0`, update `best = i` only if `windowSum[i] > windowSum[best]`, and store `left[i] = best`.
3. Build `right` from `m - 1` down to `0`: keep `best = m - 1`, update `best = i` if `windowSum[i] >= windowSum[best]`, and store `right[i] = best`.
4. Iterate `mid` from `k` to `m - k - 1`:
   - Let `l = left[mid - k]` and `r = right[mid + k]`.
   - If `windowSum[l] + windowSum[mid] + windowSum[r] > maxTotal`, update `maxTotal` and record `[l, mid, r]`.
5. Return the best triple.

::tabs-start

```python
class Solution:
    def maxSumOfThreeSubarrays(self, nums: List[int], k: int) -> List[int]:
        n = len(nums)
        m = n - k + 1
        window_sum = [0] * m
        cur = sum(nums[:k])
        window_sum[0] = cur
        for i in range(1, m):
            cur += nums[i + k - 1] - nums[i - 1]
            window_sum[i] = cur

        left = [0] * m
        best = 0
        for i in range(m):
            if window_sum[i] > window_sum[best]:
                best = i
            left[i] = best

        right = [0] * m
        best = m - 1
        for i in range(m - 1, -1, -1):
            if window_sum[i] >= window_sum[best]:
                best = i
            right[i] = best

        max_total = -1
        res = []
        for mid in range(k, m - k):
            l, r = left[mid - k], right[mid + k]
            total = window_sum[l] + window_sum[mid] + window_sum[r]
            if total > max_total:
                max_total = total
                res = [l, mid, r]

        return res
```

```java
class Solution {
    public int[] maxSumOfThreeSubarrays(int[] nums, int k) {
        int n = nums.length;
        int m = n - k + 1;
        int[] windowSum = new int[m];
        int cur = 0;
        for (int i = 0; i < k; i++) {
            cur += nums[i];
        }
        windowSum[0] = cur;
        for (int i = 1; i < m; i++) {
            cur += nums[i + k - 1] - nums[i - 1];
            windowSum[i] = cur;
        }

        int[] left = new int[m];
        int best = 0;
        for (int i = 0; i < m; i++) {
            if (windowSum[i] > windowSum[best]) {
                best = i;
            }
            left[i] = best;
        }

        int[] right = new int[m];
        best = m - 1;
        for (int i = m - 1; i >= 0; i--) {
            if (windowSum[i] >= windowSum[best]) {
                best = i;
            }
            right[i] = best;
        }

        int maxTotal = -1;
        int[] res = new int[3];
        for (int mid = k; mid < m - k; mid++) {
            int l = left[mid - k];
            int r = right[mid + k];
            int total = windowSum[l] + windowSum[mid] + windowSum[r];
            if (total > maxTotal) {
                maxTotal = total;
                res[0] = l;
                res[1] = mid;
                res[2] = r;
            }
        }

        return res;
    }
}
```

```cpp
class Solution {
public:
    vector<int> maxSumOfThreeSubarrays(vector<int>& nums, int k) {
        int n = nums.size();
        int m = n - k + 1;
        vector<int> windowSum(m, 0);
        int cur = 0;
        for (int i = 0; i < k; i++) {
            cur += nums[i];
        }
        windowSum[0] = cur;
        for (int i = 1; i < m; i++) {
            cur += nums[i + k - 1] - nums[i - 1];
            windowSum[i] = cur;
        }

        vector<int> left(m), right(m);
        int best = 0;
        for (int i = 0; i < m; i++) {
            if (windowSum[i] > windowSum[best]) {
                best = i;
            }
            left[i] = best;
        }

        best = m - 1;
        for (int i = m - 1; i >= 0; i--) {
            if (windowSum[i] >= windowSum[best]) {
                best = i;
            }
            right[i] = best;
        }

        int maxTotal = -1;
        vector<int> res(3);
        for (int mid = k; mid < m - k; mid++) {
            int l = left[mid - k];
            int r = right[mid + k];
            int total = windowSum[l] + windowSum[mid] + windowSum[r];
            if (total > maxTotal) {
                maxTotal = total;
                res = {l, mid, r};
            }
        }

        return res;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[]} nums
     * @param {number} k
     * @return {number[]}
     */
    maxSumOfThreeSubarrays(nums, k) {
        const n = nums.length;
        const m = n - k + 1;
        const windowSum = new Array(m).fill(0);
        let cur = 0;
        for (let i = 0; i < k; i++) {
            cur += nums[i];
        }
        windowSum[0] = cur;
        for (let i = 1; i < m; i++) {
            cur += nums[i + k - 1] - nums[i - 1];
            windowSum[i] = cur;
        }

        const left = new Array(m).fill(0);
        let best = 0;
        for (let i = 0; i < m; i++) {
            if (windowSum[i] > windowSum[best]) {
                best = i;
            }
            left[i] = best;
        }

        const right = new Array(m).fill(0);
        best = m - 1;
        for (let i = m - 1; i >= 0; i--) {
            if (windowSum[i] >= windowSum[best]) {
                best = i;
            }
            right[i] = best;
        }

        let maxTotal = -1;
        let res = [];
        for (let mid = k; mid < m - k; mid++) {
            const l = left[mid - k];
            const r = right[mid + k];
            const total = windowSum[l] + windowSum[mid] + windowSum[r];
            if (total > maxTotal) {
                maxTotal = total;
                res = [l, mid, r];
            }
        }

        return res;
    }
}
```

```csharp
public class Solution {
    public int[] MaxSumOfThreeSubarrays(int[] nums, int k) {
        int n = nums.Length;
        int m = n - k + 1;
        int[] windowSum = new int[m];
        int cur = 0;
        for (int i = 0; i < k; i++) {
            cur += nums[i];
        }
        windowSum[0] = cur;
        for (int i = 1; i < m; i++) {
            cur += nums[i + k - 1] - nums[i - 1];
            windowSum[i] = cur;
        }

        int[] left = new int[m];
        int best = 0;
        for (int i = 0; i < m; i++) {
            if (windowSum[i] > windowSum[best]) {
                best = i;
            }
            left[i] = best;
        }

        int[] right = new int[m];
        best = m - 1;
        for (int i = m - 1; i >= 0; i--) {
            if (windowSum[i] >= windowSum[best]) {
                best = i;
            }
            right[i] = best;
        }

        int maxTotal = -1;
        int[] res = new int[3];
        for (int mid = k; mid < m - k; mid++) {
            int l = left[mid - k];
            int r = right[mid + k];
            int total = windowSum[l] + windowSum[mid] + windowSum[r];
            if (total > maxTotal) {
                maxTotal = total;
                res[0] = l;
                res[1] = mid;
                res[2] = r;
            }
        }

        return res;
    }
}
```

```go
func maxSumOfThreeSubarrays(nums []int, k int) []int {
    n := len(nums)
    m := n - k + 1
    windowSum := make([]int, m)
    cur := 0
    for i := 0; i < k; i++ {
        cur += nums[i]
    }
    windowSum[0] = cur
    for i := 1; i < m; i++ {
        cur += nums[i+k-1] - nums[i-1]
        windowSum[i] = cur
    }

    left := make([]int, m)
    best := 0
    for i := 0; i < m; i++ {
        if windowSum[i] > windowSum[best] {
            best = i
        }
        left[i] = best
    }

    right := make([]int, m)
    best = m - 1
    for i := m - 1; i >= 0; i-- {
        if windowSum[i] >= windowSum[best] {
            best = i
        }
        right[i] = best
    }

    maxTotal := -1
    res := make([]int, 3)
    for mid := k; mid < m-k; mid++ {
        l, r := left[mid-k], right[mid+k]
        total := windowSum[l] + windowSum[mid] + windowSum[r]
        if total > maxTotal {
            maxTotal = total
            res[0], res[1], res[2] = l, mid, r
        }
    }

    return res
}
```

```kotlin
class Solution {
    fun maxSumOfThreeSubarrays(nums: IntArray, k: Int): IntArray {
        val n = nums.size
        val m = n - k + 1
        val windowSum = IntArray(m)
        var cur = 0
        for (i in 0 until k) {
            cur += nums[i]
        }
        windowSum[0] = cur
        for (i in 1 until m) {
            cur += nums[i + k - 1] - nums[i - 1]
            windowSum[i] = cur
        }

        val left = IntArray(m)
        var best = 0
        for (i in 0 until m) {
            if (windowSum[i] > windowSum[best]) {
                best = i
            }
            left[i] = best
        }

        val right = IntArray(m)
        best = m - 1
        for (i in m - 1 downTo 0) {
            if (windowSum[i] >= windowSum[best]) {
                best = i
            }
            right[i] = best
        }

        var maxTotal = -1
        val res = IntArray(3)
        for (mid in k until m - k) {
            val l = left[mid - k]
            val r = right[mid + k]
            val total = windowSum[l] + windowSum[mid] + windowSum[r]
            if (total > maxTotal) {
                maxTotal = total
                res[0] = l
                res[1] = mid
                res[2] = r
            }
        }

        return res
    }
}
```

```swift
class Solution {
    func maxSumOfThreeSubarrays(_ nums: [Int], _ k: Int) -> [Int] {
        let n = nums.count
        let m = n - k + 1
        var windowSum = Array(repeating: 0, count: m)
        var cur = 0
        for i in 0..<k {
            cur += nums[i]
        }
        windowSum[0] = cur
        for i in 1..<m {
            cur += nums[i + k - 1] - nums[i - 1]
            windowSum[i] = cur
        }

        var left = Array(repeating: 0, count: m)
        var best = 0
        for i in 0..<m {
            if windowSum[i] > windowSum[best] {
                best = i
            }
            left[i] = best
        }

        var right = Array(repeating: 0, count: m)
        best = m - 1
        for i in stride(from: m - 1, through: 0, by: -1) {
            if windowSum[i] >= windowSum[best] {
                best = i
            }
            right[i] = best
        }

        var maxTotal = -1
        var res = [0, 0, 0]
        for mid in k..<(m - k) {
            let l = left[mid - k]
            let r = right[mid + k]
            let total = windowSum[l] + windowSum[mid] + windowSum[r]
            if total > maxTotal {
                maxTotal = total
                res = [l, mid, r]
            }
        }

        return res
    }
}
```

```rust
impl Solution {
    pub fn max_sum_of_three_subarrays(nums: Vec<i32>, k: i32) -> Vec<i32> {
        let k = k as usize;
        let n = nums.len();
        let m = n - k + 1;
        let mut window_sum = vec![0; m];
        let mut cur: i32 = nums[..k].iter().sum();
        window_sum[0] = cur;
        for i in 1..m {
            cur += nums[i + k - 1] - nums[i - 1];
            window_sum[i] = cur;
        }

        let mut left = vec![0; m];
        let mut best = 0;
        for i in 0..m {
            if window_sum[i] > window_sum[best] {
                best = i;
            }
            left[i] = best;
        }

        let mut right = vec![0; m];
        best = m - 1;
        for i in (0..m).rev() {
            if window_sum[i] >= window_sum[best] {
                best = i;
            }
            right[i] = best;
        }

        let mut max_total = -1;
        let mut res = vec![0; 3];
        for mid in k..(m - k) {
            let l = left[mid - k];
            let r = right[mid + k];
            let total = window_sum[l] + window_sum[mid] + window_sum[r];
            if total > max_total {
                max_total = total;
                res = vec![l as i32, mid as i32, r as i32];
            }
        }

        res
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[]} nums
     * @param {number} k
     * @return {number[]}
     */
    maxSumOfThreeSubarrays(nums: number[], k: number): number[] {
        const n = nums.length;
        const m = n - k + 1;
        const windowSum: number[] = new Array(m).fill(0);
        let cur = 0;
        for (let i = 0; i < k; i++) {
            cur += nums[i];
        }
        windowSum[0] = cur;
        for (let i = 1; i < m; i++) {
            cur += nums[i + k - 1] - nums[i - 1];
            windowSum[i] = cur;
        }

        const left: number[] = new Array(m).fill(0);
        let best = 0;
        for (let i = 0; i < m; i++) {
            if (windowSum[i] > windowSum[best]) {
                best = i;
            }
            left[i] = best;
        }

        const right: number[] = new Array(m).fill(0);
        best = m - 1;
        for (let i = m - 1; i >= 0; i--) {
            if (windowSum[i] >= windowSum[best]) {
                best = i;
            }
            right[i] = best;
        }

        let maxTotal = -1;
        let res: number[] = [];
        for (let mid = k; mid < m - k; mid++) {
            const l = left[mid - k];
            const r = right[mid + k];
            const total = windowSum[l] + windowSum[mid] + windowSum[r];
            if (total > maxTotal) {
                maxTotal = total;
                res = [l, mid, r];
            }
        }

        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n)$
- Space complexity: $O(n)$

> Where $n$ is the length of `nums`.

---

## 3. Three Sliding Windows (Space Optimized)

### Intuition

We can eliminate all auxiliary arrays by sliding three adjacent windows of length `k` together across `nums`, starting at indices `i`, `i + k`, and `i + 2k`. As `i` advances from `0` to `n - 3k`, we maintain running best states for picking `1`, `2`, and `3` non-overlapping windows seen so far.

At each position `i`, `best1` tracks the largest single window starting at or before `i`, `best2` combines `best1` with the second window at `i + k` (guaranteed non-overlapping), and `best3` combines `best2` with the third window at `i + 2k`. Updating each running best only on strict inequality (`>`) automatically preserves the lexicographically smallest starting indices.

### Algorithm

1. Compute initial sums `sum1`, `sum2`, and `sum3` for the windows starting at `0`, `k`, and `2 * k`.
2. Initialize `best1Sum = 0`, `best2Sum = 0`, `best3Sum = 0`, along with tracking variables for their best indices.
3. For `i` from `0` to `n - 3 * k`:
   - If `sum1 > best1Sum`, update `best1Sum = sum1` and `best1Idx = i`.
   - If `best1Sum + sum2 > best2Sum`, update `best2Sum = best1Sum + sum2` and `best2Idx = [best1Idx, i + k]`.
   - If `best2Sum + sum3 > best3Sum`, update `best3Sum = best2Sum + sum3` and `res = [best2Idx[0], best2Idx[1], i + 2 * k]`.
   - If `i + 3 * k < n`, slide all three windows forward by one element.
4. Return `res`.

::tabs-start

```python
class Solution:
    def maxSumOfThreeSubarrays(self, nums: List[int], k: int) -> List[int]:
        n = len(nums)
        sum1 = sum(nums[0:k])
        sum2 = sum(nums[k : 2 * k])
        sum3 = sum(nums[2 * k : 3 * k])

        best1_sum = 0
        best1_idx = 0
        best2_sum = 0
        best2_idx = [0, k]
        best3_sum = 0
        res = [0, k, 2 * k]

        for i in range(n - 3 * k + 1):
            if sum1 > best1_sum:
                best1_sum = sum1
                best1_idx = i

            if best1_sum + sum2 > best2_sum:
                best2_sum = best1_sum + sum2
                best2_idx = [best1_idx, i + k]

            if best2_sum + sum3 > best3_sum:
                best3_sum = best2_sum + sum3
                res = [best2_idx[0], best2_idx[1], i + 2 * k]

            if i + 3 * k < n:
                sum1 += nums[i + k] - nums[i]
                sum2 += nums[i + 2 * k] - nums[i + k]
                sum3 += nums[i + 3 * k] - nums[i + 2 * k]

        return res
```

```java
class Solution {
    public int[] maxSumOfThreeSubarrays(int[] nums, int k) {
        int n = nums.length;
        int sum1 = 0, sum2 = 0, sum3 = 0;
        for (int i = 0; i < k; i++) {
            sum1 += nums[i];
            sum2 += nums[i + k];
            sum3 += nums[i + 2 * k];
        }

        int best1Sum = 0, best1Idx = 0;
        int best2Sum = 0, best2Idx0 = 0, best2Idx1 = k;
        int best3Sum = 0;
        int[] res = new int[] {0, k, 2 * k};

        for (int i = 0; i <= n - 3 * k; i++) {
            if (sum1 > best1Sum) {
                best1Sum = sum1;
                best1Idx = i;
            }
            if (best1Sum + sum2 > best2Sum) {
                best2Sum = best1Sum + sum2;
                best2Idx0 = best1Idx;
                best2Idx1 = i + k;
            }
            if (best2Sum + sum3 > best3Sum) {
                best3Sum = best2Sum + sum3;
                res[0] = best2Idx0;
                res[1] = best2Idx1;
                res[2] = i + 2 * k;
            }

            if (i + 3 * k < n) {
                sum1 += nums[i + k] - nums[i];
                sum2 += nums[i + 2 * k] - nums[i + k];
                sum3 += nums[i + 3 * k] - nums[i + 2 * k];
            }
        }

        return res;
    }
}
```

```cpp
class Solution {
public:
    vector<int> maxSumOfThreeSubarrays(vector<int>& nums, int k) {
        int n = nums.size();
        int sum1 = 0, sum2 = 0, sum3 = 0;
        for (int i = 0; i < k; i++) {
            sum1 += nums[i];
            sum2 += nums[i + k];
            sum3 += nums[i + 2 * k];
        }

        int best1Sum = 0, best1Idx = 0;
        int best2Sum = 0, best2Idx0 = 0, best2Idx1 = k;
        int best3Sum = 0;
        vector<int> res = {0, k, 2 * k};

        for (int i = 0; i <= n - 3 * k; i++) {
            if (sum1 > best1Sum) {
                best1Sum = sum1;
                best1Idx = i;
            }
            if (best1Sum + sum2 > best2Sum) {
                best2Sum = best1Sum + sum2;
                best2Idx0 = best1Idx;
                best2Idx1 = i + k;
            }
            if (best2Sum + sum3 > best3Sum) {
                best3Sum = best2Sum + sum3;
                res = {best2Idx0, best2Idx1, i + 2 * k};
            }

            if (i + 3 * k < n) {
                sum1 += nums[i + k] - nums[i];
                sum2 += nums[i + 2 * k] - nums[i + k];
                sum3 += nums[i + 3 * k] - nums[i + 2 * k];
            }
        }

        return res;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[]} nums
     * @param {number} k
     * @return {number[]}
     */
    maxSumOfThreeSubarrays(nums, k) {
        const n = nums.length;
        let sum1 = 0,
            sum2 = 0,
            sum3 = 0;
        for (let i = 0; i < k; i++) {
            sum1 += nums[i];
            sum2 += nums[i + k];
            sum3 += nums[i + 2 * k];
        }

        let best1Sum = 0,
            best1Idx = 0;
        let best2Sum = 0,
            best2Idx0 = 0,
            best2Idx1 = k;
        let best3Sum = 0;
        let res = [0, k, 2 * k];

        for (let i = 0; i <= n - 3 * k; i++) {
            if (sum1 > best1Sum) {
                best1Sum = sum1;
                best1Idx = i;
            }
            if (best1Sum + sum2 > best2Sum) {
                best2Sum = best1Sum + sum2;
                best2Idx0 = best1Idx;
                best2Idx1 = i + k;
            }
            if (best2Sum + sum3 > best3Sum) {
                best3Sum = best2Sum + sum3;
                res = [best2Idx0, best2Idx1, i + 2 * k];
            }

            if (i + 3 * k < n) {
                sum1 += nums[i + k] - nums[i];
                sum2 += nums[i + 2 * k] - nums[i + k];
                sum3 += nums[i + 3 * k] - nums[i + 2 * k];
            }
        }

        return res;
    }
}
```

```csharp
public class Solution {
    public int[] MaxSumOfThreeSubarrays(int[] nums, int k) {
        int n = nums.Length;
        int sum1 = 0, sum2 = 0, sum3 = 0;
        for (int i = 0; i < k; i++) {
            sum1 += nums[i];
            sum2 += nums[i + k];
            sum3 += nums[i + 2 * k];
        }

        int best1Sum = 0, best1Idx = 0;
        int best2Sum = 0, best2Idx0 = 0, best2Idx1 = k;
        int best3Sum = 0;
        int[] res = new int[] { 0, k, 2 * k };

        for (int i = 0; i <= n - 3 * k; i++) {
            if (sum1 > best1Sum) {
                best1Sum = sum1;
                best1Idx = i;
            }
            if (best1Sum + sum2 > best2Sum) {
                best2Sum = best1Sum + sum2;
                best2Idx0 = best1Idx;
                best2Idx1 = i + k;
            }
            if (best2Sum + sum3 > best3Sum) {
                best3Sum = best2Sum + sum3;
                res[0] = best2Idx0;
                res[1] = best2Idx1;
                res[2] = i + 2 * k;
            }

            if (i + 3 * k < n) {
                sum1 += nums[i + k] - nums[i];
                sum2 += nums[i + 2 * k] - nums[i + k];
                sum3 += nums[i + 3 * k] - nums[i + 2 * k];
            }
        }

        return res;
    }
}
```

```go
func maxSumOfThreeSubarrays(nums []int, k int) []int {
    n := len(nums)
    sum1, sum2, sum3 := 0, 0, 0
    for i := 0; i < k; i++ {
        sum1 += nums[i]
        sum2 += nums[i+k]
        sum3 += nums[i+2*k]
    }

    best1Sum, best1Idx := 0, 0
    best2Sum, best2Idx0, best2Idx1 := 0, 0, k
    best3Sum := 0
    res := []int{0, k, 2 * k}

    for i := 0; i <= n-3*k; i++ {
        if sum1 > best1Sum {
            best1Sum = sum1
            best1Idx = i
        }
        if best1Sum+sum2 > best2Sum {
            best2Sum = best1Sum + sum2
            best2Idx0 = best1Idx
            best2Idx1 = i + k
        }
        if best2Sum+sum3 > best3Sum {
            best3Sum = best2Sum + sum3
            res[0], res[1], res[2] = best2Idx0, best2Idx1, i+2*k
        }

        if i+3*k < n {
            sum1 += nums[i+k] - nums[i]
            sum2 += nums[i+2*k] - nums[i+k]
            sum3 += nums[i+3*k] - nums[i+2*k]
        }
    }

    return res
}
```

```kotlin
class Solution {
    fun maxSumOfThreeSubarrays(nums: IntArray, k: Int): IntArray {
        val n = nums.size
        var sum1 = 0
        var sum2 = 0
        var sum3 = 0
        for (i in 0 until k) {
            sum1 += nums[i]
            sum2 += nums[i + k]
            sum3 += nums[i + 2 * k]
        }

        var best1Sum = 0
        var best1Idx = 0
        var best2Sum = 0
        var best2Idx0 = 0
        var best2Idx1 = k
        var best3Sum = 0
        val res = intArrayOf(0, k, 2 * k)

        for (i in 0..n - 3 * k) {
            if (sum1 > best1Sum) {
                best1Sum = sum1
                best1Idx = i
            }
            if (best1Sum + sum2 > best2Sum) {
                best2Sum = best1Sum + sum2
                best2Idx0 = best1Idx
                best2Idx1 = i + k
            }
            if (best2Sum + sum3 > best3Sum) {
                best3Sum = best2Sum + sum3
                res[0] = best2Idx0
                res[1] = best2Idx1
                res[2] = i + 2 * k
            }

            if (i + 3 * k < n) {
                sum1 += nums[i + k] - nums[i]
                sum2 += nums[i + 2 * k] - nums[i + k]
                sum3 += nums[i + 3 * k] - nums[i + 2 * k]
            }
        }

        return res
    }
}
```

```swift
class Solution {
    func maxSumOfThreeSubarrays(_ nums: [Int], _ k: Int) -> [Int] {
        let n = nums.count
        var sum1 = 0
        var sum2 = 0
        var sum3 = 0
        for i in 0..<k {
            sum1 += nums[i]
            sum2 += nums[i + k]
            sum3 += nums[i + 2 * k]
        }

        var best1Sum = 0
        var best1Idx = 0
        var best2Sum = 0
        var best2Idx0 = 0
        var best2Idx1 = k
        var best3Sum = 0
        var res = [0, k, 2 * k]

        for i in 0...(n - 3 * k) {
            if sum1 > best1Sum {
                best1Sum = sum1
                best1Idx = i
            }
            if best1Sum + sum2 > best2Sum {
                best2Sum = best1Sum + sum2
                best2Idx0 = best1Idx
                best2Idx1 = i + k
            }
            if best2Sum + sum3 > best3Sum {
                best3Sum = best2Sum + sum3
                res = [best2Idx0, best2Idx1, i + 2 * k]
            }

            if i + 3 * k < n {
                sum1 += nums[i + k] - nums[i]
                sum2 += nums[i + 2 * k] - nums[i + k]
                sum3 += nums[i + 3 * k] - nums[i + 2 * k]
            }
        }

        return res
    }
}
```

```rust
impl Solution {
    pub fn max_sum_of_three_subarrays(nums: Vec<i32>, k: i32) -> Vec<i32> {
        let k = k as usize;
        let n = nums.len();
        let mut sum1: i32 = nums[0..k].iter().sum();
        let mut sum2: i32 = nums[k..2 * k].iter().sum();
        let mut sum3: i32 = nums[2 * k..3 * k].iter().sum();

        let mut best1_sum = 0;
        let mut best1_idx = 0;
        let mut best2_sum = 0;
        let mut best2_idx = (0, k);
        let mut best3_sum = 0;
        let mut res = vec![0, k as i32, (2 * k) as i32];

        for i in 0..=(n - 3 * k) {
            if sum1 > best1_sum {
                best1_sum = sum1;
                best1_idx = i;
            }
            if best1_sum + sum2 > best2_sum {
                best2_sum = best1_sum + sum2;
                best2_idx = (best1_idx, i + k);
            }
            if best2_sum + sum3 > best3_sum {
                best3_sum = best2_sum + sum3;
                res = vec![best2_idx.0 as i32, best2_idx.1 as i32, (i + 2 * k) as i32];
            }

            if i + 3 * k < n {
                sum1 += nums[i + k] - nums[i];
                sum2 += nums[i + 2 * k] - nums[i + k];
                sum3 += nums[i + 3 * k] - nums[i + 2 * k];
            }
        }

        res
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[]} nums
     * @param {number} k
     * @return {number[]}
     */
    maxSumOfThreeSubarrays(nums: number[], k: number): number[] {
        const n = nums.length;
        let sum1 = 0;
        let sum2 = 0;
        let sum3 = 0;
        for (let i = 0; i < k; i++) {
            sum1 += nums[i];
            sum2 += nums[i + k];
            sum3 += nums[i + 2 * k];
        }

        let best1Sum = 0;
        let best1Idx = 0;
        let best2Sum = 0;
        let best2Idx0 = 0;
        let best2Idx1 = k;
        let best3Sum = 0;
        let res: number[] = [0, k, 2 * k];

        for (let i = 0; i <= n - 3 * k; i++) {
            if (sum1 > best1Sum) {
                best1Sum = sum1;
                best1Idx = i;
            }
            if (best1Sum + sum2 > best2Sum) {
                best2Sum = best1Sum + sum2;
                best2Idx0 = best1Idx;
                best2Idx1 = i + k;
            }
            if (best2Sum + sum3 > best3Sum) {
                best3Sum = best2Sum + sum3;
                res = [best2Idx0, best2Idx1, i + 2 * k];
            }

            if (i + 3 * k < n) {
                sum1 += nums[i + k] - nums[i];
                sum2 += nums[i + 2 * k] - nums[i + k];
                sum3 += nums[i + 3 * k] - nums[i + 2 * k];
            }
        }

        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n)$
- Space complexity: $O(1)$

> Where $n$ is the length of `nums`.

---

## Common Pitfalls

### Breaking Ties Incorrectly on the Suffix Pass

When building the `right` best-index array from right to left, using strict inequality (`windowSum[i] > windowSum[best]`) keeps the rightmost index instead of the leftmost index on ties. Because we traverse backwards, you must use `>=` for `right` and `>` for `left` so both arrays always store the earliest index achieving the maximum sum.

### Overlapping Subarrays by Off-by-One

If the middle subarray starts at `mid`, the left subarray must end at or before `mid - 1`, which means its starting index is at most `mid - k`, and the right subarray must start at least at `mid + k`. Using `mid - k + 1` or `mid + k - 1` causes adjacent subarrays to overlap by one element.
