## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Subarrays and Nested Loops** - Enumerating contiguous subarrays with two nested loops forms the baseline brute force solution
- **Prefix Sums** - Expressing any subarray sum as the difference between two prefix sums enables constant-time range sum evaluation
- **Hash Maps** - Recording the earliest index of each prefix sum allows $O(1)$ lookups to find the longest valid subarray in a single pass

---

## 1. Brute Force

### Intuition

A contiguous subarray is uniquely determined by its starting index `i` and ending index `j`. We can try every possible starting index and extend the subarray one element at a time while maintaining a running sum `cur`. Whenever `cur` equals `k`, we update our maximum length with `j - i + 1`.

### Algorithm

1. Initialize `res = 0` to track the maximum subarray length found so far.
2. Iterate the starting index `i` from `0` to `n - 1`:
   - Reset the running sum `cur = 0`.
   - Iterate the ending index `j` from `i` to `n - 1`:
     - Add `nums[j]` to `cur`.
     - If `cur == k`, update `res = max(res, j - i + 1)`.
3. Return `res`.

::tabs-start

```python
class Solution:
    def maxSubArrayLen(self, nums: List[int], k: int) -> int:
        n = len(nums)
        res = 0
        for i in range(n):
            cur = 0
            for j in range(i, n):
                cur += nums[j]
                if cur == k:
                    res = max(res, j - i + 1)
        return res
```

```java
public class Solution {
    public int maxSubArrayLen(int[] nums, int k) {
        int n = nums.length;
        int res = 0;
        for (int i = 0; i < n; i++) {
            long cur = 0;
            for (int j = i; j < n; j++) {
                cur += nums[j];
                if (cur == k) {
                    res = Math.max(res, j - i + 1);
                }
            }
        }
        return res;
    }
}
```

```cpp
class Solution {
public:
    int maxSubArrayLen(vector<int>& nums, int k) {
        int n = nums.size();
        int res = 0;
        for (int i = 0; i < n; i++) {
            long long cur = 0;
            for (int j = i; j < n; j++) {
                cur += nums[j];
                if (cur == k) {
                    res = max(res, j - i + 1);
                }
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
     * @return {number}
     */
    maxSubArrayLen(nums, k) {
        const n = nums.length;
        let res = 0;
        for (let i = 0; i < n; i++) {
            let cur = 0;
            for (let j = i; j < n; j++) {
                cur += nums[j];
                if (cur === k) {
                    res = Math.max(res, j - i + 1);
                }
            }
        }
        return res;
    }
}
```

```csharp
public class Solution {
    public int MaxSubArrayLen(int[] nums, int k) {
        int n = nums.Length;
        int res = 0;
        for (int i = 0; i < n; i++) {
            long cur = 0;
            for (int j = i; j < n; j++) {
                cur += nums[j];
                if (cur == k) {
                    res = Math.Max(res, j - i + 1);
                }
            }
        }
        return res;
    }
}
```

```go
func maxSubArrayLen(nums []int, k int) int {
    n := len(nums)
    res := 0
    for i := 0; i < n; i++ {
        cur := 0
        for j := i; j < n; j++ {
            cur += nums[j]
            if cur == k && j-i+1 > res {
                res = j - i + 1
            }
        }
    }
    return res
}
```

```kotlin
class Solution {
    fun maxSubArrayLen(nums: IntArray, k: Int): Int {
        val n = nums.size
        var res = 0
        for (i in 0 until n) {
            var cur = 0L
            for (j in i until n) {
                cur += nums[j]
                if (cur == k.toLong()) {
                    res = maxOf(res, j - i + 1)
                }
            }
        }
        return res
    }
}
```

```swift
class Solution {
    func maxSubArrayLen(_ nums: [Int], _ k: Int) -> Int {
        let n = nums.count
        var res = 0
        for i in 0..<n {
            var cur = 0
            for j in i..<n {
                cur += nums[j]
                if cur == k {
                    res = max(res, j - i + 1)
                }
            }
        }
        return res
    }
}
```

```rust
impl Solution {
    pub fn max_sub_array_len(nums: Vec<i32>, k: i32) -> i32 {
        let n = nums.len();
        let mut res = 0;
        for i in 0..n {
            let mut cur: i64 = 0;
            for j in i..n {
                cur += nums[j] as i64;
                if cur == k as i64 {
                    res = res.max(j - i + 1);
                }
            }
        }
        res as i32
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
    maxSubArrayLen(nums: number[], k: number): number {
        const n = nums.length;
        let res = 0;
        for (let i = 0; i < n; i++) {
            let cur = 0;
            for (let j = i; j < n; j++) {
                cur += nums[j];
                if (cur === k) {
                    res = Math.max(res, j - i + 1);
                }
            }
        }
        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n ^ 2)$
- Space complexity: $O(1)$

> Where $n$ is the length of the array $nums$.

---

## 2. Prefix Sum

### Intuition

Instead of recomputing sums as we extend each subarray, we can precompute a `prefix` array where `prefix[i]` holds the sum of the first `i` elements of `nums`. Then the sum of the subarray from index `i` to `j - 1` is simply `prefix[j] - prefix[i]`, with length `j - i`. Checking all pairs `(i, j)` with `i < j` still takes quadratic time, but it sets up the prefix sum equation needed for the linear-time optimization.

### Algorithm

1. Build a `prefix` array of length `n + 1` with `prefix[0] = 0` and `prefix[i + 1] = prefix[i] + nums[i]` for `0 <= i < n`.
2. Initialize `res = 0`.
3. For each `i` from `0` to `n - 1`:
   - For each `j` from `i + 1` to `n`:
     - If `prefix[j] - prefix[i] == k`, update `res = max(res, j - i)`.
4. Return `res`.

::tabs-start

```python
class Solution:
    def maxSubArrayLen(self, nums: List[int], k: int) -> int:
        n = len(nums)
        prefix = [0] * (n + 1)
        for i in range(n):
            prefix[i + 1] = prefix[i] + nums[i]

        res = 0
        for i in range(n):
            for j in range(i + 1, n + 1):
                if prefix[j] - prefix[i] == k:
                    res = max(res, j - i)
        return res
```

```java
public class Solution {
    public int maxSubArrayLen(int[] nums, int k) {
        int n = nums.length;
        long[] prefix = new long[n + 1];
        for (int i = 0; i < n; i++) {
            prefix[i + 1] = prefix[i] + nums[i];
        }

        int res = 0;
        for (int i = 0; i < n; i++) {
            for (int j = i + 1; j <= n; j++) {
                if (prefix[j] - prefix[i] == k) {
                    res = Math.max(res, j - i);
                }
            }
        }
        return res;
    }
}
```

```cpp
class Solution {
public:
    int maxSubArrayLen(vector<int>& nums, int k) {
        int n = nums.size();
        vector<long long> prefix(n + 1, 0);
        for (int i = 0; i < n; i++) {
            prefix[i + 1] = prefix[i] + nums[i];
        }

        int res = 0;
        for (int i = 0; i < n; i++) {
            for (int j = i + 1; j <= n; j++) {
                if (prefix[j] - prefix[i] == k) {
                    res = max(res, j - i);
                }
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
     * @return {number}
     */
    maxSubArrayLen(nums, k) {
        const n = nums.length;
        const prefix = new Array(n + 1).fill(0);
        for (let i = 0; i < n; i++) {
            prefix[i + 1] = prefix[i] + nums[i];
        }

        let res = 0;
        for (let i = 0; i < n; i++) {
            for (let j = i + 1; j <= n; j++) {
                if (prefix[j] - prefix[i] === k) {
                    res = Math.max(res, j - i);
                }
            }
        }
        return res;
    }
}
```

```csharp
public class Solution {
    public int MaxSubArrayLen(int[] nums, int k) {
        int n = nums.Length;
        long[] prefix = new long[n + 1];
        for (int i = 0; i < n; i++) {
            prefix[i + 1] = prefix[i] + nums[i];
        }

        int res = 0;
        for (int i = 0; i < n; i++) {
            for (int j = i + 1; j <= n; j++) {
                if (prefix[j] - prefix[i] == k) {
                    res = Math.Max(res, j - i);
                }
            }
        }
        return res;
    }
}
```

```go
func maxSubArrayLen(nums []int, k int) int {
    n := len(nums)
    prefix := make([]int, n+1)
    for i := 0; i < n; i++ {
        prefix[i+1] = prefix[i] + nums[i]
    }

    res := 0
    for i := 0; i < n; i++ {
        for j := i + 1; j <= n; j++ {
            if prefix[j]-prefix[i] == k && j-i > res {
                res = j - i
            }
        }
    }
    return res
}
```

```kotlin
class Solution {
    fun maxSubArrayLen(nums: IntArray, k: Int): Int {
        val n = nums.size
        val prefix = LongArray(n + 1)
        for (i in 0 until n) {
            prefix[i + 1] = prefix[i] + nums[i]
        }

        var res = 0
        for (i in 0 until n) {
            for (j in i + 1..n) {
                if (prefix[j] - prefix[i] == k.toLong()) {
                    res = maxOf(res, j - i)
                }
            }
        }
        return res
    }
}
```

```swift
class Solution {
    func maxSubArrayLen(_ nums: [Int], _ k: Int) -> Int {
        let n = nums.count
        var prefix = [Int](repeating: 0, count: n + 1)
        for i in 0..<n {
            prefix[i + 1] = prefix[i] + nums[i]
        }

        var res = 0
        for i in 0..<n {
            for j in (i + 1)...n {
                if prefix[j] - prefix[i] == k {
                    res = max(res, j - i)
                }
            }
        }
        return res
    }
}
```

```rust
impl Solution {
    pub fn max_sub_array_len(nums: Vec<i32>, k: i32) -> i32 {
        let n = nums.len();
        let mut prefix = vec![0i64; n + 1];
        for i in 0..n {
            prefix[i + 1] = prefix[i] + nums[i] as i64;
        }

        let mut res = 0;
        for i in 0..n {
            for j in i + 1..=n {
                if prefix[j] - prefix[i] == k as i64 {
                    res = res.max(j - i);
                }
            }
        }
        res as i32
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
    maxSubArrayLen(nums: number[], k: number): number {
        const n = nums.length;
        const prefix: number[] = new Array(n + 1).fill(0);
        for (let i = 0; i < n; i++) {
            prefix[i + 1] = prefix[i] + nums[i];
        }

        let res = 0;
        for (let i = 0; i < n; i++) {
            for (let j = i + 1; j <= n; j++) {
                if (prefix[j] - prefix[i] === k) {
                    res = Math.max(res, j - i);
                }
            }
        }
        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n ^ 2)$
- Space complexity: $O(n)$

> Where $n$ is the length of the array $nums$.

---

## 3. Prefix Sum + Hash Map

### Intuition

For a subarray ending at index `i` to have sum `k`, we need an earlier index `j` such that $\text{prefix}[i] - \text{prefix}[j] = k$, which rearranges to $\text{prefix}[j] = \text{prefix}[i] - k$. Using a hash map `first` that stores the earliest index where each prefix sum occurs, we can check in $O(1)$ time whether `prefix - k` has been seen before and compute the candidate length `i - first[prefix - k]`. Keeping only the first occurrence of each prefix sum guarantees that `j` is as small as possible, maximizing the subarray length `i - j`.

### Algorithm

1. Initialize a hash map `first` with `{0: -1}` to represent an empty prefix before index `0`, along with `prefix = 0` and `res = 0`.
2. Iterate through `nums` with index `i` and value `num`:
   - Update `prefix += num`.
   - If `prefix - k` exists in `first`, update `res = max(res, i - first[prefix - k])`.
   - If `prefix` is not yet in `first`, record `first[prefix] = i`.
3. Return `res`.

::tabs-start

```python
class Solution:
    def maxSubArrayLen(self, nums: List[int], k: int) -> int:
        first = {0: -1}
        prefix = res = 0
        for i, num in enumerate(nums):
            prefix += num
            if prefix - k in first:
                res = max(res, i - first[prefix - k])
            if prefix not in first:
                first[prefix] = i
        return res
```

```java
public class Solution {
    public int maxSubArrayLen(int[] nums, int k) {
        Map<Long, Integer> first = new HashMap<>();
        first.put(0L, -1);
        long prefix = 0;
        int res = 0;
        for (int i = 0; i < nums.length; i++) {
            prefix += nums[i];
            Integer j = first.get(prefix - k);
            if (j != null) {
                res = Math.max(res, i - j);
            }
            first.putIfAbsent(prefix, i);
        }
        return res;
    }
}
```

```cpp
class Solution {
public:
    int maxSubArrayLen(vector<int>& nums, int k) {
        unordered_map<long long, int> first;
        first[0] = -1;
        long long prefix = 0;
        int res = 0;
        for (int i = 0; i < nums.size(); i++) {
            prefix += nums[i];
            auto it = first.find(prefix - k);
            if (it != first.end()) {
                res = max(res, i - it->second);
            }
            if (!first.count(prefix)) {
                first[prefix] = i;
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
     * @return {number}
     */
    maxSubArrayLen(nums, k) {
        const first = new Map([[0, -1]]);
        let prefix = 0;
        let res = 0;
        for (let i = 0; i < nums.length; i++) {
            prefix += nums[i];
            if (first.has(prefix - k)) {
                res = Math.max(res, i - first.get(prefix - k));
            }
            if (!first.has(prefix)) {
                first.set(prefix, i);
            }
        }
        return res;
    }
}
```

```csharp
public class Solution {
    public int MaxSubArrayLen(int[] nums, int k) {
        Dictionary<long, int> first = new Dictionary<long, int>();
        first[0] = -1;
        long prefix = 0;
        int res = 0;
        for (int i = 0; i < nums.Length; i++) {
            prefix += nums[i];
            if (first.TryGetValue(prefix - k, out int j)) {
                res = Math.Max(res, i - j);
            }
            if (!first.ContainsKey(prefix)) {
                first[prefix] = i;
            }
        }
        return res;
    }
}
```

```go
func maxSubArrayLen(nums []int, k int) int {
    first := map[int]int{0: -1}
    prefix, res := 0, 0
    for i, num := range nums {
        prefix += num
        if j, ok := first[prefix-k]; ok && i-j > res {
            res = i - j
        }
        if _, ok := first[prefix]; !ok {
            first[prefix] = i
        }
    }
    return res
}
```

```kotlin
class Solution {
    fun maxSubArrayLen(nums: IntArray, k: Int): Int {
        val first = HashMap<Long, Int>()
        first[0L] = -1
        var prefix = 0L
        var res = 0
        for (i in nums.indices) {
            prefix += nums[i]
            val j = first[prefix - k]
            if (j != null) {
                res = maxOf(res, i - j)
            }
            if (prefix !in first) {
                first[prefix] = i
            }
        }
        return res
    }
}
```

```swift
class Solution {
    func maxSubArrayLen(_ nums: [Int], _ k: Int) -> Int {
        var first: [Int: Int] = [0: -1]
        var prefix = 0
        var res = 0
        for (i, num) in nums.enumerated() {
            prefix += num
            if let j = first[prefix - k] {
                res = max(res, i - j)
            }
            if first[prefix] == nil {
                first[prefix] = i
            }
        }
        return res
    }
}
```

```rust
use std::collections::HashMap;

impl Solution {
    pub fn max_sub_array_len(nums: Vec<i32>, k: i32) -> i32 {
        let mut first: HashMap<i64, i32> = HashMap::new();
        first.insert(0, -1);
        let mut prefix: i64 = 0;
        let mut res = 0;
        for (i, &num) in nums.iter().enumerate() {
            let i = i as i32;
            prefix += num as i64;
            if let Some(&j) = first.get(&(prefix - k as i64)) {
                res = res.max(i - j);
            }
            first.entry(prefix).or_insert(i);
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
     * @return {number}
     */
    maxSubArrayLen(nums: number[], k: number): number {
        const first = new Map<number, number>([[0, -1]]);
        let prefix = 0;
        let res = 0;
        for (let i = 0; i < nums.length; i++) {
            prefix += nums[i];
            if (first.has(prefix - k)) {
                res = Math.max(res, i - (first.get(prefix - k) as number));
            }
            if (!first.has(prefix)) {
                first.set(prefix, i);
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

> Where $n$ is the length of the array $nums$.

---

## Common Pitfalls

### Overwriting the Earliest Prefix Sum Index

Updating `first[prefix] = i` unconditionally replaces an earlier index with a later one, shortening any future subarray that uses that prefix sum. Because we want the longest subarray, only store `prefix` in the map the first time it appears.

### Forgetting the Base Case `{0: -1}`

Without seeding the hash map with `{0: -1}`, any valid subarray starting at index `0` (where `prefix == k` and thus `prefix - k == 0`) will be missed unless you add a separate check. Initializing `0` at index `-1` handles prefix subarrays seamlessly since `i - (-1) = i + 1`.

### Applying Sliding Window or Using 32-Bit Sums

Because `nums` can contain negative numbers and zeros, expanding or shrinking a window does not change its sum monotonically, so a sliding window approach fails. Additionally, with up to $2 \times 10^5$ elements and values up to $10^4$, the running sum and `prefix - k` can exceed 32-bit signed integer limits in languages like Java, C++, and Rust, so use a 64-bit integer type for prefix sums.
