## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Greedy Algorithms** - Placing replacements as far right as possible to cover future intervals
- **Prefix Sums** - Querying subarray sums in $O(1)$ using cumulative totals
- **64-Bit Integer Arithmetic** - Preventing signed 32-bit overflow when summing large values

---

## 1. Greedy + Prefix Sums

### Intuition

Since `n <= 10^5` and `nums[k] >= -10^9`, the sum of all elements in the entire array is at least $-10^{14}$. Replacing a single element at index `i` with $10^{18}$ guarantees that **every** subarray containing index `i` has a strictly positive sum. Therefore, after modifying index `i`, we can treat `last = i` as a barrier and only check subarrays that start strictly after `last`.

Scanning left to right, the first time we encounter an index `i` that ends a non-positive subarray `nums[j..i]` of length at least `3` (with `last < j <= i - 2`), we must replace at least one element inside `[j, i]`. Greedily replacing `nums[i]` itself resolves the violation and pushes `last` as far right as possible, maximizing the number of future subarrays covered. Using prefix sums `prefix[k] = sum(nums[0..k-1])`, a non-positive subarray ending at `i` exists if and only if `prefix[i + 1] <= max(prefix[j])` for `last + 1 <= j <= i - 2`.

### Algorithm

1. Build a 64-bit prefix sum array `prefix` of length `n + 1`, where `prefix[0] = 0` and `prefix[i + 1] = prefix[i] + nums[i]`.
2. Initialize `last = -1`, `ops = 0`, and `maxPrefix = 0`.
3. For each index `i` from `0` to `n - 1`:
    - If `i - last >= 3`:
        - If `i - last == 3`, set `maxPrefix = prefix[i - 2]`; otherwise update `maxPrefix = max(maxPrefix, prefix[i - 2])`.
        - If `prefix[i + 1] <= maxPrefix`, increment `ops` and set `last = i`.
4. Return `ops`.

::tabs-start

```python
class Solution:
    def makeArrayPositive(self, nums: List[int]) -> int:
        n = len(nums)
        prefix = [0] * (n + 1)
        for i in range(n):
            prefix[i + 1] = prefix[i] + nums[i]

        last = -1
        ops = 0
        max_prefix = 0

        for i in range(n):
            if i - last >= 3:
                if i - last == 3 or prefix[i - 2] > max_prefix:
                    max_prefix = prefix[i - 2]
                if prefix[i + 1] <= max_prefix:
                    ops += 1
                    last = i

        return ops
```

```java
public class Solution {
    public int makeArrayPositive(int[] nums) {
        int n = nums.length;
        long[] prefix = new long[n + 1];
        for (int i = 0; i < n; i++) {
            prefix[i + 1] = prefix[i] + nums[i];
        }

        int last = -1;
        int ops = 0;
        long maxPrefix = 0;

        for (int i = 0; i < n; i++) {
            if (i - last >= 3) {
                if (i - last == 3 || prefix[i - 2] > maxPrefix) {
                    maxPrefix = prefix[i - 2];
                }
                if (prefix[i + 1] <= maxPrefix) {
                    ops++;
                    last = i;
                }
            }
        }
        return ops;
    }
}
```

```cpp
class Solution {
public:
    int makeArrayPositive(vector<int>& nums) {
        int n = nums.size();
        vector<long long> prefix(n + 1, 0);
        for (int i = 0; i < n; i++) {
            prefix[i + 1] = prefix[i] + nums[i];
        }

        int last = -1;
        int ops = 0;
        long long maxPrefix = 0;

        for (int i = 0; i < n; i++) {
            if (i - last >= 3) {
                if (i - last == 3 || prefix[i - 2] > maxPrefix) {
                    maxPrefix = prefix[i - 2];
                }
                if (prefix[i + 1] <= maxPrefix) {
                    ops++;
                    last = i;
                }
            }
        }
        return ops;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[]} nums
     * @return {number}
     */
    makeArrayPositive(nums) {
        const n = nums.length;
        const prefix = new Array(n + 1).fill(0);
        for (let i = 0; i < n; i++) {
            prefix[i + 1] = prefix[i] + nums[i];
        }

        let last = -1;
        let ops = 0;
        let maxPrefix = 0;

        for (let i = 0; i < n; i++) {
            if (i - last >= 3) {
                if (i - last === 3 || prefix[i - 2] > maxPrefix) {
                    maxPrefix = prefix[i - 2];
                }
                if (prefix[i + 1] <= maxPrefix) {
                    ops++;
                    last = i;
                }
            }
        }
        return ops;
    }
}
```

```csharp
public class Solution {
    public int MakeArrayPositive(int[] nums) {
        int n = nums.Length;
        long[] prefix = new long[n + 1];
        for (int i = 0; i < n; i++) {
            prefix[i + 1] = prefix[i] + nums[i];
        }

        int last = -1;
        int ops = 0;
        long maxPrefix = 0;

        for (int i = 0; i < n; i++) {
            if (i - last >= 3) {
                if (i - last == 3 || prefix[i - 2] > maxPrefix) {
                    maxPrefix = prefix[i - 2];
                }
                if (prefix[i + 1] <= maxPrefix) {
                    ops++;
                    last = i;
                }
            }
        }
        return ops;
    }
}
```

```go
func makeArrayPositive(nums []int) int {
    n := len(nums)
    prefix := make([]int64, n+1)
    for i := 0; i < n; i++ {
        prefix[i+1] = prefix[i] + int64(nums[i])
    }

    last := -1
    ops := 0
    var maxPrefix int64

    for i := 0; i < n; i++ {
        if i-last >= 3 {
            if i-last == 3 || prefix[i-2] > maxPrefix {
                maxPrefix = prefix[i-2]
            }
            if prefix[i+1] <= maxPrefix {
                ops++
                last = i
            }
        }
    }
    return ops
}
```

```kotlin
class Solution {
    fun makeArrayPositive(nums: IntArray): Int {
        val n = nums.size
        val prefix = LongArray(n + 1)
        for (i in 0 until n) {
            prefix[i + 1] = prefix[i] + nums[i]
        }

        var last = -1
        var ops = 0
        var maxPrefix = 0L

        for (i in 0 until n) {
            if (i - last >= 3) {
                if (i - last == 3 || prefix[i - 2] > maxPrefix) {
                    maxPrefix = prefix[i - 2]
                }
                if (prefix[i + 1] <= maxPrefix) {
                    ops++
                    last = i
                }
            }
        }
        return ops
    }
}
```

```swift
class Solution {
    func makeArrayPositive(_ nums: [Int]) -> Int {
        let n = nums.count
        var prefix = Array(repeating: 0, count: n + 1)
        for i in 0..<n {
            prefix[i + 1] = prefix[i] + nums[i]
        }

        var last = -1
        var ops = 0
        var maxPrefix = 0

        for i in 0..<n {
            if i - last >= 3 {
                if i - last == 3 || prefix[i - 2] > maxPrefix {
                    maxPrefix = prefix[i - 2]
                }
                if prefix[i + 1] <= maxPrefix {
                    ops += 1
                    last = i
                }
            }
        }
        return ops
    }
}
```

```rust
impl Solution {
    pub fn make_array_positive(nums: Vec<i32>) -> i32 {
        let n = nums.len();
        let mut prefix = vec![0i64; n + 1];
        for i in 0..n {
            prefix[i + 1] = prefix[i] + nums[i] as i64;
        }

        let mut last: i32 = -1;
        let mut ops = 0;
        let mut max_prefix = 0i64;

        for i in 0..n as i32 {
            if i - last >= 3 {
                let start = (i - 2) as usize;
                if i - last == 3 || prefix[start] > max_prefix {
                    max_prefix = prefix[start];
                }
                if prefix[(i + 1) as usize] <= max_prefix {
                    ops += 1;
                    last = i;
                }
            }
        }
        ops
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[]} nums
     * @return {number}
     */
    makeArrayPositive(nums: number[]): number {
        const n = nums.length;
        const prefix: number[] = new Array(n + 1).fill(0);
        for (let i = 0; i < n; i++) {
            prefix[i + 1] = prefix[i] + nums[i];
        }

        let last = -1;
        let ops = 0;
        let maxPrefix = 0;

        for (let i = 0; i < n; i++) {
            if (i - last >= 3) {
                if (i - last === 3 || prefix[i - 2] > maxPrefix) {
                    maxPrefix = prefix[i - 2];
                }
                if (prefix[i + 1] <= maxPrefix) {
                    ops++;
                    last = i;
                }
            }
        }
        return ops;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n)$
- Space complexity: $O(n)$

> Where $n$ is the length of `nums`.

---

## 2. Greedy + Bounded Subarray Check

### Intuition

Notice that any contiguous subarray of length $L \ge 6$ can be split into two disjoint contiguous subarrays of lengths `3` and $L - 3 \ge 3$. By induction, if every subarray of length `3`, `4`, and `5` has a strictly positive sum, then every subarray of length `6` or greater is a sum of positive parts and is automatically strictly positive.

This eliminates the need for a prefix sum array. At each index `i`, we simply walk backward up to `5` elements (stopping at the most recently modified index `last`), accumulate the running sum in a 64-bit integer, and check only subarrays of lengths `3`, `4`, and `5`. As soon as one is non-positive, we greedily replace `nums[i]`, increment `ops`, and update `last = i`.

### Algorithm

1. Initialize `last = -1` and `ops = 0`.
2. For each index `i` from `0` to `n - 1`:
    - Initialize a 64-bit sum `total = 0`.
    - Loop `j` downward from `i` while `j > last` and `j > i - 5`:
        - Add `nums[j]` to `total`.
        - If `i - j + 1 >= 3` and `total <= 0`:
            - Increment `ops`.
            - Set `last = i` and break out of the inner loop.
3. Return `ops`.

::tabs-start

```python
class Solution:
    def makeArrayPositive(self, nums: List[int]) -> int:
        last = -1
        ops = 0

        for i in range(len(nums)):
            total = 0
            for j in range(i, max(last, i - 5), -1):
                total += nums[j]
                if i - j + 1 >= 3 and total <= 0:
                    ops += 1
                    last = i
                    break

        return ops
```

```java
public class Solution {
    public int makeArrayPositive(int[] nums) {
        int last = -1;
        int ops = 0;

        for (int i = 0; i < nums.length; i++) {
            long total = 0;
            for (int j = i; j > last && j > i - 5; j--) {
                total += nums[j];
                if (i - j + 1 >= 3 && total <= 0) {
                    ops++;
                    last = i;
                    break;
                }
            }
        }
        return ops;
    }
}
```

```cpp
class Solution {
public:
    int makeArrayPositive(vector<int>& nums) {
        int last = -1;
        int ops = 0;

        for (int i = 0; i < (int)nums.size(); i++) {
            long long total = 0;
            for (int j = i; j > last && j > i - 5; j--) {
                total += nums[j];
                if (i - j + 1 >= 3 && total <= 0) {
                    ops++;
                    last = i;
                    break;
                }
            }
        }
        return ops;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[]} nums
     * @return {number}
     */
    makeArrayPositive(nums) {
        let last = -1;
        let ops = 0;

        for (let i = 0; i < nums.length; i++) {
            let total = 0;
            for (let j = i; j > last && j > i - 5; j--) {
                total += nums[j];
                if (i - j + 1 >= 3 && total <= 0) {
                    ops++;
                    last = i;
                    break;
                }
            }
        }
        return ops;
    }
}
```

```csharp
public class Solution {
    public int MakeArrayPositive(int[] nums) {
        int last = -1;
        int ops = 0;

        for (int i = 0; i < nums.Length; i++) {
            long total = 0;
            for (int j = i; j > last && j > i - 5; j--) {
                total += nums[j];
                if (i - j + 1 >= 3 && total <= 0) {
                    ops++;
                    last = i;
                    break;
                }
            }
        }
        return ops;
    }
}
```

```go
func makeArrayPositive(nums []int) int {
    last := -1
    ops := 0

    for i := range nums {
        var total int64
        for j := i; j > last && j > i-5; j-- {
            total += int64(nums[j])
            if i-j+1 >= 3 && total <= 0 {
                ops++
                last = i
                break
            }
        }
    }
    return ops
}
```

```kotlin
class Solution {
    fun makeArrayPositive(nums: IntArray): Int {
        var last = -1
        var ops = 0

        for (i in nums.indices) {
            var total = 0L
            var j = i
            while (j > last && j > i - 5) {
                total += nums[j]
                if (i - j + 1 >= 3 && total <= 0) {
                    ops++
                    last = i
                    break
                }
                j--
            }
        }
        return ops
    }
}
```

```swift
class Solution {
    func makeArrayPositive(_ nums: [Int]) -> Int {
        var last = -1
        var ops = 0

        for i in nums.indices {
            var total = 0
            var j = i
            while j > last && j > i - 5 {
                total += nums[j]
                if i - j + 1 >= 3 && total <= 0 {
                    ops += 1
                    last = i
                    break
                }
                j -= 1
            }
        }
        return ops
    }
}
```

```rust
impl Solution {
    pub fn make_array_positive(nums: Vec<i32>) -> i32 {
        let mut last: i32 = -1;
        let mut ops = 0;

        for i in 0..nums.len() as i32 {
            let mut total = 0i64;
            let mut j = i;
            while j > last && j > i - 5 {
                total += nums[j as usize] as i64;
                if i - j + 1 >= 3 && total <= 0 {
                    ops += 1;
                    last = i;
                    break;
                }
                j -= 1;
            }
        }
        ops
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[]} nums
     * @return {number}
     */
    makeArrayPositive(nums: number[]): number {
        let last = -1;
        let ops = 0;

        for (let i = 0; i < nums.length; i++) {
            let total = 0;
            for (let j = i; j > last && j > i - 5; j--) {
                total += nums[j];
                if (i - j + 1 >= 3 && total <= 0) {
                    ops++;
                    last = i;
                    break;
                }
            }
        }
        return ops;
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

### Checking Only Subarrays of Length 3

A subarray of length `4` or `5` can have a non-positive sum even when every shorter qualifying subarray inside it is positive: for example, `[-2, 3, 0, -2]` has length-`3` sums `1` and `1` but a length-`4` sum of `-1`, and `[-3, 2, 2, 2, -3]` has positive sums for all lengths `3` and `4` yet a length-`5` sum of `0`. Checking lengths `3`, `4`, and `5` is necessary and sufficient because any length-`6` or longer subarray splits into two subarrays of length at least `3`.

### 32-Bit Signed Integer Overflow

Each element can be as small as $-10^9$ or as large as $10^9$. Summing even `3` to `5` elements can reach $\pm 5 \times 10^9$ (and full prefix sums can reach $\pm 10^{14}$), which overflows a 32-bit signed integer; always accumulate sums in a 64-bit integer (`long`, `long long`, `int64`, or `i64`).
