## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Greedy Algorithms** - Matching constrained items optimally by processing extremes first
- **Sorting** - Ordering box heights to pair them with warehouse rooms in linear time
- **Prefix Minimums** - Computing the effective bottleneck height for every room in a single pass

---

## 1. Prefix Minimum + Greedy (Smallest Boxes First)

### Intuition

Because every box must be pushed in from the left, a box placed in room `i` must fit through every room from `0` to `i`. Therefore, the true maximum height a box can have to reach room `i` is not `warehouse[i]`, but the prefix minimum `min(warehouse[0], ..., warehouse[i])`.

These effective room heights are non-increasing from left to right, meaning the tightest rooms are at the back of the warehouse. To fit as many boxes as possible, we should place the smallest boxes into the tightest rooms at the back first, saving taller rooms near the entrance for larger boxes.

### Algorithm

1. Build an array `minHeight` of length `n` where `minHeight[i]` is the minimum height among `warehouse[0..i]`.
2. Sort `boxes` in ascending order.
3. Initialize `count = 0` (also serving as the index of the next smallest box).
4. Iterate `i` from `n - 1` down to `0`:
    - If `count < len(boxes)` and `boxes[count] <= minHeight[i]`, place the box in room `i` and increment `count`.
5. Return `count`.

::tabs-start

```python
class Solution:
    def maxBoxesInWarehouse(self, boxes: List[int], warehouse: List[int]) -> int:
        n = len(warehouse)
        minHeight = [0] * n
        minHeight[0] = warehouse[0]
        for i in range(1, n):
            minHeight[i] = min(minHeight[i - 1], warehouse[i])

        boxes.sort()
        count = 0
        for i in range(n - 1, -1, -1):
            if count < len(boxes) and boxes[count] <= minHeight[i]:
                count += 1

        return count
```

```java
class Solution {
    public int maxBoxesInWarehouse(int[] boxes, int[] warehouse) {
        int n = warehouse.length;
        int[] minHeight = new int[n];
        minHeight[0] = warehouse[0];
        for (int i = 1; i < n; i++) {
            minHeight[i] = Math.min(minHeight[i - 1], warehouse[i]);
        }

        Arrays.sort(boxes);
        int count = 0;
        for (int i = n - 1; i >= 0; i--) {
            if (count < boxes.length && boxes[count] <= minHeight[i]) {
                count++;
            }
        }

        return count;
    }
}
```

```cpp
class Solution {
public:
    int maxBoxesInWarehouse(vector<int>& boxes, vector<int>& warehouse) {
        int n = warehouse.size();
        vector<int> minHeight(n);
        minHeight[0] = warehouse[0];
        for (int i = 1; i < n; i++) {
            minHeight[i] = min(minHeight[i - 1], warehouse[i]);
        }

        sort(boxes.begin(), boxes.end());
        int count = 0;
        for (int i = n - 1; i >= 0; i--) {
            if (count < (int)boxes.size() && boxes[count] <= minHeight[i]) {
                count++;
            }
        }

        return count;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[]} boxes
     * @param {number[]} warehouse
     * @return {number}
     */
    maxBoxesInWarehouse(boxes, warehouse) {
        const n = warehouse.length;
        const minHeight = new Array(n);
        minHeight[0] = warehouse[0];
        for (let i = 1; i < n; i++) {
            minHeight[i] = Math.min(minHeight[i - 1], warehouse[i]);
        }

        boxes.sort((a, b) => a - b);
        let count = 0;
        for (let i = n - 1; i >= 0; i--) {
            if (count < boxes.length && boxes[count] <= minHeight[i]) {
                count++;
            }
        }

        return count;
    }
}
```

```csharp
public class Solution {
    public int MaxBoxesInWarehouse(int[] boxes, int[] warehouse) {
        int n = warehouse.Length;
        int[] minHeight = new int[n];
        minHeight[0] = warehouse[0];
        for (int i = 1; i < n; i++) {
            minHeight[i] = Math.Min(minHeight[i - 1], warehouse[i]);
        }

        Array.Sort(boxes);
        int count = 0;
        for (int i = n - 1; i >= 0; i--) {
            if (count < boxes.Length && boxes[count] <= minHeight[i]) {
                count++;
            }
        }

        return count;
    }
}
```

```go
func maxBoxesInWarehouse(boxes []int, warehouse []int) int {
    n := len(warehouse)
    minHeight := make([]int, n)
    minHeight[0] = warehouse[0]
    for i := 1; i < n; i++ {
        if warehouse[i] < minHeight[i-1] {
            minHeight[i] = warehouse[i]
        } else {
            minHeight[i] = minHeight[i-1]
        }
    }

    sort.Ints(boxes)
    count := 0
    for i := n - 1; i >= 0; i-- {
        if count < len(boxes) && boxes[count] <= minHeight[i] {
            count++
        }
    }

    return count
}
```

```kotlin
class Solution {
    fun maxBoxesInWarehouse(boxes: IntArray, warehouse: IntArray): Int {
        val n = warehouse.size
        val minHeight = IntArray(n)
        minHeight[0] = warehouse[0]
        for (i in 1 until n) {
            minHeight[i] = minOf(minHeight[i - 1], warehouse[i])
        }

        boxes.sort()
        var count = 0
        for (i in n - 1 downTo 0) {
            if (count < boxes.size && boxes[count] <= minHeight[i]) {
                count++
            }
        }

        return count
    }
}
```

```swift
class Solution {
    func maxBoxesInWarehouse(_ boxes: [Int], _ warehouse: [Int]) -> Int {
        let n = warehouse.count
        var minHeight = Array(repeating: 0, count: n)
        minHeight[0] = warehouse[0]
        for i in 1..<n {
            minHeight[i] = min(minHeight[i - 1], warehouse[i])
        }

        let sortedBoxes = boxes.sorted()
        var count = 0
        for i in stride(from: n - 1, through: 0, by: -1) {
            if count < sortedBoxes.count && sortedBoxes[count] <= minHeight[i] {
                count += 1
            }
        }

        return count
    }
}
```

```rust
impl Solution {
    pub fn max_boxes_in_warehouse(boxes: Vec<i32>, warehouse: Vec<i32>) -> i32 {
        let n = warehouse.len();
        let mut min_height = vec![0; n];
        min_height[0] = warehouse[0];
        for i in 1..n {
            min_height[i] = min_height[i - 1].min(warehouse[i]);
        }

        let mut boxes = boxes;
        boxes.sort_unstable();
        let mut count = 0;
        for i in (0..n).rev() {
            if count < boxes.len() && boxes[count] <= min_height[i] {
                count += 1;
            }
        }

        count as i32
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[]} boxes
     * @param {number[]} warehouse
     * @return {number}
     */
    maxBoxesInWarehouse(boxes: number[], warehouse: number[]): number {
        const n = warehouse.length;
        const minHeight: number[] = new Array(n);
        minHeight[0] = warehouse[0];
        for (let i = 1; i < n; i++) {
            minHeight[i] = Math.min(minHeight[i - 1], warehouse[i]);
        }

        boxes.sort((a, b) => a - b);
        let count = 0;
        for (let i = n - 1; i >= 0; i--) {
            if (count < boxes.length && boxes[count] <= minHeight[i]) {
                count++;
            }
        }

        return count;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(m \log m + n)$
- Space complexity: $O(n)$ for the prefix minimum array, plus $O(1)$ or $O(m)$ depending on the sorting algorithm.

> Where $m$ is the number of boxes and $n$ is the number of rooms in the warehouse.

---

## 2. Greedy Without Extra Warehouse Array (Largest Boxes First)

### Intuition

We can avoid precomputing a prefix minimum array by processing the warehouse from left to right and the boxes from tallest to shortest. When we reach a room of height `room`, any remaining box taller than `room` cannot pass through this room or reach any room beyond it, so we can permanently skip those boxes.

Because we already skipped every box taller than earlier rooms, the first remaining box with height at most `room` is guaranteed to fit through all preceding rooms as well. Since we are allowed to choose the insertion order, placing the tallest valid box at the leftmost available room always leaves smaller boxes free to be pushed deeper first.

### Algorithm

1. Sort `boxes` in ascending order and initialize a pointer `i = len(boxes) - 1` (starting from the tallest box) and `count = 0`.
2. Iterate through each `room` height in `warehouse` from left to right:
    - While `i >= 0` and `boxes[i] > room`, decrement `i` to discard boxes that cannot pass this room.
    - If `i < 0`, no more boxes can fit, so return `count`.
    - Otherwise, increment `count` and decrement `i` to mark this box as placed.
3. Return `count`.

::tabs-start

```python
class Solution:
    def maxBoxesInWarehouse(self, boxes: List[int], warehouse: List[int]) -> int:
        boxes.sort()
        i = len(boxes) - 1
        count = 0

        for room in warehouse:
            while i >= 0 and boxes[i] > room:
                i -= 1
            if i < 0:
                return count
            count += 1
            i -= 1

        return count
```

```java
class Solution {
    public int maxBoxesInWarehouse(int[] boxes, int[] warehouse) {
        Arrays.sort(boxes);
        int i = boxes.length - 1;
        int count = 0;

        for (int room : warehouse) {
            while (i >= 0 && boxes[i] > room) {
                i--;
            }
            if (i < 0) {
                return count;
            }
            count++;
            i--;
        }

        return count;
    }
}
```

```cpp
class Solution {
public:
    int maxBoxesInWarehouse(vector<int>& boxes, vector<int>& warehouse) {
        sort(boxes.begin(), boxes.end());
        int i = (int)boxes.size() - 1;
        int count = 0;

        for (int room : warehouse) {
            while (i >= 0 && boxes[i] > room) {
                i--;
            }
            if (i < 0) {
                return count;
            }
            count++;
            i--;
        }

        return count;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[]} boxes
     * @param {number[]} warehouse
     * @return {number}
     */
    maxBoxesInWarehouse(boxes, warehouse) {
        boxes.sort((a, b) => a - b);
        let i = boxes.length - 1;
        let count = 0;

        for (const room of warehouse) {
            while (i >= 0 && boxes[i] > room) {
                i--;
            }
            if (i < 0) {
                return count;
            }
            count++;
            i--;
        }

        return count;
    }
}
```

```csharp
public class Solution {
    public int MaxBoxesInWarehouse(int[] boxes, int[] warehouse) {
        Array.Sort(boxes);
        int i = boxes.Length - 1;
        int count = 0;

        foreach (int room in warehouse) {
            while (i >= 0 && boxes[i] > room) {
                i--;
            }
            if (i < 0) {
                return count;
            }
            count++;
            i--;
        }

        return count;
    }
}
```

```go
func maxBoxesInWarehouse(boxes []int, warehouse []int) int {
    sort.Ints(boxes)
    i := len(boxes) - 1
    count := 0

    for _, room := range warehouse {
        for i >= 0 && boxes[i] > room {
            i--
        }
        if i < 0 {
            return count
        }
        count++
        i--
    }

    return count
}
```

```kotlin
class Solution {
    fun maxBoxesInWarehouse(boxes: IntArray, warehouse: IntArray): Int {
        boxes.sort()
        var i = boxes.size - 1
        var count = 0

        for (room in warehouse) {
            while (i >= 0 && boxes[i] > room) {
                i--
            }
            if (i < 0) {
                return count
            }
            count++
            i--
        }

        return count
    }
}
```

```swift
class Solution {
    func maxBoxesInWarehouse(_ boxes: [Int], _ warehouse: [Int]) -> Int {
        let sortedBoxes = boxes.sorted()
        var i = sortedBoxes.count - 1
        var count = 0

        for room in warehouse {
            while i >= 0 && sortedBoxes[i] > room {
                i -= 1
            }
            if i < 0 {
                return count
            }
            count += 1
            i -= 1
        }

        return count
    }
}
```

```rust
impl Solution {
    pub fn max_boxes_in_warehouse(boxes: Vec<i32>, warehouse: Vec<i32>) -> i32 {
        let mut boxes = boxes;
        boxes.sort_unstable_by(|a, b| b.cmp(a));
        let mut i = 0;
        let mut count = 0;

        for room in warehouse {
            while i < boxes.len() && boxes[i] > room {
                i += 1;
            }
            if i == boxes.len() {
                return count;
            }
            count += 1;
            i += 1;
        }

        count
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[]} boxes
     * @param {number[]} warehouse
     * @return {number}
     */
    maxBoxesInWarehouse(boxes: number[], warehouse: number[]): number {
        boxes.sort((a, b) => a - b);
        let i = boxes.length - 1;
        let count = 0;

        for (const room of warehouse) {
            while (i >= 0 && boxes[i] > room) {
                i--;
            }
            if (i < 0) {
                return count;
            }
            count++;
            i--;
        }

        return count;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(m \log m + n)$
- Space complexity: $O(1)$ or $O(m)$ depending on the sorting algorithm.

> Where $m$ is the number of boxes and $n$ is the number of rooms in the warehouse.

---

## Common Pitfalls

### Ignoring Earlier Room Bottlenecks

Checking only whether `box <= warehouse[i]` fails when an earlier room `j < i` is shorter than `warehouse[i]`. Every box reaching room `i` must fit through `min(warehouse[0..i])`, not just `warehouse[i]` itself.

### Placing Boxes in Arbitrary Order Without Sorting

Trying to match boxes in their original input order can block smaller boxes behind taller rooms or waste tall rooms near the entrance on tiny boxes. Sorting `boxes` ensures each room gets paired optimally without missing valid placements.
