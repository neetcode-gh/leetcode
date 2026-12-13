## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Kadane's Algorithm** - Finding the maximum contiguous subarray sum in a single linear pass
- **Prefix & Suffix Precomputation** - Combining the best subarray ending before an index with the best subarray starting after it
- **Dynamic Programming (State Machines)** - Tracking a bounded number of operation states (before and after squaring one element)

---

## 1. Prefix and Suffix Maximum Subarray Sums

### Intuition

Suppose we choose index `i` to be the element that gets squared. Because `nums[i]^2` is always at least `nums[i]` for any integer, there is always an optimal subarray that includes the squared index `i`.

For a fixed squared index `i`, the maximum subarray containing `i` combines three independent pieces:
- `left[i]`: the maximum sum of a (possibly empty) contiguous subarray ending at `i - 1`, which is `max(0, best subarray ending at i - 1)`.
- `nums[i] * nums[i]`: the squared element itself.
- `right[i]`: the maximum sum of a (possibly empty) contiguous subarray starting at `i + 1`, which is `max(0, best subarray starting at i + 1)`.

Precomputing `left` with a forward Kadane pass and `right` with a backward Kadane pass lets us evaluate every candidate index `i` in $O(1)$ time.

### Algorithm

1. Allocate arrays `left` and `right` of length `n`.
2. Run a forward pass from `i = 1` to `n - 1` setting `left[i] = max(0, left[i - 1] + nums[i - 1])`.
3. Run a backward pass from `i = n - 2` down to `0` setting `right[i] = max(0, right[i + 1] + nums[i + 1])`.
4. Compute `ans = max(left[i] + nums[i] * nums[i] + right[i])` across all indices `0 <= i < n` and return `ans`.

::tabs-start

```python
class Solution:
    def maxSumAfterOperation(self, nums: List[int]) -> int:
        n = len(nums)
        left = [0] * n
        right = [0] * n

        for i in range(1, n):
            left[i] = max(0, left[i - 1] + nums[i - 1])

        for i in range(n - 2, -1, -1):
            right[i] = max(0, right[i + 1] + nums[i + 1])

        ans = 0
        for i in range(n):
            ans = max(ans, left[i] + nums[i] * nums[i] + right[i])

        return ans
```

```java
class Solution {
    public int maxSumAfterOperation(int[] nums) {
        int n = nums.length;
        int[] left = new int[n];
        int[] right = new int[n];

        for (int i = 1; i < n; i++) {
            left[i] = Math.max(0, left[i - 1] + nums[i - 1]);
        }

        for (int i = n - 2; i >= 0; i--) {
            right[i] = Math.max(0, right[i + 1] + nums[i + 1]);
        }

        int ans = 0;
        for (int i = 0; i < n; i++) {
            ans = Math.max(ans, left[i] + nums[i] * nums[i] + right[i]);
        }

        return ans;
    }
}
```

```cpp
class Solution {
public:
    int maxSumAfterOperation(vector<int>& nums) {
        int n = nums.size();
        vector<int> left(n, 0), right(n, 0);

        for (int i = 1; i < n; i++) {
            left[i] = max(0, left[i - 1] + nums[i - 1]);
        }

        for (int i = n - 2; i >= 0; i--) {
            right[i] = max(0, right[i + 1] + nums[i + 1]);
        }

        int ans = 0;
        for (int i = 0; i < n; i++) {
            ans = max(ans, left[i] + nums[i] * nums[i] + right[i]);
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
    maxSumAfterOperation(nums) {
        const n = nums.length;
        const left = new Array(n).fill(0);
        const right = new Array(n).fill(0);

        for (let i = 1; i < n; i++) {
            left[i] = Math.max(0, left[i - 1] + nums[i - 1]);
        }

        for (let i = n - 2; i >= 0; i--) {
            right[i] = Math.max(0, right[i + 1] + nums[i + 1]);
        }

        let ans = 0;
        for (let i = 0; i < n; i++) {
            ans = Math.max(ans, left[i] + nums[i] * nums[i] + right[i]);
        }

        return ans;
    }
}
```

```csharp
public class Solution {
    public int MaxSumAfterOperation(int[] nums) {
        int n = nums.Length;
        int[] left = new int[n];
        int[] right = new int[n];

        for (int i = 1; i < n; i++) {
            left[i] = Math.Max(0, left[i - 1] + nums[i - 1]);
        }

        for (int i = n - 2; i >= 0; i--) {
            right[i] = Math.Max(0, right[i + 1] + nums[i + 1]);
        }

        int ans = 0;
        for (int i = 0; i < n; i++) {
            ans = Math.Max(ans, left[i] + nums[i] * nums[i] + right[i]);
        }

        return ans;
    }
}
```

```go
func maxSumAfterOperation(nums []int) int {
    n := len(nums)
    left := make([]int, n)
    right := make([]int, n)

    for i := 1; i < n; i++ {
        if val := left[i-1] + nums[i-1]; val > 0 {
            left[i] = val
        }
    }

    for i := n - 2; i >= 0; i-- {
        if val := right[i+1] + nums[i+1]; val > 0 {
            right[i] = val
        }
    }

    ans := 0
    for i := 0; i < n; i++ {
        if sum := left[i] + nums[i]*nums[i] + right[i]; sum > ans {
            ans = sum
        }
    }

    return ans
}
```

```kotlin
class Solution {
    fun maxSumAfterOperation(nums: IntArray): Int {
        val n = nums.size
        val left = IntArray(n)
        val right = IntArray(n)

        for (i in 1 until n) {
            left[i] = maxOf(0, left[i - 1] + nums[i - 1])
        }

        for (i in n - 2 downTo 0) {
            right[i] = maxOf(0, right[i + 1] + nums[i + 1])
        }

        var ans = 0
        for (i in 0 until n) {
            ans = maxOf(ans, left[i] + nums[i] * nums[i] + right[i])
        }

        return ans
    }
}
```

```swift
class Solution {
    func maxSumAfterOperation(_ nums: [Int]) -> Int {
        let n = nums.count
        var left = Array(repeating: 0, count: n)
        var right = Array(repeating: 0, count: n)

        for i in 1..<n {
            left[i] = max(0, left[i - 1] + nums[i - 1])
        }

        if n >= 2 {
            for i in stride(from: n - 2, through: 0, by: -1) {
                right[i] = max(0, right[i + 1] + nums[i + 1])
            }
        }

        var ans = 0
        for i in 0..<n {
            ans = max(ans, left[i] + nums[i] * nums[i] + right[i])
        }

        return ans
    }
}
```

```rust
impl Solution {
    pub fn max_sum_after_operation(nums: Vec<i32>) -> i32 {
        let n = nums.len();
        let mut left = vec![0; n];
        let mut right = vec![0; n];

        for i in 1..n {
            left[i] = 0.max(left[i - 1] + nums[i - 1]);
        }

        for i in (0..n.saturating_sub(1)).rev() {
            right[i] = 0.max(right[i + 1] + nums[i + 1]);
        }

        let mut ans = 0;
        for i in 0..n {
            ans = ans.max(left[i] + nums[i] * nums[i] + right[i]);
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
    maxSumAfterOperation(nums: number[]): number {
        const n = nums.length;
        const left: number[] = new Array(n).fill(0);
        const right: number[] = new Array(n).fill(0);

        for (let i = 1; i < n; i++) {
            left[i] = Math.max(0, left[i - 1] + nums[i - 1]);
        }

        for (let i = n - 2; i >= 0; i--) {
            right[i] = Math.max(0, right[i + 1] + nums[i + 1]);
        }

        let ans = 0;
        for (let i = 0; i < n; i++) {
            ans = Math.max(ans, left[i] + nums[i] * nums[i] + right[i]);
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

## 2. Dynamic Programming (Bottom-Up)

### Intuition

Instead of scanning left and right separately, we can track two Kadane-style states in a single left-to-right pass:
- `plain[i]`: maximum subarray sum ending at `i` **without** squaring any element.
- `squared[i]`: maximum subarray sum ending at `i` having **squared exactly one** element in the subarray.

At index `i`, `squared[i]` has three possibilities: extend a subarray that already used its square (`squared[i - 1] + nums[i]`), extend an unsquared subarray by squaring `nums[i]` (`plain[i - 1] + nums[i]^2`), or start a new subarray by squaring `nums[i]` (`nums[i]^2`). The latter two combine neatly into `max(0, plain[i - 1]) + nums[i]^2`.

### Algorithm

1. Allocate arrays `plain` and `squared` of size `n`.
2. Initialize `plain[0] = nums[0]`, `squared[0] = nums[0] * nums[0]`, and `ans = squared[0]`.
3. For `i` from `1` to `n - 1`:
   - `plain[i] = max(nums[i], plain[i - 1] + nums[i])`
   - `squared[i] = max(squared[i - 1] + nums[i], max(0, plain[i - 1]) + nums[i] * nums[i])`
   - `ans = max(ans, squared[i])`
4. Return `ans`.

::tabs-start

```python
class Solution:
    def maxSumAfterOperation(self, nums: List[int]) -> int:
        n = len(nums)
        plain = [0] * n
        squared = [0] * n
        plain[0] = nums[0]
        squared[0] = nums[0] * nums[0]
        ans = squared[0]

        for i in range(1, n):
            x = nums[i]
            plain[i] = max(x, plain[i - 1] + x)
            squared[i] = max(squared[i - 1] + x, max(0, plain[i - 1]) + x * x)
            ans = max(ans, squared[i])

        return ans
```

```java
class Solution {
    public int maxSumAfterOperation(int[] nums) {
        int n = nums.length;
        int[] plain = new int[n];
        int[] squared = new int[n];
        plain[0] = nums[0];
        squared[0] = nums[0] * nums[0];
        int ans = squared[0];

        for (int i = 1; i < n; i++) {
            int x = nums[i];
            plain[i] = Math.max(x, plain[i - 1] + x);
            squared[i] = Math.max(squared[i - 1] + x, Math.max(0, plain[i - 1]) + x * x);
            ans = Math.max(ans, squared[i]);
        }

        return ans;
    }
}
```

```cpp
class Solution {
public:
    int maxSumAfterOperation(vector<int>& nums) {
        int n = nums.size();
        vector<int> plain(n), squared(n);
        plain[0] = nums[0];
        squared[0] = nums[0] * nums[0];
        int ans = squared[0];

        for (int i = 1; i < n; i++) {
            int x = nums[i];
            plain[i] = max(x, plain[i - 1] + x);
            squared[i] = max(squared[i - 1] + x, max(0, plain[i - 1]) + x * x);
            ans = max(ans, squared[i]);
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
    maxSumAfterOperation(nums) {
        const n = nums.length;
        const plain = new Array(n).fill(0);
        const squared = new Array(n).fill(0);
        plain[0] = nums[0];
        squared[0] = nums[0] * nums[0];
        let ans = squared[0];

        for (let i = 1; i < n; i++) {
            const x = nums[i];
            plain[i] = Math.max(x, plain[i - 1] + x);
            squared[i] = Math.max(squared[i - 1] + x, Math.max(0, plain[i - 1]) + x * x);
            ans = Math.max(ans, squared[i]);
        }

        return ans;
    }
}
```

```csharp
public class Solution {
    public int MaxSumAfterOperation(int[] nums) {
        int n = nums.Length;
        int[] plain = new int[n];
        int[] squared = new int[n];
        plain[0] = nums[0];
        squared[0] = nums[0] * nums[0];
        int ans = squared[0];

        for (int i = 1; i < n; i++) {
            int x = nums[i];
            plain[i] = Math.Max(x, plain[i - 1] + x);
            squared[i] = Math.Max(squared[i - 1] + x, Math.Max(0, plain[i - 1]) + x * x);
            ans = Math.Max(ans, squared[i]);
        }

        return ans;
    }
}
```

```go
func maxSumAfterOperation(nums []int) int {
    n := len(nums)
    plain := make([]int, n)
    squared := make([]int, n)
    plain[0] = nums[0]
    squared[0] = nums[0] * nums[0]
    ans := squared[0]

    for i := 1; i < n; i++ {
        x := nums[i]
        plain[i] = x
        if plain[i-1]+x > plain[i] {
            plain[i] = plain[i-1] + x
        }

        prevPlain := plain[i-1]
        if prevPlain < 0 {
            prevPlain = 0
        }
        squared[i] = squared[i-1] + x
        if prevPlain+x*x > squared[i] {
            squared[i] = prevPlain + x*x
        }
        if squared[i] > ans {
            ans = squared[i]
        }
    }

    return ans
}
```

```kotlin
class Solution {
    fun maxSumAfterOperation(nums: IntArray): Int {
        val n = nums.size
        val plain = IntArray(n)
        val squared = IntArray(n)
        plain[0] = nums[0]
        squared[0] = nums[0] * nums[0]
        var ans = squared[0]

        for (i in 1 until n) {
            val x = nums[i]
            plain[i] = maxOf(x, plain[i - 1] + x)
            squared[i] = maxOf(squared[i - 1] + x, maxOf(0, plain[i - 1]) + x * x)
            ans = maxOf(ans, squared[i])
        }

        return ans
    }
}
```

```swift
class Solution {
    func maxSumAfterOperation(_ nums: [Int]) -> Int {
        let n = nums.count
        var plain = Array(repeating: 0, count: n)
        var squared = Array(repeating: 0, count: n)
        plain[0] = nums[0]
        squared[0] = nums[0] * nums[0]
        var ans = squared[0]

        for i in 1..<n {
            let x = nums[i]
            plain[i] = max(x, plain[i - 1] + x)
            squared[i] = max(squared[i - 1] + x, max(0, plain[i - 1]) + x * x)
            ans = max(ans, squared[i])
        }

        return ans
    }
}
```

```rust
impl Solution {
    pub fn max_sum_after_operation(nums: Vec<i32>) -> i32 {
        let n = nums.len();
        let mut plain = vec![0; n];
        let mut squared = vec![0; n];
        plain[0] = nums[0];
        squared[0] = nums[0] * nums[0];
        let mut ans = squared[0];

        for i in 1..n {
            let x = nums[i];
            plain[i] = x.max(plain[i - 1] + x);
            squared[i] = (squared[i - 1] + x).max(plain[i - 1].max(0) + x * x);
            ans = ans.max(squared[i]);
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
    maxSumAfterOperation(nums: number[]): number {
        const n = nums.length;
        const plain: number[] = new Array(n).fill(0);
        const squared: number[] = new Array(n).fill(0);
        plain[0] = nums[0];
        squared[0] = nums[0] * nums[0];
        let ans = squared[0];

        for (let i = 1; i < n; i++) {
            const x = nums[i];
            plain[i] = Math.max(x, plain[i - 1] + x);
            squared[i] = Math.max(squared[i - 1] + x, Math.max(0, plain[i - 1]) + x * x);
            ans = Math.max(ans, squared[i]);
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

## 3. Dynamic Programming (Space-Optimized)

### Intuition

Because `plain[i]` and `squared[i]` only read from index `i - 1`, we can collapse both arrays into two scalar variables. Updating `squared` before `plain` ensures that `squared` reads the previous step's `plain` value without needing a temporary copy.

### Algorithm

1. Initialize `plain = nums[0]`, `squared = nums[0] * nums[0]`, and `ans = squared`.
2. For each element `x` from index `1` to `n - 1`:
   - Update `squared = max(squared + x, max(0, plain) + x * x)`.
   - Update `plain = max(x, plain + x)`.
   - Update `ans = max(ans, squared)`.
3. Return `ans`.

::tabs-start

```python
class Solution:
    def maxSumAfterOperation(self, nums: List[int]) -> int:
        plain = nums[0]
        squared = nums[0] * nums[0]
        ans = squared

        for i in range(1, len(nums)):
            x = nums[i]
            squared = max(squared + x, max(0, plain) + x * x)
            plain = max(x, plain + x)
            ans = max(ans, squared)

        return ans
```

```java
class Solution {
    public int maxSumAfterOperation(int[] nums) {
        int plain = nums[0];
        int squared = nums[0] * nums[0];
        int ans = squared;

        for (int i = 1; i < nums.length; i++) {
            int x = nums[i];
            squared = Math.max(squared + x, Math.max(0, plain) + x * x);
            plain = Math.max(x, plain + x);
            ans = Math.max(ans, squared);
        }

        return ans;
    }
}
```

```cpp
class Solution {
public:
    int maxSumAfterOperation(vector<int>& nums) {
        int plain = nums[0];
        int squared = nums[0] * nums[0];
        int ans = squared;

        for (int i = 1; i < (int)nums.size(); i++) {
            int x = nums[i];
            squared = max(squared + x, max(0, plain) + x * x);
            plain = max(x, plain + x);
            ans = max(ans, squared);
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
    maxSumAfterOperation(nums) {
        let plain = nums[0];
        let squared = nums[0] * nums[0];
        let ans = squared;

        for (let i = 1; i < nums.length; i++) {
            const x = nums[i];
            squared = Math.max(squared + x, Math.max(0, plain) + x * x);
            plain = Math.max(x, plain + x);
            ans = Math.max(ans, squared);
        }

        return ans;
    }
}
```

```csharp
public class Solution {
    public int MaxSumAfterOperation(int[] nums) {
        int plain = nums[0];
        int squared = nums[0] * nums[0];
        int ans = squared;

        for (int i = 1; i < nums.Length; i++) {
            int x = nums[i];
            squared = Math.Max(squared + x, Math.Max(0, plain) + x * x);
            plain = Math.Max(x, plain + x);
            ans = Math.Max(ans, squared);
        }

        return ans;
    }
}
```

```go
func maxSumAfterOperation(nums []int) int {
    plain := nums[0]
    squared := nums[0] * nums[0]
    ans := squared

    for i := 1; i < len(nums); i++ {
        x := nums[i]
        prevPlain := plain
        if prevPlain < 0 {
            prevPlain = 0
        }
        squared = squared + x
        if prevPlain+x*x > squared {
            squared = prevPlain + x*x
        }
        if plain+x > x {
            plain = plain + x
        } else {
            plain = x
        }
        if squared > ans {
            ans = squared
        }
    }

    return ans
}
```

```kotlin
class Solution {
    fun maxSumAfterOperation(nums: IntArray): Int {
        var plain = nums[0]
        var squared = nums[0] * nums[0]
        var ans = squared

        for (i in 1 until nums.size) {
            val x = nums[i]
            squared = maxOf(squared + x, maxOf(0, plain) + x * x)
            plain = maxOf(x, plain + x)
            ans = maxOf(ans, squared)
        }

        return ans
    }
}
```

```swift
class Solution {
    func maxSumAfterOperation(_ nums: [Int]) -> Int {
        var plain = nums[0]
        var squared = nums[0] * nums[0]
        var ans = squared

        for i in 1..<nums.count {
            let x = nums[i]
            squared = max(squared + x, max(0, plain) + x * x)
            plain = max(x, plain + x)
            ans = max(ans, squared)
        }

        return ans
    }
}
```

```rust
impl Solution {
    pub fn max_sum_after_operation(nums: Vec<i32>) -> i32 {
        let mut plain = nums[0];
        let mut squared = nums[0] * nums[0];
        let mut ans = squared;

        for &x in &nums[1..] {
            squared = (squared + x).max(plain.max(0) + x * x);
            plain = x.max(plain + x);
            ans = ans.max(squared);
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
    maxSumAfterOperation(nums: number[]): number {
        let plain = nums[0];
        let squared = nums[0] * nums[0];
        let ans = squared;

        for (let i = 1; i < nums.length; i++) {
            const x = nums[i];
            squared = Math.max(squared + x, Math.max(0, plain) + x * x);
            plain = Math.max(x, plain + x);
            ans = Math.max(ans, squared);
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

### Updating `plain` Before `squared` in Space-Optimized DP

In the $O(1)$ space transition, `squared` must combine the current `x * x` with the **previous** index's `plain` value. If you update `plain` first, `squared` will include `x` twice (`x + x * x`) instead of replacing `x` with `x * x`.

### Squaring Only the Element with Largest Absolute Value

Greedily squaring the element with maximum `|nums[i]|` does not always work. A slightly smaller element embedded inside a large positive subarray can yield a larger total sum than a slightly larger negative element isolated between large negative numbers.
