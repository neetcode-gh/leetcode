## Prerequisites

- **Greedy Algorithms** — Choosing the highest legal tower at each position for a fixed peak
- **Monotonic Stacks** — Removing a suffix of entries that exceed a new limit

---

## 1. Monotonic Stack

### Intuition

Pick a peak at index `i`. We can safely give it its maximum height. Moving away from the peak, each tower can be as high as the smaller of its own limit and the height of the previous tower. Choosing a shorter tower would reduce the total and could only restrict the towers farther away.

We could build this mountain for every peak, but most of the work would repeat. Consider just the left half, including the peak. When we extend it by a new tower of height `h`, every tower taller than `h` must come down to `h`. These towers form one suffix because the heights rise toward the peak.

Store blocks of towers as `(height, width)` pairs on a stack. When a new limit cuts down a suffix, pop its blocks, subtract their areas from the running sum and combine their widths with the new tower. Push the combined block and add its area.

For `[4, 2, 7, 4, 6]`, the first tower starts at `4`. The next limit of `2` turns the first two towers into a single block of width two and height two. Appending `7` gives a left total of `11`. A scan from the other end gives a right total of `15` at that same peak, from `[7, 4, 4]`. Both halves include the peak, so the mountain totals `11 + 15 - 7 = 19`.

### Algorithm

1. Initialize an array `totals` of zeros.
2. Scan from left to right with an empty stack and a running total of zero.
3. At each index, start a block of width one. Pop every taller block, subtract its area and add its width to the new block.
4. Push the new block, add its area to the running total and accumulate that total into `totals[i]`.
5. Start with a fresh stack and repeat from right to left.
6. Return the largest value of `totals[i] - maxHeights[i]` across all possible peaks.

::tabs-start

```python
class Solution:
    def maximumSumOfHeights(self, maxHeights: List[int]) -> int:
        n = len(maxHeights)
        totals = [0] * n
        for indices in (range(n), range(n - 1, -1, -1)):
            stack = []
            total = 0
            for i in indices:
                height, width = maxHeights[i], 1
                while stack and stack[-1][0] > height:
                    old, size = stack.pop()
                    total -= old * size
                    width += size
                stack.append((height, width))
                total += height * width
                totals[i] += total
        return max(totals[i] - maxHeights[i] for i in range(n))
```

```java
class Solution {
    public long maximumSumOfHeights(int[] maxHeights) {
        int n = maxHeights.length;
        long[] totals = new long[n];
        long best = 0;
        for (int pass = 0; pass < 2; pass++) {
            Deque<int[]> stack = new ArrayDeque<>();
            long sum = 0;
            for (int j = 0; j < n; j++) {
                int i = pass == 0 ? j : n - 1 - j;
                int h = maxHeights[i], width = 1;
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
    long long maximumSumOfHeights(vector<int>& maxHeights) {
        int n = maxHeights.size();
        vector<long long> totals(n);
        long long best = 0;
        for (int pass = 0; pass < 2; ++pass) {
            vector<pair<int, int>> blocks;
            long long sum = 0;
            for (int j = 0; j < n; ++j) {
                int i = pass == 0 ? j : n - 1 - j;
                int h = maxHeights[i], width = 1;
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
     * @param {number[]} maxHeights
     * @return {number}
     */
    maximumSumOfHeights(maxHeights) {
        const n = maxHeights.length;
        const totals = new Array(n).fill(0);
        let best = 0;
        for (let pass = 0; pass < 2; pass++) {
            const stack = [];
            let sum = 0;
            for (let j = 0; j < n; j++) {
                const i = pass === 0 ? j : n - 1 - j;
                const h = maxHeights[i];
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
    public long MaximumSumOfHeights(int[] maxHeights) {
        int n = maxHeights.Length;
        long[] totals = new long[n];
        long best = 0;
        for (int pass = 0; pass < 2; pass++) {
            var stack = new Stack<int[]>();
            long sum = 0;
            for (int j = 0; j < n; j++) {
                int i = pass == 0 ? j : n - 1 - j;
                int h = maxHeights[i], width = 1;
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
func maximumSumOfHeights(maxHeights []int) int64 {
    n := len(maxHeights)
    totals := make([]int64, n)
    var best int64
    for pass := 0; pass < 2; pass++ {
        stack := [][2]int{}
        var sum int64
        for j := 0; j < n; j++ {
            i := j
            if pass == 1 { i = n - 1 - j }
            h, width := maxHeights[i], 1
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
    fun maximumSumOfHeights(maxHeights: IntArray): Long {
        val n = maxHeights.size
        val totals = LongArray(n)
        var best = 0L
        repeat(2) { pass ->
            val stack = mutableListOf<Pair<Int, Int>>()
            var sum = 0L
            for (j in 0 until n) {
                val i = if (pass == 0) j else n - 1 - j
                val h = maxHeights[i]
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
    func maximumSumOfHeights(_ maxHeights: [Int]) -> Int {
        let n = maxHeights.count
        var totals = Array(repeating: 0, count: n)
        var best = 0
        for pass in 0..<2 {
            var stack: [(Int, Int)] = []
            var sum = 0
            for j in 0..<n {
                let i = pass == 0 ? j : n - 1 - j
                let h = maxHeights[i]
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
    pub fn maximum_sum_of_heights(max_heights: Vec<i32>) -> i64 {
        let n = max_heights.len();
        let mut totals = vec![0_i64; n];
        let mut best = 0;
        for pass in 0..2 {
            let mut stack: Vec<(i64, i64)> = Vec::new();
            let mut sum = 0;
            for j in 0..n {
                let i = if pass == 0 { j } else { n - 1 - j };
                let h = i64::from(max_heights[i]);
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
     * @param {number[]} maxHeights
     * @return {number}
     */
    maximumSumOfHeights(maxHeights: number[]): number {
        const n = maxHeights.length;
        const totals = new Array(n).fill(0);
        let best = 0;
        for (let pass = 0; pass < 2; pass++) {
            const stack: number[][] = [];
            let sum = 0;
            for (let j = 0; j < n; j++) {
                const i = pass === 0 ? j : n - 1 - j;
                const h = maxHeights[i];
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

- Each of the $n$ towers creates one block per pass. Each block is popped at most once, giving $O(n)$ time.
- The stack and totals array use $O(n)$ extra space.

---

## Common Pitfalls

### Losing the Width of a Popped Block

One stack entry can represent many towers. Add its entire width to the new block when you lower it.

### Overflowing Before Adding to the Total

The area of a block can reach $10^{14}$. In fixed-width languages, make sure the multiplication itself uses 64-bit arithmetic.
