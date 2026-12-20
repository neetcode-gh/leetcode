## Prerequisites

- **Greedy choices** — Decide how high the next tower can stand after fixing its neighbor.
- **Monotonic stacks** — Combine adjacent ranges that share a height limit.

---

## 1. Try Every Peak

### Intuition

Suppose we keep the second tower of `[4,6,2,5]` as the peak. The last tower can be at most `2`, since climbing back up to `5` would create another peak. On the left, the tower of height `4` can stay as it is. The best row for this peak is `[4,6,2,2]`, with sum `14`.

Once we choose the peak position, there's no benefit in shortening the peak itself. Raising it to its original height can only give its neighbors more room. Moving away from the peak, the tallest possible next tower is the smaller of its original height and its newly chosen neighbor's height. Taking that maximum gives us the most height now and the least restrictive bound on the next step.

### Algorithm

1. Try each index as the peak, adding its original height to the sum once.
2. Walk left, keeping the minimum height seen since the peak. Add that minimum at each position.
3. Reset the running minimum to the peak's height and repeat to the right.
4. Keep the largest total across all peak positions.

::tabs-start

```python
class Solution:
    def maximumSumOfHeights(self, heights: List[int]) -> int:
        best = 0
        for peak, cap in enumerate(heights):
            total = height = cap
            for i in range(peak - 1, -1, -1):
                height = min(height, heights[i])
                total += height
            height = cap
            for i in range(peak + 1, len(heights)):
                height = min(height, heights[i])
                total += height
            best = max(best, total)
        return best
```

```java
class Solution {
    public long maximumSumOfHeights(int[] heights) {
        long best = 0;
        for (int peak = 0; peak < heights.length; peak++) {
            int height = heights[peak];
            long total = height;
            for (int i = peak - 1; i >= 0; i--) {
                height = Math.min(height, heights[i]);
                total += height;
            }
            height = heights[peak];
            for (int i = peak + 1; i < heights.length; i++) {
                height = Math.min(height, heights[i]);
                total += height;
            }
            best = Math.max(best, total);
        }
        return best;
    }
}
```

```cpp
class Solution {
public:
    long long maximumSumOfHeights(vector<int>& heights) {
        long long best = 0;
        for (int peak = 0; peak < static_cast<int>(heights.size()); peak++) {
            int height = heights[peak];
            long long total = height;
            for (int i = peak - 1; i >= 0; i--) {
                height = min(height, heights[i]);
                total += height;
            }
            height = heights[peak];
            for (int i = peak + 1; i < static_cast<int>(heights.size()); i++) {
                height = min(height, heights[i]);
                total += height;
            }
            best = max(best, total);
        }
        return best;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[]} heights
     * @return {number}
     */
    maximumSumOfHeights(heights) {
        let best = 0;
        for (let peak = 0; peak < heights.length; peak++) {
            let height = heights[peak];
            let total = height;
            for (let i = peak - 1; i >= 0; i--) {
                height = Math.min(height, heights[i]);
                total += height;
            }
            height = heights[peak];
            for (let i = peak + 1; i < heights.length; i++) {
                height = Math.min(height, heights[i]);
                total += height;
            }
            best = Math.max(best, total);
        }
        return best;
    }
}
```

```csharp
public class Solution {
    public long MaximumSumOfHeights(int[] heights) {
        long best = 0;
        for (int peak = 0; peak < heights.Length; peak++) {
            int height = heights[peak];
            long total = height;
            for (int i = peak - 1; i >= 0; i--) {
                height = Math.Min(height, heights[i]);
                total += height;
            }
            height = heights[peak];
            for (int i = peak + 1; i < heights.Length; i++) {
                height = Math.Min(height, heights[i]);
                total += height;
            }
            best = Math.Max(best, total);
        }
        return best;
    }
}
```

```go
func maximumSumOfHeights(heights []int) int64 {
    var best int64
    for peak, cap := range heights {
        total, height := int64(cap), cap
        for i := peak - 1; i >= 0; i-- {
            if heights[i] < height {
                height = heights[i]
            }
            total += int64(height)
        }
        height = cap
        for i := peak + 1; i < len(heights); i++ {
            if heights[i] < height {
                height = heights[i]
            }
            total += int64(height)
        }
        if total > best {
            best = total
        }
    }
    return best
}
```

```kotlin
class Solution {
    fun maximumSumOfHeights(heights: IntArray): Long {
        var best = 0L
        for (peak in heights.indices) {
            var height = heights[peak]
            var total = height.toLong()
            for (i in peak - 1 downTo 0) {
                height = minOf(height, heights[i])
                total += height
            }
            height = heights[peak]
            for (i in peak + 1 until heights.size) {
                height = minOf(height, heights[i])
                total += height
            }
            best = maxOf(best, total)
        }
        return best
    }
}
```

```swift
class Solution {
    func maximumSumOfHeights(_ heights: [Int]) -> Int {
        var best = 0
        for peak in heights.indices {
            var height = heights[peak]
            var total = height
            for i in (0..<peak).reversed() {
                height = min(height, heights[i])
                total += height
            }
            height = heights[peak]
            for i in (peak + 1)..<heights.count {
                height = min(height, heights[i])
                total += height
            }
            best = max(best, total)
        }
        return best
    }
}
```

```rust
impl Solution {
    pub fn maximum_sum_of_heights(heights: Vec<i32>) -> i64 {
        let mut best = 0;
        for (peak, &cap) in heights.iter().enumerate() {
            let mut height = cap;
            let mut total = i64::from(cap);
            for &h in heights[..peak].iter().rev() {
                height = height.min(h);
                total += i64::from(height);
            }
            height = cap;
            for &h in &heights[peak + 1..] {
                height = height.min(h);
                total += i64::from(height);
            }
            best = best.max(total);
        }
        best
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[]} heights
     * @return {number}
     */
    maximumSumOfHeights(heights: number[]): number {
        let best = 0;
        for (let peak = 0; peak < heights.length; peak++) {
            let height = heights[peak];
            let total = height;
            for (let i = peak - 1; i >= 0; i--) {
                height = Math.min(height, heights[i]);
                total += height;
            }
            height = heights[peak];
            for (let i = peak + 1; i < heights.length; i++) {
                height = Math.min(height, heights[i]);
                total += height;
            }
            best = Math.max(best, total);
        }
        return best;
    }
}
```

::tabs-end

### Time & Space Complexity

- Each of the $n$ choices visits $n$ towers, giving $O(n^2)$ time.
- The running minimum, sum and best answer use $O(1)$ auxiliary space.

---

## 2. Combine Equal Heights With a Monotonic Stack

### Intuition

The first approach recomputes the same stretches of skyline many times. Instead, sweep through the array from left to right and treat each new tower as the peak of the prefix seen so far. The previous towers already form a nondecreasing sequence. If the new tower is shorter than some of them, only the taller blocks at the right end must come down.

A stack entry stores the height of a block and the number of towers it represents. The block heights stay nondecreasing. Keep a running sum so an entire block can be removed at once.

For `[4,6,2,5]`, the first two prefix sums are `4` and `10`. When the height `2` arrives, both earlier blocks must shrink. Replace them with a block of three towers of height `2`, giving a sum of `6`. The last tower can stand at `5`, giving a sum of `11`.

Repeat the sweep from the other end. For each possible peak, we now know the best total on each side, including that peak.

| Peak index | Left sum | Right sum | Combined sum |
| --- | --- | --- | --- |
| 0 | 4 | 12 | 12 |
| 1 | 10 | 10 | 14 |
| 2 | 6 | 4 | 8 |
| 3 | 11 | 5 | 11 |

### Algorithm

1. Start a sweep with an empty stack and a running total of zero.
2. At each index, begin a new block of width one. Pop taller blocks, subtract their contributions from the total and add their widths to the new block.
3. Push the new block, add its height times its width, and accumulate the running total at this index.
4. Repeat in reverse using a fresh stack and total.
5. Subtract each peak's height once because both sweeps counted it. Return the largest result.

::tabs-start

```python
class Solution:
    def maximumSumOfHeights(self, heights: List[int]) -> int:
        n = len(heights)
        totals = [0] * n
        for indices in (range(n), range(n - 1, -1, -1)):
            stack = []
            total = 0
            for i in indices:
                height, width = heights[i], 1
                while stack and stack[-1][0] > height:
                    old, size = stack.pop()
                    total -= old * size
                    width += size
                stack.append((height, width))
                total += height * width
                totals[i] += total
        return max(totals[i] - heights[i] for i in range(n))
```

```java
class Solution {
    public long maximumSumOfHeights(int[] heights) {
        int n = heights.length;
        long[] totals = new long[n];
        long best = 0;
        for (int pass = 0; pass < 2; pass++) {
            Deque<int[]> stack = new ArrayDeque<>();
            long sum = 0;
            for (int j = 0; j < n; j++) {
                int i = pass == 0 ? j : n - 1 - j;
                int h = heights[i], width = 1;
                while (!stack.isEmpty() && stack.peek()[0] > h) {
                    int[] block = stack.pop();
                    sum -= (long)block[0] * block[1];
                    width += block[1];
                }
                stack.push(new int[]{h, width});
                sum += (long)h * width;
                totals[i] += sum;
                if (pass == 1) best = Math.max(best, totals[i] - h);
            }
        }
        return best;
    }
}
```

```cpp
class Solution {
public:
    long long maximumSumOfHeights(vector<int>& heights) {
        int n = heights.size();
        vector<long long> totals(n);
        long long best = 0;
        for (int pass = 0; pass < 2; ++pass) {
            vector<pair<int, int>> blocks;
            long long sum = 0;
            for (int j = 0; j < n; ++j) {
                int i = pass == 0 ? j : n - 1 - j;
                int h = heights[i], width = 1;
                while (!blocks.empty() && blocks.back().first > h) {
                    auto [old, size] = blocks.back();
                    blocks.pop_back();
                    sum -= 1LL * old * size;
                    width += size;
                }
                blocks.emplace_back(h, width);
                sum += 1LL * h * width;
                totals[i] += sum;
                if (pass == 1) best = max(best, totals[i] - h);
            }
        }
        return best;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[]} heights
     * @return {number}
     */
    maximumSumOfHeights(heights) {
        const n = heights.length;
        const totals = new Array(n).fill(0);
        let best = 0;
        for (let pass = 0; pass < 2; pass++) {
            const stack = [];
            let sum = 0;
            for (let j = 0; j < n; j++) {
                const i = pass === 0 ? j : n - 1 - j;
                const h = heights[i];
                let width = 1;
                while (stack.length && stack[stack.length - 1][0] > h) {
                    const [old, size] = stack.pop();
                    sum -= old * size;
                    width += size;
                }
                stack.push([h, width]);
                sum += h * width;
                totals[i] += sum;
                if (pass === 1) best = Math.max(best, totals[i] - h);
            }
        }
        return best;
    }
}
```

```csharp
public class Solution {
    public long MaximumSumOfHeights(int[] heights) {
        int n = heights.Length;
        long[] totals = new long[n];
        long best = 0;
        for (int pass = 0; pass < 2; pass++) {
            var stack = new Stack<int[]>();
            long sum = 0;
            for (int j = 0; j < n; j++) {
                int i = pass == 0 ? j : n - 1 - j;
                int h = heights[i], width = 1;
                while (stack.Count > 0 && stack.Peek()[0] > h) {
                    int[] block = stack.Pop();
                    sum -= (long)block[0] * block[1];
                    width += block[1];
                }
                stack.Push(new int[]{h, width});
                sum += (long)h * width;
                totals[i] += sum;
                if (pass == 1) best = Math.Max(best, totals[i] - h);
            }
        }
        return best;
    }
}
```

```go
func maximumSumOfHeights(heights []int) int64 {
    n := len(heights)
    totals := make([]int64, n)
    var best int64
    for pass := 0; pass < 2; pass++ {
        stack := [][2]int{}
        var sum int64
        for j := 0; j < n; j++ {
            i := j
            if pass == 1 { i = n - 1 - j }
            h, width := heights[i], 1
            for len(stack) > 0 && stack[len(stack)-1][0] > h {
                block := stack[len(stack)-1]
                stack = stack[:len(stack)-1]
                sum -= int64(block[0]) * int64(block[1])
                width += block[1]
            }
            stack = append(stack, [2]int{h, width})
            sum += int64(h) * int64(width)
            totals[i] += sum
            if score := totals[i] - int64(h); pass == 1 && score > best {
                best = score
            }
        }
    }
    return best
}
```

```kotlin
class Solution {
    fun maximumSumOfHeights(heights: IntArray): Long {
        val n = heights.size
        val totals = LongArray(n)
        var best = 0L
        repeat(2) { pass ->
            val stack = mutableListOf<Pair<Int, Int>>()
            var sum = 0L
            for (j in 0 until n) {
                val i = if (pass == 0) j else n - 1 - j
                val h = heights[i]
                var width = 1
                while (stack.isNotEmpty() && stack.last().first > h) {
                    val (old, size) = stack.removeAt(stack.lastIndex)
                    sum -= old.toLong() * size
                    width += size
                }
                stack.add(h to width)
                sum += h.toLong() * width
                totals[i] += sum
                if (pass == 1) best = maxOf(best, totals[i] - h)
            }
        }
        return best
    }
}
```

```swift
class Solution {
    func maximumSumOfHeights(_ heights: [Int]) -> Int {
        let n = heights.count
        var totals = Array(repeating: 0, count: n)
        var best = 0
        for pass in 0..<2 {
            var stack: [(Int, Int)] = []
            var sum = 0
            for j in 0..<n {
                let i = pass == 0 ? j : n - 1 - j
                let h = heights[i]
                var width = 1
                while let (old, size) = stack.last, old > h {
                    stack.removeLast()
                    sum -= old * size
                    width += size
                }
                stack.append((h, width))
                sum += h * width
                totals[i] += sum
                if pass == 1 { best = max(best, totals[i] - h) }
            }
        }
        return best
    }
}
```

```rust
impl Solution {
    pub fn maximum_sum_of_heights(heights: Vec<i32>) -> i64 {
        let n = heights.len();
        let mut totals = vec![0_i64; n];
        let mut best = 0;
        for pass in 0..2 {
            let mut stack: Vec<(i64, i64)> = Vec::new();
            let mut sum = 0;
            for j in 0..n {
                let i = if pass == 0 { j } else { n - 1 - j };
                let h = i64::from(heights[i]);
                let mut width = 1;
                while let Some(&(old, size)) = stack.last() {
                    if old <= h { break; }
                    stack.pop();
                    sum -= old * size;
                    width += size;
                }
                stack.push((h, width));
                sum += h * width;
                totals[i] += sum;
                if pass == 1 { best = best.max(totals[i] - h); }
            }
        }
        best
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[]} heights
     * @return {number}
     */
    maximumSumOfHeights(heights: number[]): number {
        const n = heights.length;
        const totals = new Array(n).fill(0);
        let best = 0;
        for (let pass = 0; pass < 2; pass++) {
            const stack: number[][] = [];
            let sum = 0;
            for (let j = 0; j < n; j++) {
                const i = pass === 0 ? j : n - 1 - j;
                const h = heights[i];
                let width = 1;
                while (stack.length && stack[stack.length - 1][0] > h) {
                    const [old, size] = stack.pop()!;
                    sum -= old * size;
                    width += size;
                }
                stack.push([h, width]);
                sum += h * width;
                totals[i] += sum;
                if (pass === 1) best = Math.max(best, totals[i] - h);
            }
        }
        return best;
    }
}
```

::tabs-end

### Time & Space Complexity

- Each block enters and leaves the stack at most once per sweep, giving $O(n)$ time.
- The stack and accumulated totals use $O(n)$ space.

---

## Common Pitfalls

### Carrying the left minimum into the right sweep

When trying one peak at a time, start both directions from the peak's height. A low cap on the left has no effect on towers to its right.

### Assuming that the tallest tower is the best peak

For `[8,1,5,5,5]`, keeping the first tower as the peak gives `12`. A plateau of height `5` at the end gives `17`.

### Overflowing the total

A thousand towers of height $10^9$ have sum $10^{12}$. In languages with fixed-width integers, use a 64-bit sum and widen before multiplying a block's height by its width.
