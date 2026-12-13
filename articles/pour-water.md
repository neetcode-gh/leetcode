## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Array Traversal** - Scanning left and right from a starting index while enforcing array bounds
- **Simulation** - Translating step-by-step physical rules into an iterative loop that updates state after each unit
- **Greedy Local Search** - Tracking the nearest index that achieves the lowest reachable height along a non-increasing path

---

## 1. Simulation

### Intuition

Since each unit of water settles completely before the next unit is poured and the constraints are small (`heights.length <= 100`, `volume <= 2000`), we can simulate the process one droplet at a time. For each droplet starting at `k`, we scan left first along a non-increasing path (`heights[i + d] <= heights[i]`) and record `best` only when we step onto a strictly lower column (`heights[i + d] < heights[i]`). Updating `best` only on strict drops ensures that if the lowest reachable level is a flat plateau, the droplet settles at the column closest to `k`; if no lower column is reachable to the left, we repeat the scan to the right, and if neither side goes lower, the droplet stays at `k`.

### Algorithm

1. Repeat `volume` times for each unit of water:
   - Set `placed = false`.
   - For each direction `d` in `[-1, 1]` (left first, then right):
     - Initialize `i = k` and `best = k`.
     - While `i + d` is within `[0, n - 1]` and `heights[i + d] <= heights[i]`:
       - If `heights[i + d] < heights[i]`, update `best = i + d`.
       - Advance `i += d`.
     - If `best != k`, increment `heights[best]`, set `placed = true`, and break out of the direction loop.
   - If `placed` is still `false`, increment `heights[k]`.
2. Return the updated `heights` array.

::tabs-start

```python
class Solution:
    def pourWater(self, heights: List[int], volume: int, k: int) -> List[int]:
        n = len(heights)
        for _ in range(volume):
            placed = False
            for d in (-1, 1):
                i = best = k
                while 0 <= i + d < n and heights[i + d] <= heights[i]:
                    if heights[i + d] < heights[i]:
                        best = i + d
                    i += d
                if best != k:
                    heights[best] += 1
                    placed = True
                    break
            if not placed:
                heights[k] += 1
        return heights
```

```java
public class Solution {
    public int[] pourWater(int[] heights, int volume, int k) {
        int n = heights.length;
        int[] dirs = {-1, 1};
        for (int v = 0; v < volume; v++) {
            boolean placed = false;
            for (int d : dirs) {
                int i = k, best = k;
                while (i + d >= 0 && i + d < n && heights[i + d] <= heights[i]) {
                    if (heights[i + d] < heights[i]) {
                        best = i + d;
                    }
                    i += d;
                }
                if (best != k) {
                    heights[best]++;
                    placed = true;
                    break;
                }
            }
            if (!placed) {
                heights[k]++;
            }
        }
        return heights;
    }
}
```

```cpp
class Solution {
public:
    vector<int> pourWater(vector<int>& heights, int volume, int k) {
        int n = heights.size();
        for (int v = 0; v < volume; v++) {
            bool placed = false;
            for (int d : {-1, 1}) {
                int i = k, best = k;
                while (i + d >= 0 && i + d < n && heights[i + d] <= heights[i]) {
                    if (heights[i + d] < heights[i]) {
                        best = i + d;
                    }
                    i += d;
                }
                if (best != k) {
                    heights[best]++;
                    placed = true;
                    break;
                }
            }
            if (!placed) {
                heights[k]++;
            }
        }
        return heights;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[]} heights
     * @param {number} volume
     * @param {number} k
     * @return {number[]}
     */
    pourWater(heights, volume, k) {
        const n = heights.length;
        for (let v = 0; v < volume; v++) {
            let placed = false;
            for (const d of [-1, 1]) {
                let i = k,
                    best = k;
                while (i + d >= 0 && i + d < n && heights[i + d] <= heights[i]) {
                    if (heights[i + d] < heights[i]) {
                        best = i + d;
                    }
                    i += d;
                }
                if (best !== k) {
                    heights[best]++;
                    placed = true;
                    break;
                }
            }
            if (!placed) {
                heights[k]++;
            }
        }
        return heights;
    }
}
```

```csharp
public class Solution {
    public int[] PourWater(int[] heights, int volume, int k) {
        int n = heights.Length;
        int[] dirs = { -1, 1 };
        for (int v = 0; v < volume; v++) {
            bool placed = false;
            foreach (int d in dirs) {
                int i = k, best = k;
                while (i + d >= 0 && i + d < n && heights[i + d] <= heights[i]) {
                    if (heights[i + d] < heights[i]) {
                        best = i + d;
                    }
                    i += d;
                }
                if (best != k) {
                    heights[best]++;
                    placed = true;
                    break;
                }
            }
            if (!placed) {
                heights[k]++;
            }
        }
        return heights;
    }
}
```

```go
func pourWater(heights []int, volume int, k int) []int {
    n := len(heights)
    for v := 0; v < volume; v++ {
        placed := false
        for _, d := range []int{-1, 1} {
            i, best := k, k
            for i+d >= 0 && i+d < n && heights[i+d] <= heights[i] {
                if heights[i+d] < heights[i] {
                    best = i + d
                }
                i += d
            }
            if best != k {
                heights[best]++
                placed = true
                break
            }
        }
        if !placed {
            heights[k]++
        }
    }
    return heights
}
```

```kotlin
class Solution {
    fun pourWater(heights: IntArray, volume: Int, k: Int): IntArray {
        val n = heights.size
        repeat(volume) {
            var placed = false
            for (d in intArrayOf(-1, 1)) {
                var i = k
                var best = k
                while (i + d >= 0 && i + d < n && heights[i + d] <= heights[i]) {
                    if (heights[i + d] < heights[i]) {
                        best = i + d
                    }
                    i += d
                }
                if (best != k) {
                    heights[best]++
                    placed = true
                    break
                }
            }
            if (!placed) {
                heights[k]++
            }
        }
        return heights
    }
}
```

```swift
class Solution {
    func pourWater(_ heights: [Int], _ volume: Int, _ k: Int) -> [Int] {
        var heights = heights
        let n = heights.count
        for _ in 0..<volume {
            var placed = false
            for d in [-1, 1] {
                var i = k, best = k
                while i + d >= 0 && i + d < n && heights[i + d] <= heights[i] {
                    if heights[i + d] < heights[i] {
                        best = i + d
                    }
                    i += d
                }
                if best != k {
                    heights[best] += 1
                    placed = true
                    break
                }
            }
            if !placed {
                heights[k] += 1
            }
        }
        return heights
    }
}
```

```rust
impl Solution {
    pub fn pour_water(heights: Vec<i32>, volume: i32, k: i32) -> Vec<i32> {
        let mut heights = heights;
        let n = heights.len() as i32;
        for _ in 0..volume {
            let mut placed = false;
            for d in [-1, 1] {
                let (mut i, mut best) = (k, k);
                while i + d >= 0
                    && i + d < n
                    && heights[(i + d) as usize] <= heights[i as usize]
                {
                    if heights[(i + d) as usize] < heights[i as usize] {
                        best = i + d;
                    }
                    i += d;
                }
                if best != k {
                    heights[best as usize] += 1;
                    placed = true;
                    break;
                }
            }
            if !placed {
                heights[k as usize] += 1;
            }
        }
        heights
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[]} heights
     * @param {number} volume
     * @param {number} k
     * @return {number[]}
     */
    pourWater(heights: number[], volume: number, k: number): number[] {
        const n = heights.length;
        for (let v = 0; v < volume; v++) {
            let placed = false;
            for (const d of [-1, 1]) {
                let i = k,
                    best = k;
                while (i + d >= 0 && i + d < n && heights[i + d] <= heights[i]) {
                    if (heights[i + d] < heights[i]) {
                        best = i + d;
                    }
                    i += d;
                }
                if (best !== k) {
                    heights[best]++;
                    placed = true;
                    break;
                }
            }
            if (!placed) {
                heights[k]++;
            }
        }
        return heights;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(v * n)$
- Space complexity: $O(1)$ extra space.

> Where $n$ is the length of the array $heights$ and $v$ is the volume of water.

---

## Common Pitfalls

### Updating `best` on Equal Heights

A droplet is allowed to travel across equal-height columns (`heights[i + d] <= heights[i]`) in search of a lower column beyond them, so the `while` condition must use `<=`. However, `best` must only update on a strict drop (`heights[i + d] < heights[i]`); updating on `<=` pushes the droplet to the far edge of a plateau instead of the nearest position to `k`.

### Stopping at the First Lower Column

Stopping as soon as a single column lower than `heights[k]` is found ignores deeper columns reachable farther in the same direction. Continue scanning as long as the terrain does not rise (`heights[i + d] <= heights[i]`), updating `best` each time a strictly lower level is reached.

### Comparing Against `heights[k]` Instead of `heights[i]`

Checking `heights[i + d] <= heights[k]` allows water to climb uphill over an intermediate barrier to reach a lower column beyond it. Always compare the next column against the current column `heights[i]` so the droplet never moves uphill.
