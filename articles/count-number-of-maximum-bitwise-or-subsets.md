## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Bitwise Manipulation** - Understanding how bitwise OR (`|`) sets bits monotonically and never clears them
- **Backtracking / Subsets** - Generating all subsets via include-or-exclude recursive branching
- **Dynamic Programming** - Counting subsets that reach a target state using a tabulation table

---

## 1. Backtracking

### Intuition

Bitwise OR is monotonic: adding more numbers to a subset can only turn `0` bits into `1` bits and can never clear a bit. Therefore, the maximum possible bitwise OR across all subsets is simply the bitwise OR of the entire array, `maxOr`.

Once we know `maxOr`, we can explore every subset using depth-first search by deciding at each index `i` whether to include or skip `nums[i]`. Because every element in `nums` is at least `1`, `maxOr` is always positive, so the empty subset (which has OR `0`) will never be counted.

### Algorithm

1. Compute `maxOr` by taking the bitwise OR of all elements in `nums`.
2. Define a recursive function `dfs(i, curOr)`:
    - If `i == nums.length`, return `1` if `curOr == maxOr`, otherwise `0`.
    - Return `dfs(i + 1, curOr) + dfs(i + 1, curOr | nums[i])`.
3. Call and return `dfs(0, 0)`.

::tabs-start

```python
class Solution:
    def countMaxOrSubsets(self, nums: List[int]) -> int:
        max_or = 0
        for num in nums:
            max_or |= num

        def dfs(i: int, cur_or: int) -> int:
            if i == len(nums):
                return 1 if cur_or == max_or else 0
            return dfs(i + 1, cur_or) + dfs(i + 1, cur_or | nums[i])

        return dfs(0, 0)
```

```java
public class Solution {
    public int countMaxOrSubsets(int[] nums) {
        int maxOr = 0;
        for (int num : nums) {
            maxOr |= num;
        }
        return dfs(0, 0, maxOr, nums);
    }

    private int dfs(int i, int curOr, int maxOr, int[] nums) {
        if (i == nums.length) {
            return curOr == maxOr ? 1 : 0;
        }
        return dfs(i + 1, curOr, maxOr, nums) +
               dfs(i + 1, curOr | nums[i], maxOr, nums);
    }
}
```

```cpp
class Solution {
public:
    int countMaxOrSubsets(vector<int>& nums) {
        int maxOr = 0;
        for (int num : nums) {
            maxOr |= num;
        }
        return dfs(0, 0, maxOr, nums);
    }

private:
    int dfs(int i, int curOr, int maxOr, const vector<int>& nums) {
        if (i == static_cast<int>(nums.size())) {
            return curOr == maxOr ? 1 : 0;
        }
        return dfs(i + 1, curOr, maxOr, nums) +
               dfs(i + 1, curOr | nums[i], maxOr, nums);
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[]} nums
     * @return {number}
     */
    countMaxOrSubsets(nums) {
        let maxOr = 0;
        for (const num of nums) {
            maxOr |= num;
        }

        const dfs = (i, curOr) => {
            if (i === nums.length) {
                return curOr === maxOr ? 1 : 0;
            }
            return dfs(i + 1, curOr) + dfs(i + 1, curOr | nums[i]);
        };

        return dfs(0, 0);
    }
}
```

```csharp
public class Solution {
    public int CountMaxOrSubsets(int[] nums) {
        int maxOr = 0;
        foreach (int num in nums) {
            maxOr |= num;
        }
        return Dfs(0, 0, maxOr, nums);
    }

    private int Dfs(int i, int curOr, int maxOr, int[] nums) {
        if (i == nums.Length) {
            return curOr == maxOr ? 1 : 0;
        }
        return Dfs(i + 1, curOr, maxOr, nums) +
               Dfs(i + 1, curOr | nums[i], maxOr, nums);
    }
}
```

```go
func countMaxOrSubsets(nums []int) int {
    maxOr := 0
    for _, num := range nums {
        maxOr |= num
    }

    var dfs func(i, curOr int) int
    dfs = func(i, curOr int) int {
        if i == len(nums) {
            if curOr == maxOr {
                return 1
            }
            return 0
        }
        return dfs(i+1, curOr) + dfs(i+1, curOr|nums[i])
    }

    return dfs(0, 0)
}
```

```kotlin
class Solution {
    fun countMaxOrSubsets(nums: IntArray): Int {
        var maxOr = 0
        for (num in nums) {
            maxOr = maxOr or num
        }

        fun dfs(i: Int, curOr: Int): Int {
            if (i == nums.size) {
                return if (curOr == maxOr) 1 else 0
            }
            return dfs(i + 1, curOr) + dfs(i + 1, curOr or nums[i])
        }

        return dfs(0, 0)
    }
}
```

```swift
class Solution {
    func countMaxOrSubsets(_ nums: [Int]) -> Int {
        var maxOr = 0
        for num in nums {
            maxOr |= num
        }

        func dfs(_ i: Int, _ curOr: Int) -> Int {
            if i == nums.count {
                return curOr == maxOr ? 1 : 0
            }
            return dfs(i + 1, curOr) + dfs(i + 1, curOr | nums[i])
        }

        return dfs(0, 0)
    }
}
```

```rust
impl Solution {
    pub fn count_max_or_subsets(nums: Vec<i32>) -> i32 {
        let mut max_or = 0;
        for &num in &nums {
            max_or |= num;
        }
        Self::dfs(0, 0, max_or, &nums)
    }

    fn dfs(i: usize, cur_or: i32, max_or: i32, nums: &[i32]) -> i32 {
        if i == nums.len() {
            return if cur_or == max_or { 1 } else { 0 };
        }
        Self::dfs(i + 1, cur_or, max_or, nums) +
            Self::dfs(i + 1, cur_or | nums[i], max_or, nums)
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[]} nums
     * @return {number}
     */
    countMaxOrSubsets(nums: number[]): number {
        let maxOr = 0;
        for (const num of nums) {
            maxOr |= num;
        }

        const dfs = (i: number, curOr: number): number => {
            if (i === nums.length) {
                return curOr === maxOr ? 1 : 0;
            }
            return dfs(i + 1, curOr) + dfs(i + 1, curOr | nums[i]);
        };

        return dfs(0, 0);
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(2^n)$
- Space complexity: $O(n)$

> Where $n$ is the length of `nums`. The recursion stack reaches depth $n$.

---

## 2. Backtracking with Pruning

### Intuition

We can prune large subtrees of the recursion tree in two ways:

- **Early success**: As soon as `curOr == maxOr`, including or excluding any of the remaining `n - i` elements will keep the bitwise OR equal to `maxOr`. All `2^(n - i)` completions are valid, so we can immediately return `1 << (n - i)`.
- **Early failure**: Precompute `suffixOr[i]`, the bitwise OR of all elements from index `i` to `n - 1`. If `(curOr | suffixOr[i]) != maxOr`, even taking every remaining element cannot produce `maxOr`, so we can immediately return `0`.

### Algorithm

1. Build `suffixOr` of length `n + 1` where `suffixOr[n] = 0` and `suffixOr[i] = nums[i] | suffixOr[i + 1]`. Let `maxOr = suffixOr[0]`.
2. Define `dfs(i, curOr)`:
    - If `curOr == maxOr`, return `1 << (n - i)`.
    - If `i == n` or `(curOr | suffixOr[i]) != maxOr`, return `0`.
    - Return `dfs(i + 1, curOr) + dfs(i + 1, curOr | nums[i])`.
3. Call and return `dfs(0, 0)`.

::tabs-start

```python
class Solution:
    def countMaxOrSubsets(self, nums: List[int]) -> int:
        n = len(nums)
        suffix_or = [0] * (n + 1)
        for i in range(n - 1, -1, -1):
            suffix_or[i] = nums[i] | suffix_or[i + 1]
        max_or = suffix_or[0]

        def dfs(i: int, cur_or: int) -> int:
            if cur_or == max_or:
                return 1 << (n - i)
            if i == n or (cur_or | suffix_or[i]) != max_or:
                return 0
            return dfs(i + 1, cur_or) + dfs(i + 1, cur_or | nums[i])

        return dfs(0, 0)
```

```java
public class Solution {
    public int countMaxOrSubsets(int[] nums) {
        int n = nums.length;
        int[] suffixOr = new int[n + 1];
        for (int i = n - 1; i >= 0; i--) {
            suffixOr[i] = nums[i] | suffixOr[i + 1];
        }
        return dfs(0, 0, suffixOr[0], suffixOr, nums);
    }

    private int dfs(int i, int curOr, int maxOr, int[] suffixOr, int[] nums) {
        if (curOr == maxOr) {
            return 1 << (nums.length - i);
        }
        if (i == nums.length || (curOr | suffixOr[i]) != maxOr) {
            return 0;
        }
        return dfs(i + 1, curOr, maxOr, suffixOr, nums) +
               dfs(i + 1, curOr | nums[i], maxOr, suffixOr, nums);
    }
}
```

```cpp
class Solution {
public:
    int countMaxOrSubsets(vector<int>& nums) {
        int n = nums.size();
        vector<int> suffixOr(n + 1, 0);
        for (int i = n - 1; i >= 0; i--) {
            suffixOr[i] = nums[i] | suffixOr[i + 1];
        }
        return dfs(0, 0, suffixOr[0], suffixOr, nums);
    }

private:
    int dfs(int i, int curOr, int maxOr, const vector<int>& suffixOr, const vector<int>& nums) {
        int n = nums.size();
        if (curOr == maxOr) {
            return 1 << (n - i);
        }
        if (i == n || (curOr | suffixOr[i]) != maxOr) {
            return 0;
        }
        return dfs(i + 1, curOr, maxOr, suffixOr, nums) +
               dfs(i + 1, curOr | nums[i], maxOr, suffixOr, nums);
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[]} nums
     * @return {number}
     */
    countMaxOrSubsets(nums) {
        const n = nums.length;
        const suffixOr = new Array(n + 1).fill(0);
        for (let i = n - 1; i >= 0; i--) {
            suffixOr[i] = nums[i] | suffixOr[i + 1];
        }
        const maxOr = suffixOr[0];

        const dfs = (i, curOr) => {
            if (curOr === maxOr) {
                return 1 << (n - i);
            }
            if (i === n || (curOr | suffixOr[i]) !== maxOr) {
                return 0;
            }
            return dfs(i + 1, curOr) + dfs(i + 1, curOr | nums[i]);
        };

        return dfs(0, 0);
    }
}
```

```csharp
public class Solution {
    public int CountMaxOrSubsets(int[] nums) {
        int n = nums.Length;
        int[] suffixOr = new int[n + 1];
        for (int i = n - 1; i >= 0; i--) {
            suffixOr[i] = nums[i] | suffixOr[i + 1];
        }
        return Dfs(0, 0, suffixOr[0], suffixOr, nums);
    }

    private int Dfs(int i, int curOr, int maxOr, int[] suffixOr, int[] nums) {
        if (curOr == maxOr) {
            return 1 << (nums.Length - i);
        }
        if (i == nums.Length || (curOr | suffixOr[i]) != maxOr) {
            return 0;
        }
        return Dfs(i + 1, curOr, maxOr, suffixOr, nums) +
               Dfs(i + 1, curOr | nums[i], maxOr, suffixOr, nums);
    }
}
```

```go
func countMaxOrSubsets(nums []int) int {
    n := len(nums)
    suffixOr := make([]int, n+1)
    for i := n - 1; i >= 0; i-- {
        suffixOr[i] = nums[i] | suffixOr[i+1]
    }
    maxOr := suffixOr[0]

    var dfs func(i, curOr int) int
    dfs = func(i, curOr int) int {
        if curOr == maxOr {
            return 1 << (n - i)
        }
        if i == n || (curOr|suffixOr[i]) != maxOr {
            return 0
        }
        return dfs(i+1, curOr) + dfs(i+1, curOr|nums[i])
    }

    return dfs(0, 0)
}
```

```kotlin
class Solution {
    fun countMaxOrSubsets(nums: IntArray): Int {
        val n = nums.size
        val suffixOr = IntArray(n + 1)
        for (i in n - 1 downTo 0) {
            suffixOr[i] = nums[i] or suffixOr[i + 1]
        }
        val maxOr = suffixOr[0]

        fun dfs(i: Int, curOr: Int): Int {
            if (curOr == maxOr) {
                return 1 shl (n - i)
            }
            if (i == n || (curOr or suffixOr[i]) != maxOr) {
                return 0
            }
            return dfs(i + 1, curOr) + dfs(i + 1, curOr or nums[i])
        }

        return dfs(0, 0)
    }
}
```

```swift
class Solution {
    func countMaxOrSubsets(_ nums: [Int]) -> Int {
        let n = nums.count
        var suffixOr = [Int](repeating: 0, count: n + 1)
        for i in stride(from: n - 1, through: 0, by: -1) {
            suffixOr[i] = nums[i] | suffixOr[i + 1]
        }
        let maxOr = suffixOr[0]

        func dfs(_ i: Int, _ curOr: Int) -> Int {
            if curOr == maxOr {
                return 1 << (n - i)
            }
            if i == n || (curOr | suffixOr[i]) != maxOr {
                return 0
            }
            return dfs(i + 1, curOr) + dfs(i + 1, curOr | nums[i])
        }

        return dfs(0, 0)
    }
}
```

```rust
impl Solution {
    pub fn count_max_or_subsets(nums: Vec<i32>) -> i32 {
        let n = nums.len();
        let mut suffix_or = vec![0; n + 1];
        for i in (0..n).rev() {
            suffix_or[i] = nums[i] | suffix_or[i + 1];
        }
        Self::dfs(0, 0, suffix_or[0], &suffix_or, &nums)
    }

    fn dfs(i: usize, cur_or: i32, max_or: i32, suffix_or: &[i32], nums: &[i32]) -> i32 {
        if cur_or == max_or {
            return 1 << (nums.len() - i);
        }
        if i == nums.len() || (cur_or | suffix_or[i]) != max_or {
            return 0;
        }
        Self::dfs(i + 1, cur_or, max_or, suffix_or, nums) +
            Self::dfs(i + 1, cur_or | nums[i], max_or, suffix_or, nums)
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[]} nums
     * @return {number}
     */
    countMaxOrSubsets(nums: number[]): number {
        const n = nums.length;
        const suffixOr: number[] = new Array(n + 1).fill(0);
        for (let i = n - 1; i >= 0; i--) {
            suffixOr[i] = nums[i] | suffixOr[i + 1];
        }
        const maxOr = suffixOr[0];

        const dfs = (i: number, curOr: number): number => {
            if (curOr === maxOr) {
                return 1 << (n - i);
            }
            if (i === n || (curOr | suffixOr[i]) !== maxOr) {
                return 0;
            }
            return dfs(i + 1, curOr) + dfs(i + 1, curOr | nums[i]);
        };

        return dfs(0, 0);
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(2^n)$
- Space complexity: $O(n)$

> Where $n$ is the length of `nums`. The worst-case bound remains $O(2^n)$, but early success and suffix-OR pruning cut the explored branches dramatically on typical and adversarial inputs.

---

## 3. Dynamic Programming (Bottom-Up)

### Intuition

Instead of tracking subsets individually, we can count how many subsets achieve each bitwise OR value `v` in an array `dp[v]`. Since `nums[i] <= 100000`, the maximum bitwise OR `maxOr` is bounded by `2^17 - 1 = 131071`, making a flat DP table small and cache-friendly.

For each element `num`, every existing subset with OR value `v` can either skip `num` (keeping OR `v`) or include `num` (producing OR `v | num`). Because `v | num >= v` always holds, iterating `v` downwards from the current maximum OR `curMax` down to `0` lets us update `dp[v | num] += dp[v]` in place without overwriting values we still need to read. Even when `v | num == v`, adding `dp[v]` to itself properly doubles the count to reflect both skipping and taking `num`.

### Algorithm

1. Compute `maxOr` by taking the bitwise OR of all elements in `nums`.
2. Create an array `dp` of size `maxOr + 1` initialized to `0`, and set `dp[0] = 1` for the empty subset.
3. Initialize `curMax = 0`.
4. For each `num` in `nums`:
    - Loop `v` from `curMax` down to `0`:
        - If `dp[v] > 0`, add `dp[v]` to `dp[v | num]`.
    - Update `curMax |= num`.
5. Return `dp[maxOr]`.

::tabs-start

```python
class Solution:
    def countMaxOrSubsets(self, nums: List[int]) -> int:
        max_or = 0
        for num in nums:
            max_or |= num

        dp = [0] * (max_or + 1)
        dp[0] = 1
        cur_max = 0

        for num in nums:
            for v in range(cur_max, -1, -1):
                if dp[v]:
                    dp[v | num] += dp[v]
            cur_max |= num

        return dp[max_or]
```

```java
public class Solution {
    public int countMaxOrSubsets(int[] nums) {
        int maxOr = 0;
        for (int num : nums) {
            maxOr |= num;
        }

        int[] dp = new int[maxOr + 1];
        dp[0] = 1;
        int curMax = 0;

        for (int num : nums) {
            for (int v = curMax; v >= 0; v--) {
                if (dp[v] > 0) {
                    dp[v | num] += dp[v];
                }
            }
            curMax |= num;
        }

        return dp[maxOr];
    }
}
```

```cpp
class Solution {
public:
    int countMaxOrSubsets(vector<int>& nums) {
        int maxOr = 0;
        for (int num : nums) {
            maxOr |= num;
        }

        vector<int> dp(maxOr + 1, 0);
        dp[0] = 1;
        int curMax = 0;

        for (int num : nums) {
            for (int v = curMax; v >= 0; v--) {
                if (dp[v] > 0) {
                    dp[v | num] += dp[v];
                }
            }
            curMax |= num;
        }

        return dp[maxOr];
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[]} nums
     * @return {number}
     */
    countMaxOrSubsets(nums) {
        let maxOr = 0;
        for (const num of nums) {
            maxOr |= num;
        }

        const dp = new Int32Array(maxOr + 1);
        dp[0] = 1;
        let curMax = 0;

        for (const num of nums) {
            for (let v = curMax; v >= 0; v--) {
                if (dp[v] > 0) {
                    dp[v | num] += dp[v];
                }
            }
            curMax |= num;
        }

        return dp[maxOr];
    }
}
```

```csharp
public class Solution {
    public int CountMaxOrSubsets(int[] nums) {
        int maxOr = 0;
        foreach (int num in nums) {
            maxOr |= num;
        }

        int[] dp = new int[maxOr + 1];
        dp[0] = 1;
        int curMax = 0;

        foreach (int num in nums) {
            for (int v = curMax; v >= 0; v--) {
                if (dp[v] > 0) {
                    dp[v | num] += dp[v];
                }
            }
            curMax |= num;
        }

        return dp[maxOr];
    }
}
```

```go
func countMaxOrSubsets(nums []int) int {
    maxOr := 0
    for _, num := range nums {
        maxOr |= num
    }

    dp := make([]int, maxOr+1)
    dp[0] = 1
    curMax := 0

    for _, num := range nums {
        for v := curMax; v >= 0; v-- {
            if dp[v] > 0 {
                dp[v|num] += dp[v]
            }
        }
        curMax |= num
    }

    return dp[maxOr]
}
```

```kotlin
class Solution {
    fun countMaxOrSubsets(nums: IntArray): Int {
        var maxOr = 0
        for (num in nums) {
            maxOr = maxOr or num
        }

        val dp = IntArray(maxOr + 1)
        dp[0] = 1
        var curMax = 0

        for (num in nums) {
            for (v in curMax downTo 0) {
                if (dp[v] > 0) {
                    dp[v or num] += dp[v]
                }
            }
            curMax = curMax or num
        }

        return dp[maxOr]
    }
}
```

```swift
class Solution {
    func countMaxOrSubsets(_ nums: [Int]) -> Int {
        var maxOr = 0
        for num in nums {
            maxOr |= num
        }

        var dp = [Int](repeating: 0, count: maxOr + 1)
        dp[0] = 1
        var curMax = 0

        for num in nums {
            for v in stride(from: curMax, through: 0, by: -1) {
                if dp[v] > 0 {
                    dp[v | num] += dp[v]
                }
            }
            curMax |= num
        }

        return dp[maxOr]
    }
}
```

```rust
impl Solution {
    pub fn count_max_or_subsets(nums: Vec<i32>) -> i32 {
        let mut max_or = 0usize;
        for &num in &nums {
            max_or |= num as usize;
        }

        let mut dp = vec![0; max_or + 1];
        dp[0] = 1;
        let mut cur_max = 0usize;

        for &num in &nums {
            let x = num as usize;
            for v in (0..=cur_max).rev() {
                if dp[v] > 0 {
                    dp[v | x] += dp[v];
                }
            }
            cur_max |= x;
        }

        dp[max_or]
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[]} nums
     * @return {number}
     */
    countMaxOrSubsets(nums: number[]): number {
        let maxOr = 0;
        for (const num of nums) {
            maxOr |= num;
        }

        const dp = new Int32Array(maxOr + 1);
        dp[0] = 1;
        let curMax = 0;

        for (const num of nums) {
            for (let v = curMax; v >= 0; v--) {
                if (dp[v] > 0) {
                    dp[v | num] += dp[v];
                }
            }
            curMax |= num;
        }

        return dp[maxOr];
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n \cdot M)$
- Space complexity: $O(M)$

> Where $n$ is the length of `nums` and $M$ is the maximum bitwise OR of `nums` (at most $2^{17} - 1$).

---

## Common Pitfalls

### Updating the DP Array in Ascending Order

When updating the 1D DP array in place for a number `num`, iterating `v` from `0` up to `curMax` causes elements to be counted more than once in the same step because `v | num >= v`. Always iterate `v` in descending order from `curMax` down to `0` (or write into a copy of the table) so each element is used at most once per subset.

### Deduplicating Equal Values in `nums`

The problem asks for subsets of *indices*, not distinct value multisets. For example, `nums = [4, 4]` has three subsets with maximum OR `4` (`[4]` at index `0`, `[4]` at index `1`, and `[4, 4]`). Sorting and skipping duplicate values will undercount valid subsets.

### Missing Operator Precedence Around Bitwise OR

In languages like C++, Java, JavaScript, and Go, comparison operators (`==`, `!=`) have higher precedence than bitwise OR (`|`). Writing `curOr | suffixOr[i] != maxOr` without parentheses parses as `curOr | (suffixOr[i] != maxOr)` and silently breaks pruning; always parenthesize `(curOr | suffixOr[i]) != maxOr`.
