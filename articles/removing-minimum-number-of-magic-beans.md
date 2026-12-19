## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Sorting** - Ordering the bags so that "bags at least this big" forms a suffix of the array
- **Greedy Algorithms** - Choosing the final bean count among the existing bag sizes
- **Integer Overflow** - Recognizing that totals and products can exceed the 32-bit range

---

## 1. Brute Force

### Intuition

Every bag that still has beans must end with the same count, and we can only remove beans, never add them. So the final count `t` cannot be larger than the bags we keep, and it is never worse to pick `t` equal to the size of some existing bag. Choosing a value that no bag has only wastes beans.

For a chosen target `t = beans[i]`:
- Every bag smaller than `t` can't reach `t`, so it must be emptied completely.
- Every bag at least as large as `t` is trimmed down to `t`, which removes `bag - t` beans.

We try each bag size as the target, count the removed beans, and keep the smallest total.

### Algorithm

1. Initialize `res` to the total number of beans (emptying every bag is always valid).
2. For each `target` in `beans`:
    - Set `removed = 0`.
    - For each bag `b`:
        - If `b < target`, add `b` to `removed`.
        - Otherwise, add `b - target` to `removed`.
    - Update `res = min(res, removed)`.
3. Return `res`.

::tabs-start

```python
class Solution:
    def minimumRemoval(self, beans: List[int]) -> int:
        res = sum(beans)

        for target in beans:
            removed = 0
            for b in beans:
                if b < target:
                    removed += b
                else:
                    removed += b - target
            res = min(res, removed)

        return res
```

```java
public class Solution {
    public long minimumRemoval(int[] beans) {
        long res = 0;
        for (int b : beans) {
            res += b;
        }

        for (int target : beans) {
            long removed = 0;
            for (int b : beans) {
                if (b < target) {
                    removed += b;
                } else {
                    removed += b - target;
                }
            }
            res = Math.min(res, removed);
        }

        return res;
    }
}
```

```cpp
class Solution {
public:
    long long minimumRemoval(vector<int>& beans) {
        long long res = 0;
        for (int b : beans) {
            res += b;
        }

        for (int target : beans) {
            long long removed = 0;
            for (int b : beans) {
                if (b < target) {
                    removed += b;
                } else {
                    removed += b - target;
                }
            }
            res = min(res, removed);
        }

        return res;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[]} beans
     * @return {number}
     */
    minimumRemoval(beans) {
        let res = 0;
        for (const b of beans) {
            res += b;
        }

        for (const target of beans) {
            let removed = 0;
            for (const b of beans) {
                if (b < target) {
                    removed += b;
                } else {
                    removed += b - target;
                }
            }
            res = Math.min(res, removed);
        }

        return res;
    }
}
```

```csharp
public class Solution {
    public long MinimumRemoval(int[] beans) {
        long res = 0;
        foreach (int b in beans) {
            res += b;
        }

        foreach (int target in beans) {
            long removed = 0;
            foreach (int b in beans) {
                if (b < target) {
                    removed += b;
                } else {
                    removed += b - target;
                }
            }
            res = Math.Min(res, removed);
        }

        return res;
    }
}
```

```go
func minimumRemoval(beans []int) int64 {
    var res int64 = 0
    for _, b := range beans {
        res += int64(b)
    }

    for _, target := range beans {
        var removed int64 = 0
        for _, b := range beans {
            if b < target {
                removed += int64(b)
            } else {
                removed += int64(b - target)
            }
        }
        if removed < res {
            res = removed
        }
    }

    return res
}
```

```kotlin
class Solution {
    fun minimumRemoval(beans: IntArray): Long {
        var res = 0L
        for (b in beans) {
            res += b
        }

        for (target in beans) {
            var removed = 0L
            for (b in beans) {
                if (b < target) {
                    removed += b
                } else {
                    removed += b - target
                }
            }
            res = minOf(res, removed)
        }

        return res
    }
}
```

```swift
class Solution {
    func minimumRemoval(_ beans: [Int]) -> Int {
        var res = beans.reduce(0, +)

        for target in beans {
            var removed = 0
            for b in beans {
                if b < target {
                    removed += b
                } else {
                    removed += b - target
                }
            }
            res = min(res, removed)
        }

        return res
    }
}
```

```rust
impl Solution {
    pub fn minimum_removal(beans: Vec<i32>) -> i64 {
        let mut res: i64 = beans.iter().map(|&b| b as i64).sum();

        for &target in &beans {
            let mut removed: i64 = 0;
            for &b in &beans {
                if b < target {
                    removed += b as i64;
                } else {
                    removed += (b - target) as i64;
                }
            }
            res = res.min(removed);
        }

        res
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[]} beans
     * @return {number}
     */
    minimumRemoval(beans: number[]): number {
        let res = 0;
        for (const b of beans) {
            res += b;
        }

        for (const target of beans) {
            let removed = 0;
            for (const b of beans) {
                if (b < target) {
                    removed += b;
                } else {
                    removed += b - target;
                }
            }
            res = Math.min(res, removed);
        }

        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n^2)$
- Space complexity: $O(1)$

> Where $n$ is the length of `beans`.

---

## 2. Sorting

### Intuition

Instead of counting removed beans for each target, count the beans we **keep**. Sort the bags in ascending order. If the target is `beans[i]` in sorted order, every bag from index `i` onward is at least that big, so there are `n - i` bags that each keep exactly `beans[i]` beans. All the smaller bags are emptied.

So the kept total is `beans[i] * (n - i)`, and the removed total is `sum(beans) - beans[i] * (n - i)`. Minimizing the removal means maximizing the kept amount, which we can compute for every `i` in one pass over the sorted array.

### Algorithm

1. Sort `beans` in ascending order and compute `total = sum(beans)`.
2. Initialize `keep = 0`.
3. For each index `i` from `0` to `n - 1`:
    - Update `keep = max(keep, beans[i] * (n - i))`.
4. Return `total - keep`.

::tabs-start

```python
class Solution:
    def minimumRemoval(self, beans: List[int]) -> int:
        beans.sort()
        n = len(beans)
        keep = 0

        for i, b in enumerate(beans):
            keep = max(keep, b * (n - i))

        return sum(beans) - keep
```

```java
public class Solution {
    public long minimumRemoval(int[] beans) {
        Arrays.sort(beans);
        int n = beans.length;
        long total = 0;
        long keep = 0;

        for (int i = 0; i < n; i++) {
            total += beans[i];
            keep = Math.max(keep, (long) beans[i] * (n - i));
        }

        return total - keep;
    }
}
```

```cpp
class Solution {
public:
    long long minimumRemoval(vector<int>& beans) {
        sort(beans.begin(), beans.end());
        int n = beans.size();
        long long total = 0;
        long long keep = 0;

        for (int i = 0; i < n; i++) {
            total += beans[i];
            keep = max(keep, (long long)beans[i] * (n - i));
        }

        return total - keep;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[]} beans
     * @return {number}
     */
    minimumRemoval(beans) {
        beans.sort((a, b) => a - b);
        const n = beans.length;
        let total = 0;
        let keep = 0;

        for (let i = 0; i < n; i++) {
            total += beans[i];
            keep = Math.max(keep, beans[i] * (n - i));
        }

        return total - keep;
    }
}
```

```csharp
public class Solution {
    public long MinimumRemoval(int[] beans) {
        Array.Sort(beans);
        int n = beans.Length;
        long total = 0;
        long keep = 0;

        for (int i = 0; i < n; i++) {
            total += beans[i];
            keep = Math.Max(keep, (long)beans[i] * (n - i));
        }

        return total - keep;
    }
}
```

```go
func minimumRemoval(beans []int) int64 {
    sort.Ints(beans)
    n := len(beans)
    var total, keep int64

    for i, b := range beans {
        total += int64(b)
        cur := int64(b) * int64(n-i)
        if cur > keep {
            keep = cur
        }
    }

    return total - keep
}
```

```kotlin
class Solution {
    fun minimumRemoval(beans: IntArray): Long {
        beans.sort()
        val n = beans.size
        var total = 0L
        var keep = 0L

        for (i in 0 until n) {
            total += beans[i]
            keep = maxOf(keep, beans[i].toLong() * (n - i))
        }

        return total - keep
    }
}
```

```swift
class Solution {
    func minimumRemoval(_ beans: [Int]) -> Int {
        let sorted = beans.sorted()
        let n = sorted.count
        var total = 0
        var keep = 0

        for i in 0..<n {
            total += sorted[i]
            keep = max(keep, sorted[i] * (n - i))
        }

        return total - keep
    }
}
```

```rust
impl Solution {
    pub fn minimum_removal(beans: Vec<i32>) -> i64 {
        let mut beans = beans;
        beans.sort();
        let n = beans.len();
        let mut total: i64 = 0;
        let mut keep: i64 = 0;

        for i in 0..n {
            total += beans[i] as i64;
            keep = keep.max(beans[i] as i64 * (n - i) as i64);
        }

        total - keep
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[]} beans
     * @return {number}
     */
    minimumRemoval(beans: number[]): number {
        beans.sort((a, b) => a - b);
        const n = beans.length;
        let total = 0;
        let keep = 0;

        for (let i = 0; i < n; i++) {
            total += beans[i];
            keep = Math.max(keep, beans[i] * (n - i));
        }

        return total - keep;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n \log n)$
- Space complexity: $O(1)$ or $O(n)$ depending on the sorting algorithm

> Where $n$ is the length of `beans`.

---

## Common Pitfalls

### Integer Overflow

The total number of beans can reach `10^5 * 10^5 = 10^10`, and `beans[i] * (n - i)` can too. Both overflow a 32-bit integer, which is why the starters return a 64-bit type. Cast to `long` before multiplying, not after, so the product itself is computed in 64 bits.

### Forgetting That Smaller Bags Must Be Emptied

A bag smaller than the target can't be raised, and it can't stay as it is, because every nonempty bag must hold the same count. Such a bag loses all of its beans. In the brute force this is the `b < target` branch, and in the sorted version it is why only the suffix from index `i` contributes to the kept total.

### Choosing a Target That Is Not a Bag Size

It can look as if some in-between value might remove fewer beans. It never does: raising the target up to the next existing bag size keeps every bag that was kept and can only keep more beans. Checking only the existing bag sizes is enough.
