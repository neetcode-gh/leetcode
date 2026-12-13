## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Bitwise Operations** - Using bitwise AND (`&`), OR (`|`), XOR (`^`), and lowest-set-bit isolation (`x & -x`)
- **Sliding Window** - Expanding and shrinking a contiguous window `[l, r]` to maintain a validity invariant
- **Hash Maps** - Tracking the most recent index where each set bit appeared

---

## 1. Last Seen Bit Position

### Intuition

A subarray is nice if and only if no bit position is set in more than one of its elements. As we scan `nums` from left to right with index `r`, every set bit of `nums[r]` that previously appeared at some index `prev` forces the start of any valid subarray ending at `r` to be at least `prev + 1`.

Using `lsb = x & -x` lets us jump directly from one set bit of `nums[r]` to the next without checking unset bits. By recording the most recent index of each set bit in a hash map `lastSeen` and keeping `l` as the earliest valid start index, we can compute the longest nice subarray ending at every `r`.

### Algorithm

1. Initialize an empty hash map `lastSeen`, left boundary `l = 0`, and `res = 0`.
2. Iterate through each element `num` at index `r` in `nums`:
   - Set `x = num`.
   - While `x > 0`:
     - Extract the lowest set bit `lsb = x & -x`.
     - If `lsb` is in `lastSeen` and `lastSeen[lsb] >= l`, advance `l = lastSeen[lsb] + 1`.
     - Update `lastSeen[lsb] = r`.
     - Clear that bit via `x ^= lsb`.
   - Update `res = max(res, r - l + 1)`.
3. Return `res`.

::tabs-start

```python
class Solution:
    def longestNiceSubarray(self, nums: List[int]) -> int:
        lastSeen = {}
        l = 0
        res = 0

        for r, num in enumerate(nums):
            x = num
            while x > 0:
                lsb = x & -x
                if lsb in lastSeen and lastSeen[lsb] >= l:
                    l = lastSeen[lsb] + 1
                lastSeen[lsb] = r
                x ^= lsb
            res = max(res, r - l + 1)

        return res
```

```java
public class Solution {
    public int longestNiceSubarray(int[] nums) {
        Map<Integer, Integer> lastSeen = new HashMap<>();
        int l = 0;
        int res = 0;

        for (int r = 0; r < nums.length; r++) {
            int x = nums[r];
            while (x > 0) {
                int lsb = x & -x;
                if (lastSeen.containsKey(lsb) && lastSeen.get(lsb) >= l) {
                    l = lastSeen.get(lsb) + 1;
                }
                lastSeen.put(lsb, r);
                x ^= lsb;
            }
            res = Math.max(res, r - l + 1);
        }
        return res;
    }
}
```

```cpp
class Solution {
public:
    int longestNiceSubarray(vector<int>& nums) {
        unordered_map<int, int> lastSeen;
        int l = 0;
        int res = 0;

        for (int r = 0; r < nums.size(); r++) {
            int x = nums[r];
            while (x > 0) {
                int lsb = x & -x;
                if (lastSeen.count(lsb) && lastSeen[lsb] >= l) {
                    l = lastSeen[lsb] + 1;
                }
                lastSeen[lsb] = r;
                x ^= lsb;
            }
            res = max(res, r - l + 1);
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
    longestNiceSubarray(nums) {
        const lastSeen = new Map();
        let l = 0;
        let res = 0;

        for (let r = 0; r < nums.length; r++) {
            let x = nums[r];
            while (x > 0) {
                const lsb = x & -x;
                if (lastSeen.has(lsb) && lastSeen.get(lsb) >= l) {
                    l = lastSeen.get(lsb) + 1;
                }
                lastSeen.set(lsb, r);
                x ^= lsb;
            }
            res = Math.max(res, r - l + 1);
        }
        return res;
    }
}
```

```csharp
public class Solution {
    public int LongestNiceSubarray(int[] nums) {
        var lastSeen = new Dictionary<int, int>();
        int l = 0;
        int res = 0;

        for (int r = 0; r < nums.Length; r++) {
            int x = nums[r];
            while (x > 0) {
                int lsb = x & -x;
                if (lastSeen.TryGetValue(lsb, out int prev) && prev >= l) {
                    l = prev + 1;
                }
                lastSeen[lsb] = r;
                x ^= lsb;
            }
            res = Math.Max(res, r - l + 1);
        }
        return res;
    }
}
```

```go
func longestNiceSubarray(nums []int) int {
    lastSeen := make(map[int]int)
    l, res := 0, 0

    for r, num := range nums {
        x := num
        for x > 0 {
            lsb := x & -x
            if prev, ok := lastSeen[lsb]; ok && prev >= l {
                l = prev + 1
            }
            lastSeen[lsb] = r
            x ^= lsb
        }
        if r-l+1 > res {
            res = r - l + 1
        }
    }
    return res
}
```

```kotlin
class Solution {
    fun longestNiceSubarray(nums: IntArray): Int {
        val lastSeen = HashMap<Int, Int>()
        var l = 0
        var res = 0

        for (r in nums.indices) {
            var x = nums[r]
            while (x > 0) {
                val lsb = x and -x
                val prev = lastSeen[lsb]
                if (prev != null && prev >= l) {
                    l = prev + 1
                }
                lastSeen[lsb] = r
                x = x xor lsb
            }
            res = maxOf(res, r - l + 1)
        }
        return res
    }
}
```

```swift
class Solution {
    func longestNiceSubarray(_ nums: [Int]) -> Int {
        var lastSeen: [Int: Int] = [:]
        var l = 0
        var res = 0

        for (r, num) in nums.enumerated() {
            var x = num
            while x > 0 {
                let lsb = x & -x
                if let prev = lastSeen[lsb], prev >= l {
                    l = prev + 1
                }
                lastSeen[lsb] = r
                x ^= lsb
            }
            res = max(res, r - l + 1)
        }
        return res
    }
}
```

```rust
use std::collections::HashMap;

impl Solution {
    pub fn longest_nice_subarray(nums: Vec<i32>) -> i32 {
        let mut last_seen: HashMap<i32, usize> = HashMap::new();
        let mut l = 0usize;
        let mut res = 0usize;

        for (r, &num) in nums.iter().enumerate() {
            let mut x = num;
            while x > 0 {
                let lsb = x & -x;
                if let Some(&prev) = last_seen.get(&lsb) {
                    if prev >= l {
                        l = prev + 1;
                    }
                }
                last_seen.insert(lsb, r);
                x ^= lsb;
            }
            res = res.max(r - l + 1);
        }
        res as i32
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[]} nums
     * @return {number}
     */
    longestNiceSubarray(nums: number[]): number {
        const lastSeen = new Map<number, number>();
        let l = 0;
        let res = 0;

        for (let r = 0; r < nums.length; r++) {
            let x = nums[r];
            while (x > 0) {
                const lsb = x & -x;
                const prev = lastSeen.get(lsb);
                if (prev !== undefined && prev >= l) {
                    l = prev + 1;
                }
                lastSeen.set(lsb, r);
                x ^= lsb;
            }
            res = Math.max(res, r - l + 1);
        }
        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n \cdot \log M)$
- Space complexity: $O(\log M)$

> Where $n$ is the length of `nums` and $M = \max(\text{nums}) \le 10^9$. Since $\log_2 M < 30$, each element has at most $30$ set bits and `lastSeen` holds at most $30$ entries.

---

## 2. Sliding Window (Bitmask)

### Intuition

Instead of tracking individual bit positions, we can maintain a sliding window `[l, r]` of pairwise bit-disjoint elements along with their combined bitmask `mask`. Because no two elements in `[l, r]` share a `1` bit, each set bit in `mask` belongs to a unique element in the window, which means removing `nums[l]` from the window simply clears its bits with `mask ^= nums[l]`.

When expanding `r` introduces a bit conflict (`(mask & nums[r]) != 0`), we advance `l` and XOR out `nums[l]` until all conflicting bits are cleared, then OR in `nums[r]`. Each element enters and leaves the window at most once, avoiding any per-bit inner loop.

### Algorithm

1. Initialize `mask = 0`, `l = 0`, and `res = 0`.
2. Iterate `r` from `0` to `n - 1`:
   - While `(mask & nums[r]) != 0`:
     - Clear `nums[l]`'s bits from `mask` via `mask ^= nums[l]`.
     - Increment `l`.
   - Add `nums[r]`'s bits to `mask` via `mask |= nums[r]`.
   - Update `res = max(res, r - l + 1)`.
3. Return `res`.

::tabs-start

```python
class Solution:
    def longestNiceSubarray(self, nums: List[int]) -> int:
        mask = 0
        l = 0
        res = 0

        for r, num in enumerate(nums):
            while (mask & num) != 0:
                mask ^= nums[l]
                l += 1
            mask |= num
            res = max(res, r - l + 1)

        return res
```

```java
public class Solution {
    public int longestNiceSubarray(int[] nums) {
        int mask = 0;
        int l = 0;
        int res = 0;

        for (int r = 0; r < nums.length; r++) {
            while ((mask & nums[r]) != 0) {
                mask ^= nums[l];
                l++;
            }
            mask |= nums[r];
            res = Math.max(res, r - l + 1);
        }
        return res;
    }
}
```

```cpp
class Solution {
public:
    int longestNiceSubarray(vector<int>& nums) {
        int mask = 0;
        int l = 0;
        int res = 0;

        for (int r = 0; r < nums.size(); r++) {
            while ((mask & nums[r]) != 0) {
                mask ^= nums[l];
                l++;
            }
            mask |= nums[r];
            res = max(res, r - l + 1);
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
    longestNiceSubarray(nums) {
        let mask = 0;
        let l = 0;
        let res = 0;

        for (let r = 0; r < nums.length; r++) {
            while ((mask & nums[r]) !== 0) {
                mask ^= nums[l];
                l++;
            }
            mask |= nums[r];
            res = Math.max(res, r - l + 1);
        }
        return res;
    }
}
```

```csharp
public class Solution {
    public int LongestNiceSubarray(int[] nums) {
        int mask = 0;
        int l = 0;
        int res = 0;

        for (int r = 0; r < nums.Length; r++) {
            while ((mask & nums[r]) != 0) {
                mask ^= nums[l];
                l++;
            }
            mask |= nums[r];
            res = Math.Max(res, r - l + 1);
        }
        return res;
    }
}
```

```go
func longestNiceSubarray(nums []int) int {
    mask, l, res := 0, 0, 0

    for r, num := range nums {
        for (mask & num) != 0 {
            mask ^= nums[l]
            l++
        }
        mask |= num
        if r-l+1 > res {
            res = r - l + 1
        }
    }
    return res
}
```

```kotlin
class Solution {
    fun longestNiceSubarray(nums: IntArray): Int {
        var mask = 0
        var l = 0
        var res = 0

        for (r in nums.indices) {
            while ((mask and nums[r]) != 0) {
                mask = mask xor nums[l]
                l++
            }
            mask = mask or nums[r]
            res = maxOf(res, r - l + 1)
        }
        return res
    }
}
```

```swift
class Solution {
    func longestNiceSubarray(_ nums: [Int]) -> Int {
        var mask = 0
        var l = 0
        var res = 0

        for (r, num) in nums.enumerated() {
            while (mask & num) != 0 {
                mask ^= nums[l]
                l += 1
            }
            mask |= num
            res = max(res, r - l + 1)
        }
        return res
    }
}
```

```rust
impl Solution {
    pub fn longest_nice_subarray(nums: Vec<i32>) -> i32 {
        let mut mask = 0;
        let mut l = 0;
        let mut res = 0;

        for (r, &num) in nums.iter().enumerate() {
            while (mask & num) != 0 {
                mask ^= nums[l];
                l += 1;
            }
            mask |= num;
            res = res.max(r - l + 1);
        }
        res as i32
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[]} nums
     * @return {number}
     */
    longestNiceSubarray(nums: number[]): number {
        let mask = 0;
        let l = 0;
        let res = 0;

        for (let r = 0; r < nums.length; r++) {
            while ((mask & nums[r]) !== 0) {
                mask ^= nums[l];
                l++;
            }
            mask |= nums[r];
            res = Math.max(res, r - l + 1);
        }
        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n)$
- Space complexity: $O(1)$

> Where $n$ is the length of `nums`. Each element is added to and removed from `mask` at most once.

---

## Common Pitfalls

### Checking Only Adjacent Pairs Instead of All Pairs

Ensuring `nums[i] & nums[i + 1] == 0` is not enough because non-adjacent elements inside the subarray might still share a set bit (for example, `[1, 2, 1]` has `1 & 2 == 0` and `2 & 1 == 0`, yet `1 & 1 == 1`). Maintaining the cumulative bitmask of all elements currently in the window guarantees pairwise disjointness across the entire subarray.

### Operator Precedence With Bitwise `&` and `==` / `!=`

In languages like Java, C++, C#, JavaScript, and TypeScript, comparison operators (`==`, `!=`) have higher precedence than bitwise `&`. Writing `mask & nums[r] != 0` without parentheses parses as `mask & (nums[r] != 0)` and either fails to compile or produces wrong logic—always wrap the bitwise expression as `(mask & nums[r]) != 0`.
