## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Kadane's Algorithm** - Extending or restarting a contiguous subarray at each index to maximize its sum
- **Dynamic Programming (State Transitions)** - Tracking multiple states per index (here, whether the current element is added or subtracted)
- **64-Bit Integer Arithmetic** - Avoiding 32-bit overflow when summing up to $10^5$ integers of magnitude up to $10^5$

---

## 1. Dynamic Programming (Bottom-Up)

### Intuition

A subarray ending at index `i` has its last element `nums[i]` either **added** (when the subarray has odd length) or **subtracted** (when the subarray has even length). Because the first element of any chosen subarray must have a `+` sign, we can start a brand-new subarray at `i` only in the "added" state.

This naturally defines two DP arrays:
- `plus[i]`: maximum alternating sum of a subarray ending at `i` where `nums[i]` is added. We either start a fresh one-element subarray `[nums[i]]`, or append `+nums[i]` after a subarray ending at `i - 1` where `nums[i - 1]` was subtracted (`minus[i - 1] + nums[i]`).
- `minus[i]`: maximum alternating sum of a subarray ending at `i` where `nums[i]` is subtracted. This must append `-nums[i]` after a subarray ending at `i - 1` where `nums[i - 1]` was added (`plus[i - 1] - nums[i]`).

### Algorithm

1. Allocate two 64-bit arrays `plus` and `minus` of size `n`.
2. Initialize `plus[0] = nums[0]`, `minus[0] = -INF` (no even-length subarray ends at index `0`), and `ans = nums[0]`.
3. For `i` from `1` to `n - 1`:
   - `plus[i] = max(nums[i], minus[i - 1] + nums[i])`
   - `minus[i] = plus[i - 1] - nums[i]`
   - `ans = max(ans, plus[i], minus[i])`
4. Return `ans`.

::tabs-start

```python
class Solution:
    def maximumAlternatingSubarraySum(self, nums: List[int]) -> int:
        n = len(nums)
        plus = [0] * n
        minus = [0] * n
        plus[0] = nums[0]
        minus[0] = -10**15
        ans = nums[0]

        for i in range(1, n):
            plus[i] = max(nums[i], minus[i - 1] + nums[i])
            minus[i] = plus[i - 1] - nums[i]
            ans = max(ans, plus[i], minus[i])

        return ans
```

```java
class Solution {
    public long maximumAlternatingSubarraySum(int[] nums) {
        int n = nums.length;
        long[] plus = new long[n];
        long[] minus = new long[n];
        plus[0] = nums[0];
        minus[0] = -1_000_000_000_000_000L;
        long ans = nums[0];

        for (int i = 1; i < n; i++) {
            plus[i] = Math.max((long) nums[i], minus[i - 1] + nums[i]);
            minus[i] = plus[i - 1] - nums[i];
            ans = Math.max(ans, Math.max(plus[i], minus[i]));
        }

        return ans;
    }
}
```

```cpp
class Solution {
public:
    long long maximumAlternatingSubarraySum(vector<int>& nums) {
        int n = nums.size();
        vector<long long> plus(n), minus(n);
        plus[0] = nums[0];
        minus[0] = -1000000000000000LL;
        long long ans = nums[0];

        for (int i = 1; i < n; i++) {
            plus[i] = max((long long)nums[i], minus[i - 1] + nums[i]);
            minus[i] = plus[i - 1] - nums[i];
            ans = max({ans, plus[i], minus[i]});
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
    maximumAlternatingSubarraySum(nums) {
        const n = nums.length;
        const plus = new Array(n).fill(0);
        const minus = new Array(n).fill(0);
        plus[0] = nums[0];
        minus[0] = -1e15;
        let ans = nums[0];

        for (let i = 1; i < n; i++) {
            plus[i] = Math.max(nums[i], minus[i - 1] + nums[i]);
            minus[i] = plus[i - 1] - nums[i];
            ans = Math.max(ans, plus[i], minus[i]);
        }

        return ans;
    }
}
```

```csharp
public class Solution {
    public long MaximumAlternatingSubarraySum(int[] nums) {
        int n = nums.Length;
        long[] plus = new long[n];
        long[] minus = new long[n];
        plus[0] = nums[0];
        minus[0] = -1_000_000_000_000_000L;
        long ans = nums[0];

        for (int i = 1; i < n; i++) {
            plus[i] = Math.Max((long)nums[i], minus[i - 1] + nums[i]);
            minus[i] = plus[i - 1] - nums[i];
            ans = Math.Max(ans, Math.Max(plus[i], minus[i]));
        }

        return ans;
    }
}
```

```go
func maximumAlternatingSubarraySum(nums []int) int64 {
    n := len(nums)
    plus := make([]int64, n)
    minus := make([]int64, n)
    plus[0] = int64(nums[0])
    minus[0] = -1000000000000000
    ans := plus[0]

    for i := 1; i < n; i++ {
        v := int64(nums[i])
        plus[i] = minus[i-1] + v
        if v > plus[i] {
            plus[i] = v
        }
        minus[i] = plus[i-1] - v
        if plus[i] > ans {
            ans = plus[i]
        }
        if minus[i] > ans {
            ans = minus[i]
        }
    }

    return ans
}
```

```kotlin
class Solution {
    fun maximumAlternatingSubarraySum(nums: IntArray): Long {
        val n = nums.size
        val plus = LongArray(n)
        val minus = LongArray(n)
        plus[0] = nums[0].toLong()
        minus[0] = -1_000_000_000_000_000L
        var ans = plus[0]

        for (i in 1 until n) {
            val v = nums[i].toLong()
            plus[i] = maxOf(v, minus[i - 1] + v)
            minus[i] = plus[i - 1] - v
            ans = maxOf(ans, plus[i], minus[i])
        }

        return ans
    }
}
```

```swift
class Solution {
    func maximumAlternatingSubarraySum(_ nums: [Int]) -> Int {
        let n = nums.count
        var plus = Array(repeating: 0, count: n)
        var minus = Array(repeating: 0, count: n)
        plus[0] = nums[0]
        minus[0] = -1_000_000_000_000_000
        var ans = nums[0]

        for i in 1..<n {
            let v = nums[i]
            plus[i] = max(v, minus[i - 1] + v)
            minus[i] = plus[i - 1] - v
            ans = max(ans, max(plus[i], minus[i]))
        }

        return ans
    }
}
```

```rust
impl Solution {
    pub fn maximum_alternating_subarray_sum(nums: Vec<i32>) -> i64 {
        let n = nums.len();
        let mut plus = vec![0i64; n];
        let mut minus = vec![0i64; n];
        plus[0] = nums[0] as i64;
        minus[0] = -1_000_000_000_000_000;
        let mut ans = plus[0];

        for i in 1..n {
            let v = nums[i] as i64;
            plus[i] = v.max(minus[i - 1] + v);
            minus[i] = plus[i - 1] - v;
            ans = ans.max(plus[i]).max(minus[i]);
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
    maximumAlternatingSubarraySum(nums: number[]): number {
        const n = nums.length;
        const plus: number[] = new Array(n).fill(0);
        const minus: number[] = new Array(n).fill(0);
        plus[0] = nums[0];
        minus[0] = -1e15;
        let ans = nums[0];

        for (let i = 1; i < n; i++) {
            plus[i] = Math.max(nums[i], minus[i - 1] + nums[i]);
            minus[i] = plus[i - 1] - nums[i];
            ans = Math.max(ans, plus[i], minus[i]);
        }

        return ans;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n)$
- Space complexity: $O(n)$

> Where $n$ is the length of `nums`.

---

## 2. Dynamic Programming (Space-Optimized)

### Intuition

At each index `i`, both `plus[i]` and `minus[i]` depend only on `plus[i - 1]` and `minus[i - 1]`. Therefore, we do not need full DP arrays—two scalar variables `plus` and `minus` suffice to carry the previous states forward.

Note that we must compute the new `plus` into a temporary variable (or perform a simultaneous assignment) before overwriting `plus`, since the new `minus` needs the previous `plus`.

### Algorithm

1. Initialize `plus = nums[0]`, `minus = -INF`, and `ans = nums[0]`.
2. For each element `v` from index `1` to `n - 1`:
   - Compute `nextPlus = max(v, minus + v)`.
   - Update `minus = plus - v` and `plus = nextPlus`.
   - Update `ans = max(ans, plus, minus)`.
3. Return `ans`.

::tabs-start

```python
class Solution:
    def maximumAlternatingSubarraySum(self, nums: List[int]) -> int:
        plus = nums[0]
        minus = -10**15
        ans = nums[0]

        for i in range(1, len(nums)):
            v = nums[i]
            plus, minus = max(v, minus + v), plus - v
            ans = max(ans, plus, minus)

        return ans
```

```java
class Solution {
    public long maximumAlternatingSubarraySum(int[] nums) {
        long plus = nums[0];
        long minus = -1_000_000_000_000_000L;
        long ans = nums[0];

        for (int i = 1; i < nums.length; i++) {
            long v = nums[i];
            long nextPlus = Math.max(v, minus + v);
            minus = plus - v;
            plus = nextPlus;
            ans = Math.max(ans, Math.max(plus, minus));
        }

        return ans;
    }
}
```

```cpp
class Solution {
public:
    long long maximumAlternatingSubarraySum(vector<int>& nums) {
        long long plus = nums[0];
        long long minus = -1000000000000000LL;
        long long ans = nums[0];

        for (int i = 1; i < (int)nums.size(); i++) {
            long long v = nums[i];
            long long nextPlus = max(v, minus + v);
            minus = plus - v;
            plus = nextPlus;
            ans = max({ans, plus, minus});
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
    maximumAlternatingSubarraySum(nums) {
        let plus = nums[0];
        let minus = -1e15;
        let ans = nums[0];

        for (let i = 1; i < nums.length; i++) {
            const v = nums[i];
            const nextPlus = Math.max(v, minus + v);
            minus = plus - v;
            plus = nextPlus;
            ans = Math.max(ans, plus, minus);
        }

        return ans;
    }
}
```

```csharp
public class Solution {
    public long MaximumAlternatingSubarraySum(int[] nums) {
        long plus = nums[0];
        long minus = -1_000_000_000_000_000L;
        long ans = nums[0];

        for (int i = 1; i < nums.Length; i++) {
            long v = nums[i];
            long nextPlus = Math.Max(v, minus + v);
            minus = plus - v;
            plus = nextPlus;
            ans = Math.Max(ans, Math.Max(plus, minus));
        }

        return ans;
    }
}
```

```go
func maximumAlternatingSubarraySum(nums []int) int64 {
    plus := int64(nums[0])
    minus := int64(-1000000000000000)
    ans := plus

    for i := 1; i < len(nums); i++ {
        v := int64(nums[i])
        nextPlus := minus + v
        if v > nextPlus {
            nextPlus = v
        }
        minus = plus - v
        plus = nextPlus
        if plus > ans {
            ans = plus
        }
        if minus > ans {
            ans = minus
        }
    }

    return ans
}
```

```kotlin
class Solution {
    fun maximumAlternatingSubarraySum(nums: IntArray): Long {
        var plus = nums[0].toLong()
        var minus = -1_000_000_000_000_000L
        var ans = plus

        for (i in 1 until nums.size) {
            val v = nums[i].toLong()
            val nextPlus = maxOf(v, minus + v)
            minus = plus - v
            plus = nextPlus
            ans = maxOf(ans, plus, minus)
        }

        return ans
    }
}
```

```swift
class Solution {
    func maximumAlternatingSubarraySum(_ nums: [Int]) -> Int {
        var plus = nums[0]
        var minus = -1_000_000_000_000_000
        var ans = plus

        for i in 1..<nums.count {
            let v = nums[i]
            let nextPlus = max(v, minus + v)
            minus = plus - v
            plus = nextPlus
            ans = max(ans, max(plus, minus))
        }

        return ans
    }
}
```

```rust
impl Solution {
    pub fn maximum_alternating_subarray_sum(nums: Vec<i32>) -> i64 {
        let mut plus = nums[0] as i64;
        let mut minus = -1_000_000_000_000_000i64;
        let mut ans = plus;

        for &x in &nums[1..] {
            let v = x as i64;
            let next_plus = v.max(minus + v);
            minus = plus - v;
            plus = next_plus;
            ans = ans.max(plus).max(minus);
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
    maximumAlternatingSubarraySum(nums: number[]): number {
        let plus = nums[0];
        let minus = -1e15;
        let ans = nums[0];

        for (let i = 1; i < nums.length; i++) {
            const v = nums[i];
            const nextPlus = Math.max(v, minus + v);
            minus = plus - v;
            plus = nextPlus;
            ans = Math.max(ans, plus, minus);
        }

        return ans;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n)$
- Space complexity: $O(1)$

> Where $n$ is the length of `nums`.

---

## 3. Alternating Prefix Sum

### Intuition

Define a single alternating prefix sum `prefix[k]` that adds elements at even indices and subtracts elements at odd indices: `prefix[k] = nums[0] - nums[1] + nums[2] - ...` for the first `k` elements.

Now consider any subarray `nums[l..r]`:
- If `l` is **even**, the signs inside `nums[l..r]` match `prefix`, so its alternating sum is `prefix[r + 1] - prefix[l]`. To maximize this over all even `l <= r`, we only need the minimum `prefix[l]` seen at an even index `l` so far (`minEven`).
- If `l` is **odd**, every sign inside `nums[l..r]` is flipped relative to `prefix`, so its alternating sum is `-(prefix[r + 1] - prefix[l]) = prefix[l] - prefix[r + 1]`. To maximize this over all odd `l <= r`, we only need the maximum `prefix[l]` seen at an odd index `l` so far (`maxOdd`).

### Algorithm

1. Initialize `prefix = 0`, `minEven = 0` (representing `prefix[0]`), `maxOdd = -INF`, and `ans = -INF`.
2. For each index `i` from `0` to `n - 1`:
   - If `i` is even, add `nums[i]` to `prefix`; otherwise subtract `nums[i]` from `prefix`.
   - Update `ans = max(ans, prefix - minEven)` for subarrays starting at an even index.
   - If `i >= 1`, update `ans = max(ans, maxOdd - prefix)` for subarrays starting at an odd index.
   - Record `prefix` (which is `prefix[i + 1]`) for future start positions: if `i` is even (`i + 1` is odd), update `maxOdd = max(maxOdd, prefix)`; otherwise (`i + 1` is even), update `minEven = min(minEven, prefix)`.
3. Return `ans`.

::tabs-start

```python
class Solution:
    def maximumAlternatingSubarraySum(self, nums: List[int]) -> int:
        prefix = 0
        min_even = 0
        max_odd = -10**15
        ans = -10**15

        for i, v in enumerate(nums):
            if i % 2 == 0:
                prefix += v
            else:
                prefix -= v

            ans = max(ans, prefix - min_even)
            if i >= 1:
                ans = max(ans, max_odd - prefix)

            if i % 2 == 0:
                max_odd = max(max_odd, prefix)
            else:
                min_even = min(min_even, prefix)

        return ans
```

```java
class Solution {
    public long maximumAlternatingSubarraySum(int[] nums) {
        long prefix = 0;
        long minEven = 0;
        long maxOdd = -1_000_000_000_000_000L;
        long ans = -1_000_000_000_000_000L;

        for (int i = 0; i < nums.length; i++) {
            if (i % 2 == 0) {
                prefix += nums[i];
            } else {
                prefix -= nums[i];
            }

            ans = Math.max(ans, prefix - minEven);
            if (i >= 1) {
                ans = Math.max(ans, maxOdd - prefix);
            }

            if (i % 2 == 0) {
                maxOdd = Math.max(maxOdd, prefix);
            } else {
                minEven = Math.min(minEven, prefix);
            }
        }

        return ans;
    }
}
```

```cpp
class Solution {
public:
    long long maximumAlternatingSubarraySum(vector<int>& nums) {
        long long prefix = 0;
        long long minEven = 0;
        long long maxOdd = -1000000000000000LL;
        long long ans = -1000000000000000LL;

        for (int i = 0; i < (int)nums.size(); i++) {
            if (i % 2 == 0) {
                prefix += nums[i];
            } else {
                prefix -= nums[i];
            }

            ans = max(ans, prefix - minEven);
            if (i >= 1) {
                ans = max(ans, maxOdd - prefix);
            }

            if (i % 2 == 0) {
                maxOdd = max(maxOdd, prefix);
            } else {
                minEven = min(minEven, prefix);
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
     * @return {number}
     */
    maximumAlternatingSubarraySum(nums) {
        let prefix = 0;
        let minEven = 0;
        let maxOdd = -1e15;
        let ans = -1e15;

        for (let i = 0; i < nums.length; i++) {
            if (i % 2 === 0) {
                prefix += nums[i];
            } else {
                prefix -= nums[i];
            }

            ans = Math.max(ans, prefix - minEven);
            if (i >= 1) {
                ans = Math.max(ans, maxOdd - prefix);
            }

            if (i % 2 === 0) {
                maxOdd = Math.max(maxOdd, prefix);
            } else {
                minEven = Math.min(minEven, prefix);
            }
        }

        return ans;
    }
}
```

```csharp
public class Solution {
    public long MaximumAlternatingSubarraySum(int[] nums) {
        long prefix = 0;
        long minEven = 0;
        long maxOdd = -1_000_000_000_000_000L;
        long ans = -1_000_000_000_000_000L;

        for (int i = 0; i < nums.Length; i++) {
            if (i % 2 == 0) {
                prefix += nums[i];
            } else {
                prefix -= nums[i];
            }

            ans = Math.Max(ans, prefix - minEven);
            if (i >= 1) {
                ans = Math.Max(ans, maxOdd - prefix);
            }

            if (i % 2 == 0) {
                maxOdd = Math.Max(maxOdd, prefix);
            } else {
                minEven = Math.Min(minEven, prefix);
            }
        }

        return ans;
    }
}
```

```go
func maximumAlternatingSubarraySum(nums []int) int64 {
    var prefix int64 = 0
    var minEven int64 = 0
    var maxOdd int64 = -1000000000000000
    var ans int64 = -1000000000000000

    for i, x := range nums {
        if i%2 == 0 {
            prefix += int64(x)
        } else {
            prefix -= int64(x)
        }

        if prefix-minEven > ans {
            ans = prefix - minEven
        }
        if i >= 1 && maxOdd-prefix > ans {
            ans = maxOdd - prefix
        }

        if i%2 == 0 {
            if prefix > maxOdd {
                maxOdd = prefix
            }
        } else {
            if prefix < minEven {
                minEven = prefix
            }
        }
    }

    return ans
}
```

```kotlin
class Solution {
    fun maximumAlternatingSubarraySum(nums: IntArray): Long {
        var prefix = 0L
        var minEven = 0L
        var maxOdd = -1_000_000_000_000_000L
        var ans = -1_000_000_000_000_000L

        for (i in nums.indices) {
            if (i % 2 == 0) {
                prefix += nums[i]
            } else {
                prefix -= nums[i]
            }

            ans = maxOf(ans, prefix - minEven)
            if (i >= 1) {
                ans = maxOf(ans, maxOdd - prefix)
            }

            if (i % 2 == 0) {
                maxOdd = maxOf(maxOdd, prefix)
            } else {
                minEven = minOf(minEven, prefix)
            }
        }

        return ans
    }
}
```

```swift
class Solution {
    func maximumAlternatingSubarraySum(_ nums: [Int]) -> Int {
        var prefix = 0
        var minEven = 0
        var maxOdd = -1_000_000_000_000_000
        var ans = -1_000_000_000_000_000

        for i in 0..<nums.count {
            if i % 2 == 0 {
                prefix += nums[i]
            } else {
                prefix -= nums[i]
            }

            ans = max(ans, prefix - minEven)
            if i >= 1 {
                ans = max(ans, maxOdd - prefix)
            }

            if i % 2 == 0 {
                maxOdd = max(maxOdd, prefix)
            } else {
                minEven = min(minEven, prefix)
            }
        }

        return ans
    }
}
```

```rust
impl Solution {
    pub fn maximum_alternating_subarray_sum(nums: Vec<i32>) -> i64 {
        let mut prefix = 0i64;
        let mut min_even = 0i64;
        let mut max_odd = -1_000_000_000_000_000i64;
        let mut ans = -1_000_000_000_000_000i64;

        for (i, &x) in nums.iter().enumerate() {
            if i % 2 == 0 {
                prefix += x as i64;
            } else {
                prefix -= x as i64;
            }

            ans = ans.max(prefix - min_even);
            if i >= 1 {
                ans = ans.max(max_odd - prefix);
            }

            if i % 2 == 0 {
                max_odd = max_odd.max(prefix);
            } else {
                min_even = min_even.min(prefix);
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
     * @return {number}
     */
    maximumAlternatingSubarraySum(nums: number[]): number {
        let prefix = 0;
        let minEven = 0;
        let maxOdd = -1e15;
        let ans = -1e15;

        for (let i = 0; i < nums.length; i++) {
            if (i % 2 === 0) {
                prefix += nums[i];
            } else {
                prefix -= nums[i];
            }

            ans = Math.max(ans, prefix - minEven);
            if (i >= 1) {
                ans = Math.max(ans, maxOdd - prefix);
            }

            if (i % 2 === 0) {
                maxOdd = Math.max(maxOdd, prefix);
            } else {
                minEven = Math.min(minEven, prefix);
            }
        }

        return ans;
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

### Allowing an Empty Subarray or Starting with a Minus Sign

If `ans` is initialized to `0`, all-negative arrays like `[-7]` or `[-200, -10]` will wrongly return `0`. Similarly, never allow `minus` to restart as `-nums[i]` on its own—every nonempty alternating subarray must begin with a `+` sign.

### 32-Bit Integer Overflow and Sentinel Underflow

With up to $10^5$ elements each of magnitude up to $10^5$, the alternating sum can reach $10^{10}$, which overflows 32-bit integers. Also avoid initializing `minus` to `Long.MIN_VALUE` (or `LLONG_MIN`), because adding a negative `nums[i]` to `Long.MIN_VALUE` causes signed underflow; use a safe finite sentinel like `-10^15` instead.
