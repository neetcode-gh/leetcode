## 1. Simulation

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
