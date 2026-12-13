## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Binary Search on Answer** - Searching over a monotonic value range to find the smallest value meeting a count threshold
- **Prefix Sums** - Computing subarray sums in constant time using a strictly increasing cumulative sum array
- **Sliding Window** - Maintaining a contiguous subarray with sum at most a given limit in linear time for positive numbers

---

## 1. Binary Search + Prefix Sums

### Intuition

Generating all $n(n + 1) / 2$ subarray sums takes $O(n^2)$ time and memory, which is too slow when $n = 20000$. Instead, notice that the number of subarrays with sum at most $x$ is monotonically nondecreasing with $x$. The $k$-th smallest subarray sum is therefore the smallest integer $x$ for which at least $k$ subarrays have sum $\le x$.

Because every element in `nums` is strictly positive, the prefix sum array `prefix` is strictly increasing. For a fixed candidate sum `mid` and each starting index `i`, a subarray `nums[i..j-1]` has sum $\le \text{mid}$ if and only if `prefix[j] <= prefix[i] + mid`. We can binary search `prefix[i + 1..n]` for the first index exceeding `prefix[i] + mid` to count all valid subarrays starting at `i` in $O(\log n)$ time.

### Algorithm

1. Build the prefix sum array `prefix` of size `n + 1`, where `prefix[0] = 0` and `prefix[i + 1] = prefix[i] + nums[i]`.
2. Set the binary search bounds to `low = min(nums)` and `high = prefix[n]`.
3. While `low < high`:
    - Compute `mid = low + (high - low) / 2`.
    - Count subarrays with sum at most `mid`: for each start index `i` from `0` to `n - 1`, use binary search on `prefix[i + 1..n]` to find the number of endpoints `j` with `prefix[j] <= prefix[i] + mid`, and add it to `count`.
    - If `count >= k`, set `high = mid`; otherwise, set `low = mid + 1`.
4. Return `low`.

::tabs-start

```python
from bisect import bisect_right

class Solution:
    def kthSmallestSubarraySum(self, nums: List[int], k: int) -> int:
        n = len(nums)
        prefix = [0] * (n + 1)
        for i, num in enumerate(nums):
            prefix[i + 1] = prefix[i] + num

        low, high = min(nums), prefix[n]
        while low < high:
            mid = (low + high) // 2
            count = 0
            for i in range(n):
                j = bisect_right(prefix, prefix[i] + mid, i + 1)
                count += j - (i + 1)
            if count >= k:
                high = mid
            else:
                low = mid + 1

        return low
```

```java
public class Solution {
    public int kthSmallestSubarraySum(int[] nums, int k) {
        int n = nums.length;
        long[] prefix = new long[n + 1];
        int low = nums[0];
        for (int i = 0; i < n; i++) {
            prefix[i + 1] = prefix[i] + nums[i];
            low = Math.min(low, nums[i]);
        }

        int high = (int) prefix[n];
        while (low < high) {
            int mid = low + (high - low) / 2;
            int count = 0;
            for (int i = 0; i < n; i++) {
                long target = prefix[i] + mid;
                int l = i + 1, r = n + 1;
                while (l < r) {
                    int m = l + (r - l) / 2;
                    if (prefix[m] <= target) {
                        l = m + 1;
                    } else {
                        r = m;
                    }
                }
                count += l - (i + 1);
            }
            if (count >= k) {
                high = mid;
            } else {
                low = mid + 1;
            }
        }

        return low;
    }
}
```

```cpp
class Solution {
public:
    int kthSmallestSubarraySum(vector<int>& nums, int k) {
        int n = nums.size();
        vector<long long> prefix(n + 1, 0);
        int low = nums[0];
        for (int i = 0; i < n; i++) {
            prefix[i + 1] = prefix[i] + nums[i];
            low = min(low, nums[i]);
        }

        int high = (int)prefix[n];
        while (low < high) {
            int mid = low + (high - low) / 2;
            int count = 0;
            for (int i = 0; i < n; i++) {
                long long target = prefix[i] + mid;
                auto it = upper_bound(prefix.begin() + i + 1, prefix.end(), target);
                count += (int)(it - (prefix.begin() + i + 1));
            }
            if (count >= k) {
                high = mid;
            } else {
                low = mid + 1;
            }
        }

        return low;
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
    kthSmallestSubarraySum(nums, k) {
        const n = nums.length;
        const prefix = new Array(n + 1).fill(0);
        let low = nums[0];
        for (let i = 0; i < n; i++) {
            prefix[i + 1] = prefix[i] + nums[i];
            if (nums[i] < low) low = nums[i];
        }

        let high = prefix[n];
        while (low < high) {
            const mid = low + Math.floor((high - low) / 2);
            let count = 0;
            for (let i = 0; i < n; i++) {
                const target = prefix[i] + mid;
                let l = i + 1;
                let r = n + 1;
                while (l < r) {
                    const m = l + Math.floor((r - l) / 2);
                    if (prefix[m] <= target) {
                        l = m + 1;
                    } else {
                        r = m;
                    }
                }
                count += l - (i + 1);
            }
            if (count >= k) {
                high = mid;
            } else {
                low = mid + 1;
            }
        }

        return low;
    }
}
```

```csharp
public class Solution {
    public int KthSmallestSubarraySum(int[] nums, int k) {
        int n = nums.Length;
        long[] prefix = new long[n + 1];
        int low = nums[0];
        for (int i = 0; i < n; i++) {
            prefix[i + 1] = prefix[i] + nums[i];
            low = Math.Min(low, nums[i]);
        }

        int high = (int)prefix[n];
        while (low < high) {
            int mid = low + (high - low) / 2;
            int count = 0;
            for (int i = 0; i < n; i++) {
                long target = prefix[i] + mid;
                int l = i + 1, r = n + 1;
                while (l < r) {
                    int m = l + (r - l) / 2;
                    if (prefix[m] <= target) {
                        l = m + 1;
                    } else {
                        r = m;
                    }
                }
                count += l - (i + 1);
            }
            if (count >= k) {
                high = mid;
            } else {
                low = mid + 1;
            }
        }

        return low;
    }
}
```

```go
func kthSmallestSubarraySum(nums []int, k int) int {
    n := len(nums)
    prefix := make([]int64, n+1)
    low := nums[0]
    for i, x := range nums {
        prefix[i+1] = prefix[i] + int64(x)
        if x < low {
            low = x
        }
    }

    high := int(prefix[n])
    for low < high {
        mid := low + (high-low)/2
        count := 0
        for i := 0; i < n; i++ {
            target := prefix[i] + int64(mid)
            count += sort.Search(n-i, func(offset int) bool {
                return prefix[i+1+offset] > target
            })
        }
        if count >= k {
            high = mid
        } else {
            low = mid + 1
        }
    }

    return low
}
```

```kotlin
class Solution {
    fun kthSmallestSubarraySum(nums: IntArray, k: Int): Int {
        val n = nums.size
        val prefix = LongArray(n + 1)
        var low = nums[0]
        for (i in 0 until n) {
            prefix[i + 1] = prefix[i] + nums[i]
            if (nums[i] < low) low = nums[i]
        }

        var high = prefix[n].toInt()
        while (low < high) {
            val mid = low + (high - low) / 2
            var count = 0
            for (i in 0 until n) {
                val target = prefix[i] + mid
                var l = i + 1
                var r = n + 1
                while (l < r) {
                    val m = l + (r - l) / 2
                    if (prefix[m] <= target) {
                        l = m + 1
                    } else {
                        r = m
                    }
                }
                count += l - (i + 1)
            }
            if (count >= k) {
                high = mid
            } else {
                low = mid + 1
            }
        }

        return low
    }
}
```

```swift
class Solution {
    func kthSmallestSubarraySum(_ nums: [Int], _ k: Int) -> Int {
        let n = nums.count
        var prefix = Array(repeating: 0, count: n + 1)
        var low = nums[0]
        for i in 0..<n {
            prefix[i + 1] = prefix[i] + nums[i]
            low = min(low, nums[i])
        }

        var high = prefix[n]
        while low < high {
            let mid = low + (high - low) / 2
            var count = 0
            for i in 0..<n {
                let target = prefix[i] + mid
                var l = i + 1
                var r = n + 1
                while l < r {
                    let m = l + (r - l) / 2
                    if prefix[m] <= target {
                        l = m + 1
                    } else {
                        r = m
                    }
                }
                count += l - (i + 1)
            }
            if count >= k {
                high = mid
            } else {
                low = mid + 1
            }
        }

        return low
    }
}
```

```rust
impl Solution {
    pub fn kth_smallest_subarray_sum(nums: Vec<i32>, k: i32) -> i32 {
        let n = nums.len();
        let mut prefix = vec![0i64; n + 1];
        let mut low = nums[0];
        for i in 0..n {
            prefix[i + 1] = prefix[i] + nums[i] as i64;
            low = low.min(nums[i]);
        }

        let mut high = prefix[n] as i32;
        while low < high {
            let mid = low + (high - low) / 2;
            let mut count = 0i32;
            for i in 0..n {
                let target = prefix[i] + mid as i64;
                count += prefix[i + 1..].partition_point(|&s| s <= target) as i32;
            }
            if count >= k {
                high = mid;
            } else {
                low = mid + 1;
            }
        }

        low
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
    kthSmallestSubarraySum(nums: number[], k: number): number {
        const n = nums.length;
        const prefix: number[] = new Array(n + 1).fill(0);
        let low = nums[0];
        for (let i = 0; i < n; i++) {
            prefix[i + 1] = prefix[i] + nums[i];
            if (nums[i] < low) low = nums[i];
        }

        let high = prefix[n];
        while (low < high) {
            const mid = low + Math.floor((high - low) / 2);
            let count = 0;
            for (let i = 0; i < n; i++) {
                const target = prefix[i] + mid;
                let l = i + 1;
                let r = n + 1;
                while (l < r) {
                    const m = l + Math.floor((r - l) / 2);
                    if (prefix[m] <= target) {
                        l = m + 1;
                    } else {
                        r = m;
                    }
                }
                count += l - (i + 1);
            }
            if (count >= k) {
                high = mid;
            } else {
                low = mid + 1;
            }
        }

        return low;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n \log n \log S)$
- Space complexity: $O(n)$

> Where $n$ is the length of `nums` and $S$ is the total sum of elements in `nums`.

---

## 2. Binary Search + Sliding Window

### Intuition

Instead of binary searching a prefix sum array for every starting index, we can count how many subarrays have sum at most `mid` in $O(n)$ time and $O(1)$ space using a sliding window. Since every element in `nums` is positive, expanding the right endpoint strictly increases the window sum and advancing the left endpoint strictly decreases it.

For each `right` index, after shrinking `left` until the window sum `total <= mid`, every subarray ending at `right` and starting anywhere in `[left, right]` has sum $\le \text{mid}$. There are `right - left + 1` such subarrays, so accumulating this across all `right` gives the exact count in a single linear pass.

### Algorithm

1. Initialize `low = min(nums)` and `high = sum(nums)`.
2. While `low < high`:
    - Compute `mid = low + (high - low) / 2`.
    - Initialize `left = 0`, `total = 0`, and `count = 0`.
    - For `right` from `0` to `n - 1`:
        - Add `nums[right]` to `total`.
        - While `total > mid`, subtract `nums[left]` from `total` and increment `left`.
        - Add `right - left + 1` to `count`.
    - If `count >= k`, set `high = mid`; otherwise, set `low = mid + 1`.
3. Return `low`.

::tabs-start

```python
class Solution:
    def kthSmallestSubarraySum(self, nums: List[int], k: int) -> int:
        low, high = min(nums), sum(nums)

        while low < high:
            mid = (low + high) // 2
            left = total = count = 0
            for right, value in enumerate(nums):
                total += value
                while total > mid:
                    total -= nums[left]
                    left += 1
                count += right - left + 1

            if count >= k:
                high = mid
            else:
                low = mid + 1

        return low
```

```java
public class Solution {
    public int kthSmallestSubarraySum(int[] nums, int k) {
        int low = nums[0], high = 0;
        for (int num : nums) {
            low = Math.min(low, num);
            high += num;
        }

        while (low < high) {
            int mid = low + (high - low) / 2;
            int left = 0, total = 0, count = 0;
            for (int right = 0; right < nums.length; right++) {
                total += nums[right];
                while (total > mid) {
                    total -= nums[left++];
                }
                count += right - left + 1;
            }
            if (count >= k) {
                high = mid;
            } else {
                low = mid + 1;
            }
        }

        return low;
    }
}
```

```cpp
class Solution {
public:
    int kthSmallestSubarraySum(vector<int>& nums, int k) {
        int low = *min_element(nums.begin(), nums.end());
        int high = accumulate(nums.begin(), nums.end(), 0);

        while (low < high) {
            int mid = low + (high - low) / 2;
            int left = 0, total = 0, count = 0;
            for (int right = 0; right < (int)nums.size(); right++) {
                total += nums[right];
                while (total > mid) {
                    total -= nums[left++];
                }
                count += right - left + 1;
            }
            if (count >= k) {
                high = mid;
            } else {
                low = mid + 1;
            }
        }

        return low;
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
    kthSmallestSubarraySum(nums, k) {
        let low = nums[0];
        let high = 0;
        for (const num of nums) {
            if (num < low) low = num;
            high += num;
        }

        while (low < high) {
            const mid = low + Math.floor((high - low) / 2);
            let left = 0;
            let total = 0;
            let count = 0;
            for (let right = 0; right < nums.length; right++) {
                total += nums[right];
                while (total > mid) {
                    total -= nums[left++];
                }
                count += right - left + 1;
            }
            if (count >= k) {
                high = mid;
            } else {
                low = mid + 1;
            }
        }

        return low;
    }
}
```

```csharp
public class Solution {
    public int KthSmallestSubarraySum(int[] nums, int k) {
        int low = nums[0], high = 0;
        foreach (int num in nums) {
            low = Math.Min(low, num);
            high += num;
        }

        while (low < high) {
            int mid = low + (high - low) / 2;
            int left = 0, total = 0, count = 0;
            for (int right = 0; right < nums.Length; right++) {
                total += nums[right];
                while (total > mid) {
                    total -= nums[left++];
                }
                count += right - left + 1;
            }
            if (count >= k) {
                high = mid;
            } else {
                low = mid + 1;
            }
        }

        return low;
    }
}
```

```go
func kthSmallestSubarraySum(nums []int, k int) int {
    low, high := nums[0], 0
    for _, x := range nums {
        if x < low {
            low = x
        }
        high += x
    }

    for low < high {
        mid := low + (high-low)/2
        left, total, count := 0, 0, 0
        for right, x := range nums {
            total += x
            for total > mid {
                total -= nums[left]
                left++
            }
            count += right - left + 1
        }
        if count >= k {
            high = mid
        } else {
            low = mid + 1
        }
    }

    return low
}
```

```kotlin
class Solution {
    fun kthSmallestSubarraySum(nums: IntArray, k: Int): Int {
        var low = nums[0]
        var high = 0
        for (num in nums) {
            if (num < low) low = num
            high += num
        }

        while (low < high) {
            val mid = low + (high - low) / 2
            var left = 0
            var total = 0
            var count = 0
            for (right in nums.indices) {
                total += nums[right]
                while (total > mid) {
                    total -= nums[left++]
                }
                count += right - left + 1
            }
            if (count >= k) {
                high = mid
            } else {
                low = mid + 1
            }
        }

        return low
    }
}
```

```swift
class Solution {
    func kthSmallestSubarraySum(_ nums: [Int], _ k: Int) -> Int {
        var low = nums[0]
        var high = 0
        for num in nums {
            low = min(low, num)
            high += num
        }

        while low < high {
            let mid = low + (high - low) / 2
            var left = 0
            var total = 0
            var count = 0
            for right in nums.indices {
                total += nums[right]
                while total > mid {
                    total -= nums[left]
                    left += 1
                }
                count += right - left + 1
            }
            if count >= k {
                high = mid
            } else {
                low = mid + 1
            }
        }

        return low
    }
}
```

```rust
impl Solution {
    pub fn kth_smallest_subarray_sum(nums: Vec<i32>, k: i32) -> i32 {
        let mut low = nums[0];
        let mut high = 0;
        for &num in &nums {
            low = low.min(num);
            high += num;
        }

        while low < high {
            let mid = low + (high - low) / 2;
            let (mut left, mut total, mut count) = (0, 0, 0);
            for (right, &x) in nums.iter().enumerate() {
                total += x;
                while total > mid {
                    total -= nums[left];
                    left += 1;
                }
                count += (right + 1 - left) as i32;
            }
            if count >= k {
                high = mid;
            } else {
                low = mid + 1;
            }
        }

        low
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
    kthSmallestSubarraySum(nums: number[], k: number): number {
        let low = nums[0];
        let high = 0;
        for (const num of nums) {
            if (num < low) low = num;
            high += num;
        }

        while (low < high) {
            const mid = low + Math.floor((high - low) / 2);
            let left = 0;
            let total = 0;
            let count = 0;
            for (let right = 0; right < nums.length; right++) {
                total += nums[right];
                while (total > mid) {
                    total -= nums[left++];
                }
                count += right - left + 1;
            }
            if (count >= k) {
                high = mid;
            } else {
                low = mid + 1;
            }
        }

        return low;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n \log S)$
- Space complexity: $O(1)$

> Where $n$ is the length of `nums` and $S$ is the total sum of elements in `nums`.

---

## Common Pitfalls

### Stopping Early When `count == k`

If `count == k` for a candidate value `mid`, `mid` itself might not be an actual subarray sum—it could lie strictly above the $k$-th smallest sum in a gap between two subarray sums. You must keep shrinking `high = mid` until `low == high`, which guarantees the returned value is the smallest integer with at least $k$ subarrays and therefore an actual subarray sum.

### Ignoring Duplicate Subarray Sums

Equal sums from distinct subarrays count separately. Using `<` instead of `<=` when comparing subarray sums to `mid`, or deduplicating sums, will shift the count and produce wrong answers whenever multiple subarrays share the same sum.

### Overflowing the Midpoint or Prefix Sum Target

Because `nums.length <= 20000` and `nums[i] <= 50000`, the total sum can reach $10^9$. Computing `(low + high) / 2` or `prefix[i] + mid` in 32-bit signed integers risks overflow when both terms approach $10^9$; always use `low + (high - low) / 2` and 64-bit integers for prefix sum targets.
