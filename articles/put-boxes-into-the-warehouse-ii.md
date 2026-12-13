## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Greedy Algorithms** - Matching constrained resources optimally by ordering choices
- **Prefix & Suffix Extremes** - Tracking running minimums from both ends of an array
- **Two Pointers** - Shrinking a valid range from both ends simultaneously
- **Sorting** - Ordering elements to enable linear greedy matching

---

## 1. Effective Room Heights + Sorting

### Intuition

A box can only reach room `i` if it is no taller than every room along the path from whichever entrance it enters. From the left entrance, the tallest box that can reach room `i` is bounded by `min(warehouse[0..i])`. From the right entrance, it is bounded by `min(warehouse[i..m-1])`. Since we may push boxes from either side, the true effective capacity of room `i` is the maximum of those two limits.

Because we can always insert deeper boxes before shallower ones on each side, any subset of boxes that fits into these effective capacities can be placed without blocking each other. Sorting both `boxes` and `capacity` in ascending order lets us greedily match the smallest remaining box with the smallest room that can hold it.

### Algorithm

1. Copy `warehouse` into an array `capacity` of length `m`.
2. Scan left to right so that `capacity[i]` holds the prefix minimum `min(warehouse[0..i])`.
3. Scan right to left maintaining the suffix minimum `rightMin = min(warehouse[i..m-1])`, and update `capacity[i] = max(capacity[i], rightMin)`.
4. Sort both `boxes` and `capacity` in ascending order.
5. Maintain a box pointer `i = 0`. Iterate through each room height `h` in `capacity`:
    - If `i < len(boxes)` and `boxes[i] <= h`, increment `i`.
6. Return `i`.

::tabs-start

```python
class Solution:
    def maxBoxesInWarehouse(self, boxes: List[int], warehouse: List[int]) -> int:
        m = len(warehouse)
        capacity = warehouse[:]
        for i in range(1, m):
            capacity[i] = min(capacity[i], capacity[i - 1])

        right_min = warehouse[-1]
        for i in range(m - 1, -1, -1):
            right_min = min(right_min, warehouse[i])
            capacity[i] = max(capacity[i], right_min)

        boxes.sort()
        capacity.sort()

        res = 0
        for h in capacity:
            if res < len(boxes) and boxes[res] <= h:
                res += 1
        return res
```

```java
public class Solution {
    public int maxBoxesInWarehouse(int[] boxes, int[] warehouse) {
        int m = warehouse.length;
        int[] capacity = warehouse.clone();
        for (int i = 1; i < m; i++) {
            capacity[i] = Math.min(capacity[i], capacity[i - 1]);
        }

        int rightMin = warehouse[m - 1];
        for (int i = m - 1; i >= 0; i--) {
            rightMin = Math.min(rightMin, warehouse[i]);
            capacity[i] = Math.max(capacity[i], rightMin);
        }

        Arrays.sort(boxes);
        Arrays.sort(capacity);

        int res = 0;
        for (int h : capacity) {
            if (res < boxes.length && boxes[res] <= h) {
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
    int maxBoxesInWarehouse(vector<int>& boxes, vector<int>& warehouse) {
        int m = warehouse.size();
        vector<int> capacity = warehouse;
        for (int i = 1; i < m; i++) {
            capacity[i] = min(capacity[i], capacity[i - 1]);
        }

        int rightMin = warehouse[m - 1];
        for (int i = m - 1; i >= 0; i--) {
            rightMin = min(rightMin, warehouse[i]);
            capacity[i] = max(capacity[i], rightMin);
        }

        sort(boxes.begin(), boxes.end());
        sort(capacity.begin(), capacity.end());

        int res = 0;
        for (int h : capacity) {
            if (res < (int)boxes.size() && boxes[res] <= h) {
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
     * @param {number[]} boxes
     * @param {number[]} warehouse
     * @return {number}
     */
    maxBoxesInWarehouse(boxes, warehouse) {
        const m = warehouse.length;
        const capacity = warehouse.slice();
        for (let i = 1; i < m; i++) {
            capacity[i] = Math.min(capacity[i], capacity[i - 1]);
        }

        let rightMin = warehouse[m - 1];
        for (let i = m - 1; i >= 0; i--) {
            rightMin = Math.min(rightMin, warehouse[i]);
            capacity[i] = Math.max(capacity[i], rightMin);
        }

        boxes.sort((a, b) => a - b);
        capacity.sort((a, b) => a - b);

        let res = 0;
        for (const h of capacity) {
            if (res < boxes.length && boxes[res] <= h) {
                res++;
            }
        }
        return res;
    }
}
```

```csharp
public class Solution {
    public int MaxBoxesInWarehouse(int[] boxes, int[] warehouse) {
        int m = warehouse.Length;
        int[] capacity = (int[])warehouse.Clone();
        for (int i = 1; i < m; i++) {
            capacity[i] = Math.Min(capacity[i], capacity[i - 1]);
        }

        int rightMin = warehouse[m - 1];
        for (int i = m - 1; i >= 0; i--) {
            rightMin = Math.Min(rightMin, warehouse[i]);
            capacity[i] = Math.Max(capacity[i], rightMin);
        }

        Array.Sort(boxes);
        Array.Sort(capacity);

        int res = 0;
        foreach (int h in capacity) {
            if (res < boxes.Length && boxes[res] <= h) {
                res++;
            }
        }
        return res;
    }
}
```

```go
func maxBoxesInWarehouse(boxes []int, warehouse []int) int {
    m := len(warehouse)
    capacity := make([]int, m)
    copy(capacity, warehouse)
    for i := 1; i < m; i++ {
        if capacity[i-1] < capacity[i] {
            capacity[i] = capacity[i-1]
        }
    }

    rightMin := warehouse[m-1]
    for i := m - 1; i >= 0; i-- {
        if warehouse[i] < rightMin {
            rightMin = warehouse[i]
        }
        if rightMin > capacity[i] {
            capacity[i] = rightMin
        }
    }

    sort.Ints(boxes)
    sort.Ints(capacity)

    res := 0
    for _, h := range capacity {
        if res < len(boxes) && boxes[res] <= h {
            res++
        }
    }
    return res
}
```

```kotlin
class Solution {
    fun maxBoxesInWarehouse(boxes: IntArray, warehouse: IntArray): Int {
        val m = warehouse.size
        val capacity = warehouse.clone()
        for (i in 1 until m) {
            capacity[i] = minOf(capacity[i], capacity[i - 1])
        }

        var rightMin = warehouse[m - 1]
        for (i in m - 1 downTo 0) {
            rightMin = minOf(rightMin, warehouse[i])
            capacity[i] = maxOf(capacity[i], rightMin)
        }

        boxes.sort()
        capacity.sort()

        var res = 0
        for (h in capacity) {
            if (res < boxes.size && boxes[res] <= h) {
                res++
            }
        }
        return res
    }
}
```

```swift
class Solution {
    func maxBoxesInWarehouse(_ boxes: [Int], _ warehouse: [Int]) -> Int {
        let m = warehouse.count
        var capacity = warehouse
        for i in 1..<m {
            capacity[i] = min(capacity[i], capacity[i - 1])
        }

        var rightMin = warehouse[m - 1]
        for i in stride(from: m - 1, through: 0, by: -1) {
            rightMin = min(rightMin, warehouse[i])
            capacity[i] = max(capacity[i], rightMin)
        }

        let sortedBoxes = boxes.sorted()
        capacity.sort()

        var res = 0
        for h in capacity {
            if res < sortedBoxes.count && sortedBoxes[res] <= h {
                res += 1
            }
        }
        return res
    }
}
```

```rust
impl Solution {
    pub fn max_boxes_in_warehouse(mut boxes: Vec<i32>, warehouse: Vec<i32>) -> i32 {
        let m = warehouse.len();
        let mut capacity = warehouse.clone();
        for i in 1..m {
            capacity[i] = capacity[i].min(capacity[i - 1]);
        }

        let mut right_min = warehouse[m - 1];
        for i in (0..m).rev() {
            right_min = right_min.min(warehouse[i]);
            capacity[i] = capacity[i].max(right_min);
        }

        boxes.sort_unstable();
        capacity.sort_unstable();

        let mut res = 0;
        for h in capacity {
            if res < boxes.len() && boxes[res] <= h {
                res += 1;
            }
        }
        res as i32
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
        const m = warehouse.length;
        const capacity = warehouse.slice();
        for (let i = 1; i < m; i++) {
            capacity[i] = Math.min(capacity[i], capacity[i - 1]);
        }

        let rightMin = warehouse[m - 1];
        for (let i = m - 1; i >= 0; i--) {
            rightMin = Math.min(rightMin, warehouse[i]);
            capacity[i] = Math.max(capacity[i], rightMin);
        }

        boxes.sort((a, b) => a - b);
        capacity.sort((a, b) => a - b);

        let res = 0;
        for (const h of capacity) {
            if (res < boxes.length && boxes[res] <= h) {
                res++;
            }
        }
        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n \log n + m \log m)$
- Space complexity: $O(n + m)$

> Where $n$ is the number of boxes and $m$ is the number of rooms in the warehouse.

---

## 2. Sorting Boxes + Two Pointers

### Intuition

We can avoid building and sorting a separate `capacity` array by processing boxes from **tallest to shortest** and filling the warehouse from both entrances inward. Maintain two pointers `left = 0` and `right = m - 1` marking the outermost unoccupied rooms.

For each box `b` in descending order, if `b <= warehouse[left]` we assign it to the left side and advance `left`; otherwise, if `b <= warehouse[right]` we assign it to the right side and move `right` inward. Because every subsequent box is no taller than `b`, any room we have already stepped past is guaranteed to be at least as tall as all remaining boxes, so it never acts as a bottleneck for future placements. If neither entrance can admit `b`, that box cannot fit anywhere and is skipped.

### Algorithm

1. Sort `boxes` in ascending order and iterate through it from largest to smallest (or sort descending).
2. Initialize `left = 0`, `right = len(warehouse) - 1`, and `res = 0`.
3. For each box height `b` from tallest to shortest while `left <= right`:
    - If `b <= warehouse[left]`: increment `res` and `left`.
    - Else if `b <= warehouse[right]`: increment `res` and decrement `right`.
4. Return `res`.

::tabs-start

```python
class Solution:
    def maxBoxesInWarehouse(self, boxes: List[int], warehouse: List[int]) -> int:
        boxes.sort(reverse=True)
        left, right = 0, len(warehouse) - 1
        res = 0

        for b in boxes:
            if left > right:
                break
            if b <= warehouse[left]:
                res += 1
                left += 1
            elif b <= warehouse[right]:
                res += 1
                right -= 1

        return res
```

```java
public class Solution {
    public int maxBoxesInWarehouse(int[] boxes, int[] warehouse) {
        Arrays.sort(boxes);
        int left = 0, right = warehouse.length - 1;
        int res = 0;

        for (int i = boxes.length - 1; i >= 0 && left <= right; i--) {
            if (boxes[i] <= warehouse[left]) {
                res++;
                left++;
            } else if (boxes[i] <= warehouse[right]) {
                res++;
                right--;
            }
        }
        return res;
    }
}
```

```cpp
class Solution {
public:
    int maxBoxesInWarehouse(vector<int>& boxes, vector<int>& warehouse) {
        sort(boxes.begin(), boxes.end(), greater<int>());
        int left = 0, right = (int)warehouse.size() - 1;
        int res = 0;

        for (int b : boxes) {
            if (left > right) break;
            if (b <= warehouse[left]) {
                res++;
                left++;
            } else if (b <= warehouse[right]) {
                res++;
                right--;
            }
        }
        return res;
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
        boxes.sort((a, b) => b - a);
        let left = 0;
        let right = warehouse.length - 1;
        let res = 0;

        for (const b of boxes) {
            if (left > right) break;
            if (b <= warehouse[left]) {
                res++;
                left++;
            } else if (b <= warehouse[right]) {
                res++;
                right--;
            }
        }
        return res;
    }
}
```

```csharp
public class Solution {
    public int MaxBoxesInWarehouse(int[] boxes, int[] warehouse) {
        Array.Sort(boxes);
        int left = 0, right = warehouse.Length - 1;
        int res = 0;

        for (int i = boxes.Length - 1; i >= 0 && left <= right; i--) {
            if (boxes[i] <= warehouse[left]) {
                res++;
                left++;
            } else if (boxes[i] <= warehouse[right]) {
                res++;
                right--;
            }
        }
        return res;
    }
}
```

```go
func maxBoxesInWarehouse(boxes []int, warehouse []int) int {
    sort.Ints(boxes)
    left, right := 0, len(warehouse)-1
    res := 0

    for i := len(boxes) - 1; i >= 0 && left <= right; i-- {
        if boxes[i] <= warehouse[left] {
            res++
            left++
        } else if boxes[i] <= warehouse[right] {
            res++
            right--
        }
    }
    return res
}
```

```kotlin
class Solution {
    fun maxBoxesInWarehouse(boxes: IntArray, warehouse: IntArray): Int {
        boxes.sort()
        var left = 0
        var right = warehouse.size - 1
        var res = 0

        for (i in boxes.size - 1 downTo 0) {
            if (left > right) break
            if (boxes[i] <= warehouse[left]) {
                res++
                left++
            } else if (boxes[i] <= warehouse[right]) {
                res++
                right--
            }
        }
        return res
    }
}
```

```swift
class Solution {
    func maxBoxesInWarehouse(_ boxes: [Int], _ warehouse: [Int]) -> Int {
        let sortedBoxes = boxes.sorted(by: >)
        var left = 0
        var right = warehouse.count - 1
        var res = 0

        for b in sortedBoxes {
            if left > right { break }
            if b <= warehouse[left] {
                res += 1
                left += 1
            } else if b <= warehouse[right] {
                res += 1
                right -= 1
            }
        }
        return res
    }
}
```

```rust
impl Solution {
    pub fn max_boxes_in_warehouse(mut boxes: Vec<i32>, warehouse: Vec<i32>) -> i32 {
        boxes.sort_unstable();
        let mut left: i32 = 0;
        let mut right: i32 = warehouse.len() as i32 - 1;
        let mut res = 0;

        for &b in boxes.iter().rev() {
            if left > right {
                break;
            }
            if b <= warehouse[left as usize] {
                res += 1;
                left += 1;
            } else if b <= warehouse[right as usize] {
                res += 1;
                right -= 1;
            }
        }
        res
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
        boxes.sort((a, b) => b - a);
        let left = 0;
        let right = warehouse.length - 1;
        let res = 0;

        for (const b of boxes) {
            if (left > right) break;
            if (b <= warehouse[left]) {
                res++;
                left++;
            } else if (b <= warehouse[right]) {
                res++;
                right--;
            }
        }
        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n \log n + m)$
- Space complexity: $O(1)$ or $O(n)$ depending on the sorting algorithm.

> Where $n$ is the number of boxes and $m$ is the number of rooms in the warehouse.

---

## Common Pitfalls

### Computing Prefix Minimum Only From the Left

Unlike *Put Boxes Into the Warehouse I*, boxes can enter from either end here. Taking only `min(warehouse[0..i])` misses rooms that are reachable from the right entrance despite a low room to their left; each room's effective capacity is `max(prefixMin[i], suffixMin[i])`.

### Overwriting `warehouse` Before Computing the Suffix Minimum

If you overwrite `warehouse` in place during the left-to-right prefix pass and then reuse it in the right-to-left pass, the suffix minimums are corrupted by left-side bottlenecks. Always compute the suffix minimum using the original `warehouse` heights (or use the two-pointer approach without modifying `warehouse`).

### Failing to Stop When `left > right` in Two Pointers

When there are more boxes than rooms, the two pointers `left` and `right` can cross before all boxes are inspected. Always check `left <= right` before placing another box, and avoid decrementing an unsigned index below zero in languages like Rust.
