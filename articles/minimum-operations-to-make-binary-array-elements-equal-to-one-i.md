## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Greedy Algorithms** - Making a locally forced choice at each index that leads to a globally optimal solution
- **Sliding Window** - Tracking active effects over a fixed-size window of length `3`
- **Bit Manipulation (XOR)** - Using `^= 1` to toggle binary values cleanly between `0` and `1`

---

## 1. Greedy (Sliding Window with Flip Tracking Array)

### Intuition

Consider the leftmost index `i` whose current value is `0`. Any operation starting before `i` would flip an earlier element that is already `1` back into a `0`, and any operation starting after `i` cannot reach index `i`. Therefore, the only valid way to fix index `i` is to start a flip at index `i` covering `[i, i + 1, i + 2]`.

If we do not want to mutate the input array, we can record where each flip starts in a helper array `flipped` and track `flipParity`, the parity (`0` or `1`) of active flips affecting the current index `i`. Because a flip started at `i - 3` only affects `i - 3`, `i - 2`, and `i - 1`, its effect expires once we reach index `i`, so we XOR it back out of `flipParity`.

### Algorithm

1. Initialize an integer array `flipped` of size `n` filled with `0`, `flipParity = 0`, and `res = 0`.
2. Iterate `i` from `0` to `n - 1`:
    - If `i >= 3`, expire the flip from `i - 3` by setting `flipParity ^= flipped[i - 3]`.
    - Compute the effective value at index `i` as `nums[i] ^ flipParity`.
    - If this value is `0`:
        - If `i + 2 >= n`, a 3-element flip cannot fit, so return `-1`.
        - Mark `flipped[i] = 1`, toggle `flipParity ^= 1`, and increment `res`.
3. Return `res`.

::tabs-start

```python
class Solution:
    def minOperations(self, nums: List[int]) -> int:
        n = len(nums)
        flipped = [0] * n
        flip_parity = 0
        res = 0

        for i in range(n):
            if i >= 3:
                flip_parity ^= flipped[i - 3]
            if (nums[i] ^ flip_parity) == 0:
                if i + 2 >= n:
                    return -1
                flipped[i] = 1
                flip_parity ^= 1
                res += 1

        return res
```

```java
public class Solution {
    public int minOperations(int[] nums) {
        int n = nums.length;
        int[] flipped = new int[n];
        int flipParity = 0;
        int res = 0;

        for (int i = 0; i < n; i++) {
            if (i >= 3) {
                flipParity ^= flipped[i - 3];
            }
            if ((nums[i] ^ flipParity) == 0) {
                if (i + 2 >= n) {
                    return -1;
                }
                flipped[i] = 1;
                flipParity ^= 1;
                res++;
            }
        }

        return res;
    }
}
```

```cpp
class Solution {
public:
    int minOperations(vector<int>& nums) {
        int n = nums.size();
        vector<int> flipped(n, 0);
        int flipParity = 0;
        int res = 0;

        for (int i = 0; i < n; i++) {
            if (i >= 3) {
                flipParity ^= flipped[i - 3];
            }
            if ((nums[i] ^ flipParity) == 0) {
                if (i + 2 >= n) {
                    return -1;
                }
                flipped[i] = 1;
                flipParity ^= 1;
                res++;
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
     * @return {number}
     */
    minOperations(nums) {
        const n = nums.length;
        const flipped = new Array(n).fill(0);
        let flipParity = 0;
        let res = 0;

        for (let i = 0; i < n; i++) {
            if (i >= 3) {
                flipParity ^= flipped[i - 3];
            }
            if ((nums[i] ^ flipParity) === 0) {
                if (i + 2 >= n) {
                    return -1;
                }
                flipped[i] = 1;
                flipParity ^= 1;
                res++;
            }
        }

        return res;
    }
}
```

```csharp
public class Solution {
    public int MinOperations(int[] nums) {
        int n = nums.Length;
        int[] flipped = new int[n];
        int flipParity = 0;
        int res = 0;

        for (int i = 0; i < n; i++) {
            if (i >= 3) {
                flipParity ^= flipped[i - 3];
            }
            if ((nums[i] ^ flipParity) == 0) {
                if (i + 2 >= n) {
                    return -1;
                }
                flipped[i] = 1;
                flipParity ^= 1;
                res++;
            }
        }

        return res;
    }
}
```

```go
func minOperations(nums []int) int {
    n := len(nums)
    flipped := make([]int, n)
    flipParity := 0
    res := 0

    for i := 0; i < n; i++ {
        if i >= 3 {
            flipParity ^= flipped[i-3]
        }
        if (nums[i] ^ flipParity) == 0 {
            if i+2 >= n {
                return -1
            }
            flipped[i] = 1
            flipParity ^= 1
            res++
        }
    }

    return res
}
```

```kotlin
class Solution {
    fun minOperations(nums: IntArray): Int {
        val n = nums.size
        val flipped = IntArray(n)
        var flipParity = 0
        var res = 0

        for (i in 0 until n) {
            if (i >= 3) {
                flipParity = flipParity xor flipped[i - 3]
            }
            if ((nums[i] xor flipParity) == 0) {
                if (i + 2 >= n) {
                    return -1
                }
                flipped[i] = 1
                flipParity = flipParity xor 1
                res++
            }
        }

        return res
    }
}
```

```swift
class Solution {
    func minOperations(_ nums: [Int]) -> Int {
        let n = nums.count
        var flipped = [Int](repeating: 0, count: n)
        var flipParity = 0
        var res = 0

        for i in 0..<n {
            if i >= 3 {
                flipParity ^= flipped[i - 3]
            }
            if (nums[i] ^ flipParity) == 0 {
                if i + 2 >= n {
                    return -1
                }
                flipped[i] = 1
                flipParity ^= 1
                res += 1
            }
        }

        return res
    }
}
```

```rust
impl Solution {
    pub fn min_operations(nums: Vec<i32>) -> i32 {
        let n = nums.len();
        let mut flipped = vec![0; n];
        let mut flip_parity = 0;
        let mut res = 0;

        for i in 0..n {
            if i >= 3 {
                flip_parity ^= flipped[i - 3];
            }
            if (nums[i] ^ flip_parity) == 0 {
                if i + 2 >= n {
                    return -1;
                }
                flipped[i] = 1;
                flip_parity ^= 1;
                res += 1;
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
     * @return {number}
     */
    minOperations(nums: number[]): number {
        const n = nums.length;
        const flipped: number[] = new Array(n).fill(0);
        let flipParity = 0;
        let res = 0;

        for (let i = 0; i < n; i++) {
            if (i >= 3) {
                flipParity ^= flipped[i - 3];
            }
            if ((nums[i] ^ flipParity) === 0) {
                if (i + 2 >= n) {
                    return -1;
                }
                flipped[i] = 1;
                flipParity ^= 1;
                res++;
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

> Where $n$ is the length of the array `nums`.

---

## 2. Greedy (In-Place Flip)

### Intuition

Since the window size is fixed at `3`, we do not need an auxiliary array if we are allowed to modify `nums` directly. As we sweep from left to right, whenever `nums[i]` is `0`, we immediately flip `nums[i]`, `nums[i + 1]`, and `nums[i + 2]` in place and increment our operation counter.

Because flipping `3` elements takes constant time per operation, the entire pass remains linear. After scanning up to index `n - 3`, every element before `n - 2` is guaranteed to be `1`, so we only need to check whether the last two elements are also `1`.

### Algorithm

1. Initialize `res = 0` and let `n` be the length of `nums`.
2. Iterate `i` from `0` to `n - 3`:
    - If `nums[i] == 0`:
        - Flip `nums[i]`, `nums[i + 1]`, and `nums[i + 2]` using XOR with `1`.
        - Increment `res`.
3. If `nums[n - 2] == 1` and `nums[n - 1] == 1`, return `res`; otherwise return `-1`.

::tabs-start

```python
class Solution:
    def minOperations(self, nums: List[int]) -> int:
        res = 0
        n = len(nums)

        for i in range(n - 2):
            if nums[i] == 0:
                nums[i] ^= 1
                nums[i + 1] ^= 1
                nums[i + 2] ^= 1
                res += 1

        return res if nums[n - 2] == 1 and nums[n - 1] == 1 else -1
```

```java
public class Solution {
    public int minOperations(int[] nums) {
        int res = 0;
        int n = nums.length;

        for (int i = 0; i < n - 2; i++) {
            if (nums[i] == 0) {
                nums[i] ^= 1;
                nums[i + 1] ^= 1;
                nums[i + 2] ^= 1;
                res++;
            }
        }

        return (nums[n - 2] == 1 && nums[n - 1] == 1) ? res : -1;
    }
}
```

```cpp
class Solution {
public:
    int minOperations(vector<int>& nums) {
        int res = 0;
        int n = nums.size();

        for (int i = 0; i < n - 2; i++) {
            if (nums[i] == 0) {
                nums[i] ^= 1;
                nums[i + 1] ^= 1;
                nums[i + 2] ^= 1;
                res++;
            }
        }

        return (nums[n - 2] == 1 && nums[n - 1] == 1) ? res : -1;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[]} nums
     * @return {number}
     */
    minOperations(nums) {
        let res = 0;
        const n = nums.length;

        for (let i = 0; i < n - 2; i++) {
            if (nums[i] === 0) {
                nums[i] ^= 1;
                nums[i + 1] ^= 1;
                nums[i + 2] ^= 1;
                res++;
            }
        }

        return nums[n - 2] === 1 && nums[n - 1] === 1 ? res : -1;
    }
}
```

```csharp
public class Solution {
    public int MinOperations(int[] nums) {
        int res = 0;
        int n = nums.Length;

        for (int i = 0; i < n - 2; i++) {
            if (nums[i] == 0) {
                nums[i] ^= 1;
                nums[i + 1] ^= 1;
                nums[i + 2] ^= 1;
                res++;
            }
        }

        return (nums[n - 2] == 1 && nums[n - 1] == 1) ? res : -1;
    }
}
```

```go
func minOperations(nums []int) int {
    res := 0
    n := len(nums)

    for i := 0; i < n-2; i++ {
        if nums[i] == 0 {
            nums[i] ^= 1
            nums[i+1] ^= 1
            nums[i+2] ^= 1
            res++
        }
    }

    if nums[n-2] == 1 && nums[n-1] == 1 {
        return res
    }
    return -1
}
```

```kotlin
class Solution {
    fun minOperations(nums: IntArray): Int {
        var res = 0
        val n = nums.size

        for (i in 0 until n - 2) {
            if (nums[i] == 0) {
                nums[i] = nums[i] xor 1
                nums[i + 1] = nums[i + 1] xor 1
                nums[i + 2] = nums[i + 2] xor 1
                res++
            }
        }

        return if (nums[n - 2] == 1 && nums[n - 1] == 1) res else -1
    }
}
```

```swift
class Solution {
    func minOperations(_ nums: [Int]) -> Int {
        var nums = nums
        var res = 0
        let n = nums.count

        for i in 0..<(n - 2) {
            if nums[i] == 0 {
                nums[i] ^= 1
                nums[i + 1] ^= 1
                nums[i + 2] ^= 1
                res += 1
            }
        }

        return (nums[n - 2] == 1 && nums[n - 1] == 1) ? res : -1
    }
}
```

```rust
impl Solution {
    pub fn min_operations(mut nums: Vec<i32>) -> i32 {
        let mut res = 0;
        let n = nums.len();

        for i in 0..(n - 2) {
            if nums[i] == 0 {
                nums[i] ^= 1;
                nums[i + 1] ^= 1;
                nums[i + 2] ^= 1;
                res += 1;
            }
        }

        if nums[n - 2] == 1 && nums[n - 1] == 1 {
            res
        } else {
            -1
        }
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[]} nums
     * @return {number}
     */
    minOperations(nums: number[]): number {
        let res = 0;
        const n = nums.length;

        for (let i = 0; i < n - 2; i++) {
            if (nums[i] === 0) {
                nums[i] ^= 1;
                nums[i + 1] ^= 1;
                nums[i + 2] ^= 1;
                res++;
            }
        }

        return nums[n - 2] === 1 && nums[n - 1] === 1 ? res : -1;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n)$
- Space complexity: $O(1)$ extra space (modifies `nums` in place; $O(n)$ in Swift due to value-type copy)

> Where $n$ is the length of the array `nums`.

---

## 3. Greedy (Space-Optimized Sliding Window)

### Intuition

At any index `i`, the only earlier flips that can still affect `nums[i]` are the flips started at `i - 2` and `i - 1`. This means we do not need the full `flipped` array from Approach 1, nor do we need to mutate `nums` as in Approach 2.

By keeping just two binary variables, `prev2` (whether we flipped at `i - 2`) and `prev1` (whether we flipped at `i - 1`), we can determine the current bit at `i` in constant time as `nums[i] ^ prev1 ^ prev2` while using strictly $O(1)$ extra space without modifying the input.

### Algorithm

1. Initialize `prev2 = 0`, `prev1 = 0`, and `res = 0`.
2. Iterate `i` from `0` to `n - 1`:
    - Compute the effective bit `val = nums[i] ^ prev1 ^ prev2`.
    - Set `curr = 0`.
    - If `val == 0`:
        - If `i + 2 >= n`, return `-1`.
        - Set `curr = 1` and increment `res`.
    - Shift the window state: `prev2 = prev1`, `prev1 = curr`.
3. Return `res`.

::tabs-start

```python
class Solution:
    def minOperations(self, nums: List[int]) -> int:
        n = len(nums)
        prev2 = 0
        prev1 = 0
        res = 0

        for i in range(n):
            curr = 0
            if (nums[i] ^ prev1 ^ prev2) == 0:
                if i + 2 >= n:
                    return -1
                curr = 1
                res += 1
            prev2 = prev1
            prev1 = curr

        return res
```

```java
public class Solution {
    public int minOperations(int[] nums) {
        int n = nums.length;
        int prev2 = 0;
        int prev1 = 0;
        int res = 0;

        for (int i = 0; i < n; i++) {
            int curr = 0;
            if ((nums[i] ^ prev1 ^ prev2) == 0) {
                if (i + 2 >= n) {
                    return -1;
                }
                curr = 1;
                res++;
            }
            prev2 = prev1;
            prev1 = curr;
        }

        return res;
    }
}
```

```cpp
class Solution {
public:
    int minOperations(vector<int>& nums) {
        int n = nums.size();
        int prev2 = 0;
        int prev1 = 0;
        int res = 0;

        for (int i = 0; i < n; i++) {
            int curr = 0;
            if ((nums[i] ^ prev1 ^ prev2) == 0) {
                if (i + 2 >= n) {
                    return -1;
                }
                curr = 1;
                res++;
            }
            prev2 = prev1;
            prev1 = curr;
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
    minOperations(nums) {
        const n = nums.length;
        let prev2 = 0;
        let prev1 = 0;
        let res = 0;

        for (let i = 0; i < n; i++) {
            let curr = 0;
            if ((nums[i] ^ prev1 ^ prev2) === 0) {
                if (i + 2 >= n) {
                    return -1;
                }
                curr = 1;
                res++;
            }
            prev2 = prev1;
            prev1 = curr;
        }

        return res;
    }
}
```

```csharp
public class Solution {
    public int MinOperations(int[] nums) {
        int n = nums.Length;
        int prev2 = 0;
        int prev1 = 0;
        int res = 0;

        for (int i = 0; i < n; i++) {
            int curr = 0;
            if ((nums[i] ^ prev1 ^ prev2) == 0) {
                if (i + 2 >= n) {
                    return -1;
                }
                curr = 1;
                res++;
            }
            prev2 = prev1;
            prev1 = curr;
        }

        return res;
    }
}
```

```go
func minOperations(nums []int) int {
    n := len(nums)
    prev2, prev1 := 0, 0
    res := 0

    for i := 0; i < n; i++ {
        curr := 0
        if (nums[i] ^ prev1 ^ prev2) == 0 {
            if i+2 >= n {
                return -1
            }
            curr = 1
            res++
        }
        prev2 = prev1
        prev1 = curr
    }

    return res
}
```

```kotlin
class Solution {
    fun minOperations(nums: IntArray): Int {
        val n = nums.size
        var prev2 = 0
        var prev1 = 0
        var res = 0

        for (i in 0 until n) {
            var curr = 0
            if ((nums[i] xor prev1 xor prev2) == 0) {
                if (i + 2 >= n) {
                    return -1
                }
                curr = 1
                res++
            }
            prev2 = prev1
            prev1 = curr
        }

        return res
    }
}
```

```swift
class Solution {
    func minOperations(_ nums: [Int]) -> Int {
        let n = nums.count
        var prev2 = 0
        var prev1 = 0
        var res = 0

        for i in 0..<n {
            var curr = 0
            if (nums[i] ^ prev1 ^ prev2) == 0 {
                if i + 2 >= n {
                    return -1
                }
                curr = 1
                res += 1
            }
            prev2 = prev1
            prev1 = curr
        }

        return res
    }
}
```

```rust
impl Solution {
    pub fn min_operations(nums: Vec<i32>) -> i32 {
        let n = nums.len();
        let mut prev2 = 0;
        let mut prev1 = 0;
        let mut res = 0;

        for i in 0..n {
            let mut curr = 0;
            if (nums[i] ^ prev1 ^ prev2) == 0 {
                if i + 2 >= n {
                    return -1;
                }
                curr = 1;
                res += 1;
            }
            prev2 = prev1;
            prev1 = curr;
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
    minOperations(nums: number[]): number {
        const n = nums.length;
        let prev2 = 0;
        let prev1 = 0;
        let res = 0;

        for (let i = 0; i < n; i++) {
            let curr = 0;
            if ((nums[i] ^ prev1 ^ prev2) === 0) {
                if (i + 2 >= n) {
                    return -1;
                }
                curr = 1;
                res++;
            }
            prev2 = prev1;
            prev1 = curr;
        }

        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n)$
- Space complexity: $O(1)$

> Where $n$ is the length of the array `nums`.

---

## Common Pitfalls

### Forgetting to Check Both Trailing Elements

In the in-place greedy approach, stopping the loop at `n - 3` guarantees that indices `0` through `n - 3` are all `1`, but either `nums[n - 2]` or `nums[n - 1]` could still be `0`. Checking only `nums[n - 1]` misses cases like `[0, 1, 0, 1]` where `nums[n - 2]` ends up as `0` and the array cannot be made all ones.

### Operator Precedence with Bitwise XOR

In C++, Java, C#, JavaScript, TypeScript, and Rust, `==` has higher precedence than `^`. Writing `nums[i] ^ flipParity == 0` evaluates as `nums[i] ^ (flipParity == 0)` instead of `(nums[i] ^ flipParity) == 0`, so always wrap bitwise XOR expressions in parentheses before comparing.

### Flipping Beyond the End of the Array

When a `0` appears at index `n - 2` or `n - 1`, there are fewer than three elements remaining, so a flip cannot be performed there. Always check `i + 2 >= n` (or restrict the in-place loop to `i < n - 2`) to prevent out-of-bounds access and properly return `-1`.
