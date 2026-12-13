## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Dynamic Programming (1D)** - Defining a state that counts valid subarrays ending at each index
- **Two Pointers / Sliding Runs** - Partitioning an array into maximal contiguous segments satisfying a monotonic condition
- **Arithmetic Series Sum** - Counting all subarrays within a contiguous segment of length $L$ using $\frac{L(L + 1)}{2}$

---

## 1. Dynamic Programming (1D Array)

### Intuition

Every subarray has a unique ending index `i`. If we define `dp[i]` as the number of strictly increasing subarrays that end at index `i`, then the answer is simply the sum of `dp[i]` across all indices `0` to `n - 1`.

A single element `[nums[i]]` is always a valid strictly increasing subarray, so `dp[i]` is at least `1`. If `nums[i] > nums[i - 1]`, we can extend every strictly increasing subarray ending at `i - 1` by appending `nums[i]`, giving `dp[i] = dp[i - 1] + 1`. Otherwise, no strictly increasing subarray ending at `i - 1` can be extended, so `dp[i] = 1`.

### Algorithm

1. Initialize an array `dp` of length `n` with `dp[0] = 1` and a 64-bit accumulator `res = 1`.
2. For `i` from `1` to `n - 1`:
   - If `nums[i] > nums[i - 1]`, set `dp[i] = dp[i - 1] + 1`.
   - Otherwise, set `dp[i] = 1`.
   - Add `dp[i]` to `res`.
3. Return `res`.

::tabs-start

```python
class Solution:
    def countSubarrays(self, nums: List[int]) -> int:
        n = len(nums)
        dp = [1] * n
        res = 1

        for i in range(1, n):
            if nums[i] > nums[i - 1]:
                dp[i] = dp[i - 1] + 1
            res += dp[i]

        return res
```

```java
class Solution {
    public long countSubarrays(int[] nums) {
        int n = nums.length;
        int[] dp = new int[n];
        dp[0] = 1;
        long res = 1;

        for (int i = 1; i < n; i++) {
            if (nums[i] > nums[i - 1]) {
                dp[i] = dp[i - 1] + 1;
            } else {
                dp[i] = 1;
            }
            res += dp[i];
        }

        return res;
    }
}
```

```cpp
class Solution {
public:
    long long countSubarrays(vector<int>& nums) {
        int n = nums.size();
        vector<int> dp(n, 1);
        long long res = 1;

        for (int i = 1; i < n; i++) {
            if (nums[i] > nums[i - 1]) {
                dp[i] = dp[i - 1] + 1;
            }
            res += dp[i];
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
    countSubarrays(nums) {
        const n = nums.length;
        const dp = new Array(n).fill(1);
        let res = 1;

        for (let i = 1; i < n; i++) {
            if (nums[i] > nums[i - 1]) {
                dp[i] = dp[i - 1] + 1;
            }
            res += dp[i];
        }

        return res;
    }
}
```

```csharp
public class Solution {
    public long CountSubarrays(int[] nums) {
        int n = nums.Length;
        int[] dp = new int[n];
        dp[0] = 1;
        long res = 1;

        for (int i = 1; i < n; i++) {
            if (nums[i] > nums[i - 1]) {
                dp[i] = dp[i - 1] + 1;
            } else {
                dp[i] = 1;
            }
            res += dp[i];
        }

        return res;
    }
}
```

```go
func countSubarrays(nums []int) int64 {
    n := len(nums)
    dp := make([]int64, n)
    dp[0] = 1
    var res int64 = 1

    for i := 1; i < n; i++ {
        if nums[i] > nums[i-1] {
            dp[i] = dp[i-1] + 1
        } else {
            dp[i] = 1
        }
        res += dp[i]
    }

    return res
}
```

```kotlin
class Solution {
    fun countSubarrays(nums: IntArray): Long {
        val n = nums.size
        val dp = IntArray(n) { 1 }
        var res = 1L

        for (i in 1 until n) {
            if (nums[i] > nums[i - 1]) {
                dp[i] = dp[i - 1] + 1
            }
            res += dp[i]
        }

        return res
    }
}
```

```swift
class Solution {
    func countSubarrays(_ nums: [Int]) -> Int {
        let n = nums.count
        var dp = Array(repeating: 1, count: n)
        var res = 1

        for i in 1..<n {
            if nums[i] > nums[i - 1] {
                dp[i] = dp[i - 1] + 1
            }
            res += dp[i]
        }

        return res
    }
}
```

```rust
impl Solution {
    pub fn count_subarrays(nums: Vec<i32>) -> i64 {
        let n = nums.len();
        let mut dp = vec![1i64; n];
        let mut res: i64 = 1;

        for i in 1..n {
            if nums[i] > nums[i - 1] {
                dp[i] = dp[i - 1] + 1;
            }
            res += dp[i];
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
    countSubarrays(nums: number[]): number {
        const n = nums.length;
        const dp: number[] = new Array(n).fill(1);
        let res = 1;

        for (let i = 1; i < n; i++) {
            if (nums[i] > nums[i - 1]) {
                dp[i] = dp[i - 1] + 1;
            }
            res += dp[i];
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

## 2. Dynamic Programming (Space-Optimized)

### Intuition

In the 1D DP transition, `dp[i]` only depends on the immediately preceding value `dp[i - 1]`. Rather than allocating an entire array, we can keep a single running variable `curr` representing the number of strictly increasing subarrays ending at the current index.

Whenever `nums[i] > nums[i - 1]`, we increment `curr`; otherwise we reset `curr` to `1`. Adding `curr` to our 64-bit total `res` at each step produces the exact same sum in $O(1)$ extra space.

### Algorithm

1. Initialize `curr = 1` and a 64-bit accumulator `res = 1`.
2. For `i` from `1` to `n - 1`:
   - If `nums[i] > nums[i - 1]`, increment `curr`.
   - Otherwise, reset `curr = 1`.
   - Add `curr` to `res`.
3. Return `res`.

::tabs-start

```python
class Solution:
    def countSubarrays(self, nums: List[int]) -> int:
        curr = 1
        res = 1

        for i in range(1, len(nums)):
            if nums[i] > nums[i - 1]:
                curr += 1
            else:
                curr = 1
            res += curr

        return res
```

```java
class Solution {
    public long countSubarrays(int[] nums) {
        long curr = 1;
        long res = 1;

        for (int i = 1; i < nums.length; i++) {
            if (nums[i] > nums[i - 1]) {
                curr++;
            } else {
                curr = 1;
            }
            res += curr;
        }

        return res;
    }
}
```

```cpp
class Solution {
public:
    long long countSubarrays(vector<int>& nums) {
        long long curr = 1;
        long long res = 1;

        for (int i = 1; i < (int)nums.size(); i++) {
            if (nums[i] > nums[i - 1]) {
                curr++;
            } else {
                curr = 1;
            }
            res += curr;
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
    countSubarrays(nums) {
        let curr = 1;
        let res = 1;

        for (let i = 1; i < nums.length; i++) {
            if (nums[i] > nums[i - 1]) {
                curr++;
            } else {
                curr = 1;
            }
            res += curr;
        }

        return res;
    }
}
```

```csharp
public class Solution {
    public long CountSubarrays(int[] nums) {
        long curr = 1;
        long res = 1;

        for (int i = 1; i < nums.Length; i++) {
            if (nums[i] > nums[i - 1]) {
                curr++;
            } else {
                curr = 1;
            }
            res += curr;
        }

        return res;
    }
}
```

```go
func countSubarrays(nums []int) int64 {
    var curr int64 = 1
    var res int64 = 1

    for i := 1; i < len(nums); i++ {
        if nums[i] > nums[i-1] {
            curr++
        } else {
            curr = 1
        }
        res += curr
    }

    return res
}
```

```kotlin
class Solution {
    fun countSubarrays(nums: IntArray): Long {
        var curr = 1L
        var res = 1L

        for (i in 1 until nums.size) {
            if (nums[i] > nums[i - 1]) {
                curr++
            } else {
                curr = 1L
            }
            res += curr
        }

        return res
    }
}
```

```swift
class Solution {
    func countSubarrays(_ nums: [Int]) -> Int {
        var curr = 1
        var res = 1

        for i in 1..<nums.count {
            if nums[i] > nums[i - 1] {
                curr += 1
            } else {
                curr = 1
            }
            res += curr
        }

        return res
    }
}
```

```rust
impl Solution {
    pub fn count_subarrays(nums: Vec<i32>) -> i64 {
        let mut curr: i64 = 1;
        let mut res: i64 = 1;

        for i in 1..nums.len() {
            if nums[i] > nums[i - 1] {
                curr += 1;
            } else {
                curr = 1;
            }
            res += curr;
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
    countSubarrays(nums: number[]): number {
        let curr = 1;
        let res = 1;

        for (let i = 1; i < nums.length; i++) {
            if (nums[i] > nums[i - 1]) {
                curr++;
            } else {
                curr = 1;
            }
            res += curr;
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

## 3. Maximal Increasing Runs (Combinatorics)

### Intuition

Any strictly increasing subarray must lie completely inside a single maximal strictly increasing contiguous run, because no strictly increasing subarray can cross a boundary where `nums[i] <= nums[i - 1]`.

If we partition `nums` into maximal strictly increasing runs, every subarray within a run of length `L` is strictly increasing. There are $1 + 2 + \dots + L = \frac{L \cdot (L + 1)}{2}$ subarrays inside that run, so we can scan each run with two pointers and sum this closed-form formula across all runs.

### Algorithm

1. Initialize `res = 0` (64-bit) and `l = 0`.
2. While `l < n`:
   - Set `r = l`.
   - Advance `r` while `r + 1 < n` and `nums[r + 1] > nums[r]`.
   - Compute the run length `length = r - l + 1` as a 64-bit integer.
   - Add `length * (length + 1) / 2` to `res`.
   - Move `l = r + 1` to start the next maximal run.
3. Return `res`.

::tabs-start

```python
class Solution:
    def countSubarrays(self, nums: List[int]) -> int:
        n = len(nums)
        res = 0
        l = 0

        while l < n:
            r = l
            while r + 1 < n and nums[r + 1] > nums[r]:
                r += 1
            length = r - l + 1
            res += length * (length + 1) // 2
            l = r + 1

        return res
```

```java
class Solution {
    public long countSubarrays(int[] nums) {
        int n = nums.length;
        long res = 0;
        int l = 0;

        while (l < n) {
            int r = l;
            while (r + 1 < n && nums[r + 1] > nums[r]) {
                r++;
            }
            long length = r - l + 1;
            res += length * (length + 1) / 2;
            l = r + 1;
        }

        return res;
    }
}
```

```cpp
class Solution {
public:
    long long countSubarrays(vector<int>& nums) {
        int n = nums.size();
        long long res = 0;
        int l = 0;

        while (l < n) {
            int r = l;
            while (r + 1 < n && nums[r + 1] > nums[r]) {
                r++;
            }
            long long length = r - l + 1;
            res += length * (length + 1) / 2;
            l = r + 1;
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
    countSubarrays(nums) {
        const n = nums.length;
        let res = 0;
        let l = 0;

        while (l < n) {
            let r = l;
            while (r + 1 < n && nums[r + 1] > nums[r]) {
                r++;
            }
            const length = r - l + 1;
            res += (length * (length + 1)) / 2;
            l = r + 1;
        }

        return res;
    }
}
```

```csharp
public class Solution {
    public long CountSubarrays(int[] nums) {
        int n = nums.Length;
        long res = 0;
        int l = 0;

        while (l < n) {
            int r = l;
            while (r + 1 < n && nums[r + 1] > nums[r]) {
                r++;
            }
            long length = r - l + 1;
            res += length * (length + 1) / 2;
            l = r + 1;
        }

        return res;
    }
}
```

```go
func countSubarrays(nums []int) int64 {
    n := len(nums)
    var res int64 = 0
    l := 0

    for l < n {
        r := l
        for r+1 < n && nums[r+1] > nums[r] {
            r++
        }
        length := int64(r - l + 1)
        res += length * (length + 1) / 2
        l = r + 1
    }

    return res
}
```

```kotlin
class Solution {
    fun countSubarrays(nums: IntArray): Long {
        val n = nums.size
        var res = 0L
        var l = 0

        while (l < n) {
            var r = l
            while (r + 1 < n && nums[r + 1] > nums[r]) {
                r++
            }
            val length = (r - l + 1).toLong()
            res += length * (length + 1) / 2
            l = r + 1
        }

        return res
    }
}
```

```swift
class Solution {
    func countSubarrays(_ nums: [Int]) -> Int {
        let n = nums.count
        var res = 0
        var l = 0

        while l < n {
            var r = l
            while r + 1 < n && nums[r + 1] > nums[r] {
                r += 1
            }
            let length = r - l + 1
            res += length * (length + 1) / 2
            l = r + 1
        }

        return res
    }
}
```

```rust
impl Solution {
    pub fn count_subarrays(nums: Vec<i32>) -> i64 {
        let n = nums.len();
        let mut res: i64 = 0;
        let mut l = 0;

        while l < n {
            let mut r = l;
            while r + 1 < n && nums[r + 1] > nums[r] {
                r += 1;
            }
            let length = (r - l + 1) as i64;
            res += length * (length + 1) / 2;
            l = r + 1;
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
    countSubarrays(nums: number[]): number {
        const n = nums.length;
        let res = 0;
        let l = 0;

        while (l < n) {
            let r = l;
            while (r + 1 < n && nums[r + 1] > nums[r]) {
                r++;
            }
            const length = r - l + 1;
            res += (length * (length + 1)) / 2;
            l = r + 1;
        }

        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n)$
- Space complexity: $O(1)$

> Where $n$ is the length of `nums`. Each index is visited at most once across the two pointers.

---

## Common Pitfalls

### 32-Bit Integer Overflow

For a strictly increasing array of maximum length $n = 10^5$, the answer is $\frac{10^5 \cdot (10^5 + 1)}{2} \approx 5 \times 10^9$, which overflows a signed 32-bit integer. Always store both the running total and the run length `length` (before computing `length * (length + 1) / 2`) in a 64-bit integer type.

### Treating Equal Adjacent Elements as Increasing

The problem asks for **strictly** increasing subarrays, meaning adjacent equal values such as `[4, 4]` do not extend a run. Using `>=` instead of `>` overcounts flat segments; make sure the condition is strictly `nums[i] > nums[i - 1]`.
