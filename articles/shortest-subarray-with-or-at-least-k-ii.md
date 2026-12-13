## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Sliding Window** - Expanding and shrinking a contiguous window `[left, right]` when a monotonic condition holds
- **Bitwise OR Monotonicity** - Knowing that adding elements can only set bits (never clear them), so subarray OR is non-decreasing as a subarray grows
- **Bit Frequency Counting** - Tracking how many elements in a window contribute each bit so we can effectively "undo" a bitwise OR

---

## 1. Sliding Window with Bit Frequency Array

### Intuition

Bitwise OR is monotonic: expanding a subarray can only keep or increase its OR value, while shrinking it can only keep or decrease it. This monotonicity makes the problem a natural fit for a sliding window.

Unlike addition or XOR, however, bitwise OR does not have a direct inverse operation—removing `nums[left]` from the window cannot be done with a single bitwise operator because another element in the window might also have the same bit set. Since every number is at most $10^9 < 2^{30}$, we can maintain an array `counts` of size `30` where `counts[bit]` records how many elements in the current window have `bit` set. A bit is cleared from the window's OR `curOr` only when its count drops to `0`.

### Algorithm

1. If `k == 0`, any single element has OR at least `0`, so return `1`.
2. Initialize an array `counts` of size `30` with zeros, `left = 0`, `curOr = 0`, and `res = n + 1`.
3. Iterate `right` from `0` to `n - 1`:
   - Add `nums[right]` to the window: set `curOr |= nums[right]` and increment `counts[bit]` for every bit set in `nums[right]`.
   - While `left <= right` and `curOr >= k`:
     - Update `res = min(res, right - left + 1)`.
     - Remove `nums[left]` from the window: for every bit set in `nums[left]`, decrement `counts[bit]`, and if `counts[bit]` becomes `0`, clear that bit from `curOr`.
     - Increment `left`.
4. Return `res` if `res <= n`, otherwise return `-1`.

::tabs-start

```python
class Solution:
    def minimumSubarrayLength(self, nums: List[int], k: int) -> int:
        if k == 0:
            return 1
        n = len(nums)
        counts = [0] * 30
        left = 0
        cur_or = 0
        res = n + 1

        for right, num in enumerate(nums):
            cur_or |= num
            for bit in range(30):
                if num & (1 << bit):
                    counts[bit] += 1

            while left <= right and cur_or >= k:
                res = min(res, right - left + 1)
                for bit in range(30):
                    if nums[left] & (1 << bit):
                        counts[bit] -= 1
                        if counts[bit] == 0:
                            cur_or &= ~(1 << bit)
                left += 1

        return res if res <= n else -1
```

```java
public class Solution {
    public int minimumSubarrayLength(int[] nums, int k) {
        if (k == 0) {
            return 1;
        }
        int n = nums.length;
        int[] counts = new int[30];
        int left = 0, curOr = 0, res = n + 1;

        for (int right = 0; right < n; right++) {
            curOr |= nums[right];
            for (int bit = 0; bit < 30; bit++) {
                if ((nums[right] & (1 << bit)) != 0) {
                    counts[bit]++;
                }
            }

            while (left <= right && curOr >= k) {
                res = Math.min(res, right - left + 1);
                for (int bit = 0; bit < 30; bit++) {
                    if ((nums[left] & (1 << bit)) != 0) {
                        counts[bit]--;
                        if (counts[bit] == 0) {
                            curOr &= ~(1 << bit);
                        }
                    }
                }
                left++;
            }
        }

        return res <= n ? res : -1;
    }
}
```

```cpp
class Solution {
public:
    int minimumSubarrayLength(vector<int>& nums, int k) {
        if (k == 0) {
            return 1;
        }
        int n = nums.size();
        int counts[30] = {0};
        int left = 0, curOr = 0, res = n + 1;

        for (int right = 0; right < n; right++) {
            curOr |= nums[right];
            for (int bit = 0; bit < 30; bit++) {
                if (nums[right] & (1 << bit)) {
                    counts[bit]++;
                }
            }

            while (left <= right && curOr >= k) {
                res = min(res, right - left + 1);
                for (int bit = 0; bit < 30; bit++) {
                    if (nums[left] & (1 << bit)) {
                        counts[bit]--;
                        if (counts[bit] == 0) {
                            curOr &= ~(1 << bit);
                        }
                    }
                }
                left++;
            }
        }

        return res <= n ? res : -1;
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
    minimumSubarrayLength(nums, k) {
        if (k === 0) {
            return 1;
        }
        const n = nums.length;
        const counts = new Array(30).fill(0);
        let left = 0;
        let curOr = 0;
        let res = n + 1;

        for (let right = 0; right < n; right++) {
            curOr |= nums[right];
            for (let bit = 0; bit < 30; bit++) {
                if ((nums[right] & (1 << bit)) !== 0) {
                    counts[bit]++;
                }
            }

            while (left <= right && curOr >= k) {
                res = Math.min(res, right - left + 1);
                for (let bit = 0; bit < 30; bit++) {
                    if ((nums[left] & (1 << bit)) !== 0) {
                        counts[bit]--;
                        if (counts[bit] === 0) {
                            curOr &= ~(1 << bit);
                        }
                    }
                }
                left++;
            }
        }

        return res <= n ? res : -1;
    }
}
```

```csharp
public class Solution {
    public int MinimumSubarrayLength(int[] nums, int k) {
        if (k == 0) {
            return 1;
        }
        int n = nums.Length;
        int[] counts = new int[30];
        int left = 0, curOr = 0, res = n + 1;

        for (int right = 0; right < n; right++) {
            curOr |= nums[right];
            for (int bit = 0; bit < 30; bit++) {
                if ((nums[right] & (1 << bit)) != 0) {
                    counts[bit]++;
                }
            }

            while (left <= right && curOr >= k) {
                res = Math.Min(res, right - left + 1);
                for (int bit = 0; bit < 30; bit++) {
                    if ((nums[left] & (1 << bit)) != 0) {
                        counts[bit]--;
                        if (counts[bit] == 0) {
                            curOr &= ~(1 << bit);
                        }
                    }
                }
                left++;
            }
        }

        return res <= n ? res : -1;
    }
}
```

```go
func minimumSubarrayLength(nums []int, k int) int {
    if k == 0 {
        return 1
    }
    n := len(nums)
    counts := make([]int, 30)
    left, curOr, res := 0, 0, n+1

    for right, num := range nums {
        curOr |= num
        for bit := 0; bit < 30; bit++ {
            if num&(1<<bit) != 0 {
                counts[bit]++
            }
        }

        for left <= right && curOr >= k {
            if right-left+1 < res {
                res = right - left + 1
            }
            for bit := 0; bit < 30; bit++ {
                if nums[left]&(1<<bit) != 0 {
                    counts[bit]--
                    if counts[bit] == 0 {
                        curOr &^= 1 << bit
                    }
                }
            }
            left++
        }
    }

    if res <= n {
        return res
    }
    return -1
}
```

```kotlin
class Solution {
    fun minimumSubarrayLength(nums: IntArray, k: Int): Int {
        if (k == 0) return 1
        val n = nums.size
        val counts = IntArray(30)
        var left = 0
        var curOr = 0
        var res = n + 1

        for (right in 0 until n) {
            curOr = curOr or nums[right]
            for (bit in 0 until 30) {
                if ((nums[right] and (1 shl bit)) != 0) {
                    counts[bit]++
                }
            }

            while (left <= right && curOr >= k) {
                res = minOf(res, right - left + 1)
                for (bit in 0 until 30) {
                    if ((nums[left] and (1 shl bit)) != 0) {
                        counts[bit]--
                        if (counts[bit] == 0) {
                            curOr = curOr and (1 shl bit).inv()
                        }
                    }
                }
                left++
            }
        }

        return if (res <= n) res else -1
    }
}
```

```swift
class Solution {
    func minimumSubarrayLength(_ nums: [Int], _ k: Int) -> Int {
        if k == 0 {
            return 1
        }
        let n = nums.count
        var counts = [Int](repeating: 0, count: 30)
        var left = 0
        var curOr = 0
        var res = n + 1

        for right in 0..<n {
            curOr |= nums[right]
            for bit in 0..<30 {
                if (nums[right] & (1 << bit)) != 0 {
                    counts[bit] += 1
                }
            }

            while left <= right && curOr >= k {
                res = min(res, right - left + 1)
                for bit in 0..<30 {
                    if (nums[left] & (1 << bit)) != 0 {
                        counts[bit] -= 1
                        if counts[bit] == 0 {
                            curOr &= ~(1 << bit)
                        }
                    }
                }
                left += 1
            }
        }

        return res <= n ? res : -1
    }
}
```

```rust
impl Solution {
    pub fn minimum_subarray_length(nums: Vec<i32>, k: i32) -> i32 {
        if k == 0 {
            return 1;
        }
        let n = nums.len();
        let mut counts = [0; 30];
        let mut left = 0;
        let mut cur_or = 0;
        let mut res = n + 1;

        for (right, &num) in nums.iter().enumerate() {
            cur_or |= num;
            for bit in 0..30 {
                if num & (1 << bit) != 0 {
                    counts[bit] += 1;
                }
            }

            while left <= right && cur_or >= k {
                res = res.min(right - left + 1);
                for bit in 0..30 {
                    if nums[left] & (1 << bit) != 0 {
                        counts[bit] -= 1;
                        if counts[bit] == 0 {
                            cur_or &= !(1 << bit);
                        }
                    }
                }
                left += 1;
            }
        }

        if res <= n { res as i32 } else { -1 }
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
    minimumSubarrayLength(nums: number[], k: number): number {
        if (k === 0) {
            return 1;
        }
        const n = nums.length;
        const counts: number[] = new Array(30).fill(0);
        let left = 0;
        let curOr = 0;
        let res = n + 1;

        for (let right = 0; right < n; right++) {
            curOr |= nums[right];
            for (let bit = 0; bit < 30; bit++) {
                if ((nums[right] & (1 << bit)) !== 0) {
                    counts[bit]++;
                }
            }

            while (left <= right && curOr >= k) {
                res = Math.min(res, right - left + 1);
                for (let bit = 0; bit < 30; bit++) {
                    if ((nums[left] & (1 << bit)) !== 0) {
                        counts[bit]--;
                        if (counts[bit] === 0) {
                            curOr &= ~(1 << bit);
                        }
                    }
                }
                left++;
            }
        }

        return res <= n ? res : -1;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n \cdot B)$
- Space complexity: $O(B)$

> Where $n$ is the length of `nums` and $B = 30$ is the number of bits needed to represent values up to $10^9$. Since $B$ is a constant, this is $O(n)$ time and $O(1)$ space.

---

## 2. Tracking Distinct Subarray ORs

### Intuition

Fix a right endpoint `right` and consider all subarrays `[left..right]` as `left` moves backward from `right` to `0`. Every time the bitwise OR changes, at least one new bit transitions from `0` to `1`. Since values fit in 30 bits, there can be at most `31` distinct bitwise OR values ending at any given `right`.

If multiple starting indices achieve the same OR value at `right`, we only care about the **largest** starting index because it produces the shortest subarray. We can maintain a tiny list `prev` of `(orVal, maxStartIdx)` pairs from `right - 1` ordered by decreasing `maxStartIdx` (and strictly increasing `orVal`). To transition to `right`, we start with `(nums[right], right)` and OR each entry in `prev` with `nums[right]`, deduplicating identical OR values by keeping the first (largest start index) occurrence.

### Algorithm

1. Initialize an empty list `prev` of `(orVal, startIdx)` pairs and `res = n + 1`.
2. For each index `right` from `0` to `n - 1`:
   - Start a new list `curr` containing `(nums[right], right)`.
   - For each `(val, idx)` in `prev`:
     - Compute `newOr = val | nums[right]`.
     - If `newOr` differs from the last OR value in `curr`, append `(newOr, idx)` to `curr`.
   - For each `(val, idx)` in `curr`:
     - If `val >= k`, update `res = min(res, right - idx + 1)`.
   - Set `prev = curr`.
3. Return `res` if `res <= n`, otherwise return `-1`.

::tabs-start

```python
class Solution:
    def minimumSubarrayLength(self, nums: List[int], k: int) -> int:
        n = len(nums)
        res = n + 1
        prev = []

        for right, num in enumerate(nums):
            curr = [(num, right)]
            for val, idx in prev:
                new_or = val | num
                if new_or != curr[-1][0]:
                    curr.append((new_or, idx))

            for val, idx in curr:
                if val >= k:
                    res = min(res, right - idx + 1)
            prev = curr

        return res if res <= n else -1
```

```java
public class Solution {
    public int minimumSubarrayLength(int[] nums, int k) {
        int n = nums.length;
        int res = n + 1;
        List<int[]> prev = new ArrayList<>();

        for (int right = 0; right < n; right++) {
            List<int[]> curr = new ArrayList<>();
            curr.add(new int[] { nums[right], right });

            for (int[] pair : prev) {
                int newOr = pair[0] | nums[right];
                if (newOr != curr.get(curr.size() - 1)[0]) {
                    curr.add(new int[] { newOr, pair[1] });
                }
            }

            for (int[] pair : curr) {
                if (pair[0] >= k) {
                    res = Math.min(res, right - pair[1] + 1);
                }
            }
            prev = curr;
        }

        return res <= n ? res : -1;
    }
}
```

```cpp
class Solution {
public:
    int minimumSubarrayLength(vector<int>& nums, int k) {
        int n = nums.size();
        int res = n + 1;
        vector<pair<int, int>> prev;

        for (int right = 0; right < n; right++) {
            vector<pair<int, int>> curr;
            curr.push_back({nums[right], right});

            for (auto& [val, idx] : prev) {
                int newOr = val | nums[right];
                if (newOr != curr.back().first) {
                    curr.push_back({newOr, idx});
                }
            }

            for (auto& [val, idx] : curr) {
                if (val >= k) {
                    res = min(res, right - idx + 1);
                }
            }
            prev = move(curr);
        }

        return res <= n ? res : -1;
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
    minimumSubarrayLength(nums, k) {
        const n = nums.length;
        let res = n + 1;
        let prev = [];

        for (let right = 0; right < n; right++) {
            const curr = [[nums[right], right]];
            for (const [val, idx] of prev) {
                const newOr = val | nums[right];
                if (newOr !== curr[curr.length - 1][0]) {
                    curr.push([newOr, idx]);
                }
            }

            for (const [val, idx] of curr) {
                if (val >= k) {
                    res = Math.min(res, right - idx + 1);
                }
            }
            prev = curr;
        }

        return res <= n ? res : -1;
    }
}
```

```csharp
public class Solution {
    public int MinimumSubarrayLength(int[] nums, int k) {
        int n = nums.Length;
        int res = n + 1;
        var prev = new List<int[]>();

        for (int right = 0; right < n; right++) {
            var curr = new List<int[]> { new int[] { nums[right], right } };
            foreach (var pair in prev) {
                int newOr = pair[0] | nums[right];
                if (newOr != curr[curr.Count - 1][0]) {
                    curr.Add(new int[] { newOr, pair[1] });
                }
            }

            foreach (var pair in curr) {
                if (pair[0] >= k) {
                    res = Math.Min(res, right - pair[1] + 1);
                }
            }
            prev = curr;
        }

        return res <= n ? res : -1;
    }
}
```

```go
func minimumSubarrayLength(nums []int, k int) int {
    n := len(nums)
    res := n + 1
    var prev [][2]int

    for right, num := range nums {
        curr := [][2]int{{num, right}}
        for _, p := range prev {
            newOr := p[0] | num
            if newOr != curr[len(curr)-1][0] {
                curr = append(curr, [2]int{newOr, p[1]})
            }
        }

        for _, p := range curr {
            if p[0] >= k && right-p[1]+1 < res {
                res = right - p[1] + 1
            }
        }
        prev = curr
    }

    if res <= n {
        return res
    }
    return -1
}
```

```kotlin
class Solution {
    fun minimumSubarrayLength(nums: IntArray, k: Int): Int {
        val n = nums.size
        var res = n + 1
        var prev = mutableListOf<IntArray>()

        for (right in 0 until n) {
            val curr = mutableListOf(intArrayOf(nums[right], right))
            for (pair in prev) {
                val newOr = pair[0] or nums[right]
                if (newOr != curr.last()[0]) {
                    curr.add(intArrayOf(newOr, pair[1]))
                }
            }

            for (pair in curr) {
                if (pair[0] >= k) {
                    res = minOf(res, right - pair[1] + 1)
                }
            }
            prev = curr
        }

        return if (res <= n) res else -1
    }
}
```

```swift
class Solution {
    func minimumSubarrayLength(_ nums: [Int], _ k: Int) -> Int {
        let n = nums.count
        var res = n + 1
        var prev: [(Int, Int)] = []

        for right in 0..<n {
            var curr: [(Int, Int)] = [(nums[right], right)]
            for (val, idx) in prev {
                let newOr = val | nums[right]
                if newOr != curr[curr.count - 1].0 {
                    curr.append((newOr, idx))
                }
            }

            for (val, idx) in curr {
                if val >= k {
                    res = min(res, right - idx + 1)
                }
            }
            prev = curr
        }

        return res <= n ? res : -1
    }
}
```

```rust
impl Solution {
    pub fn minimum_subarray_length(nums: Vec<i32>, k: i32) -> i32 {
        let n = nums.len();
        let mut res = n + 1;
        let mut prev: Vec<(i32, usize)> = Vec::new();

        for (right, &num) in nums.iter().enumerate() {
            let mut curr = vec![(num, right)];
            for &(val, idx) in &prev {
                let new_or = val | num;
                if new_or != curr.last().unwrap().0 {
                    curr.push((new_or, idx));
                }
            }

            for &(val, idx) in &curr {
                if val >= k {
                    res = res.min(right - idx + 1);
                }
            }
            prev = curr;
        }

        if res <= n { res as i32 } else { -1 }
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
    minimumSubarrayLength(nums: number[], k: number): number {
        const n = nums.length;
        let res = n + 1;
        let prev: [number, number][] = [];

        for (let right = 0; right < n; right++) {
            const curr: [number, number][] = [[nums[right], right]];
            for (const [val, idx] of prev) {
                const newOr = val | nums[right];
                if (newOr !== curr[curr.length - 1][0]) {
                    curr.push([newOr, idx]);
                }
            }

            for (const [val, idx] of curr) {
                if (val >= k) {
                    res = Math.min(res, right - idx + 1);
                }
            }
            prev = curr;
        }

        return res <= n ? res : -1;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n \cdot B)$
- Space complexity: $O(B)$

> Where $n$ is the length of `nums` and $B = 30$ is the bit width of the numbers. Since $B$ is a constant, this is $O(n)$ time and $O(1)$ space.

---

## 3. Two-Stack Sliding Window (Suffix OR)

### Intuition

We can eliminate the factor of $B = 30$ completely by splitting the sliding window `[left..right]` at a pivot index `mid` into two halves:

- A **left half** `[left..mid]` whose suffix ORs are stored in an array `suffix`, so `suffix[left]` equals the OR of `nums[left..mid]`.
- A **right half** `[mid + 1..right]` whose running OR is maintained in a single integer `rightOr`.

The window's total OR is always `(left <= mid ? suffix[left] : 0) | rightOr` in $O(1)$ time. When `left` advances past `mid`, we rebuild `suffix` backward from `right` down to `left`, move `mid = right`, and reset `rightOr = 0`. Every element is added to `rightOr` once, rebuilt into `suffix` at most once, and removed from `left` at most once, giving true amortized $O(n)$ time independent of bit width.

### Algorithm

1. Allocate an array `suffix` of length `n` and initialize `left = 0`, `mid = -1`, `rightOr = 0`, and `res = n + 1`.
2. Iterate `right` from `0` to `n - 1`:
   - Update `rightOr |= nums[right]`.
   - While `left <= right` and `((left <= mid ? suffix[left] : 0) | rightOr) >= k`:
     - Update `res = min(res, right - left + 1)`.
     - Increment `left`.
     - If `left > mid`:
       - If `left <= right`, rebuild `suffix` from `right` down to `left` so `suffix[i] = nums[i] | suffix[i + 1]`.
       - Set `mid = right` and `rightOr = 0`.
3. Return `res` if `res <= n`, otherwise return `-1`.

::tabs-start

```python
class Solution:
    def minimumSubarrayLength(self, nums: List[int], k: int) -> int:
        n = len(nums)
        suffix = [0] * n
        left = 0
        mid = -1
        right_or = 0
        res = n + 1

        for right in range(n):
            right_or |= nums[right]
            while left <= right and ((suffix[left] if left <= mid else 0) | right_or) >= k:
                res = min(res, right - left + 1)
                left += 1
                if left > mid:
                    if left <= right:
                        suffix[right] = nums[right]
                        for i in range(right - 1, left - 1, -1):
                            suffix[i] = nums[i] | suffix[i + 1]
                    mid = right
                    right_or = 0

        return res if res <= n else -1
```

```java
public class Solution {
    public int minimumSubarrayLength(int[] nums, int k) {
        int n = nums.length;
        int[] suffix = new int[n];
        int left = 0, mid = -1, rightOr = 0, res = n + 1;

        for (int right = 0; right < n; right++) {
            rightOr |= nums[right];
            while (left <= right && ((left <= mid ? suffix[left] : 0) | rightOr) >= k) {
                res = Math.min(res, right - left + 1);
                left++;
                if (left > mid) {
                    if (left <= right) {
                        suffix[right] = nums[right];
                        for (int i = right - 1; i >= left; i--) {
                            suffix[i] = nums[i] | suffix[i + 1];
                        }
                    }
                    mid = right;
                    rightOr = 0;
                }
            }
        }

        return res <= n ? res : -1;
    }
}
```

```cpp
class Solution {
public:
    int minimumSubarrayLength(vector<int>& nums, int k) {
        int n = nums.size();
        vector<int> suffix(n, 0);
        int left = 0, mid = -1, rightOr = 0, res = n + 1;

        for (int right = 0; right < n; right++) {
            rightOr |= nums[right];
            while (left <= right && ((left <= mid ? suffix[left] : 0) | rightOr) >= k) {
                res = min(res, right - left + 1);
                left++;
                if (left > mid) {
                    if (left <= right) {
                        suffix[right] = nums[right];
                        for (int i = right - 1; i >= left; i--) {
                            suffix[i] = nums[i] | suffix[i + 1];
                        }
                    }
                    mid = right;
                    rightOr = 0;
                }
            }
        }

        return res <= n ? res : -1;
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
    minimumSubarrayLength(nums, k) {
        const n = nums.length;
        const suffix = new Array(n).fill(0);
        let left = 0;
        let mid = -1;
        let rightOr = 0;
        let res = n + 1;

        for (let right = 0; right < n; right++) {
            rightOr |= nums[right];
            while (left <= right && ((left <= mid ? suffix[left] : 0) | rightOr) >= k) {
                res = Math.min(res, right - left + 1);
                left++;
                if (left > mid) {
                    if (left <= right) {
                        suffix[right] = nums[right];
                        for (let i = right - 1; i >= left; i--) {
                            suffix[i] = nums[i] | suffix[i + 1];
                        }
                    }
                    mid = right;
                    rightOr = 0;
                }
            }
        }

        return res <= n ? res : -1;
    }
}
```

```csharp
public class Solution {
    public int MinimumSubarrayLength(int[] nums, int k) {
        int n = nums.Length;
        int[] suffix = new int[n];
        int left = 0, mid = -1, rightOr = 0, res = n + 1;

        for (int right = 0; right < n; right++) {
            rightOr |= nums[right];
            while (left <= right && ((left <= mid ? suffix[left] : 0) | rightOr) >= k) {
                res = Math.Min(res, right - left + 1);
                left++;
                if (left > mid) {
                    if (left <= right) {
                        suffix[right] = nums[right];
                        for (int i = right - 1; i >= left; i--) {
                            suffix[i] = nums[i] | suffix[i + 1];
                        }
                    }
                    mid = right;
                    rightOr = 0;
                }
            }
        }

        return res <= n ? res : -1;
    }
}
```

```go
func minimumSubarrayLength(nums []int, k int) int {
    n := len(nums)
    suffix := make([]int, n)
    left, mid, rightOr, res := 0, -1, 0, n+1

    for right := 0; right < n; right++ {
        rightOr |= nums[right]
        for left <= right {
            leftOr := 0
            if left <= mid {
                leftOr = suffix[left]
            }
            if (leftOr | rightOr) < k {
                break
            }
            if right-left+1 < res {
                res = right - left + 1
            }
            left++
            if left > mid {
                if left <= right {
                    suffix[right] = nums[right]
                    for i := right - 1; i >= left; i-- {
                        suffix[i] = nums[i] | suffix[i+1]
                    }
                }
                mid = right
                rightOr = 0
            }
        }
    }

    if res <= n {
        return res
    }
    return -1
}
```

```kotlin
class Solution {
    fun minimumSubarrayLength(nums: IntArray, k: Int): Int {
        val n = nums.size
        val suffix = IntArray(n)
        var left = 0
        var mid = -1
        var rightOr = 0
        var res = n + 1

        for (right in 0 until n) {
            rightOr = rightOr or nums[right]
            while (left <= right && ((if (left <= mid) suffix[left] else 0) or rightOr) >= k) {
                res = minOf(res, right - left + 1)
                left++
                if (left > mid) {
                    if (left <= right) {
                        suffix[right] = nums[right]
                        for (i in right - 1 downTo left) {
                            suffix[i] = nums[i] or suffix[i + 1]
                        }
                    }
                    mid = right
                    rightOr = 0
                }
            }
        }

        return if (res <= n) res else -1
    }
}
```

```swift
class Solution {
    func minimumSubarrayLength(_ nums: [Int], _ k: Int) -> Int {
        let n = nums.count
        var suffix = [Int](repeating: 0, count: n)
        var left = 0
        var mid = -1
        var rightOr = 0
        var res = n + 1

        for right in 0..<n {
            rightOr |= nums[right]
            while left <= right && ((left <= mid ? suffix[left] : 0) | rightOr) >= k {
                res = min(res, right - left + 1)
                left += 1
                if left > mid {
                    if left <= right {
                        suffix[right] = nums[right]
                        for i in stride(from: right - 1, through: left, by: -1) {
                            suffix[i] = nums[i] | suffix[i + 1]
                        }
                    }
                    mid = right
                    rightOr = 0
                }
            }
        }

        return res <= n ? res : -1
    }
}
```

```rust
impl Solution {
    pub fn minimum_subarray_length(nums: Vec<i32>, k: i32) -> i32 {
        let n = nums.len();
        let mut suffix = vec![0; n];
        let mut left: usize = 0;
        let mut mid: isize = -1;
        let mut right_or = 0;
        let mut res = n + 1;

        for right in 0..n {
            right_or |= nums[right];
            while left <= right {
                let left_or = if (left as isize) <= mid {
                    suffix[left]
                } else {
                    0
                };
                if (left_or | right_or) < k {
                    break;
                }
                res = res.min(right - left + 1);
                left += 1;
                if (left as isize) > mid {
                    if left <= right {
                        suffix[right] = nums[right];
                        for i in (left..right).rev() {
                            suffix[i] = nums[i] | suffix[i + 1];
                        }
                    }
                    mid = right as isize;
                    right_or = 0;
                }
            }
        }

        if res <= n { res as i32 } else { -1 }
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
    minimumSubarrayLength(nums: number[], k: number): number {
        const n = nums.length;
        const suffix: number[] = new Array(n).fill(0);
        let left = 0;
        let mid = -1;
        let rightOr = 0;
        let res = n + 1;

        for (let right = 0; right < n; right++) {
            rightOr |= nums[right];
            while (left <= right && ((left <= mid ? suffix[left] : 0) | rightOr) >= k) {
                res = Math.min(res, right - left + 1);
                left++;
                if (left > mid) {
                    if (left <= right) {
                        suffix[right] = nums[right];
                        for (let i = right - 1; i >= left; i--) {
                            suffix[i] = nums[i] | suffix[i + 1];
                        }
                    }
                    mid = right;
                    rightOr = 0;
                }
            }
        }

        return res <= n ? res : -1;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n)$
- Space complexity: $O(n)$

> Where $n$ is the length of `nums`.

---

## Common Pitfalls

### Allowing an Empty Window When `k == 0`

When `k == 0`, an empty window has OR equal to `0`, which satisfies `curOr >= k`. Without guarding `left <= right` (or returning `1` immediately when `k == 0`), the inner `while` loop can shrink past `right` and record a length of `0` instead of the required nonempty subarray length `1`.

### Trying to Undo Bitwise OR with XOR or Subtraction

Bitwise OR is not invertible: if two elements in the window both have bit `b` set, XORing out `nums[left]` would wrongly clear bit `b` even though the other element still sets it. You must either track per-bit counts or avoid inverting OR altogether (as in the distinct-OR or two-stack approaches).

### Forgetting to Reset `rightOr` When the Window Empties in the Two-Stack Approach

In the two-stack approach, if `left` advances to `right + 1` (emptying the window) while `left > mid`, forgetting to reset `mid = right` and `rightOr = 0` leaves stale bits from previous elements inside `rightOr`, corrupting subsequent windows.
