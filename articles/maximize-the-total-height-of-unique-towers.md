## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Sorting** - Processing the towers from the largest limit to the smallest
- **Greedy Algorithms** - Giving each tower the tallest height that is still available
- **Hash Sets** - Remembering which heights are already taken

---

## 1. Greedy with a Hash Set

### Intuition

Every tower wants to be as tall as possible. If we handle the towers from the largest limit to the smallest, each tower can take the tallest height not above its limit that no earlier tower has used. Any height a tower with a smaller limit can use is also open to a tower with a larger limit. If a solution gave a smaller-limit tower a taller height than a larger-limit tower, swapping the two heights would keep both within their limits and keep the total the same, so letting the larger limits pick first loses nothing.

To find that height, we start at the limit and walk down one unit at a time while the height is in a hash set of used heights. If we walk down to `0`, the tower has no valid height and the answer is `-1`.

This is correct, but the walk-down can be long. With many towers sharing a huge limit, each one walks over every height taken by the towers before it, so the total work grows quadratically.

### Algorithm

1. Sort `maximumHeight` in descending order and create an empty set `used`.
2. For each limit in that order:
    - Set `height = limit`.
    - While `height > 0` and `height` is in `used`, decrease `height` by `1`.
    - If `height == 0`, return `-1`.
    - Add `height` to `used` and to the running `total`.
3. Return `total`.

::tabs-start

```python
class Solution:
    def maximumTotalSum(self, maximumHeight: List[int]) -> int:
        used = set()
        total = 0

        for limit in sorted(maximumHeight, reverse=True):
            height = limit
            while height > 0 and height in used:
                height -= 1
            if height <= 0:
                return -1
            used.add(height)
            total += height

        return total
```

```java
public class Solution {
    public long maximumTotalSum(int[] maximumHeight) {
        int[] heights = maximumHeight.clone();
        Arrays.sort(heights);
        Set<Integer> used = new HashSet<>();
        long total = 0;

        for (int i = heights.length - 1; i >= 0; i--) {
            int height = heights[i];
            while (height > 0 && used.contains(height)) {
                height--;
            }
            if (height <= 0) {
                return -1;
            }
            used.add(height);
            total += height;
        }

        return total;
    }
}
```

```cpp
class Solution {
public:
    long long maximumTotalSum(vector<int>& maximumHeight) {
        vector<int> heights = maximumHeight;
        sort(heights.rbegin(), heights.rend());
        unordered_set<int> used;
        long long total = 0;

        for (int limit : heights) {
            int height = limit;
            while (height > 0 && used.count(height)) {
                height--;
            }
            if (height <= 0) {
                return -1;
            }
            used.insert(height);
            total += height;
        }

        return total;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[]} maximumHeight
     * @return {number}
     */
    maximumTotalSum(maximumHeight) {
        const heights = [...maximumHeight].sort((a, b) => b - a);
        const used = new Set();
        let total = 0;

        for (const limit of heights) {
            let height = limit;
            while (height > 0 && used.has(height)) {
                height--;
            }
            if (height <= 0) {
                return -1;
            }
            used.add(height);
            total += height;
        }

        return total;
    }
}
```

```csharp
public class Solution {
    public long MaximumTotalSum(int[] maximumHeight) {
        int[] heights = (int[])maximumHeight.Clone();
        Array.Sort(heights);
        HashSet<int> used = new HashSet<int>();
        long total = 0;

        for (int i = heights.Length - 1; i >= 0; i--) {
            int height = heights[i];
            while (height > 0 && used.Contains(height)) {
                height--;
            }
            if (height <= 0) {
                return -1;
            }
            used.Add(height);
            total += height;
        }

        return total;
    }
}
```

```go
func maximumTotalSum(maximumHeight []int) int64 {
    heights := append([]int(nil), maximumHeight...)
    sort.Sort(sort.Reverse(sort.IntSlice(heights)))
    used := make(map[int]bool)
    var total int64

    for _, limit := range heights {
        height := limit
        for height > 0 && used[height] {
            height--
        }
        if height <= 0 {
            return -1
        }
        used[height] = true
        total += int64(height)
    }

    return total
}
```

```kotlin
class Solution {
    fun maximumTotalSum(maximumHeight: IntArray): Long {
        val used = HashSet<Int>()
        var total = 0L

        for (limit in maximumHeight.sortedDescending()) {
            var height = limit
            while (height > 0 && height in used) {
                height--
            }
            if (height <= 0) {
                return -1
            }
            used.add(height)
            total += height
        }

        return total
    }
}
```

```swift
class Solution {
    func maximumTotalSum(_ maximumHeight: [Int]) -> Int {
        var used = Set<Int>()
        var total = 0

        for limit in maximumHeight.sorted(by: >) {
            var height = limit
            while height > 0 && used.contains(height) {
                height -= 1
            }
            if height <= 0 {
                return -1
            }
            used.insert(height)
            total += height
        }

        return total
    }
}
```

```rust
impl Solution {
    pub fn maximum_total_sum(maximum_height: Vec<i32>) -> i64 {
        let mut heights = maximum_height;
        heights.sort_unstable_by(|a, b| b.cmp(a));
        let mut used: HashSet<i32> = HashSet::new();
        let mut total: i64 = 0;

        for limit in heights {
            let mut height = limit;
            while height > 0 && used.contains(&height) {
                height -= 1;
            }
            if height <= 0 {
                return -1;
            }
            used.insert(height);
            total += height as i64;
        }

        total
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[]} maximumHeight
     * @return {number}
     */
    maximumTotalSum(maximumHeight: number[]): number {
        const heights = [...maximumHeight].sort((a, b) => b - a);
        const used = new Set<number>();
        let total = 0;

        for (const limit of heights) {
            let height = limit;
            while (height > 0 && used.has(height)) {
                height--;
            }
            if (height <= 0) {
                return -1;
            }
            used.add(height);
            total += height;
        }

        return total;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n^2)$
- Space complexity: $O(n)$

> Where $n$ is the length of `maximumHeight`. Each walk-down passes only heights that are already used, so it takes at most $n$ steps.

---

## 2. Sorting and Greedy

### Intuition

After sorting in descending order, we never need a set. The tower processed just before the current one holds the smallest height used so far, and every earlier tower has a larger height. So the tallest height the current tower can take is the smaller of its own limit and one less than the previous tower's height.

For `[4, 6, 6, 2]`, the sorted order is `[6, 6, 4, 2]`. The heights become `6`, `5`, `4` and `2`, which sum to `17`. For `[5, 1, 1]`, the sorted order is `[5, 1, 1]`, and the third tower would need height `0`, so the answer is `-1`.

### Algorithm

1. Sort `maximumHeight` in descending order.
2. Set `previous` to a value larger than any limit, and `total = 0`.
3. For each limit in that order:
    - Set `height = min(limit, previous - 1)`.
    - If `height <= 0`, return `-1`.
    - Add `height` to `total` and set `previous = height`.
4. Return `total`.

::tabs-start

```python
class Solution:
    def maximumTotalSum(self, maximumHeight: List[int]) -> int:
        total = 0
        previous = float('inf')
        for limit in sorted(maximumHeight, reverse=True):
            height = min(limit, previous - 1)
            if height <= 0:
                return -1
            total += height
            previous = height
        return total
```

```java
class Solution {
    public long maximumTotalSum(int[] maximumHeight) {
        int[] heights = maximumHeight.clone();
        Arrays.sort(heights);
        long total = 0;
        int previous = Integer.MAX_VALUE;
        for (int i = heights.length - 1; i >= 0; i--) {
            int height = Math.min(heights[i], previous - 1);
            if (height <= 0) {
                return -1;
            }
            total += height;
            previous = height;
        }
        return total;
    }
}
```

```cpp
class Solution {
public:
    long long maximumTotalSum(vector<int>& maximumHeight) {
        vector<int> heights = maximumHeight;
        sort(heights.rbegin(), heights.rend());
        long long total = 0;
        int previous = INT_MAX;
        for (int limit : heights) {
            int height = min(limit, previous - 1);
            if (height <= 0) {
                return -1;
            }
            total += height;
            previous = height;
        }
        return total;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[]} maximumHeight
     * @return {number}
     */
    maximumTotalSum(maximumHeight) {
        const heights = [...maximumHeight].sort((a, b) => b - a);
        let total = 0;
        let previous = Infinity;
        for (const limit of heights) {
            const height = Math.min(limit, previous - 1);
            if (height <= 0) {
                return -1;
            }
            total += height;
            previous = height;
        }
        return total;
    }
}
```

```csharp
public class Solution {
    public long MaximumTotalSum(int[] maximumHeight) {
        int[] heights = (int[]) maximumHeight.Clone();
        Array.Sort(heights);
        long total = 0;
        int previous = int.MaxValue;
        for (int i = heights.Length - 1; i >= 0; i--) {
            int height = Math.Min(heights[i], previous - 1);
            if (height <= 0) {
                return -1;
            }
            total += height;
            previous = height;
        }
        return total;
    }
}
```

```go
func maximumTotalSum(maximumHeight []int) int64 {
    heights := append([]int(nil), maximumHeight...)
    sort.Sort(sort.Reverse(sort.IntSlice(heights)))
    var total int64
    previous := math.MaxInt64
    for _, limit := range heights {
        height := limit
        if previous-1 < height {
            height = previous - 1
        }
        if height <= 0 {
            return -1
        }
        total += int64(height)
        previous = height
    }
    return total
}
```

```kotlin
class Solution {
    fun maximumTotalSum(maximumHeight: IntArray): Long {
        var total = 0L
        var previous = Int.MAX_VALUE
        for (limit in maximumHeight.sortedDescending()) {
            val height = minOf(limit, previous - 1)
            if (height <= 0) {
                return -1
            }
            total += height
            previous = height
        }
        return total
    }
}
```

```swift
class Solution {
    func maximumTotalSum(_ maximumHeight: [Int]) -> Int {
        var total = 0
        var previous = Int.max
        for limit in maximumHeight.sorted(by: >) {
            let height = min(limit, previous - 1)
            if height <= 0 {
                return -1
            }
            total += height
            previous = height
        }
        return total
    }
}
```

```rust
impl Solution {
    pub fn maximum_total_sum(maximum_height: Vec<i32>) -> i64 {
        let mut heights = maximum_height;
        heights.sort_unstable_by(|a, b| b.cmp(a));
        let mut total: i64 = 0;
        let mut previous = i32::MAX;
        for limit in heights {
            let height = limit.min(previous - 1);
            if height <= 0 {
                return -1;
            }
            total += height as i64;
            previous = height;
        }
        total
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[]} maximumHeight
     * @return {number}
     */
    maximumTotalSum(maximumHeight: number[]): number {
        const heights = [...maximumHeight].sort((a, b) => b - a);
        let total = 0;
        let previous = Infinity;
        for (const limit of heights) {
            const height = Math.min(limit, previous - 1);
            if (height <= 0) {
                return -1;
            }
            total += height;
            previous = height;
        }
        return total;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n \log n)$
- Space complexity: $O(n)$

> Where $n$ is the length of `maximumHeight`.

---

## Common Pitfalls

### Allowing Equal Heights

Heights must be strictly decreasing along the sorted order. Using `min(limit, previous)` instead of `min(limit, previous - 1)` lets two towers share a height, which breaks the uniqueness rule. For `[3, 3, 3]` this would return `9` instead of `6`.

### Overflowing the Total

The sum can reach about $10^5 \cdot 10^9 = 10^{14}$, which does not fit in a 32-bit integer. Use a 64-bit type for `total`, as the return types in this problem already suggest.

### Forgetting to Return -1

A height of `0` or below is never allowed. If `min(limit, previous - 1)` reaches `0`, there are more towers than distinct positive heights available under the limits, so the answer is `-1` and not a smaller sum.
