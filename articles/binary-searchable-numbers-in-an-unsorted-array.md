## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Binary Search Mechanics** - Understanding how pivot comparisons discard elements to the left or right
- **Prefix Maximums & Suffix Minimums** - Checking left and right boundary invariants in linear time
- **Monotonic Stack** - Maintaining a strictly increasing sequence of candidate elements in a single pass

---

## 1. Prefix Maximum and Suffix Minimum

### Intuition

Consider when a target value `nums[i]` is guaranteed to be found no matter which pivots are chosen. Whenever a pivot `nums[j]` to the left of `i` (`j < i`) is picked, we only keep `nums[i]` if `nums[j] < nums[i]`; if `nums[j] > nums[i]`, the algorithm discards `nums[j]` and everything to its right, eliminating `nums[i]`. Symmetrically, if any element `nums[k]` to the right of `i` (`k > i`) satisfies `nums[k] < nums[i]`, picking `nums[k]` as the pivot discards `nums[i]`.

Therefore, `nums[i]` is guaranteed to be found for every possible pivot sequence if and only if it is strictly greater than every element to its left and strictly smaller than every element to its right:

`max(nums[0..i - 1]) < nums[i] < min(nums[i + 1..n - 1])`

We can check both conditions in two linear passes: one left-to-right pass to mark indices that exceed all elements to their left, and one right-to-left pass tracking the running minimum on the right.

### Algorithm

1. Create a boolean array `valid` of length `n` and initialize `prefixMax = -infinity`.
2. Scan left to right (`i = 0` to `n - 1`):
    - Set `valid[i] = (nums[i] > prefixMax)`.
    - Update `prefixMax = max(prefixMax, nums[i])`.
3. Initialize `suffixMin = +infinity` and `res = 0`, then scan right to left (`i = n - 1` down to `0`):
    - If `valid[i]` is true and `nums[i] < suffixMin`, increment `res`.
    - Update `suffixMin = min(suffixMin, nums[i])`.
4. Return `res`.

::tabs-start

```python
class Solution:
    def binarySearchableNumbers(self, nums: List[int]) -> int:
        n = len(nums)
        valid = [False] * n

        prefix_max = float('-inf')
        for i in range(n):
            if nums[i] > prefix_max:
                valid[i] = True
                prefix_max = nums[i]

        res = 0
        suffix_min = float('inf')
        for i in range(n - 1, -1, -1):
            if valid[i] and nums[i] < suffix_min:
                res += 1
            if nums[i] < suffix_min:
                suffix_min = nums[i]

        return res
```

```java
public class Solution {
    public int binarySearchableNumbers(int[] nums) {
        int n = nums.length;
        boolean[] valid = new boolean[n];

        int prefixMax = Integer.MIN_VALUE;
        for (int i = 0; i < n; i++) {
            if (nums[i] > prefixMax) {
                valid[i] = true;
                prefixMax = nums[i];
            }
        }

        int res = 0;
        int suffixMin = Integer.MAX_VALUE;
        for (int i = n - 1; i >= 0; i--) {
            if (valid[i] && nums[i] < suffixMin) {
                res++;
            }
            if (nums[i] < suffixMin) {
                suffixMin = nums[i];
            }
        }

        return res;
    }
}
```

```cpp
class Solution {
public:
    int binarySearchableNumbers(vector<int>& nums) {
        int n = nums.size();
        vector<bool> valid(n, false);

        int prefixMax = INT_MIN;
        for (int i = 0; i < n; i++) {
            if (nums[i] > prefixMax) {
                valid[i] = true;
                prefixMax = nums[i];
            }
        }

        int res = 0;
        int suffixMin = INT_MAX;
        for (int i = n - 1; i >= 0; i--) {
            if (valid[i] && nums[i] < suffixMin) {
                res++;
            }
            if (nums[i] < suffixMin) {
                suffixMin = nums[i];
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
    binarySearchableNumbers(nums) {
        const n = nums.length;
        const valid = new Array(n).fill(false);

        let prefixMax = -Infinity;
        for (let i = 0; i < n; i++) {
            if (nums[i] > prefixMax) {
                valid[i] = true;
                prefixMax = nums[i];
            }
        }

        let res = 0;
        let suffixMin = Infinity;
        for (let i = n - 1; i >= 0; i--) {
            if (valid[i] && nums[i] < suffixMin) {
                res++;
            }
            if (nums[i] < suffixMin) {
                suffixMin = nums[i];
            }
        }

        return res;
    }
}
```

```csharp
public class Solution {
    public int BinarySearchableNumbers(int[] nums) {
        int n = nums.Length;
        bool[] valid = new bool[n];

        int prefixMax = int.MinValue;
        for (int i = 0; i < n; i++) {
            if (nums[i] > prefixMax) {
                valid[i] = true;
                prefixMax = nums[i];
            }
        }

        int res = 0;
        int suffixMin = int.MaxValue;
        for (int i = n - 1; i >= 0; i--) {
            if (valid[i] && nums[i] < suffixMin) {
                res++;
            }
            if (nums[i] < suffixMin) {
                suffixMin = nums[i];
            }
        }

        return res;
    }
}
```

```go
func binarySearchableNumbers(nums []int) int {
    n := len(nums)
    valid := make([]bool, n)

    prefixMax := math.MinInt32
    for i := 0; i < n; i++ {
        if nums[i] > prefixMax {
            valid[i] = true
            prefixMax = nums[i]
        }
    }

    res := 0
    suffixMin := math.MaxInt32
    for i := n - 1; i >= 0; i-- {
        if valid[i] && nums[i] < suffixMin {
            res++
        }
        if nums[i] < suffixMin {
            suffixMin = nums[i]
        }
    }

    return res
}
```

```kotlin

class Solution {
    fun binarySearchableNumbers(nums: IntArray): Int {
        val n = nums.size
        val valid = BooleanArray(n)

        var prefixMax = Int.MIN_VALUE
        for (i in 0 until n) {
            if (nums[i] > prefixMax) {
                valid[i] = true
                prefixMax = nums[i]
            }
        }

        var res = 0
        var suffixMin = Int.MAX_VALUE
        for (i in n - 1 downTo 0) {
            if (valid[i] && nums[i] < suffixMin) {
                res++
            }
            if (nums[i] < suffixMin) {
                suffixMin = nums[i]
            }
        }

        return res
    }
}
```

```swift
class Solution {
    func binarySearchableNumbers(_ nums: [Int]) -> Int {
        let n = nums.count
        var valid = Array(repeating: false, count: n)

        var prefixMax = Int.min
        for i in 0..<n {
            if nums[i] > prefixMax {
                valid[i] = true
                prefixMax = nums[i]
            }
        }

        var res = 0
        var suffixMin = Int.max
        for i in stride(from: n - 1, through: 0, by: -1) {
            if valid[i] && nums[i] < suffixMin {
                res += 1
            }
            if nums[i] < suffixMin {
                suffixMin = nums[i]
            }
        }

        return res
    }
}
```

```rust
impl Solution {
    pub fn binary_searchable_numbers(nums: Vec<i32>) -> i32 {
        let n = nums.len();
        let mut valid = vec![false; n];

        let mut prefix_max = i32::MIN;
        for i in 0..n {
            if nums[i] > prefix_max {
                valid[i] = true;
                prefix_max = nums[i];
            }
        }

        let mut res = 0;
        let mut suffix_min = i32::MAX;
        for i in (0..n).rev() {
            if valid[i] && nums[i] < suffix_min {
                res += 1;
            }
            if nums[i] < suffix_min {
                suffix_min = nums[i];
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
    binarySearchableNumbers(nums: number[]): number {
        const n = nums.length;
        const valid: boolean[] = new Array(n).fill(false);

        let prefixMax = -Infinity;
        for (let i = 0; i < n; i++) {
            if (nums[i] > prefixMax) {
                valid[i] = true;
                prefixMax = nums[i];
            }
        }

        let res = 0;
        let suffixMin = Infinity;
        for (let i = n - 1; i >= 0; i--) {
            if (valid[i] && nums[i] < suffixMin) {
                res++;
            }
            if (nums[i] < suffixMin) {
                suffixMin = nums[i];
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

> Where $n$ is the length of `nums`.

---

## 2. Monotonic Stack

### Intuition

We can check the same condition in a single left-to-right pass by maintaining a strictly increasing stack of surviving candidates along with `maxVal`, the maximum element seen so far.

When we visit `num`:
- Any candidate on the stack that is greater than `num` now has a smaller element (`num`) to its right, so it is permanently disqualified and popped from the stack.
- `num` itself is greater than every element to its left if and only if `num > maxVal`. Only in that case can `num` become a new candidate, so we push it onto the stack and update `maxVal`.

After scanning the entire array, the elements remaining on the stack are precisely those that are greater than all elements to their left and smaller than all elements to their right.

### Algorithm

1. Initialize an empty stack `stack` and `maxVal = -infinity`.
2. For each `num` in `nums`:
    - While `stack` is non-empty and the top element is greater than `num`, pop from `stack`.
    - If `num > maxVal`, push `num` onto `stack` and set `maxVal = num`.
3. Return the number of elements remaining in `stack`.

::tabs-start

```python
class Solution:
    def binarySearchableNumbers(self, nums: List[int]) -> int:
        stack = []
        max_val = float('-inf')

        for num in nums:
            while stack and stack[-1] > num:
                stack.pop()
            if num > max_val:
                stack.append(num)
                max_val = num

        return len(stack)
```

```java
public class Solution {
    public int binarySearchableNumbers(int[] nums) {
        Deque<Integer> stack = new ArrayDeque<>();
        int maxVal = Integer.MIN_VALUE;

        for (int num : nums) {
            while (!stack.isEmpty() && stack.peek() > num) {
                stack.pop();
            }
            if (num > maxVal) {
                stack.push(num);
                maxVal = num;
            }
        }

        return stack.size();
    }
}
```

```cpp
class Solution {
public:
    int binarySearchableNumbers(vector<int>& nums) {
        vector<int> stack;
        int maxVal = INT_MIN;

        for (int num : nums) {
            while (!stack.empty() && stack.back() > num) {
                stack.pop_back();
            }
            if (num > maxVal) {
                stack.push_back(num);
                maxVal = num;
            }
        }

        return stack.size();
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[]} nums
     * @return {number}
     */
    binarySearchableNumbers(nums) {
        const stack = [];
        let maxVal = -Infinity;

        for (const num of nums) {
            while (stack.length > 0 && stack[stack.length - 1] > num) {
                stack.pop();
            }
            if (num > maxVal) {
                stack.push(num);
                maxVal = num;
            }
        }

        return stack.length;
    }
}
```

```csharp
public class Solution {
    public int BinarySearchableNumbers(int[] nums) {
        Stack<int> stack = new Stack<int>();
        int maxVal = int.MinValue;

        foreach (int num in nums) {
            while (stack.Count > 0 && stack.Peek() > num) {
                stack.Pop();
            }
            if (num > maxVal) {
                stack.Push(num);
                maxVal = num;
            }
        }

        return stack.Count;
    }
}
```

```go
func binarySearchableNumbers(nums []int) int {
    stack := []int{}
    maxVal := math.MinInt32

    for _, num := range nums {
        for len(stack) > 0 && stack[len(stack)-1] > num {
            stack = stack[:len(stack)-1]
        }
        if num > maxVal {
            stack = append(stack, num)
            maxVal = num
        }
    }

    return len(stack)
}
```

```kotlin

class Solution {
    fun binarySearchableNumbers(nums: IntArray): Int {
        val stack = ArrayDeque<Int>()
        var maxVal = Int.MIN_VALUE

        for (num in nums) {
            while (stack.isNotEmpty() && stack.last() > num) {
                stack.removeLast()
            }
            if (num > maxVal) {
                stack.addLast(num)
                maxVal = num
            }
        }

        return stack.size
    }
}
```

```swift
class Solution {
    func binarySearchableNumbers(_ nums: [Int]) -> Int {
        var stack: [Int] = []
        var maxVal = Int.min

        for num in nums {
            while let last = stack.last, last > num {
                stack.removeLast()
            }
            if num > maxVal {
                stack.append(num)
                maxVal = num
            }
        }

        return stack.count
    }
}
```

```rust
impl Solution {
    pub fn binary_searchable_numbers(nums: Vec<i32>) -> i32 {
        let mut stack: Vec<i32> = Vec::new();
        let mut max_val = i32::MIN;

        for num in nums {
            while let Some(&last) = stack.last() {
                if last > num {
                    stack.pop();
                } else {
                    break;
                }
            }
            if num > max_val {
                stack.push(num);
                max_val = num;
            }
        }

        stack.len() as i32
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[]} nums
     * @return {number}
     */
    binarySearchableNumbers(nums: number[]): number {
        const stack: number[] = [];
        let maxVal = -Infinity;

        for (const num of nums) {
            while (stack.length > 0 && stack[stack.length - 1] > num) {
                stack.pop();
            }
            if (num > maxVal) {
                stack.push(num);
                maxVal = num;
            }
        }

        return stack.length;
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

### Pushing Every Element Onto the Monotonic Stack

A common mistake is using a plain monotonic increasing stack without tracking `maxVal`. If an earlier larger element was already popped (for example, in `[5, 1, 3]`), pushing `3` because `3 > 1` would wrongly count `3` as searchable even though `5` lies to its left and could discard it. Always guard pushes with `num > maxVal`.

### Initializing `prefixMax` to `0` Instead of Negative Infinity

Array values can be negative (down to `-10^5`). Initializing `prefixMax = 0` causes negative elements like `-1` in `[-1, 5, 2]` to fail the `nums[i] > prefixMax` check even when nothing lies to their left. Always initialize `prefixMax` to `-infinity` (or `INT_MIN`) and `suffixMin` to `+infinity` (or `INT_MAX`).

### Only Checking Adjacent Neighbors

Checking only `nums[i - 1] < nums[i] < nums[i + 1]` is insufficient because a pivot does not have to be adjacent to `nums[i]`. For instance, in `[10, 1, 5, 8]`, `5` satisfies `1 < 5 < 8`, yet choosing `10` as the first pivot immediately discards `5`.
