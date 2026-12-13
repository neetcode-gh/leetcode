## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Binary Search** - Searching a strictly increasing sequence in $O(\log n)$ time by halving the search interval
- **Exponential Search** - Doubling an upper bound to bracket a target when the array size is unknown
- **Sentinel Values** - Handling out-of-bounds reads that return a large sentinel (`2147483647`) seamlessly inside comparisons

---

## 1. Binary Search (Fixed Upper Bound)

### Intuition

Even though the exact length of `secret` is hidden, the problem constraints guarantee `1 <= secret.length <= 10000` and `target <= 10000`. Furthermore, calling `reader.get(index)` past the end of the array does not crash—it returns `2147483647`, which is strictly greater than every possible `target`.

Because of that sentinel behavior, we can treat the hidden array as if it were padded to length `10000` with `2147483647` values, which remains sorted. Running standard binary search on `[0, 9999]` automatically moves the right pointer left whenever `mid` lands out of bounds, finding `target` or confirming its absence in at most 14 calls to `get`.

### Algorithm

1. Initialize `low = 0` and `high = 9999`.
2. While `low <= high`:
    - Compute `mid = low + (high - low) / 2` and read `val = reader.get(mid)`.
    - If `val == target`, return `mid`.
    - If `val < target`, set `low = mid + 1`.
    - Otherwise (`val > target`, including out-of-bounds `2147483647`), set `high = mid - 1`.
3. Return `-1` if the loop ends without finding `target`.

::tabs-start

```python
class Solution:
    def search(self, reader: 'ArrayReader', target: int) -> int:
        low, high = 0, 9999
        while low <= high:
            mid = (low + high) // 2
            val = reader.get(mid)
            if val == target:
                return mid
            if val < target:
                low = mid + 1
            else:
                high = mid - 1
        return -1
```

```java
public class Solution {
    public int search(ArrayReader reader, int target) {
        int low = 0, high = 9999;
        while (low <= high) {
            int mid = low + (high - low) / 2;
            int val = reader.get(mid);
            if (val == target) {
                return mid;
            }
            if (val < target) {
                low = mid + 1;
            } else {
                high = mid - 1;
            }
        }
        return -1;
    }
}
```

```cpp
class Solution {
public:
    int search(const ArrayReader& reader, int target) {
        int low = 0, high = 9999;
        while (low <= high) {
            int mid = low + (high - low) / 2;
            int val = reader.get(mid);
            if (val == target) {
                return mid;
            }
            if (val < target) {
                low = mid + 1;
            } else {
                high = mid - 1;
            }
        }
        return -1;
    }
};
```

```javascript
class Solution {
    /**
     * @param {ArrayReader} reader
     * @param {number} target
     * @return {number}
     */
    search(reader, target) {
        let low = 0;
        let high = 9999;
        while (low <= high) {
            const mid = low + Math.floor((high - low) / 2);
            const val = reader.get(mid);
            if (val === target) {
                return mid;
            }
            if (val < target) {
                low = mid + 1;
            } else {
                high = mid - 1;
            }
        }
        return -1;
    }
}
```

```csharp
public class Solution {
    public int Search(ArrayReader reader, int target) {
        int low = 0, high = 9999;
        while (low <= high) {
            int mid = low + (high - low) / 2;
            int val = reader.Get(mid);
            if (val == target) {
                return mid;
            }
            if (val < target) {
                low = mid + 1;
            } else {
                high = mid - 1;
            }
        }
        return -1;
    }
}
```

```go
func search(reader *ArrayReader, target int) int {
    low, high := 0, 9999
    for low <= high {
        mid := low + (high-low)/2
        val := reader.Get(mid)
        if val == target {
            return mid
        }
        if val < target {
            low = mid + 1
        } else {
            high = mid - 1
        }
    }
    return -1
}
```

```kotlin
class Solution {
    fun search(reader: ArrayReader, target: Int): Int {
        var low = 0
        var high = 9999
        while (low <= high) {
            val mid = low + (high - low) / 2
            val valAtMid = reader.get(mid)
            if (valAtMid == target) {
                return mid
            }
            if (valAtMid < target) {
                low = mid + 1
            } else {
                high = mid - 1
            }
        }
        return -1
    }
}
```

```swift
class Solution {
    func search(_ reader: ArrayReader, _ target: Int) -> Int {
        var low = 0
        var high = 9999
        while low <= high {
            let mid = low + (high - low) / 2
            let val = reader.get(mid)
            if val == target {
                return mid
            }
            if val < target {
                low = mid + 1
            } else {
                high = mid - 1
            }
        }
        return -1
    }
}
```

```rust
impl Solution {
    pub fn search(reader: &ArrayReader, target: i32) -> i32 {
        let (mut low, mut high) = (0, 9999);
        while low <= high {
            let mid = low + (high - low) / 2;
            let val = reader.get(mid);
            if val == target {
                return mid;
            }
            if val < target {
                low = mid + 1;
            } else {
                high = mid - 1;
            }
        }
        -1
    }
}
```

```typescript
class Solution {
    /**
     * @param {ArrayReader} reader
     * @param {number} target
     * @return {number}
     */
    search(reader: ArrayReader, target: number): number {
        let low = 0;
        let high = 9999;
        while (low <= high) {
            const mid = low + Math.floor((high - low) / 2);
            const val = reader.get(mid);
            if (val === target) {
                return mid;
            }
            if (val < target) {
                low = mid + 1;
            } else {
                high = mid - 1;
            }
        }
        return -1;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(\log M)$
- Space complexity: $O(1)$

> Where $M = 10000$ is the maximum possible length of `secret`.

---

## 2. Exponential Search + Binary Search

### Intuition

Relying on a hardcoded upper bound `9999` only works when the maximum array length is known in advance. To handle a truly unbounded sorted array in $O(\log T)$ time—where $T$ is the index of `target`—we first find an enclosing interval `[low, high]` by starting at `low = 0, high = 1` and doubling `high` while `reader.get(high) < target`.

Each time `reader.get(high) < target`, we know `target` cannot appear at or before `high`, so we can safely advance `low = high` and double `high`. Once `reader.get(high) >= target` (either because `secret[high] >= target` or because `high` went past the end and returned `2147483647`), `target` is guaranteed to lie inside `[low, high]` if it exists, and standard binary search finishes the lookup in $O(\log T)$ steps.

### Algorithm

1. Initialize `low = 0` and `high = 1`.
2. While `reader.get(high) < target`:
    - Set `low = high`.
    - Double `high` (`high *= 2`).
3. Run standard binary search on `[low, high]`:
    - Compute `mid = low + (high - low) / 2` and read `val = reader.get(mid)`.
    - If `val == target`, return `mid`.
    - If `val < target`, set `low = mid + 1`.
    - Otherwise, set `high = mid - 1`.
4. Return `-1` if `target` is not found.

::tabs-start

```python
class Solution:
    def search(self, reader: 'ArrayReader', target: int) -> int:
        low, high = 0, 1
        while reader.get(high) < target:
            low = high
            high *= 2

        while low <= high:
            mid = (low + high) // 2
            val = reader.get(mid)
            if val == target:
                return mid
            if val < target:
                low = mid + 1
            else:
                high = mid - 1

        return -1
```

```java
public class Solution {
    public int search(ArrayReader reader, int target) {
        int low = 0, high = 1;
        while (reader.get(high) < target) {
            low = high;
            high *= 2;
        }

        while (low <= high) {
            int mid = low + (high - low) / 2;
            int val = reader.get(mid);
            if (val == target) {
                return mid;
            }
            if (val < target) {
                low = mid + 1;
            } else {
                high = mid - 1;
            }
        }

        return -1;
    }
}
```

```cpp
class Solution {
public:
    int search(const ArrayReader& reader, int target) {
        int low = 0, high = 1;
        while (reader.get(high) < target) {
            low = high;
            high *= 2;
        }

        while (low <= high) {
            int mid = low + (high - low) / 2;
            int val = reader.get(mid);
            if (val == target) {
                return mid;
            }
            if (val < target) {
                low = mid + 1;
            } else {
                high = mid - 1;
            }
        }

        return -1;
    }
};
```

```javascript
class Solution {
    /**
     * @param {ArrayReader} reader
     * @param {number} target
     * @return {number}
     */
    search(reader, target) {
        let low = 0;
        let high = 1;
        while (reader.get(high) < target) {
            low = high;
            high *= 2;
        }

        while (low <= high) {
            const mid = low + Math.floor((high - low) / 2);
            const val = reader.get(mid);
            if (val === target) {
                return mid;
            }
            if (val < target) {
                low = mid + 1;
            } else {
                high = mid - 1;
            }
        }

        return -1;
    }
}
```

```csharp
public class Solution {
    public int Search(ArrayReader reader, int target) {
        int low = 0, high = 1;
        while (reader.Get(high) < target) {
            low = high;
            high *= 2;
        }

        while (low <= high) {
            int mid = low + (high - low) / 2;
            int val = reader.Get(mid);
            if (val == target) {
                return mid;
            }
            if (val < target) {
                low = mid + 1;
            } else {
                high = mid - 1;
            }
        }

        return -1;
    }
}
```

```go
func search(reader *ArrayReader, target int) int {
    low, high := 0, 1
    for reader.Get(high) < target {
        low = high
        high *= 2
    }

    for low <= high {
        mid := low + (high-low)/2
        val := reader.Get(mid)
        if val == target {
            return mid
        }
        if val < target {
            low = mid + 1
        } else {
            high = mid - 1
        }
    }

    return -1
}
```

```kotlin
class Solution {
    fun search(reader: ArrayReader, target: Int): Int {
        var low = 0
        var high = 1
        while (reader.get(high) < target) {
            low = high
            high *= 2
        }

        while (low <= high) {
            val mid = low + (high - low) / 2
            val valAtMid = reader.get(mid)
            if (valAtMid == target) {
                return mid
            }
            if (valAtMid < target) {
                low = mid + 1
            } else {
                high = mid - 1
            }
        }

        return -1
    }
}
```

```swift
class Solution {
    func search(_ reader: ArrayReader, _ target: Int) -> Int {
        var low = 0
        var high = 1
        while reader.get(high) < target {
            low = high
            high *= 2
        }

        while low <= high {
            let mid = low + (high - low) / 2
            let val = reader.get(mid)
            if val == target {
                return mid
            }
            if val < target {
                low = mid + 1
            } else {
                high = mid - 1
            }
        }

        return -1
    }
}
```

```rust
impl Solution {
    pub fn search(reader: &ArrayReader, target: i32) -> i32 {
        let (mut low, mut high) = (0, 1);
        while reader.get(high) < target {
            low = high;
            high *= 2;
        }

        while low <= high {
            let mid = low + (high - low) / 2;
            let val = reader.get(mid);
            if val == target {
                return mid;
            }
            if val < target {
                low = mid + 1;
            } else {
                high = mid - 1;
            }
        }

        -1
    }
}
```

```typescript
class Solution {
    /**
     * @param {ArrayReader} reader
     * @param {number} target
     * @return {number}
     */
    search(reader: ArrayReader, target: number): number {
        let low = 0;
        let high = 1;
        while (reader.get(high) < target) {
            low = high;
            high *= 2;
        }

        while (low <= high) {
            const mid = low + Math.floor((high - low) / 2);
            const val = reader.get(mid);
            if (val === target) {
                return mid;
            }
            if (val < target) {
                low = mid + 1;
            } else {
                high = mid - 1;
            }
        }

        return -1;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(\log T)$
- Space complexity: $O(1)$

> Where $T$ is the index of `target` in `secret` (or $O(\log n)$ in the worst case if `target` is absent, where $n$ is the length of `secret`).

---

## Common Pitfalls

### Starting Exponential Search at `high = 0`

If `high` is initialized to `0` and updated via `high *= 2`, the doubling loop gets stuck at `0` forever whenever `reader.get(0) < target`. Always initialize `high = 1` (with `low = 0`) so doubling makes strict progress on every iteration.

### Calling `reader.get(mid)` Multiple Times per Iteration

Reading `reader.get(mid)` separately in each branch (`if`, `else if`, `else`) wastes redundant calls on the reader interface. Cache the result in a local variable `val = reader.get(mid)` once per binary search iteration.

### Using Wrong Method Casing Across Languages

In C# and Go, the `ArrayReader` method is capitalized (`reader.Get(index)`), whereas in Python, Java, C++, JavaScript, TypeScript, Kotlin, Swift, and Rust it is lowercase (`reader.get(index)`). Also avoid relying on `secret` directly—always interact solely through `reader`.
