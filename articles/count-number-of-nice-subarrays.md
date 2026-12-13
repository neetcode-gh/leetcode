## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Prefix Sums** - Converting subarray count queries into prefix difference lookups
- **Sliding Window (At Most K)** - Computing subarrays with exactly `k` occurrences via `atMost(k) - atMost(k - 1)`
- **Two / Three Pointers** - Tracking leading even elements before the first odd element in a valid window

---

## 1. Prefix Sum + Frequency Array

### Intuition

Whether an element is odd or even is all that matters—we can view each element as `nums[i] % 2` (`1` for odd, `0` for even). A subarray `nums[l..r]` contains exactly `k` odd numbers if and only if `prefixOdd[r + 1] - prefixOdd[l] == k`, or equivalently `prefixOdd[l] == prefixOdd[r + 1] - k`.

Because the running odd count `odd` never exceeds `n`, we can store the frequency of each prefix odd count in a flat array `prefixCount` of size `n + 1` instead of a hash map. As we scan `nums`, whenever `odd >= k`, every earlier prefix with `odd - k` odd numbers forms a valid subarray ending at the current index.

### Algorithm

1. Let `n` be the length of `nums`. Initialize an integer array `prefixCount` of size `n + 1` with `prefixCount[0] = 1` (representing the empty prefix).
2. Initialize `odd = 0` and `res = 0`.
3. For each `num` in `nums`:
   - Add `num % 2` to `odd`.
   - If `odd >= k`, add `prefixCount[odd - k]` to `res`.
   - Increment `prefixCount[odd]`.
4. Return `res`.

::tabs-start

```python
class Solution:
    def numberOfSubarrays(self, nums: List[int], k: int) -> int:
        prefix_count = [0] * (len(nums) + 1)
        prefix_count[0] = 1
        odd = 0
        res = 0

        for num in nums:
            odd += num % 2
            if odd >= k:
                res += prefix_count[odd - k]
            prefix_count[odd] += 1

        return res
```

```java
public class Solution {
    public int numberOfSubarrays(int[] nums, int k) {
        int[] prefixCount = new int[nums.length + 1];
        prefixCount[0] = 1;
        int odd = 0, res = 0;

        for (int num : nums) {
            odd += num % 2;
            if (odd >= k) {
                res += prefixCount[odd - k];
            }
            prefixCount[odd]++;
        }

        return res;
    }
}
```

```cpp
class Solution {
public:
    int numberOfSubarrays(vector<int>& nums, int k) {
        vector<int> prefixCount(nums.size() + 1, 0);
        prefixCount[0] = 1;
        int odd = 0, res = 0;

        for (int num : nums) {
            odd += num % 2;
            if (odd >= k) {
                res += prefixCount[odd - k];
            }
            prefixCount[odd]++;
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
    numberOfSubarrays(nums, k) {
        const prefixCount = new Array(nums.length + 1).fill(0);
        prefixCount[0] = 1;
        let odd = 0;
        let res = 0;

        for (const num of nums) {
            odd += num % 2;
            if (odd >= k) {
                res += prefixCount[odd - k];
            }
            prefixCount[odd]++;
        }

        return res;
    }
}
```

```csharp
public class Solution {
    public int NumberOfSubarrays(int[] nums, int k) {
        int[] prefixCount = new int[nums.Length + 1];
        prefixCount[0] = 1;
        int odd = 0, res = 0;

        foreach (int num in nums) {
            odd += num % 2;
            if (odd >= k) {
                res += prefixCount[odd - k];
            }
            prefixCount[odd]++;
        }

        return res;
    }
}
```

```go
func numberOfSubarrays(nums []int, k int) int {
    prefixCount := make([]int, len(nums)+1)
    prefixCount[0] = 1
    odd, res := 0, 0

    for _, num := range nums {
        odd += num % 2
        if odd >= k {
            res += prefixCount[odd-k]
        }
        prefixCount[odd]++
    }

    return res
}
```

```kotlin
class Solution {
    fun numberOfSubarrays(nums: IntArray, k: Int): Int {
        val prefixCount = IntArray(nums.size + 1)
        prefixCount[0] = 1
        var odd = 0
        var res = 0

        for (num in nums) {
            odd += num % 2
            if (odd >= k) {
                res += prefixCount[odd - k]
            }
            prefixCount[odd]++
        }

        return res
    }
}
```

```swift
class Solution {
    func numberOfSubarrays(_ nums: [Int], _ k: Int) -> Int {
        var prefixCount = Array(repeating: 0, count: nums.count + 1)
        prefixCount[0] = 1
        var odd = 0
        var res = 0

        for num in nums {
            odd += num % 2
            if odd >= k {
                res += prefixCount[odd - k]
            }
            prefixCount[odd] += 1
        }

        return res
    }
}
```

```rust
impl Solution {
    pub fn number_of_subarrays(nums: Vec<i32>, k: i32) -> i32 {
        let k = k as usize;
        let mut prefix_count = vec![0; nums.len() + 1];
        prefix_count[0] = 1;
        let mut odd = 0;
        let mut res = 0;

        for num in nums {
            odd += (num % 2) as usize;
            if odd >= k {
                res += prefix_count[odd - k];
            }
            prefix_count[odd] += 1;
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
    numberOfSubarrays(nums: number[], k: number): number {
        const prefixCount: number[] = new Array(nums.length + 1).fill(0);
        prefixCount[0] = 1;
        let odd = 0;
        let res = 0;

        for (const num of nums) {
            odd += num % 2;
            if (odd >= k) {
                res += prefixCount[odd - k];
            }
            prefixCount[odd]++;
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

## 2. Sliding Window (At Most K)

### Intuition

A standard sliding window cannot directly count subarrays with *exact* count `k` without extra bookkeeping because shrinking the left pointer skips valid subarrays when even numbers sit at the front. However, counting subarrays with *at most* `k` odd numbers is monotonic: if `[l, r]` has at most `k` odd numbers, every suffix `[l, r], [l + 1, r], ..., [r, r]` also has at most `k` odd numbers—contributing `r - l + 1` subarrays ending at `r`.

The number of subarrays with *exactly* `k` odd numbers is then simply `atMost(k) - atMost(k - 1)`, reducing space usage to $O(1)$.

### Algorithm

1. Define a helper `atMost(goal)` that counts subarrays with at most `goal` odd numbers:
   - If `goal < 0`, return `0`.
   - Initialize `l = 0`, `odd = 0`, and `res = 0`.
   - For `r` from `0` to `n - 1`:
     - Add `nums[r] % 2` to `odd`.
     - While `odd > goal`, subtract `nums[l] % 2` from `odd` and increment `l`.
     - Add `r - l + 1` to `res`.
   - Return `res`.
2. Return `atMost(k) - atMost(k - 1)`.

::tabs-start

```python
class Solution:
    def numberOfSubarrays(self, nums: List[int], k: int) -> int:
        def at_most(goal: int) -> int:
            if goal < 0:
                return 0
            l = 0
            odd = 0
            res = 0
            for r, num in enumerate(nums):
                odd += num % 2
                while odd > goal:
                    odd -= nums[l] % 2
                    l += 1
                res += r - l + 1
            return res

        return at_most(k) - at_most(k - 1)
```

```java
public class Solution {
    public int numberOfSubarrays(int[] nums, int k) {
        return atMost(nums, k) - atMost(nums, k - 1);
    }

    private int atMost(int[] nums, int goal) {
        if (goal < 0) {
            return 0;
        }
        int l = 0, odd = 0, res = 0;
        for (int r = 0; r < nums.length; r++) {
            odd += nums[r] % 2;
            while (odd > goal) {
                odd -= nums[l] % 2;
                l++;
            }
            res += r - l + 1;
        }
        return res;
    }
}
```

```cpp
class Solution {
public:
    int numberOfSubarrays(vector<int>& nums, int k) {
        return atMost(nums, k) - atMost(nums, k - 1);
    }

private:
    int atMost(const vector<int>& nums, int goal) {
        if (goal < 0) {
            return 0;
        }
        int l = 0, odd = 0, res = 0;
        for (int r = 0; r < (int)nums.size(); r++) {
            odd += nums[r] % 2;
            while (odd > goal) {
                odd -= nums[l] % 2;
                l++;
            }
            res += r - l + 1;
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
    numberOfSubarrays(nums, k) {
        const atMost = (goal) => {
            if (goal < 0) {
                return 0;
            }
            let l = 0;
            let odd = 0;
            let res = 0;
            for (let r = 0; r < nums.length; r++) {
                odd += nums[r] % 2;
                while (odd > goal) {
                    odd -= nums[l] % 2;
                    l++;
                }
                res += r - l + 1;
            }
            return res;
        };

        return atMost(k) - atMost(k - 1);
    }
}
```

```csharp
public class Solution {
    public int NumberOfSubarrays(int[] nums, int k) {
        return AtMost(nums, k) - AtMost(nums, k - 1);
    }

    private int AtMost(int[] nums, int goal) {
        if (goal < 0) {
            return 0;
        }
        int l = 0, odd = 0, res = 0;
        for (int r = 0; r < nums.Length; r++) {
            odd += nums[r] % 2;
            while (odd > goal) {
                odd -= nums[l] % 2;
                l++;
            }
            res += r - l + 1;
        }
        return res;
    }
}
```

```go
func numberOfSubarrays(nums []int, k int) int {
    atMost := func(goal int) int {
        if goal < 0 {
            return 0
        }
        l, odd, res := 0, 0, 0
        for r, num := range nums {
            odd += num % 2
            for odd > goal {
                odd -= nums[l] % 2
                l++
            }
            res += r - l + 1
        }
        return res
    }

    return atMost(k) - atMost(k-1)
}
```

```kotlin
class Solution {
    fun numberOfSubarrays(nums: IntArray, k: Int): Int {
        return atMost(nums, k) - atMost(nums, k - 1)
    }

    private fun atMost(nums: IntArray, goal: Int): Int {
        if (goal < 0) {
            return 0
        }
        var l = 0
        var odd = 0
        var res = 0
        for (r in nums.indices) {
            odd += nums[r] % 2
            while (odd > goal) {
                odd -= nums[l] % 2
                l++
            }
            res += r - l + 1
        }
        return res
    }
}
```

```swift
class Solution {
    func numberOfSubarrays(_ nums: [Int], _ k: Int) -> Int {
        func atMost(_ goal: Int) -> Int {
            if goal < 0 {
                return 0
            }
            var l = 0
            var odd = 0
            var res = 0
            for r in 0..<nums.count {
                odd += nums[r] % 2
                while odd > goal {
                    odd -= nums[l] % 2
                    l += 1
                }
                res += r - l + 1
            }
            return res
        }

        return atMost(k) - atMost(k - 1)
    }
}
```

```rust
impl Solution {
    pub fn number_of_subarrays(nums: Vec<i32>, k: i32) -> i32 {
        fn at_most(nums: &[i32], goal: i32) -> i32 {
            if goal < 0 {
                return 0;
            }
            let mut l = 0;
            let mut odd = 0;
            let mut res = 0;
            for r in 0..nums.len() {
                odd += nums[r] % 2;
                while odd > goal {
                    odd -= nums[l] % 2;
                    l += 1;
                }
                res += (r - l + 1) as i32;
            }
            res
        }

        at_most(&nums, k) - at_most(&nums, k - 1)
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
    numberOfSubarrays(nums: number[], k: number): number {
        const atMost = (goal: number): number => {
            if (goal < 0) {
                return 0;
            }
            let l = 0;
            let odd = 0;
            let res = 0;
            for (let r = 0; r < nums.length; r++) {
                odd += nums[r] % 2;
                while (odd > goal) {
                    odd -= nums[l] % 2;
                    l++;
                }
                res += r - l + 1;
            }
            return res;
        };

        return atMost(k) - atMost(k - 1);
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n)$
- Space complexity: $O(1)$

> Where $n$ is the length of `nums`. The array is scanned twice in linear time.

---

## 3. Sliding Window (Three Pointers)

### Intuition

We can eliminate the second pass by maintaining three pointers in a single traversal: `l` marks the leftmost valid start of a window ending at `r` with `k` odd numbers, and `m` marks the index of the *first* odd number inside `[l, r]`. Every index between `l` and `m` (inclusive) is a valid starting point for a nice subarray ending at `r`, giving `m - l + 1` valid subarrays at each step where `odd == k`.

Whenever `odd` exceeds `k`, we advance `l` until the oldest odd number is dropped (bringing `odd` back to `k`) and reset `m = l`. Since `l` moves strictly past the previous `m`, all three pointers `l`, `m`, and `r` only move forward, guaranteeing linear time and constant space in one pass.

### Algorithm

1. Initialize `l = 0`, `m = 0`, `odd = 0`, and `res = 0`.
2. Iterate `r` from `0` to `n - 1`:
   - Add `nums[r] % 2` to `odd`.
   - While `odd > k`:
     - Subtract `nums[l] % 2` from `odd`.
     - Increment `l` and set `m = l`.
   - If `odd == k`:
     - While `nums[m] % 2 == 0`, increment `m`.
     - Add `m - l + 1` to `res`.
3. Return `res`.

::tabs-start

```python
class Solution:
    def numberOfSubarrays(self, nums: List[int], k: int) -> int:
        l = 0
        m = 0
        odd = 0
        res = 0

        for r, num in enumerate(nums):
            odd += num % 2
            while odd > k:
                odd -= nums[l] % 2
                l += 1
                m = l
            if odd == k:
                while nums[m] % 2 == 0:
                    m += 1
                res += m - l + 1

        return res
```

```java
public class Solution {
    public int numberOfSubarrays(int[] nums, int k) {
        int l = 0, m = 0, odd = 0, res = 0;

        for (int r = 0; r < nums.length; r++) {
            odd += nums[r] % 2;
            while (odd > k) {
                odd -= nums[l] % 2;
                l++;
                m = l;
            }
            if (odd == k) {
                while (nums[m] % 2 == 0) {
                    m++;
                }
                res += m - l + 1;
            }
        }

        return res;
    }
}
```

```cpp
class Solution {
public:
    int numberOfSubarrays(vector<int>& nums, int k) {
        int l = 0, m = 0, odd = 0, res = 0;

        for (int r = 0; r < (int)nums.size(); r++) {
            odd += nums[r] % 2;
            while (odd > k) {
                odd -= nums[l] % 2;
                l++;
                m = l;
            }
            if (odd == k) {
                while (nums[m] % 2 == 0) {
                    m++;
                }
                res += m - l + 1;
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
    numberOfSubarrays(nums, k) {
        let l = 0;
        let m = 0;
        let odd = 0;
        let res = 0;

        for (let r = 0; r < nums.length; r++) {
            odd += nums[r] % 2;
            while (odd > k) {
                odd -= nums[l] % 2;
                l++;
                m = l;
            }
            if (odd === k) {
                while (nums[m] % 2 === 0) {
                    m++;
                }
                res += m - l + 1;
            }
        }

        return res;
    }
}
```

```csharp
public class Solution {
    public int NumberOfSubarrays(int[] nums, int k) {
        int l = 0, m = 0, odd = 0, res = 0;

        for (int r = 0; r < nums.Length; r++) {
            odd += nums[r] % 2;
            while (odd > k) {
                odd -= nums[l] % 2;
                l++;
                m = l;
            }
            if (odd == k) {
                while (nums[m] % 2 == 0) {
                    m++;
                }
                res += m - l + 1;
            }
        }

        return res;
    }
}
```

```go
func numberOfSubarrays(nums []int, k int) int {
    l, m, odd, res := 0, 0, 0, 0

    for _, num := range nums {
        odd += num % 2
        for odd > k {
            odd -= nums[l] % 2
            l++
            m = l
        }
        if odd == k {
            for nums[m]%2 == 0 {
                m++
            }
            res += m - l + 1
        }
    }

    return res
}
```

```kotlin
class Solution {
    fun numberOfSubarrays(nums: IntArray, k: Int): Int {
        var l = 0
        var m = 0
        var odd = 0
        var res = 0

        for (r in nums.indices) {
            odd += nums[r] % 2
            while (odd > k) {
                odd -= nums[l] % 2
                l++
                m = l
            }
            if (odd == k) {
                while (nums[m] % 2 == 0) {
                    m++
                }
                res += m - l + 1
            }
        }

        return res
    }
}
```

```swift
class Solution {
    func numberOfSubarrays(_ nums: [Int], _ k: Int) -> Int {
        var l = 0
        var m = 0
        var odd = 0
        var res = 0

        for num in nums {
            odd += num % 2
            while odd > k {
                odd -= nums[l] % 2
                l += 1
                m = l
            }
            if odd == k {
                while nums[m] % 2 == 0 {
                    m += 1
                }
                res += m - l + 1
            }
        }

        return res
    }
}
```

```rust
impl Solution {
    pub fn number_of_subarrays(nums: Vec<i32>, k: i32) -> i32 {
        let mut l = 0;
        let mut m = 0;
        let mut odd = 0;
        let mut res = 0;

        for r in 0..nums.len() {
            odd += nums[r] % 2;
            while odd > k {
                odd -= nums[l] % 2;
                l += 1;
                m = l;
            }
            if odd == k {
                while nums[m] % 2 == 0 {
                    m += 1;
                }
                res += (m - l + 1) as i32;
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
     * @return {number}
     */
    numberOfSubarrays(nums: number[], k: number): number {
        let l = 0;
        let m = 0;
        let odd = 0;
        let res = 0;

        for (let r = 0; r < nums.length; r++) {
            odd += nums[r] % 2;
            while (odd > k) {
                odd -= nums[l] % 2;
                l++;
                m = l;
            }
            if (odd === k) {
                while (nums[m] % 2 === 0) {
                    m++;
                }
                res += m - l + 1;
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

> Where $n$ is the length of `nums`. Each of `l`, `m`, and `r` advances across the array at most once.

---

## Common Pitfalls

### Forgetting `prefixCount[0] = 1`

In the prefix sum approach, failing to initialize `prefixCount[0] = 1` misses every nice subarray that starts at index `0`. The empty prefix has `0` odd numbers and must be counted before processing the first element.

### Missing Subarrays Formed by Trailing Even Numbers

In a naive two-pointer sliding window that shrinks `l` immediately when `odd == k`, moving `r` onto a subsequent even number will fail to re-count all valid left endpoints before the first odd number. Using either `atMost(k) - atMost(k - 1)` or the third pointer `m` avoids this trap.
