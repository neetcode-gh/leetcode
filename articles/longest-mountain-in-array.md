## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Arrays** - Scanning neighbors and tracking runs of consecutive elements
- **Prefix and Suffix Arrays** - Precomputing a value for each index from the left and from the right
- **Two Pointers** - Expanding outward from a candidate position or walking a window along the array

---

## 1. Prefix and Suffix Arrays

### Intuition

A mountain is a strictly rising run that meets a strictly falling run at a peak. If we know, for every index `i`, how many steps of strict rise lead up to it and how many steps of strict fall lead away from it, then any index with at least one rise before it and at least one fall after it is a peak, and the mountain around it has length `rise + fall + 1`.

We compute `up[i]` from left to right: it is `up[i - 1] + 1` when `arr[i - 1] < arr[i]` and `0` otherwise. We compute `down[i]` from right to left: it is `down[i + 1] + 1` when `arr[i] > arr[i + 1]` and `0` otherwise. Equal neighbors reset both counts, which is exactly what breaks a mountain.

### Algorithm

1. Create arrays `up` and `down` of size `n`, filled with `0`.
2. For each `i` from `1` to `n - 1`, if `arr[i - 1] < arr[i]`, set `up[i] = up[i - 1] + 1`.
3. For each `i` from `n - 2` down to `0`, if `arr[i] > arr[i + 1]`, set `down[i] = down[i + 1] + 1`.
4. Initialize `res = 0`. For each index `i`, if both `up[i] > 0` and `down[i] > 0`, update `res = max(res, up[i] + down[i] + 1)`.
5. Return `res`.

::tabs-start

```python
class Solution:
    def longestMountain(self, arr: List[int]) -> int:
        n = len(arr)
        up = [0] * n
        down = [0] * n

        for i in range(1, n):
            if arr[i - 1] < arr[i]:
                up[i] = up[i - 1] + 1

        for i in range(n - 2, -1, -1):
            if arr[i] > arr[i + 1]:
                down[i] = down[i + 1] + 1

        res = 0
        for i in range(n):
            if up[i] > 0 and down[i] > 0:
                res = max(res, up[i] + down[i] + 1)

        return res
```

```java
public class Solution {
    public int longestMountain(int[] arr) {
        int n = arr.length;
        int[] up = new int[n];
        int[] down = new int[n];

        for (int i = 1; i < n; i++) {
            if (arr[i - 1] < arr[i]) {
                up[i] = up[i - 1] + 1;
            }
        }

        for (int i = n - 2; i >= 0; i--) {
            if (arr[i] > arr[i + 1]) {
                down[i] = down[i + 1] + 1;
            }
        }

        int res = 0;
        for (int i = 0; i < n; i++) {
            if (up[i] > 0 && down[i] > 0) {
                res = Math.max(res, up[i] + down[i] + 1);
            }
        }

        return res;
    }
}
```

```cpp
class Solution {
public:
    int longestMountain(vector<int>& arr) {
        int n = arr.size();
        vector<int> up(n, 0), down(n, 0);

        for (int i = 1; i < n; i++) {
            if (arr[i - 1] < arr[i]) {
                up[i] = up[i - 1] + 1;
            }
        }

        for (int i = n - 2; i >= 0; i--) {
            if (arr[i] > arr[i + 1]) {
                down[i] = down[i + 1] + 1;
            }
        }

        int res = 0;
        for (int i = 0; i < n; i++) {
            if (up[i] > 0 && down[i] > 0) {
                res = max(res, up[i] + down[i] + 1);
            }
        }

        return res;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[]} arr
     * @return {number}
     */
    longestMountain(arr) {
        const n = arr.length;
        const up = new Array(n).fill(0);
        const down = new Array(n).fill(0);

        for (let i = 1; i < n; i++) {
            if (arr[i - 1] < arr[i]) {
                up[i] = up[i - 1] + 1;
            }
        }

        for (let i = n - 2; i >= 0; i--) {
            if (arr[i] > arr[i + 1]) {
                down[i] = down[i + 1] + 1;
            }
        }

        let res = 0;
        for (let i = 0; i < n; i++) {
            if (up[i] > 0 && down[i] > 0) {
                res = Math.max(res, up[i] + down[i] + 1);
            }
        }

        return res;
    }
}
```

```csharp
public class Solution {
    public int LongestMountain(int[] arr) {
        int n = arr.Length;
        int[] up = new int[n];
        int[] down = new int[n];

        for (int i = 1; i < n; i++) {
            if (arr[i - 1] < arr[i]) {
                up[i] = up[i - 1] + 1;
            }
        }

        for (int i = n - 2; i >= 0; i--) {
            if (arr[i] > arr[i + 1]) {
                down[i] = down[i + 1] + 1;
            }
        }

        int res = 0;
        for (int i = 0; i < n; i++) {
            if (up[i] > 0 && down[i] > 0) {
                res = Math.Max(res, up[i] + down[i] + 1);
            }
        }

        return res;
    }
}
```

```go
func longestMountain(arr []int) int {
    n := len(arr)
    up := make([]int, n)
    down := make([]int, n)

    for i := 1; i < n; i++ {
        if arr[i-1] < arr[i] {
            up[i] = up[i-1] + 1
        }
    }

    for i := n - 2; i >= 0; i-- {
        if arr[i] > arr[i+1] {
            down[i] = down[i+1] + 1
        }
    }

    res := 0
    for i := 0; i < n; i++ {
        if up[i] > 0 && down[i] > 0 {
            if up[i]+down[i]+1 > res {
                res = up[i] + down[i] + 1
            }
        }
    }

    return res
}
```

```kotlin
class Solution {
    fun longestMountain(arr: IntArray): Int {
        val n = arr.size
        val up = IntArray(n)
        val down = IntArray(n)

        for (i in 1 until n) {
            if (arr[i - 1] < arr[i]) {
                up[i] = up[i - 1] + 1
            }
        }

        for (i in n - 2 downTo 0) {
            if (arr[i] > arr[i + 1]) {
                down[i] = down[i + 1] + 1
            }
        }

        var res = 0
        for (i in 0 until n) {
            if (up[i] > 0 && down[i] > 0) {
                res = maxOf(res, up[i] + down[i] + 1)
            }
        }

        return res
    }
}
```

```swift
class Solution {
    func longestMountain(_ arr: [Int]) -> Int {
        let n = arr.count
        var up = Array(repeating: 0, count: n)
        var down = Array(repeating: 0, count: n)

        if n >= 2 {
            for i in 1..<n {
                if arr[i - 1] < arr[i] {
                    up[i] = up[i - 1] + 1
                }
            }

            for i in stride(from: n - 2, through: 0, by: -1) {
                if arr[i] > arr[i + 1] {
                    down[i] = down[i + 1] + 1
                }
            }
        }

        var res = 0
        for i in 0..<n {
            if up[i] > 0 && down[i] > 0 {
                res = max(res, up[i] + down[i] + 1)
            }
        }

        return res
    }
}
```

```rust
impl Solution {
    pub fn longest_mountain(arr: Vec<i32>) -> i32 {
        let n = arr.len();
        let mut up = vec![0; n];
        let mut down = vec![0; n];

        for i in 1..n {
            if arr[i - 1] < arr[i] {
                up[i] = up[i - 1] + 1;
            }
        }

        for i in (0..n.saturating_sub(1)).rev() {
            if arr[i] > arr[i + 1] {
                down[i] = down[i + 1] + 1;
            }
        }

        let mut res = 0;
        for i in 0..n {
            if up[i] > 0 && down[i] > 0 {
                res = res.max(up[i] + down[i] + 1);
            }
        }

        res
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[]} arr
     * @return {number}
     */
    longestMountain(arr: number[]): number {
        const n = arr.length;
        const up: number[] = new Array(n).fill(0);
        const down: number[] = new Array(n).fill(0);

        for (let i = 1; i < n; i++) {
            if (arr[i - 1] < arr[i]) {
                up[i] = up[i - 1] + 1;
            }
        }

        for (let i = n - 2; i >= 0; i--) {
            if (arr[i] > arr[i + 1]) {
                down[i] = down[i + 1] + 1;
            }
        }

        let res = 0;
        for (let i = 0; i < n; i++) {
            if (up[i] > 0 && down[i] > 0) {
                res = Math.max(res, up[i] + down[i] + 1);
            }
        }

        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n)$
- Space complexity: $O(n)$

> Where $n$ is the length of the array `arr`.

---

## 2. One Pass with Two Counters

### Intuition

A single left-to-right pass can track a mountain with two counters instead of arrays: `up`, the length of the current rise, and `down`, the number of falls since its peak. Walk through the array comparing each element with the one before it. A rise grows `up`, a fall grows `down`, and whenever both are positive we are standing on the way down a valid mountain, so we record `up + down + 1`.

The counters must be reset in two situations. Two equal neighbors end any mountain. A rise that comes after a fall (`down > 0`) means the previous mountain is over and a new rise is starting from the valley, so the old counts no longer apply. After the reset, the current comparison is counted into the fresh counters.

### Algorithm

1. Initialize `res = 0`, `up = 0` and `down = 0`.
2. For each index `i` from `1` to `n - 1`:
    - If `down > 0` and `arr[i - 1] < arr[i]`, or `arr[i - 1] == arr[i]`, reset `up = 0` and `down = 0`.
    - If `arr[i - 1] < arr[i]`, increment `up`. Otherwise, if `arr[i - 1] > arr[i]`, increment `down`.
    - If both `up > 0` and `down > 0`, update `res = max(res, up + down + 1)`.
3. Return `res`.

::tabs-start

```python
class Solution:
    def longestMountain(self, arr: List[int]) -> int:
        res = up = down = 0

        for i in range(1, len(arr)):
            if (down and arr[i - 1] < arr[i]) or arr[i - 1] == arr[i]:
                up = down = 0

            if arr[i - 1] < arr[i]:
                up += 1
            elif arr[i - 1] > arr[i]:
                down += 1

            if up and down:
                res = max(res, up + down + 1)

        return res
```

```java
public class Solution {
    public int longestMountain(int[] arr) {
        int res = 0, up = 0, down = 0;

        for (int i = 1; i < arr.length; i++) {
            if ((down > 0 && arr[i - 1] < arr[i]) || arr[i - 1] == arr[i]) {
                up = 0;
                down = 0;
            }

            if (arr[i - 1] < arr[i]) {
                up++;
            } else if (arr[i - 1] > arr[i]) {
                down++;
            }

            if (up > 0 && down > 0) {
                res = Math.max(res, up + down + 1);
            }
        }

        return res;
    }
}
```

```cpp
class Solution {
public:
    int longestMountain(vector<int>& arr) {
        int res = 0, up = 0, down = 0;

        for (int i = 1; i < (int)arr.size(); i++) {
            if ((down > 0 && arr[i - 1] < arr[i]) || arr[i - 1] == arr[i]) {
                up = 0;
                down = 0;
            }

            if (arr[i - 1] < arr[i]) {
                up++;
            } else if (arr[i - 1] > arr[i]) {
                down++;
            }

            if (up > 0 && down > 0) {
                res = max(res, up + down + 1);
            }
        }

        return res;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[]} arr
     * @return {number}
     */
    longestMountain(arr) {
        let res = 0, up = 0, down = 0;

        for (let i = 1; i < arr.length; i++) {
            if ((down > 0 && arr[i - 1] < arr[i]) || arr[i - 1] === arr[i]) {
                up = 0;
                down = 0;
            }

            if (arr[i - 1] < arr[i]) {
                up++;
            } else if (arr[i - 1] > arr[i]) {
                down++;
            }

            if (up > 0 && down > 0) {
                res = Math.max(res, up + down + 1);
            }
        }

        return res;
    }
}
```

```csharp
public class Solution {
    public int LongestMountain(int[] arr) {
        int res = 0, up = 0, down = 0;

        for (int i = 1; i < arr.Length; i++) {
            if ((down > 0 && arr[i - 1] < arr[i]) || arr[i - 1] == arr[i]) {
                up = 0;
                down = 0;
            }

            if (arr[i - 1] < arr[i]) {
                up++;
            } else if (arr[i - 1] > arr[i]) {
                down++;
            }

            if (up > 0 && down > 0) {
                res = Math.Max(res, up + down + 1);
            }
        }

        return res;
    }
}
```

```go
func longestMountain(arr []int) int {
    res, up, down := 0, 0, 0

    for i := 1; i < len(arr); i++ {
        if (down > 0 && arr[i-1] < arr[i]) || arr[i-1] == arr[i] {
            up, down = 0, 0
        }

        if arr[i-1] < arr[i] {
            up++
        } else if arr[i-1] > arr[i] {
            down++
        }

        if up > 0 && down > 0 && up+down+1 > res {
            res = up + down + 1
        }
    }

    return res
}
```

```kotlin
class Solution {
    fun longestMountain(arr: IntArray): Int {
        var res = 0
        var up = 0
        var down = 0

        for (i in 1 until arr.size) {
            if ((down > 0 && arr[i - 1] < arr[i]) || arr[i - 1] == arr[i]) {
                up = 0
                down = 0
            }

            if (arr[i - 1] < arr[i]) {
                up++
            } else if (arr[i - 1] > arr[i]) {
                down++
            }

            if (up > 0 && down > 0) {
                res = maxOf(res, up + down + 1)
            }
        }

        return res
    }
}
```

```swift
class Solution {
    func longestMountain(_ arr: [Int]) -> Int {
        var res = 0, up = 0, down = 0

        if arr.count < 2 {
            return 0
        }

        for i in 1..<arr.count {
            if (down > 0 && arr[i - 1] < arr[i]) || arr[i - 1] == arr[i] {
                up = 0
                down = 0
            }

            if arr[i - 1] < arr[i] {
                up += 1
            } else if arr[i - 1] > arr[i] {
                down += 1
            }

            if up > 0 && down > 0 {
                res = max(res, up + down + 1)
            }
        }

        return res
    }
}
```

```rust
impl Solution {
    pub fn longest_mountain(arr: Vec<i32>) -> i32 {
        let (mut res, mut up, mut down) = (0, 0, 0);

        for i in 1..arr.len() {
            if (down > 0 && arr[i - 1] < arr[i]) || arr[i - 1] == arr[i] {
                up = 0;
                down = 0;
            }

            if arr[i - 1] < arr[i] {
                up += 1;
            } else if arr[i - 1] > arr[i] {
                down += 1;
            }

            if up > 0 && down > 0 {
                res = res.max(up + down + 1);
            }
        }

        res
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[]} arr
     * @return {number}
     */
    longestMountain(arr: number[]): number {
        let res = 0, up = 0, down = 0;

        for (let i = 1; i < arr.length; i++) {
            if ((down > 0 && arr[i - 1] < arr[i]) || arr[i - 1] === arr[i]) {
                up = 0;
                down = 0;
            }

            if (arr[i - 1] < arr[i]) {
                up++;
            } else if (arr[i - 1] > arr[i]) {
                down++;
            }

            if (up > 0 && down > 0) {
                res = Math.max(res, up + down + 1);
            }
        }

        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n)$
- Space complexity: $O(1)$

> Where $n$ is the length of the array `arr`.

---

## Common Pitfalls

### Treating Equal Neighbors as Part of a Slope

The rise and the fall must both be strict. In `[1,3,3,5,4,1]` the pair `3, 3` is neither a rise nor a fall, so it cuts the array in two: the answer is `[3,5,4,1]` of length `4`, not a mountain that starts at the first `3`. Equal neighbors must reset the counts instead of being skipped.

### Counting a Slope That Has No Peak

A purely rising or purely falling run is not a mountain. A mountain needs at least one rise and at least one fall, which is why the length is only recorded when both `up` and `down` are positive. Without this check, an array like `[1,2,3]` would wrongly report `3`.

### Forgetting to Restart After a Valley

After a mountain's falling side, a new rise starts a different mountain that shares only the valley element. If `up` and `down` are not reset when a rise follows a fall, the old counts leak into the new mountain and the length is overcounted.

### Off-by-One in the Length

`up` and `down` count steps between elements, not elements. A mountain with `up` rising steps and `down` falling steps contains `up + down + 1` elements, because the peak is shared by both sides.
