## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Binary Search** - Searching over a monotonic range of candidate answers to minimize a maximum value
- **Dynamic Programming (House Robber)** - Computing the maximum count of non-adjacent elements selectable from an array
- **Greedy Algorithms** - Recognizing when locally taking the earliest valid choice is globally optimal

---

## 1. Binary Search + Dynamic Programming

### Intuition

Instead of directly searching for which $k$ non-adjacent houses minimize the maximum robbed amount, flip the question into a feasibility check: given a capability cap `mid`, can we rob at least $k$ non-adjacent houses whose values are all at most `mid`?

This condition is monotonic — if capability `mid` allows robbing at least $k$ houses, any larger capability does too. For a fixed `mid`, finding the maximum number of non-adjacent houses with `nums[i] <= mid` is identical to the classic House Robber problem where each eligible house has value `1` and each ineligible house has value `0`. Using space-optimized dynamic programming with two rolling variables computes this maximum in $O(n)$ time and $O(1)$ space.

### Algorithm

1. Initialize `l = min(nums)`, `r = max(nums)`, and `res = r`.
2. While `l <= r`:
   - Compute `mid = l + (r - l) // 2`.
   - Run space-optimized DP with `prev2 = 0` and `prev1 = 0`:
     - For each `num` in `nums`, if `num <= mid`, set `curr = max(prev1, prev2 + 1)`; otherwise set `curr = prev1`.
     - Shift `prev2 = prev1` and `prev1 = curr`.
   - If `prev1 >= k`, `mid` is feasible: update `res = mid` and search left with `r = mid - 1`.
   - Otherwise, search right with `l = mid + 1`.
3. Return `res`.

::tabs-start

```python
class Solution:
    def minCapability(self, nums: List[int], k: int) -> int:
        l, r = min(nums), max(nums)
        res = r

        while l <= r:
            mid = l + (r - l) // 2
            prev2, prev1 = 0, 0
            for num in nums:
                if num <= mid:
                    curr = max(prev1, prev2 + 1)
                else:
                    curr = prev1
                prev2, prev1 = prev1, curr

            if prev1 >= k:
                res = mid
                r = mid - 1
            else:
                l = mid + 1

        return res
```

```java
class Solution {
    public int minCapability(int[] nums, int k) {
        int l = nums[0], r = nums[0];
        for (int num : nums) {
            l = Math.min(l, num);
            r = Math.max(r, num);
        }

        int res = r;
        while (l <= r) {
            int mid = l + (r - l) / 2;
            int prev2 = 0, prev1 = 0;
            for (int num : nums) {
                int curr = num <= mid ? Math.max(prev1, prev2 + 1) : prev1;
                prev2 = prev1;
                prev1 = curr;
            }

            if (prev1 >= k) {
                res = mid;
                r = mid - 1;
            } else {
                l = mid + 1;
            }
        }

        return res;
    }
}
```

```cpp
class Solution {
public:
    int minCapability(vector<int>& nums, int k) {
        int l = *min_element(nums.begin(), nums.end());
        int r = *max_element(nums.begin(), nums.end());
        int res = r;

        while (l <= r) {
            int mid = l + (r - l) / 2;
            int prev2 = 0, prev1 = 0;
            for (int num : nums) {
                int curr = (num <= mid) ? max(prev1, prev2 + 1) : prev1;
                prev2 = prev1;
                prev1 = curr;
            }

            if (prev1 >= k) {
                res = mid;
                r = mid - 1;
            } else {
                l = mid + 1;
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
    minCapability(nums, k) {
        let l = nums[0],
            r = nums[0];
        for (const num of nums) {
            l = Math.min(l, num);
            r = Math.max(r, num);
        }

        let res = r;
        while (l <= r) {
            const mid = l + Math.floor((r - l) / 2);
            let prev2 = 0,
                prev1 = 0;
            for (const num of nums) {
                const curr = num <= mid ? Math.max(prev1, prev2 + 1) : prev1;
                prev2 = prev1;
                prev1 = curr;
            }

            if (prev1 >= k) {
                res = mid;
                r = mid - 1;
            } else {
                l = mid + 1;
            }
        }

        return res;
    }
}
```

```csharp
public class Solution {
    public int MinCapability(int[] nums, int k) {
        int l = nums[0], r = nums[0];
        foreach (int num in nums) {
            l = Math.Min(l, num);
            r = Math.Max(r, num);
        }

        int res = r;
        while (l <= r) {
            int mid = l + (r - l) / 2;
            int prev2 = 0, prev1 = 0;
            foreach (int num in nums) {
                int curr = num <= mid ? Math.Max(prev1, prev2 + 1) : prev1;
                prev2 = prev1;
                prev1 = curr;
            }

            if (prev1 >= k) {
                res = mid;
                r = mid - 1;
            } else {
                l = mid + 1;
            }
        }

        return res;
    }
}
```

```go
func minCapability(nums []int, k int) int {
    l, r := nums[0], nums[0]
    for _, num := range nums {
        if num < l {
            l = num
        }
        if num > r {
            r = num
        }
    }

    res := r
    for l <= r {
        mid := l + (r-l)/2
        prev2, prev1 := 0, 0
        for _, num := range nums {
            curr := prev1
            if num <= mid && prev2+1 > curr {
                curr = prev2 + 1
            }
            prev2, prev1 = prev1, curr
        }

        if prev1 >= k {
            res = mid
            r = mid - 1
        } else {
            l = mid + 1
        }
    }

    return res
}
```

```kotlin
class Solution {
    fun minCapability(nums: IntArray, k: Int): Int {
        var l = nums[0]
        var r = nums[0]
        for (num in nums) {
            if (num < l) l = num
            if (num > r) r = num
        }

        var res = r
        while (l <= r) {
            val mid = l + (r - l) / 2
            var prev2 = 0
            var prev1 = 0
            for (num in nums) {
                val curr = if (num <= mid) maxOf(prev1, prev2 + 1) else prev1
                prev2 = prev1
                prev1 = curr
            }

            if (prev1 >= k) {
                res = mid
                r = mid - 1
            } else {
                l = mid + 1
            }
        }

        return res
    }
}
```

```swift
class Solution {
    func minCapability(_ nums: [Int], _ k: Int) -> Int {
        var l = nums.min()!
        var r = nums.max()!
        var res = r

        while l <= r {
            let mid = l + (r - l) / 2
            var prev2 = 0
            var prev1 = 0
            for num in nums {
                let curr = num <= mid ? max(prev1, prev2 + 1) : prev1
                prev2 = prev1
                prev1 = curr
            }

            if prev1 >= k {
                res = mid
                r = mid - 1
            } else {
                l = mid + 1
            }
        }

        return res
    }
}
```

```rust
impl Solution {
    pub fn min_capability(nums: Vec<i32>, k: i32) -> i32 {
        let mut l = *nums.iter().min().unwrap();
        let mut r = *nums.iter().max().unwrap();
        let mut res = r;

        while l <= r {
            let mid = l + (r - l) / 2;
            let (mut prev2, mut prev1) = (0, 0);
            for &num in &nums {
                let curr = if num <= mid {
                    prev1.max(prev2 + 1)
                } else {
                    prev1
                };
                prev2 = prev1;
                prev1 = curr;
            }

            if prev1 >= k {
                res = mid;
                r = mid - 1;
            } else {
                l = mid + 1;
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
    minCapability(nums: number[], k: number): number {
        let l = nums[0],
            r = nums[0];
        for (const num of nums) {
            l = Math.min(l, num);
            r = Math.max(r, num);
        }

        let res = r;
        while (l <= r) {
            const mid = l + Math.floor((r - l) / 2);
            let prev2 = 0,
                prev1 = 0;
            for (const num of nums) {
                const curr = num <= mid ? Math.max(prev1, prev2 + 1) : prev1;
                prev2 = prev1;
                prev1 = curr;
            }

            if (prev1 >= k) {
                res = mid;
                r = mid - 1;
            } else {
                l = mid + 1;
            }
        }

        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n \log m)$
- Space complexity: $O(1)$

> Where $n$ is the number of houses (`nums.length`) and $m = \max(\text{nums}) - \min(\text{nums}) + 1$ is the range of house values.

---

## 2. Binary Search + Greedy

### Intuition

Unlike the original House Robber problem where houses have different rewards, here every house with `nums[i] <= mid` contributes the exact same value: `+1` toward the count of robbed houses.

Because all eligible houses are equally valuable, a greedy strategy is always optimal: whenever we encounter an eligible house at index `i`, we should rob it immediately and jump to `i + 2`. Skipping `i` to rob `i + 1` instead could never yield more houses in the remaining suffix because `i + 1` blocks `i + 2` while `i` leaves `i + 2` available. We can also stop scanning as soon as our count reaches `k`.

### Algorithm

1. Initialize `l = min(nums)` and `r = max(nums)`.
2. While `l < r`:
   - Compute `mid = l + (r - l) // 2`.
   - Scan the array with index `i = 0` and `count = 0`:
     - If `nums[i] <= mid`, increment `count`, advance `i += 2`, and break early if `count == k`.
     - Otherwise, advance `i += 1`.
   - If `count >= k`, set `r = mid`; otherwise, set `l = mid + 1`.
3. Return `l`.

::tabs-start

```python
class Solution:
    def minCapability(self, nums: List[int], k: int) -> int:
        l, r = min(nums), max(nums)

        while l < r:
            mid = l + (r - l) // 2
            count = 0
            i = 0
            while i < len(nums):
                if nums[i] <= mid:
                    count += 1
                    if count == k:
                        break
                    i += 2
                else:
                    i += 1

            if count >= k:
                r = mid
            else:
                l = mid + 1

        return l
```

```java
class Solution {
    public int minCapability(int[] nums, int k) {
        int l = nums[0], r = nums[0];
        for (int num : nums) {
            l = Math.min(l, num);
            r = Math.max(r, num);
        }

        while (l < r) {
            int mid = l + (r - l) / 2;
            int count = 0;
            for (int i = 0; i < nums.length; i++) {
                if (nums[i] <= mid) {
                    count++;
                    if (count == k) {
                        break;
                    }
                    i++;
                }
            }

            if (count >= k) {
                r = mid;
            } else {
                l = mid + 1;
            }
        }

        return l;
    }
}
```

```cpp
class Solution {
public:
    int minCapability(vector<int>& nums, int k) {
        int l = *min_element(nums.begin(), nums.end());
        int r = *max_element(nums.begin(), nums.end());

        while (l < r) {
            int mid = l + (r - l) / 2;
            int count = 0;
            for (int i = 0; i < (int)nums.size(); i++) {
                if (nums[i] <= mid) {
                    count++;
                    if (count == k) {
                        break;
                    }
                    i++;
                }
            }

            if (count >= k) {
                r = mid;
            } else {
                l = mid + 1;
            }
        }

        return l;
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
    minCapability(nums, k) {
        let l = nums[0],
            r = nums[0];
        for (const num of nums) {
            l = Math.min(l, num);
            r = Math.max(r, num);
        }

        while (l < r) {
            const mid = l + Math.floor((r - l) / 2);
            let count = 0;
            for (let i = 0; i < nums.length; i++) {
                if (nums[i] <= mid) {
                    count++;
                    if (count == k) {
                        break;
                    }
                    i++;
                }
            }

            if (count >= k) {
                r = mid;
            } else {
                l = mid + 1;
            }
        }

        return l;
    }
}
```

```csharp
public class Solution {
    public int MinCapability(int[] nums, int k) {
        int l = nums[0], r = nums[0];
        foreach (int num in nums) {
            l = Math.Min(l, num);
            r = Math.Max(r, num);
        }

        while (l < r) {
            int mid = l + (r - l) / 2;
            int count = 0;
            for (int i = 0; i < nums.Length; i++) {
                if (nums[i] <= mid) {
                    count++;
                    if (count == k) {
                        break;
                    }
                    i++;
                }
            }

            if (count >= k) {
                r = mid;
            } else {
                l = mid + 1;
            }
        }

        return l;
    }
}
```

```go
func minCapability(nums []int, k int) int {
    l, r := nums[0], nums[0]
    for _, num := range nums {
        if num < l {
            l = num
        }
        if num > r {
            r = num
        }
    }

    for l < r {
        mid := l + (r-l)/2
        count := 0
        for i := 0; i < len(nums); i++ {
            if nums[i] <= mid {
                count++
                if count == k {
                    break
                }
                i++
            }
        }

        if count >= k {
            r = mid
        } else {
            l = mid + 1
        }
    }

    return l
}
```

```kotlin
class Solution {
    fun minCapability(nums: IntArray, k: Int): Int {
        var l = nums[0]
        var r = nums[0]
        for (num in nums) {
            if (num < l) l = num
            if (num > r) r = num
        }

        while (l < r) {
            val mid = l + (r - l) / 2
            var count = 0
            var i = 0
            while (i < nums.size) {
                if (nums[i] <= mid) {
                    count++
                    if (count == k) {
                        break
                    }
                    i += 2
                } else {
                    i++
                }
            }

            if (count >= k) {
                r = mid
            } else {
                l = mid + 1
            }
        }

        return l
    }
}
```

```swift
class Solution {
    func minCapability(_ nums: [Int], _ k: Int) -> Int {
        var l = nums.min()!
        var r = nums.max()!

        while l < r {
            let mid = l + (r - l) / 2
            var count = 0
            var i = 0
            while i < nums.count {
                if nums[i] <= mid {
                    count += 1
                    if count == k {
                        break
                    }
                    i += 2
                } else {
                    i += 1
                }
            }

            if count >= k {
                r = mid
            } else {
                l = mid + 1
            }
        }

        return l
    }
}
```

```rust
impl Solution {
    pub fn min_capability(nums: Vec<i32>, k: i32) -> i32 {
        let mut l = *nums.iter().min().unwrap();
        let mut r = *nums.iter().max().unwrap();

        while l < r {
            let mid = l + (r - l) / 2;
            let mut count = 0;
            let mut i = 0;
            while i < nums.len() {
                if nums[i] <= mid {
                    count += 1;
                    if count == k {
                        break;
                    }
                    i += 2;
                } else {
                    i += 1;
                }
            }

            if count >= k {
                r = mid;
            } else {
                l = mid + 1;
            }
        }

        l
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
    minCapability(nums: number[], k: number): number {
        let l = nums[0],
            r = nums[0];
        for (const num of nums) {
            l = Math.min(l, num);
            r = Math.max(r, num);
        }

        while (l < r) {
            const mid = l + Math.floor((r - l) / 2);
            let count = 0;
            for (let i = 0; i < nums.length; i++) {
                if (nums[i] <= mid) {
                    count++;
                    if (count === k) {
                        break;
                    }
                    i++;
                }
            }

            if (count >= k) {
                r = mid;
            } else {
                l = mid + 1;
            }
        }

        return l;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n \log m)$
- Space complexity: $O(1)$

> Where $n$ is the number of houses (`nums.length`) and $m = \max(\text{nums}) - \min(\text{nums}) + 1$ is the range of house values.

---

## Common Pitfalls

### Confusing Capability with Sum of Robbed Houses

Unlike House Robber I, the objective here is not to minimize or maximize the sum of chosen houses, nor can you solve it with $O(n \cdot k)$ DP within the $n \le 10^5$ time limit. The capability is the maximum value among the chosen houses, which makes binary search over the answer the key reduction.

### Checking Only Values Present vs. Arbitrary Midpoints

A common worry is that binary searching over `[min(nums), max(nums)]` might return a value not present in `nums`. Because the predicate `count(cap) >= k` only changes at values that actually appear in `nums`, the smallest feasible `cap` found by binary search is always guaranteed to be an element of `nums`.

### Midpoint Overflow in 32-Bit Integers

Since `nums[i]` can be as large as $10^9$, computing `(l + r) / 2` stays barely under $2^{31} - 1$, whereas `l + (r - l) / 2` is safe for any 32-bit bounds and avoids signed overflow bugs entirely.
