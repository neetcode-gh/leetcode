## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Arrays** - Reading a sorted array by index and relating an index to how many elements lie to its right
- **Binary Search** - Finding the first position where a condition becomes true in a sorted array

---

## 1. Linear Scan

### Intuition

Because `citations` is sorted in non-decreasing order, the papers from index `i` to the end are exactly the `n - i` most cited ones, and the smallest of them is `citations[i]`. So if `citations[i] >= n - i`, then `n - i` papers have at least `n - i` citations each, and `h = n - i` is achievable.

The earlier we find such an `i`, the larger `n - i` is. So we scan from the left and return `n - i` at the first index that satisfies the condition. If no index does, the h-index is `0`.

For `citations = [0,1,3,5,6]`, `n = 5`: index `0` needs `0 >= 5`, index `1` needs `1 >= 4`, index `2` needs `3 >= 3`, which holds, so the answer is `3`.

### Algorithm

1. Let `n` be the length of `citations`.
2. For each index `i` from `0` to `n - 1`:
    - If `citations[i] >= n - i`, return `n - i`.
3. Return `0`.

::tabs-start

```python
class Solution:
    def hIndex(self, citations: List[int]) -> int:
        n = len(citations)

        for i in range(n):
            if citations[i] >= n - i:
                return n - i

        return 0
```

```java
public class Solution {
    public int hIndex(int[] citations) {
        int n = citations.length;

        for (int i = 0; i < n; i++) {
            if (citations[i] >= n - i) {
                return n - i;
            }
        }

        return 0;
    }
}
```

```cpp
class Solution {
public:
    int hIndex(vector<int>& citations) {
        int n = citations.size();

        for (int i = 0; i < n; i++) {
            if (citations[i] >= n - i) {
                return n - i;
            }
        }

        return 0;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[]} citations
     * @return {number}
     */
    hIndex(citations) {
        const n = citations.length;

        for (let i = 0; i < n; i++) {
            if (citations[i] >= n - i) {
                return n - i;
            }
        }

        return 0;
    }
}
```

```csharp
public class Solution {
    public int HIndex(int[] citations) {
        int n = citations.Length;

        for (int i = 0; i < n; i++) {
            if (citations[i] >= n - i) {
                return n - i;
            }
        }

        return 0;
    }
}
```

```go
func hIndex(citations []int) int {
    n := len(citations)

    for i := 0; i < n; i++ {
        if citations[i] >= n-i {
            return n - i
        }
    }

    return 0
}
```

```kotlin
class Solution {
    fun hIndex(citations: IntArray): Int {
        val n = citations.size

        for (i in 0 until n) {
            if (citations[i] >= n - i) {
                return n - i
            }
        }

        return 0
    }
}
```

```swift
class Solution {
    func hIndex(_ citations: [Int]) -> Int {
        let n = citations.count

        for i in 0..<n {
            if citations[i] >= n - i {
                return n - i
            }
        }

        return 0
    }
}
```

```rust
impl Solution {
    pub fn h_index(citations: Vec<i32>) -> i32 {
        let n = citations.len();

        for i in 0..n {
            if citations[i] >= (n - i) as i32 {
                return (n - i) as i32;
            }
        }

        0
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[]} citations
     * @return {number}
     */
    hIndex(citations: number[]): number {
        const n = citations.length;

        for (let i = 0; i < n; i++) {
            if (citations[i] >= n - i) {
                return n - i;
            }
        }

        return 0;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n)$
- Space complexity: $O(1)$

> Where $n$ is the length of `citations`.

---

## 2. Binary Search

### Intuition

The condition `citations[i] >= n - i` is monotonic. As `i` grows, `citations[i]` can only stay the same or increase (the array is sorted), while `n - i` strictly decreases. So once the condition becomes true at some index, it stays true for every later index.

That means the indices form a block of `false` followed by a block of `true`, and we want the first `true`. Binary search finds it in $O(\log n)$ time. If the first index where the condition holds is `l`, the answer is `n - l`. When the condition never holds, `l` ends at `n` and the answer is `0`, so no special case is needed.

### Algorithm

1. Set `l = 0` and `r = n - 1`.
2. While `l <= r`:
    - Compute `mid = l + (r - l) / 2`.
    - If `citations[mid] >= n - mid`, the condition holds here, so look for an earlier index: set `r = mid - 1`.
    - Otherwise set `l = mid + 1`.
3. Return `n - l`.

::tabs-start

```python
class Solution:
    def hIndex(self, citations: List[int]) -> int:
        n = len(citations)
        l, r = 0, n - 1

        while l <= r:
            mid = l + (r - l) // 2
            if citations[mid] >= n - mid:
                r = mid - 1
            else:
                l = mid + 1

        return n - l
```

```java
public class Solution {
    public int hIndex(int[] citations) {
        int n = citations.length;
        int l = 0, r = n - 1;

        while (l <= r) {
            int mid = l + (r - l) / 2;
            if (citations[mid] >= n - mid) {
                r = mid - 1;
            } else {
                l = mid + 1;
            }
        }

        return n - l;
    }
}
```

```cpp
class Solution {
public:
    int hIndex(vector<int>& citations) {
        int n = citations.size();
        int l = 0, r = n - 1;

        while (l <= r) {
            int mid = l + (r - l) / 2;
            if (citations[mid] >= n - mid) {
                r = mid - 1;
            } else {
                l = mid + 1;
            }
        }

        return n - l;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[]} citations
     * @return {number}
     */
    hIndex(citations) {
        const n = citations.length;
        let l = 0, r = n - 1;

        while (l <= r) {
            const mid = l + Math.floor((r - l) / 2);
            if (citations[mid] >= n - mid) {
                r = mid - 1;
            } else {
                l = mid + 1;
            }
        }

        return n - l;
    }
}
```

```csharp
public class Solution {
    public int HIndex(int[] citations) {
        int n = citations.Length;
        int l = 0, r = n - 1;

        while (l <= r) {
            int mid = l + (r - l) / 2;
            if (citations[mid] >= n - mid) {
                r = mid - 1;
            } else {
                l = mid + 1;
            }
        }

        return n - l;
    }
}
```

```go
func hIndex(citations []int) int {
    n := len(citations)
    l, r := 0, n-1

    for l <= r {
        mid := l + (r-l)/2
        if citations[mid] >= n-mid {
            r = mid - 1
        } else {
            l = mid + 1
        }
    }

    return n - l
}
```

```kotlin
class Solution {
    fun hIndex(citations: IntArray): Int {
        val n = citations.size
        var l = 0
        var r = n - 1

        while (l <= r) {
            val mid = l + (r - l) / 2
            if (citations[mid] >= n - mid) {
                r = mid - 1
            } else {
                l = mid + 1
            }
        }

        return n - l
    }
}
```

```swift
class Solution {
    func hIndex(_ citations: [Int]) -> Int {
        let n = citations.count
        var l = 0
        var r = n - 1

        while l <= r {
            let mid = l + (r - l) / 2
            if citations[mid] >= n - mid {
                r = mid - 1
            } else {
                l = mid + 1
            }
        }

        return n - l
    }
}
```

```rust
impl Solution {
    pub fn h_index(citations: Vec<i32>) -> i32 {
        let n = citations.len() as i32;
        let (mut l, mut r) = (0i32, n - 1);

        while l <= r {
            let mid = l + (r - l) / 2;
            if citations[mid as usize] >= n - mid {
                r = mid - 1;
            } else {
                l = mid + 1;
            }
        }

        n - l
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[]} citations
     * @return {number}
     */
    hIndex(citations: number[]): number {
        const n = citations.length;
        let l = 0, r = n - 1;

        while (l <= r) {
            const mid = l + Math.floor((r - l) / 2);
            if (citations[mid] >= n - mid) {
                r = mid - 1;
            } else {
                l = mid + 1;
            }
        }

        return n - l;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(\log n)$
- Space complexity: $O(1)$

> Where $n$ is the length of `citations`.

---

## Common Pitfalls

### Returning the Citation Value Instead of the Count

The h-index is a count of papers, not a citation number. When the condition holds at index `i`, the answer is `n - i`, not `citations[i]`. For `[0,5,6]` the condition first holds at `i = 1`, so the answer is `3 - 1 = 2`, not `citations[1] = 5`.

### Comparing Against the Wrong Count

At index `i`, the papers from `i` to the end number `n - i`. Using `n - i - 1` or `n - i + 1` shifts the answer by one on many inputs, such as `[1]`, where the answer must be `1`.

### Forgetting the No-Match Case

If every paper has too few citations, as in `[0]` or `[0,0]`, the condition never holds. The binary search then ends with `l = n`, so `n - l = 0` is correct without a special case. Reading `citations[l]` after the loop, though, would go out of bounds.
