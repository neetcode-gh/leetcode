## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Arrays** - Comparing neighboring elements by index
- **Binary Search** - Narrowing a search range by deciding which half must contain the answer

---

## 1. Linear Scan

### Intuition

In a mountain array the values rise until the peak and then fall. So the peak is the first index whose value is larger than the next one. Walking from the left, we keep moving while the next value is bigger, and the first time it is not, we are standing on the peak.

Because the problem guarantees the input is a mountain, the peak is never the first or last index, and a scan always finds it before running off the end.

### Algorithm

1. Set `i = 0`.
2. While `arr[i] < arr[i + 1]`, increment `i`.
3. Return `i`.

::tabs-start

```python
class Solution:
    def peakIndexInMountainArray(self, arr: List[int]) -> int:
        i = 0
        while arr[i] < arr[i + 1]:
            i += 1
        return i
```

```java
public class Solution {
    public int peakIndexInMountainArray(int[] arr) {
        int i = 0;
        while (arr[i] < arr[i + 1]) {
            i++;
        }
        return i;
    }
}
```

```cpp
class Solution {
public:
    int peakIndexInMountainArray(vector<int>& arr) {
        int i = 0;
        while (arr[i] < arr[i + 1]) {
            i++;
        }
        return i;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[]} arr
     * @return {number}
     */
    peakIndexInMountainArray(arr) {
        let i = 0;
        while (arr[i] < arr[i + 1]) {
            i++;
        }
        return i;
    }
}
```

```csharp
public class Solution {
    public int PeakIndexInMountainArray(int[] arr) {
        int i = 0;
        while (arr[i] < arr[i + 1]) {
            i++;
        }
        return i;
    }
}
```

```go
func peakIndexInMountainArray(arr []int) int {
    i := 0
    for arr[i] < arr[i+1] {
        i++
    }
    return i
}
```

```kotlin
class Solution {
    fun peakIndexInMountainArray(arr: IntArray): Int {
        var i = 0
        while (arr[i] < arr[i + 1]) {
            i++
        }
        return i
    }
}
```

```swift
class Solution {
    func peakIndexInMountainArray(_ arr: [Int]) -> Int {
        var i = 0
        while arr[i] < arr[i + 1] {
            i += 1
        }
        return i
    }
}
```

```rust
impl Solution {
    pub fn peak_index_in_mountain_array(arr: Vec<i32>) -> i32 {
        let mut i = 0;
        while arr[i] < arr[i + 1] {
            i += 1;
        }
        i as i32
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[]} arr
     * @return {number}
     */
    peakIndexInMountainArray(arr: number[]): number {
        let i = 0;
        while (arr[i] < arr[i + 1]) {
            i++;
        }
        return i;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n)$
- Space complexity: $O(1)$

> Where $n$ is the length of `arr`.

---

## 2. Binary Search

### Intuition

Compare a middle element with its right neighbor to learn which side of the mountain we are on:

- If `arr[mid] < arr[mid + 1]`, we are on the rising slope, so the peak is strictly to the right of `mid`.
- Otherwise `arr[mid] > arr[mid + 1]` (values are strictly decreasing after the peak, so they are never equal), so we are on the falling slope or at the peak itself. The peak is at `mid` or to its left.

So we keep a range `[l, r]` that always contains the peak. In the first case we move `l` to `mid + 1`. In the second case we move `r` to `mid`, keeping `mid` because it might be the peak. When `l == r`, one index remains and it is the peak.

For `arr = [0,10,5,2]`: `mid = 1`, and `10 > 5`, so `r = 1`. Next `mid = 0`, and `0 < 10`, so `l = 1`. Now `l == r == 1`, and the answer is `1`.

### Algorithm

1. Set `l = 0` and `r = n - 1`.
2. While `l < r`:
    - Compute `mid = l + (r - l) / 2`.
    - If `arr[mid] < arr[mid + 1]`, set `l = mid + 1`.
    - Otherwise set `r = mid`.
3. Return `l`.

::tabs-start

```python
class Solution:
    def peakIndexInMountainArray(self, arr: List[int]) -> int:
        l, r = 0, len(arr) - 1

        while l < r:
            mid = l + (r - l) // 2
            if arr[mid] < arr[mid + 1]:
                l = mid + 1
            else:
                r = mid

        return l
```

```java
public class Solution {
    public int peakIndexInMountainArray(int[] arr) {
        int l = 0, r = arr.length - 1;

        while (l < r) {
            int mid = l + (r - l) / 2;
            if (arr[mid] < arr[mid + 1]) {
                l = mid + 1;
            } else {
                r = mid;
            }
        }

        return l;
    }
}
```

```cpp
class Solution {
public:
    int peakIndexInMountainArray(vector<int>& arr) {
        int l = 0, r = arr.size() - 1;

        while (l < r) {
            int mid = l + (r - l) / 2;
            if (arr[mid] < arr[mid + 1]) {
                l = mid + 1;
            } else {
                r = mid;
            }
        }

        return l;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[]} arr
     * @return {number}
     */
    peakIndexInMountainArray(arr) {
        let l = 0, r = arr.length - 1;

        while (l < r) {
            const mid = l + Math.floor((r - l) / 2);
            if (arr[mid] < arr[mid + 1]) {
                l = mid + 1;
            } else {
                r = mid;
            }
        }

        return l;
    }
}
```

```csharp
public class Solution {
    public int PeakIndexInMountainArray(int[] arr) {
        int l = 0, r = arr.Length - 1;

        while (l < r) {
            int mid = l + (r - l) / 2;
            if (arr[mid] < arr[mid + 1]) {
                l = mid + 1;
            } else {
                r = mid;
            }
        }

        return l;
    }
}
```

```go
func peakIndexInMountainArray(arr []int) int {
    l, r := 0, len(arr)-1

    for l < r {
        mid := l + (r-l)/2
        if arr[mid] < arr[mid+1] {
            l = mid + 1
        } else {
            r = mid
        }
    }

    return l
}
```

```kotlin
class Solution {
    fun peakIndexInMountainArray(arr: IntArray): Int {
        var l = 0
        var r = arr.size - 1

        while (l < r) {
            val mid = l + (r - l) / 2
            if (arr[mid] < arr[mid + 1]) {
                l = mid + 1
            } else {
                r = mid
            }
        }

        return l
    }
}
```

```swift
class Solution {
    func peakIndexInMountainArray(_ arr: [Int]) -> Int {
        var l = 0
        var r = arr.count - 1

        while l < r {
            let mid = l + (r - l) / 2
            if arr[mid] < arr[mid + 1] {
                l = mid + 1
            } else {
                r = mid
            }
        }

        return l
    }
}
```

```rust
impl Solution {
    pub fn peak_index_in_mountain_array(arr: Vec<i32>) -> i32 {
        let (mut l, mut r) = (0usize, arr.len() - 1);

        while l < r {
            let mid = l + (r - l) / 2;
            if arr[mid] < arr[mid + 1] {
                l = mid + 1;
            } else {
                r = mid;
            }
        }

        l as i32
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[]} arr
     * @return {number}
     */
    peakIndexInMountainArray(arr: number[]): number {
        let l = 0, r = arr.length - 1;

        while (l < r) {
            const mid = l + Math.floor((r - l) / 2);
            if (arr[mid] < arr[mid + 1]) {
                l = mid + 1;
            } else {
                r = mid;
            }
        }

        return l;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(\log n)$
- Space complexity: $O(1)$

> Where $n$ is the length of `arr`.

---

## Common Pitfalls

### Moving `r` Past the Peak

When `arr[mid] > arr[mid + 1]`, `mid` itself may be the peak, so it must stay in the range. Setting `r = mid - 1` can discard the answer. Use `r = mid` together with the loop condition `l < r` so the range always shrinks.

### Reading Out of Bounds at `mid + 1`

Comparing `arr[mid]` with `arr[mid + 1]` is safe only while `mid < n - 1`. With `l < r`, `mid` is always less than `r`, so `mid + 1` stays inside the array. Using `l <= r` breaks this guarantee.

### Using Linear Search When `O(log n)` Is Required

A scan for the first drop is correct but takes $O(n)$ time, which violates the stated requirement. The strict rise and fall is what lets a single neighbor comparison discard half of the range.
