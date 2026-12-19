## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Greedy Algorithms** - Processing the array from right to left and making the best local choice for each element
- **Ceiling Division** - Computing $\lceil x / y \rceil$ with integer arithmetic
- **Integer Overflow** - Keeping a large operation count in a 64-bit type

---

## 1. Greedy (Increment the Number of Parts)

### Intuition

Splitting an element only makes it smaller, so we should never touch the last element. It sets an upper bound `limit` for everything to its left. We walk from right to left, keeping `limit` as the largest value any piece of the current element may take.

If `nums[i] <= limit`, the element already fits and needs no operation. The new limit becomes `nums[i]`, since a bigger element on the left is better for the elements further left.

Otherwise we must split `nums[i]` into `k` positive pieces, each at most `limit`. Splitting into `k` pieces costs `k - 1` operations, so we want the smallest `k` for which this is possible, which is the smallest `k` with `k * limit >= nums[i]`. We find it by trying `k = 1, 2, 3, ...`.

With `k` fixed, the pieces should be as equal as possible. The smallest piece is then `nums[i] // k`, and it is the new limit for the elements to the left. This is the largest value the smallest piece can take, which leaves the most room on the left.

For example, with `nums = [3,9,3]` the limit starts at `3`. For `9`, the smallest `k` with `3k >= 9` is `3`, which costs `2` operations and gives pieces `3, 3, 3`. The new limit is `3`, and the leading `3` fits, so the total is `2`.

### Algorithm

1. Initialize `ops = 0` and `limit = nums[n - 1]`.
2. For each index `i` from `n - 2` down to `0`:
    - Set `parts = 1`.
    - While `parts * limit < nums[i]`, increment `parts`.
    - Add `parts - 1` to `ops`.
    - Set `limit = nums[i] // parts`.
3. Return `ops`.

::tabs-start

```python
class Solution:
    def minimumReplacement(self, nums: List[int]) -> int:
        ops = 0
        limit = nums[-1]

        for i in range(len(nums) - 2, -1, -1):
            parts = 1
            while parts * limit < nums[i]:
                parts += 1
            ops += parts - 1
            limit = nums[i] // parts

        return ops
```

```java
public class Solution {
    public long minimumReplacement(int[] nums) {
        long ops = 0;
        long limit = nums[nums.length - 1];

        for (int i = nums.length - 2; i >= 0; i--) {
            long parts = 1;
            while (parts * limit < nums[i]) {
                parts++;
            }
            ops += parts - 1;
            limit = nums[i] / parts;
        }

        return ops;
    }
}
```

```cpp
class Solution {
public:
    long long minimumReplacement(vector<int>& nums) {
        long long ops = 0;
        long long limit = nums.back();

        for (int i = (int)nums.size() - 2; i >= 0; i--) {
            long long parts = 1;
            while (parts * limit < nums[i]) {
                parts++;
            }
            ops += parts - 1;
            limit = nums[i] / parts;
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
    minimumReplacement(nums) {
        let ops = 0;
        let limit = nums[nums.length - 1];

        for (let i = nums.length - 2; i >= 0; i--) {
            let parts = 1;
            while (parts * limit < nums[i]) {
                parts++;
            }
            ops += parts - 1;
            limit = Math.floor(nums[i] / parts);
        }

        return ops;
    }
}
```

```csharp
public class Solution {
    public long MinimumReplacement(int[] nums) {
        long ops = 0;
        long limit = nums[nums.Length - 1];

        for (int i = nums.Length - 2; i >= 0; i--) {
            long parts = 1;
            while (parts * limit < nums[i]) {
                parts++;
            }
            ops += parts - 1;
            limit = nums[i] / parts;
        }

        return ops;
    }
}
```

```go
func minimumReplacement(nums []int) int64 {
    var ops int64 = 0
    limit := nums[len(nums)-1]

    for i := len(nums) - 2; i >= 0; i-- {
        parts := 1
        for parts*limit < nums[i] {
            parts++
        }
        ops += int64(parts - 1)
        limit = nums[i] / parts
    }

    return ops
}
```

```kotlin
class Solution {
    fun minimumReplacement(nums: IntArray): Long {
        var ops = 0L
        var limit = nums[nums.size - 1].toLong()

        for (i in nums.size - 2 downTo 0) {
            var parts = 1L
            while (parts * limit < nums[i]) {
                parts++
            }
            ops += parts - 1
            limit = nums[i] / parts
        }

        return ops
    }
}
```

```swift
class Solution {
    func minimumReplacement(_ nums: [Int]) -> Int {
        var ops = 0
        var limit = nums[nums.count - 1]

        var i = nums.count - 2
        while i >= 0 {
            var parts = 1
            while parts * limit < nums[i] {
                parts += 1
            }
            ops += parts - 1
            limit = nums[i] / parts
            i -= 1
        }

        return ops
    }
}
```

```rust
impl Solution {
    pub fn minimum_replacement(nums: Vec<i32>) -> i64 {
        let mut ops: i64 = 0;
        let mut limit = nums[nums.len() - 1] as i64;

        for i in (0..nums.len() - 1).rev() {
            let x = nums[i] as i64;
            let mut parts: i64 = 1;
            while parts * limit < x {
                parts += 1;
            }
            ops += parts - 1;
            limit = x / parts;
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
    minimumReplacement(nums: number[]): number {
        let ops = 0;
        let limit = nums[nums.length - 1];

        for (let i = nums.length - 2; i >= 0; i--) {
            let parts = 1;
            while (parts * limit < nums[i]) {
                parts++;
            }
            ops += parts - 1;
            limit = Math.floor(nums[i] / parts);
        }

        return ops;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n \cdot m)$
- Space complexity: $O(1)$

> Where $n$ is the length of `nums` and $m$ is the maximum value in `nums`.

---

## 2. Greedy (Ceiling Division)

### Intuition

The loop in the previous approach just finds the smallest `parts` with `parts * limit >= nums[i]`. That is exactly $\lceil nums[i] / limit \rceil$, which we can compute directly as `(nums[i] + limit - 1) // limit`. This removes the inner loop, and each element costs $O(1)$.

When `nums[i] <= limit` the formula gives `parts = 1`, which adds no operations and sets `limit = nums[i]`, so the "already fits" case needs no special handling.

### Algorithm

1. Initialize `ops = 0` and `limit = nums[n - 1]`.
2. For each index `i` from `n - 2` down to `0`:
    - Compute `parts = (nums[i] + limit - 1) // limit`.
    - Add `parts - 1` to `ops`.
    - Set `limit = nums[i] // parts`.
3. Return `ops`.

::tabs-start

```python
class Solution:
    def minimumReplacement(self, nums: List[int]) -> int:
        ops = 0
        limit = nums[-1]

        for i in range(len(nums) - 2, -1, -1):
            parts = (nums[i] + limit - 1) // limit
            ops += parts - 1
            limit = nums[i] // parts

        return ops
```

```java
public class Solution {
    public long minimumReplacement(int[] nums) {
        long ops = 0;
        long limit = nums[nums.length - 1];

        for (int i = nums.length - 2; i >= 0; i--) {
            long parts = (nums[i] + limit - 1) / limit;
            ops += parts - 1;
            limit = nums[i] / parts;
        }

        return ops;
    }
}
```

```cpp
class Solution {
public:
    long long minimumReplacement(vector<int>& nums) {
        long long ops = 0;
        long long limit = nums.back();

        for (int i = (int)nums.size() - 2; i >= 0; i--) {
            long long parts = (nums[i] + limit - 1) / limit;
            ops += parts - 1;
            limit = nums[i] / parts;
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
    minimumReplacement(nums) {
        let ops = 0;
        let limit = nums[nums.length - 1];

        for (let i = nums.length - 2; i >= 0; i--) {
            const parts = Math.floor((nums[i] + limit - 1) / limit);
            ops += parts - 1;
            limit = Math.floor(nums[i] / parts);
        }

        return ops;
    }
}
```

```csharp
public class Solution {
    public long MinimumReplacement(int[] nums) {
        long ops = 0;
        long limit = nums[nums.Length - 1];

        for (int i = nums.Length - 2; i >= 0; i--) {
            long parts = (nums[i] + limit - 1) / limit;
            ops += parts - 1;
            limit = nums[i] / parts;
        }

        return ops;
    }
}
```

```go
func minimumReplacement(nums []int) int64 {
    var ops int64 = 0
    limit := nums[len(nums)-1]

    for i := len(nums) - 2; i >= 0; i-- {
        parts := (nums[i] + limit - 1) / limit
        ops += int64(parts - 1)
        limit = nums[i] / parts
    }

    return ops
}
```

```kotlin
class Solution {
    fun minimumReplacement(nums: IntArray): Long {
        var ops = 0L
        var limit = nums[nums.size - 1].toLong()

        for (i in nums.size - 2 downTo 0) {
            val parts = (nums[i] + limit - 1) / limit
            ops += parts - 1
            limit = nums[i] / parts
        }

        return ops
    }
}
```

```swift
class Solution {
    func minimumReplacement(_ nums: [Int]) -> Int {
        var ops = 0
        var limit = nums[nums.count - 1]

        var i = nums.count - 2
        while i >= 0 {
            let parts = (nums[i] + limit - 1) / limit
            ops += parts - 1
            limit = nums[i] / parts
            i -= 1
        }

        return ops
    }
}
```

```rust
impl Solution {
    pub fn minimum_replacement(nums: Vec<i32>) -> i64 {
        let mut ops: i64 = 0;
        let mut limit = nums[nums.len() - 1] as i64;

        for i in (0..nums.len() - 1).rev() {
            let x = nums[i] as i64;
            let parts = (x + limit - 1) / limit;
            ops += parts - 1;
            limit = x / parts;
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
    minimumReplacement(nums: number[]): number {
        let ops = 0;
        let limit = nums[nums.length - 1];

        for (let i = nums.length - 2; i >= 0; i--) {
            const parts = Math.floor((nums[i] + limit - 1) / limit);
            ops += parts - 1;
            limit = Math.floor(nums[i] / parts);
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

### Scanning from Left to Right

Each element's allowed size depends on the elements after it, and the last element never needs to change. Processing from the right fixes the bound `limit` before the current element is split. A left-to-right pass has no such bound and can't decide how to split.

### Splitting Into Unequal Pieces

After choosing the number of parts, make the pieces as equal as possible. The smallest piece is then `nums[i] // parts`, the largest value it can have, which leaves the most room for the elements on the left. For example, `9` into `3` parts under limit `4` should be `3, 3, 3`. Splitting it into `1, 4, 4` instead leaves a limit of `1` for the next element to the left, which can force more splits.

### Overflow in the Loop or the Ceiling Formula

Values go up to `10^9`, so `nums[i] + limit - 1` and `parts * limit` stay below `2 * 10^9` and fit in a 32-bit integer, but the total operation count can reach about `10^14`. Keep the result in a 64-bit variable. The starters return a 64-bit type for this reason.
