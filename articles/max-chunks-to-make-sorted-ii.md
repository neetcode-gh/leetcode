## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Prefix and Suffix Arrays** - Precomputing running maximums from the left and running minimums from the right
- **Monotonic Stack** - Keeping a stack of values in non-decreasing order and merging the ones that break the order
- **Greedy Algorithms** - Cutting as early as it is safe to do so to get the most chunks

---

## 1. Prefix Maximum and Suffix Minimum

### Intuition

A cut between index `i` and `i + 1` is valid when every value on the left is no larger than every value on the right. Then sorting the two sides independently never moves a value across the cut. Because values can repeat, "no larger" (`<=`) is the right test, not `<`.

So the cut is valid exactly when `max(arr[0..i]) <= min(arr[i + 1..n - 1])`. We precompute the minimum of every suffix, sweep from the left while keeping the running maximum, and count each position where this condition holds. The end of the array is always a valid cut (nothing is on its right), which accounts for the last chunk.

### Algorithm

1. Create `suffixMin` of size `n + 1`, where `suffixMin[i]` is the smallest value in `arr[i..n - 1]`, and `suffixMin[n]` is a value larger than every element.
2. Set `res = 0` and `maxSoFar` to a value smaller than every element.
3. For each index `i` from `0` to `n - 1`:
    - Update `maxSoFar = max(maxSoFar, arr[i])`.
    - If `maxSoFar <= suffixMin[i + 1]`, a chunk ends at `i`, so increment `res`.
4. Return `res`.

::tabs-start

```python
class Solution:
    def maxChunksToSorted(self, arr: List[int]) -> int:
        n = len(arr)
        suffix_min = [float("inf")] * (n + 1)
        for i in range(n - 1, -1, -1):
            suffix_min[i] = min(suffix_min[i + 1], arr[i])

        res = 0
        max_so_far = -1
        for i in range(n):
            max_so_far = max(max_so_far, arr[i])
            if max_so_far <= suffix_min[i + 1]:
                res += 1

        return res
```

```java
public class Solution {
    public int maxChunksToSorted(int[] arr) {
        int n = arr.length;
        int[] suffixMin = new int[n + 1];
        suffixMin[n] = Integer.MAX_VALUE;
        for (int i = n - 1; i >= 0; i--) {
            suffixMin[i] = Math.min(suffixMin[i + 1], arr[i]);
        }

        int res = 0;
        int maxSoFar = -1;
        for (int i = 0; i < n; i++) {
            maxSoFar = Math.max(maxSoFar, arr[i]);
            if (maxSoFar <= suffixMin[i + 1]) {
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
    int maxChunksToSorted(vector<int>& arr) {
        int n = arr.size();
        vector<int> suffixMin(n + 1, INT_MAX);
        for (int i = n - 1; i >= 0; i--) {
            suffixMin[i] = min(suffixMin[i + 1], arr[i]);
        }

        int res = 0;
        int maxSoFar = -1;
        for (int i = 0; i < n; i++) {
            maxSoFar = max(maxSoFar, arr[i]);
            if (maxSoFar <= suffixMin[i + 1]) {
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
     * @param {number[]} arr
     * @return {number}
     */
    maxChunksToSorted(arr) {
        const n = arr.length;
        const suffixMin = new Array(n + 1).fill(Infinity);
        for (let i = n - 1; i >= 0; i--) {
            suffixMin[i] = Math.min(suffixMin[i + 1], arr[i]);
        }

        let res = 0;
        let maxSoFar = -1;
        for (let i = 0; i < n; i++) {
            maxSoFar = Math.max(maxSoFar, arr[i]);
            if (maxSoFar <= suffixMin[i + 1]) {
                res++;
            }
        }

        return res;
    }
}
```

```csharp
public class Solution {
    public int MaxChunksToSorted(int[] arr) {
        int n = arr.Length;
        int[] suffixMin = new int[n + 1];
        suffixMin[n] = int.MaxValue;
        for (int i = n - 1; i >= 0; i--) {
            suffixMin[i] = Math.Min(suffixMin[i + 1], arr[i]);
        }

        int res = 0;
        int maxSoFar = -1;
        for (int i = 0; i < n; i++) {
            maxSoFar = Math.Max(maxSoFar, arr[i]);
            if (maxSoFar <= suffixMin[i + 1]) {
                res++;
            }
        }

        return res;
    }
}
```

```go
func maxChunksToSorted(arr []int) int {
    n := len(arr)
    suffixMin := make([]int, n+1)
    suffixMin[n] = 1 << 31
    for i := n - 1; i >= 0; i-- {
        suffixMin[i] = suffixMin[i+1]
        if arr[i] < suffixMin[i] {
            suffixMin[i] = arr[i]
        }
    }

    res := 0
    maxSoFar := -1
    for i := 0; i < n; i++ {
        if arr[i] > maxSoFar {
            maxSoFar = arr[i]
        }
        if maxSoFar <= suffixMin[i+1] {
            res++
        }
    }

    return res
}
```

```kotlin
class Solution {
    fun maxChunksToSorted(arr: IntArray): Int {
        val n = arr.size
        val suffixMin = IntArray(n + 1)
        suffixMin[n] = Int.MAX_VALUE
        for (i in n - 1 downTo 0) {
            suffixMin[i] = minOf(suffixMin[i + 1], arr[i])
        }

        var res = 0
        var maxSoFar = -1
        for (i in 0 until n) {
            maxSoFar = maxOf(maxSoFar, arr[i])
            if (maxSoFar <= suffixMin[i + 1]) {
                res++
            }
        }

        return res
    }
}
```

```swift
class Solution {
    func maxChunksToSorted(_ arr: [Int]) -> Int {
        let n = arr.count
        var suffixMin = [Int](repeating: Int.max, count: n + 1)
        for i in stride(from: n - 1, through: 0, by: -1) {
            suffixMin[i] = min(suffixMin[i + 1], arr[i])
        }

        var res = 0
        var maxSoFar = -1
        for i in 0..<n {
            maxSoFar = max(maxSoFar, arr[i])
            if maxSoFar <= suffixMin[i + 1] {
                res += 1
            }
        }

        return res
    }
}
```

```rust
impl Solution {
    pub fn max_chunks_to_sorted(arr: Vec<i32>) -> i32 {
        let n = arr.len();
        let mut suffix_min = vec![i32::MAX; n + 1];
        for i in (0..n).rev() {
            suffix_min[i] = suffix_min[i + 1].min(arr[i]);
        }

        let mut res = 0;
        let mut max_so_far = -1;
        for i in 0..n {
            max_so_far = max_so_far.max(arr[i]);
            if max_so_far <= suffix_min[i + 1] {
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
     * @param {number[]} arr
     * @return {number}
     */
    maxChunksToSorted(arr: number[]): number {
        const n = arr.length;
        const suffixMin: number[] = new Array(n + 1).fill(Infinity);
        for (let i = n - 1; i >= 0; i--) {
            suffixMin[i] = Math.min(suffixMin[i + 1], arr[i]);
        }

        let res = 0;
        let maxSoFar = -1;
        for (let i = 0; i < n; i++) {
            maxSoFar = Math.max(maxSoFar, arr[i]);
            if (maxSoFar <= suffixMin[i + 1]) {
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

> Where $n$ is the length of the array `arr`.

---

## 2. Monotonic Stack

### Intuition

Think of every chunk as being represented by its maximum value. The stack holds one maximum per chunk, from left to right, in non-decreasing order.

When a new value `num` arrives, it starts as a chunk of its own. If the chunk on top of the stack has a maximum larger than `num`, then `num` belongs before part of that chunk once sorted, so the two cannot be separated and must merge. We pop every such chunk and remember the largest maximum among them, since the merged chunk is represented by that value. Then we push the merged maximum back. A value equal to the top does not force a merge, which lets duplicates stay in separate chunks.

At the end, the stack size is the number of chunks.

### Algorithm

1. Create an empty `stack`.
2. For each `num` in `arr`:
    - Set `top = num`.
    - While `stack` is non-empty and its top is greater than `num`:
        - Pop it and set `top = max(top, popped)`.
    - Push `top`.
3. Return the size of `stack`.

::tabs-start

```python
class Solution:
    def maxChunksToSorted(self, arr: List[int]) -> int:
        stack = []
        for num in arr:
            top = num
            while stack and stack[-1] > num:
                top = max(top, stack.pop())
            stack.append(top)

        return len(stack)
```

```java
public class Solution {
    public int maxChunksToSorted(int[] arr) {
        Deque<Integer> stack = new ArrayDeque<>();
        for (int num : arr) {
            int top = num;
            while (!stack.isEmpty() && stack.peek() > num) {
                top = Math.max(top, stack.pop());
            }
            stack.push(top);
        }

        return stack.size();
    }
}
```

```cpp
class Solution {
public:
    int maxChunksToSorted(vector<int>& arr) {
        vector<int> stack;
        for (int num : arr) {
            int top = num;
            while (!stack.empty() && stack.back() > num) {
                top = max(top, stack.back());
                stack.pop_back();
            }
            stack.push_back(top);
        }

        return stack.size();
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[]} arr
     * @return {number}
     */
    maxChunksToSorted(arr) {
        const stack = [];
        for (const num of arr) {
            let top = num;
            while (stack.length > 0 && stack[stack.length - 1] > num) {
                top = Math.max(top, stack.pop());
            }
            stack.push(top);
        }

        return stack.length;
    }
}
```

```csharp
public class Solution {
    public int MaxChunksToSorted(int[] arr) {
        Stack<int> stack = new Stack<int>();
        foreach (int num in arr) {
            int top = num;
            while (stack.Count > 0 && stack.Peek() > num) {
                top = Math.Max(top, stack.Pop());
            }
            stack.Push(top);
        }

        return stack.Count;
    }
}
```

```go
func maxChunksToSorted(arr []int) int {
    stack := []int{}
    for _, num := range arr {
        top := num
        for len(stack) > 0 && stack[len(stack)-1] > num {
            if stack[len(stack)-1] > top {
                top = stack[len(stack)-1]
            }
            stack = stack[:len(stack)-1]
        }
        stack = append(stack, top)
    }

    return len(stack)
}
```

```kotlin
class Solution {
    fun maxChunksToSorted(arr: IntArray): Int {
        val stack = ArrayDeque<Int>()
        for (num in arr) {
            var top = num
            while (stack.isNotEmpty() && stack.last() > num) {
                top = maxOf(top, stack.removeLast())
            }
            stack.addLast(top)
        }

        return stack.size
    }
}
```

```swift
class Solution {
    func maxChunksToSorted(_ arr: [Int]) -> Int {
        var stack = [Int]()
        for num in arr {
            var top = num
            while let last = stack.last, last > num {
                top = max(top, last)
                stack.removeLast()
            }
            stack.append(top)
        }

        return stack.count
    }
}
```

```rust
impl Solution {
    pub fn max_chunks_to_sorted(arr: Vec<i32>) -> i32 {
        let mut stack: Vec<i32> = Vec::new();
        for &num in &arr {
            let mut top = num;
            while let Some(&last) = stack.last() {
                if last <= num {
                    break;
                }
                top = top.max(last);
                stack.pop();
            }
            stack.push(top);
        }

        stack.len() as i32
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[]} arr
     * @return {number}
     */
    maxChunksToSorted(arr: number[]): number {
        const stack: number[] = [];
        for (const num of arr) {
            let top = num;
            while (stack.length > 0 && stack[stack.length - 1] > num) {
                top = Math.max(top, stack.pop()!);
            }
            stack.push(top);
        }

        return stack.length;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n)$
- Space complexity: $O(n)$

> Where $n$ is the length of the array `arr`.

---

## Common Pitfalls

### Using a Strict Comparison with Duplicates

A cut is valid when the left maximum is **less than or equal to** the right minimum. Using `<` treats equal values as if they had to share a chunk, so for `[2,1,3,4,4]` you would report `3` instead of `4`. In the stack version, only pop when the top is strictly greater than the new value.

### Solving the Permutation Version

The simpler "chunks to make sorted" problem for a permutation of `0..n - 1` can be answered by checking `max == index`. That shortcut does not work here: values are arbitrary and repeat, so the comparison has to be between the prefix maximum and the suffix minimum.

### Pushing the Current Value Instead of the Merged Maximum

After merging chunks in the stack, the value pushed back must be the largest maximum among the merged chunks, not the new `num`. Pushing `num` would let a later, smaller value merge with only part of a chunk and produce too many chunks.

### Off-by-One in the Suffix Minimum

The cut after index `i` compares with the minimum of `arr[i + 1..]`, so the suffix array needs an extra entry at index `n` holding a very large value. Without it the last position is read out of bounds, or the final chunk is not counted.
