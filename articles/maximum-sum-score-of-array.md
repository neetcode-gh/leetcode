## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Prefix and Suffix Sums** - Precomputing cumulative sums from both ends lets us evaluate each index's score in $O(1)$ time
- **Running Sum Optimization** - Deriving the suffix sum from the total sum minus the prior prefix sum reduces space complexity to $O(1)$
- **64-Bit Integer Arithmetic** - Summing up to $10^5$ elements with magnitudes up to $10^5$ can overflow 32-bit signed integers

---

## 1. Brute Force

### Intuition

At every index `i`, the sum score is the larger of the prefix sum `nums[0..i]` and the suffix sum `nums[i..n-1]`. The most direct approach computes both sums from scratch with inner loops for each index `i` and tracks the overall maximum.

### Algorithm

1. Initialize `res = nums[0]` so the baseline handles all-negative arrays correctly.
2. For each index `i` from `0` to `n - 1`:
   - Sum `nums[0]` through `nums[i]` to compute `prefix`.
   - Sum `nums[i]` through `nums[n - 1]` to compute `suffix`.
   - Update `res = max(res, prefix, suffix)`.
3. Return `res`.

::tabs-start

```python
class Solution:
    def maximumSumScore(self, nums: List[int]) -> int:
        n = len(nums)
        res = nums[0]
        for i in range(n):
            prefix = 0
            for j in range(i + 1):
                prefix += nums[j]
            suffix = 0
            for j in range(i, n):
                suffix += nums[j]
            res = max(res, prefix, suffix)
        return res
```

```java
public class Solution {
    public long maximumSumScore(int[] nums) {
        int n = nums.length;
        long res = nums[0];
        for (int i = 0; i < n; i++) {
            long prefix = 0;
            for (int j = 0; j <= i; j++) {
                prefix += nums[j];
            }
            long suffix = 0;
            for (int j = i; j < n; j++) {
                suffix += nums[j];
            }
            res = Math.max(res, Math.max(prefix, suffix));
        }
        return res;
    }
}
```

```cpp
class Solution {
public:
    long long maximumSumScore(vector<int>& nums) {
        int n = nums.size();
        long long res = nums[0];
        for (int i = 0; i < n; i++) {
            long long prefix = 0;
            for (int j = 0; j <= i; j++) {
                prefix += nums[j];
            }
            long long suffix = 0;
            for (int j = i; j < n; j++) {
                suffix += nums[j];
            }
            res = max({res, prefix, suffix});
        }
        return res;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[]} nums
     * @return {number}
     */
    maximumSumScore(nums) {
        const n = nums.length;
        let res = nums[0];
        for (let i = 0; i < n; i++) {
            let prefix = 0;
            for (let j = 0; j <= i; j++) {
                prefix += nums[j];
            }
            let suffix = 0;
            for (let j = i; j < n; j++) {
                suffix += nums[j];
            }
            res = Math.max(res, prefix, suffix);
        }
        return res;
    }
}
```

```csharp
public class Solution {
    public long MaximumSumScore(int[] nums) {
        int n = nums.Length;
        long res = nums[0];
        for (int i = 0; i < n; i++) {
            long prefix = 0;
            for (int j = 0; j <= i; j++) {
                prefix += nums[j];
            }
            long suffix = 0;
            for (int j = i; j < n; j++) {
                suffix += nums[j];
            }
            res = Math.Max(res, Math.Max(prefix, suffix));
        }
        return res;
    }
}
```

```go
func maximumSumScore(nums []int) int64 {
    n := len(nums)
    res := int64(nums[0])
    for i := 0; i < n; i++ {
        var prefix, suffix int64
        for j := 0; j <= i; j++ {
            prefix += int64(nums[j])
        }
        for j := i; j < n; j++ {
            suffix += int64(nums[j])
        }
        res = max(res, prefix, suffix)
    }
    return res
}
```

```kotlin
class Solution {
    fun maximumSumScore(nums: IntArray): Long {
        val n = nums.size
        var res = nums[0].toLong()
        for (i in 0 until n) {
            var prefix = 0L
            for (j in 0..i) {
                prefix += nums[j]
            }
            var suffix = 0L
            for (j in i until n) {
                suffix += nums[j]
            }
            res = maxOf(res, prefix, suffix)
        }
        return res
    }
}
```

```swift
class Solution {
    func maximumSumScore(_ nums: [Int]) -> Int {
        let n = nums.count
        var res = nums[0]
        for i in 0..<n {
            var prefix = 0
            for j in 0...i {
                prefix += nums[j]
            }
            var suffix = 0
            for j in i..<n {
                suffix += nums[j]
            }
            res = max(res, prefix, suffix)
        }
        return res
    }
}
```

```rust
impl Solution {
    pub fn maximum_sum_score(nums: Vec<i32>) -> i64 {
        let n = nums.len();
        let mut res = nums[0] as i64;
        for i in 0..n {
            let mut prefix: i64 = 0;
            for j in 0..=i {
                prefix += nums[j] as i64;
            }
            let mut suffix: i64 = 0;
            for j in i..n {
                suffix += nums[j] as i64;
            }
            res = res.max(prefix).max(suffix);
        }
        res
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[]} nums
     * @return {number}
     */
    maximumSumScore(nums: number[]): number {
        const n = nums.length;
        let res = nums[0];
        for (let i = 0; i < n; i++) {
            let prefix = 0;
            for (let j = 0; j <= i; j++) {
                prefix += nums[j];
            }
            let suffix = 0;
            for (let j = i; j < n; j++) {
                suffix += nums[j];
            }
            res = Math.max(res, prefix, suffix);
        }
        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n ^ 2)$
- Space complexity: $O(1)$

---

## 2. Prefix & Suffix Sums

### Intuition

The brute force approach repeatedly re-sums overlapping segments of the array. By building a `prefix` array from left to right and a `suffix` array from right to left, each entry builds on its neighbor in $O(1)$ time. Once both arrays are computed, finding the maximum sum score is a single linear pass comparing `prefix[i]` and `suffix[i]`.

### Algorithm

1. Create `prefix` and `suffix` arrays of length `n`.
2. Set `prefix[0] = nums[0]` and compute `prefix[i] = prefix[i - 1] + nums[i]` for `i` from `1` to `n - 1`.
3. Set `suffix[n - 1] = nums[n - 1]` and compute `suffix[i] = suffix[i + 1] + nums[i]` for `i` from `n - 2` down to `0`.
4. Initialize `res = nums[0]`, iterate `i` from `0` to `n - 1`, and update `res = max(res, prefix[i], suffix[i])`.
5. Return `res`.

::tabs-start

```python
class Solution:
    def maximumSumScore(self, nums: List[int]) -> int:
        n = len(nums)
        prefix = [0] * n
        suffix = [0] * n

        prefix[0] = nums[0]
        for i in range(1, n):
            prefix[i] = prefix[i - 1] + nums[i]
        suffix[n - 1] = nums[n - 1]
        for i in range(n - 2, -1, -1):
            suffix[i] = suffix[i + 1] + nums[i]

        res = nums[0]
        for i in range(n):
            res = max(res, prefix[i], suffix[i])
        return res
```

```java
public class Solution {
    public long maximumSumScore(int[] nums) {
        int n = nums.length;
        long[] prefix = new long[n];
        long[] suffix = new long[n];

        prefix[0] = nums[0];
        for (int i = 1; i < n; i++) {
            prefix[i] = prefix[i - 1] + nums[i];
        }
        suffix[n - 1] = nums[n - 1];
        for (int i = n - 2; i >= 0; i--) {
            suffix[i] = suffix[i + 1] + nums[i];
        }

        long res = nums[0];
        for (int i = 0; i < n; i++) {
            res = Math.max(res, Math.max(prefix[i], suffix[i]));
        }
        return res;
    }
}
```

```cpp
class Solution {
public:
    long long maximumSumScore(vector<int>& nums) {
        int n = nums.size();
        vector<long long> prefix(n), suffix(n);

        prefix[0] = nums[0];
        for (int i = 1; i < n; i++) {
            prefix[i] = prefix[i - 1] + nums[i];
        }
        suffix[n - 1] = nums[n - 1];
        for (int i = n - 2; i >= 0; i--) {
            suffix[i] = suffix[i + 1] + nums[i];
        }

        long long res = nums[0];
        for (int i = 0; i < n; i++) {
            res = max({res, prefix[i], suffix[i]});
        }
        return res;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[]} nums
     * @return {number}
     */
    maximumSumScore(nums) {
        const n = nums.length;
        const prefix = new Array(n).fill(0);
        const suffix = new Array(n).fill(0);

        prefix[0] = nums[0];
        for (let i = 1; i < n; i++) {
            prefix[i] = prefix[i - 1] + nums[i];
        }
        suffix[n - 1] = nums[n - 1];
        for (let i = n - 2; i >= 0; i--) {
            suffix[i] = suffix[i + 1] + nums[i];
        }

        let res = nums[0];
        for (let i = 0; i < n; i++) {
            res = Math.max(res, prefix[i], suffix[i]);
        }
        return res;
    }
}
```

```csharp
public class Solution {
    public long MaximumSumScore(int[] nums) {
        int n = nums.Length;
        long[] prefix = new long[n];
        long[] suffix = new long[n];

        prefix[0] = nums[0];
        for (int i = 1; i < n; i++) {
            prefix[i] = prefix[i - 1] + nums[i];
        }
        suffix[n - 1] = nums[n - 1];
        for (int i = n - 2; i >= 0; i--) {
            suffix[i] = suffix[i + 1] + nums[i];
        }

        long res = nums[0];
        for (int i = 0; i < n; i++) {
            res = Math.Max(res, Math.Max(prefix[i], suffix[i]));
        }
        return res;
    }
}
```

```go
func maximumSumScore(nums []int) int64 {
    n := len(nums)
    prefix := make([]int64, n)
    suffix := make([]int64, n)

    prefix[0] = int64(nums[0])
    for i := 1; i < n; i++ {
        prefix[i] = prefix[i-1] + int64(nums[i])
    }
    suffix[n-1] = int64(nums[n-1])
    for i := n - 2; i >= 0; i-- {
        suffix[i] = suffix[i+1] + int64(nums[i])
    }

    res := int64(nums[0])
    for i := 0; i < n; i++ {
        res = max(res, prefix[i], suffix[i])
    }
    return res
}
```

```kotlin
class Solution {
    fun maximumSumScore(nums: IntArray): Long {
        val n = nums.size
        val prefix = LongArray(n)
        val suffix = LongArray(n)

        prefix[0] = nums[0].toLong()
        for (i in 1 until n) {
            prefix[i] = prefix[i - 1] + nums[i]
        }
        suffix[n - 1] = nums[n - 1].toLong()
        for (i in n - 2 downTo 0) {
            suffix[i] = suffix[i + 1] + nums[i]
        }

        var res = nums[0].toLong()
        for (i in 0 until n) {
            res = maxOf(res, prefix[i], suffix[i])
        }
        return res
    }
}
```

```swift
class Solution {
    func maximumSumScore(_ nums: [Int]) -> Int {
        let n = nums.count
        var prefix = Array(repeating: 0, count: n)
        var suffix = Array(repeating: 0, count: n)

        prefix[0] = nums[0]
        for i in 1..<n {
            prefix[i] = prefix[i - 1] + nums[i]
        }
        suffix[n - 1] = nums[n - 1]
        for i in stride(from: n - 2, through: 0, by: -1) {
            suffix[i] = suffix[i + 1] + nums[i]
        }

        var res = nums[0]
        for i in 0..<n {
            res = max(res, prefix[i], suffix[i])
        }
        return res
    }
}
```

```rust
impl Solution {
    pub fn maximum_sum_score(nums: Vec<i32>) -> i64 {
        let n = nums.len();
        let mut prefix = vec![0i64; n];
        let mut suffix = vec![0i64; n];

        prefix[0] = nums[0] as i64;
        for i in 1..n {
            prefix[i] = prefix[i - 1] + nums[i] as i64;
        }
        suffix[n - 1] = nums[n - 1] as i64;
        for i in (0..n - 1).rev() {
            suffix[i] = suffix[i + 1] + nums[i] as i64;
        }

        let mut res = nums[0] as i64;
        for i in 0..n {
            res = res.max(prefix[i]).max(suffix[i]);
        }
        res
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[]} nums
     * @return {number}
     */
    maximumSumScore(nums: number[]): number {
        const n = nums.length;
        const prefix: number[] = new Array(n).fill(0);
        const suffix: number[] = new Array(n).fill(0);

        prefix[0] = nums[0];
        for (let i = 1; i < n; i++) {
            prefix[i] = prefix[i - 1] + nums[i];
        }
        suffix[n - 1] = nums[n - 1];
        for (let i = n - 2; i >= 0; i--) {
            suffix[i] = suffix[i + 1] + nums[i];
        }

        let res = nums[0];
        for (let i = 0; i < n; i++) {
            res = Math.max(res, prefix[i], suffix[i]);
        }
        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n)$
- Space complexity: $O(n)$

---

## 3. Prefix Sum (Optimal)

### Intuition

We do not need to store full `prefix` and `suffix` arrays because we only need their values at the current index `i`. After computing the `total` sum of `nums` once, the suffix sum starting at index `i` is simply `total` minus the sum of all elements strictly before index `i`. Maintaining a single running `prefix` variable lets us evaluate both the suffix (before adding `num`) and the prefix (after adding `num`) in $O(1)$ extra space.

### Algorithm

1. Compute `total` as the sum of all elements in `nums`.
2. Initialize `res = nums[0]` and `prefix = 0`.
3. For each `num` in `nums`:
   - Compute `suffix = total - prefix` (which includes `num`).
   - Add `num` to `prefix` (so `prefix` now includes `num`).
   - Update `res = max(res, prefix, suffix)`.
4. Return `res`.

::tabs-start

```python
class Solution:
    def maximumSumScore(self, nums: List[int]) -> int:
        total = sum(nums)
        res = nums[0]
        prefix = 0
        for num in nums:
            suffix = total - prefix
            prefix += num
            res = max(res, prefix, suffix)
        return res
```

```java
public class Solution {
    public long maximumSumScore(int[] nums) {
        long total = 0;
        for (int num : nums) {
            total += num;
        }

        long res = nums[0];
        long prefix = 0;
        for (int num : nums) {
            long suffix = total - prefix;
            prefix += num;
            res = Math.max(res, Math.max(prefix, suffix));
        }
        return res;
    }
}
```

```cpp
class Solution {
public:
    long long maximumSumScore(vector<int>& nums) {
        long long total = 0;
        for (int num : nums) {
            total += num;
        }

        long long res = nums[0];
        long long prefix = 0;
        for (int num : nums) {
            long long suffix = total - prefix;
            prefix += num;
            res = max({res, prefix, suffix});
        }
        return res;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[]} nums
     * @return {number}
     */
    maximumSumScore(nums) {
        const total = nums.reduce((a, b) => a + b, 0);
        let res = nums[0];
        let prefix = 0;
        for (const num of nums) {
            const suffix = total - prefix;
            prefix += num;
            res = Math.max(res, prefix, suffix);
        }
        return res;
    }
}
```

```csharp
public class Solution {
    public long MaximumSumScore(int[] nums) {
        long total = 0;
        foreach (int num in nums) {
            total += num;
        }

        long res = nums[0];
        long prefix = 0;
        foreach (int num in nums) {
            long suffix = total - prefix;
            prefix += num;
            res = Math.Max(res, Math.Max(prefix, suffix));
        }
        return res;
    }
}
```

```go
func maximumSumScore(nums []int) int64 {
    var total int64
    for _, num := range nums {
        total += int64(num)
    }

    res := int64(nums[0])
    var prefix int64
    for _, num := range nums {
        suffix := total - prefix
        prefix += int64(num)
        res = max(res, prefix, suffix)
    }
    return res
}
```

```kotlin
class Solution {
    fun maximumSumScore(nums: IntArray): Long {
        var total = 0L
        for (num in nums) {
            total += num
        }

        var res = nums[0].toLong()
        var prefix = 0L
        for (num in nums) {
            val suffix = total - prefix
            prefix += num
            res = maxOf(res, prefix, suffix)
        }
        return res
    }
}
```

```swift
class Solution {
    func maximumSumScore(_ nums: [Int]) -> Int {
        let total = nums.reduce(0, +)
        var res = nums[0]
        var prefix = 0
        for num in nums {
            let suffix = total - prefix
            prefix += num
            res = max(res, prefix, suffix)
        }
        return res
    }
}
```

```rust
impl Solution {
    pub fn maximum_sum_score(nums: Vec<i32>) -> i64 {
        let total: i64 = nums.iter().map(|&x| x as i64).sum();
        let mut res = nums[0] as i64;
        let mut prefix: i64 = 0;
        for &num in &nums {
            let suffix = total - prefix;
            prefix += num as i64;
            res = res.max(prefix).max(suffix);
        }
        res
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[]} nums
     * @return {number}
     */
    maximumSumScore(nums: number[]): number {
        const total = nums.reduce((a, b) => a + b, 0);
        let res = nums[0];
        let prefix = 0;
        for (const num of nums) {
            const suffix = total - prefix;
            prefix += num;
            res = Math.max(res, prefix, suffix);
        }
        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n)$
- Space complexity: $O(1)$

---

## Common Pitfalls

### Initializing `res` to `0`

When every element in `nums` is negative (for example, `[-8, -2, -7]`), every prefix and suffix sum is negative. Initializing `res = 0` will wrongly return `0` instead of the largest negative score; initialize `res` to `nums[0]` (or negative infinity).

### Updating `prefix` Before Computing `suffix`

Both the prefix sum and the suffix sum at index `i` must include `nums[i]`. In the $O(1)$-space approach, adding `num` to `prefix` before evaluating `suffix = total - prefix` drops `nums[i]` from the suffix sum, yielding wrong scores and even an empty suffix of `0` at the final index.

### 32-Bit Integer Overflow

With up to $10^5$ elements each ranging from $-10^5$ to $10^5$, the cumulative sum can reach $\pm 10^{10}$, which overflows a 32-bit signed integer. Always use a 64-bit integer type (`long`, `long long`, `int64`, `i64`) for sums and the result in fixed-width languages.
