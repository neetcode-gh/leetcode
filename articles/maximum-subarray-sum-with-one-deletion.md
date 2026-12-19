## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Kadane's Algorithm** - Tracking the best subarray sum that ends at each index
- **Dynamic Programming** - Defining states for "no deletion used" and "one deletion used" and transitioning between them
- **Prefix and Suffix Arrays** - Precomputing values from both directions so they can be combined at any split point

---

## 1. Dynamic Programming (Prefix and Suffix Arrays)

### Intuition

Without any deletion, the answer is the classic maximum subarray sum: for each index, keep the best sum of a subarray that ends there. Now suppose we delete the element at index `i`. The remaining elements are the part of the subarray to the left of `i` and the part to its right, and both parts must touch `i`'s neighbors (otherwise the deletion would not be needed).

So we compute two arrays: `fromLeft[i]` is the best sum of a subarray ending at `i`, and `fromRight[i]` is the best sum of a subarray starting at `i`. Deleting `i` gives `fromLeft[i - 1] + fromRight[i + 1]`. Not deleting anything gives `fromLeft[i]`. The answer is the maximum over all of these candidates. Because each side is non-empty, at least one element always remains.

### Algorithm

1. Create arrays `fromLeft` and `fromRight` of size `n`.
2. Set `fromLeft[0] = arr[0]` and for each `i` from `1` to `n - 1`, set `fromLeft[i] = max(fromLeft[i - 1] + arr[i], arr[i])`.
3. Set `fromRight[n - 1] = arr[n - 1]` and for each `i` from `n - 2` down to `0`, set `fromRight[i] = max(fromRight[i + 1] + arr[i], arr[i])`.
4. Initialize `res` with the maximum value in `fromLeft` (no deletion).
5. For each `i` from `1` to `n - 2`, update `res = max(res, fromLeft[i - 1] + fromRight[i + 1])`.
6. Return `res`.

::tabs-start

```python
class Solution:
    def maximumSum(self, arr: List[int]) -> int:
        n = len(arr)
        from_left = [0] * n
        from_right = [0] * n

        from_left[0] = arr[0]
        for i in range(1, n):
            from_left[i] = max(from_left[i - 1] + arr[i], arr[i])

        from_right[n - 1] = arr[n - 1]
        for i in range(n - 2, -1, -1):
            from_right[i] = max(from_right[i + 1] + arr[i], arr[i])

        res = max(from_left)
        for i in range(1, n - 1):
            res = max(res, from_left[i - 1] + from_right[i + 1])

        return res
```

```java
public class Solution {
    public int maximumSum(int[] arr) {
        int n = arr.length;
        int[] fromLeft = new int[n];
        int[] fromRight = new int[n];

        fromLeft[0] = arr[0];
        for (int i = 1; i < n; i++) {
            fromLeft[i] = Math.max(fromLeft[i - 1] + arr[i], arr[i]);
        }

        fromRight[n - 1] = arr[n - 1];
        for (int i = n - 2; i >= 0; i--) {
            fromRight[i] = Math.max(fromRight[i + 1] + arr[i], arr[i]);
        }

        int res = fromLeft[0];
        for (int i = 1; i < n; i++) {
            res = Math.max(res, fromLeft[i]);
        }
        for (int i = 1; i < n - 1; i++) {
            res = Math.max(res, fromLeft[i - 1] + fromRight[i + 1]);
        }

        return res;
    }
}
```

```cpp
class Solution {
public:
    int maximumSum(vector<int>& arr) {
        int n = arr.size();
        vector<int> fromLeft(n), fromRight(n);

        fromLeft[0] = arr[0];
        for (int i = 1; i < n; i++) {
            fromLeft[i] = max(fromLeft[i - 1] + arr[i], arr[i]);
        }

        fromRight[n - 1] = arr[n - 1];
        for (int i = n - 2; i >= 0; i--) {
            fromRight[i] = max(fromRight[i + 1] + arr[i], arr[i]);
        }

        int res = *max_element(fromLeft.begin(), fromLeft.end());
        for (int i = 1; i < n - 1; i++) {
            res = max(res, fromLeft[i - 1] + fromRight[i + 1]);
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
    maximumSum(arr) {
        const n = arr.length;
        const fromLeft = new Array(n).fill(0);
        const fromRight = new Array(n).fill(0);

        fromLeft[0] = arr[0];
        for (let i = 1; i < n; i++) {
            fromLeft[i] = Math.max(fromLeft[i - 1] + arr[i], arr[i]);
        }

        fromRight[n - 1] = arr[n - 1];
        for (let i = n - 2; i >= 0; i--) {
            fromRight[i] = Math.max(fromRight[i + 1] + arr[i], arr[i]);
        }

        let res = fromLeft[0];
        for (let i = 1; i < n; i++) {
            res = Math.max(res, fromLeft[i]);
        }
        for (let i = 1; i < n - 1; i++) {
            res = Math.max(res, fromLeft[i - 1] + fromRight[i + 1]);
        }

        return res;
    }
}
```

```csharp
public class Solution {
    public int MaximumSum(int[] arr) {
        int n = arr.Length;
        int[] fromLeft = new int[n];
        int[] fromRight = new int[n];

        fromLeft[0] = arr[0];
        for (int i = 1; i < n; i++) {
            fromLeft[i] = Math.Max(fromLeft[i - 1] + arr[i], arr[i]);
        }

        fromRight[n - 1] = arr[n - 1];
        for (int i = n - 2; i >= 0; i--) {
            fromRight[i] = Math.Max(fromRight[i + 1] + arr[i], arr[i]);
        }

        int res = fromLeft[0];
        for (int i = 1; i < n; i++) {
            res = Math.Max(res, fromLeft[i]);
        }
        for (int i = 1; i < n - 1; i++) {
            res = Math.Max(res, fromLeft[i - 1] + fromRight[i + 1]);
        }

        return res;
    }
}
```

```go
func maximumSum(arr []int) int {
    n := len(arr)
    fromLeft := make([]int, n)
    fromRight := make([]int, n)

    fromLeft[0] = arr[0]
    for i := 1; i < n; i++ {
        fromLeft[i] = max(fromLeft[i-1]+arr[i], arr[i])
    }

    fromRight[n-1] = arr[n-1]
    for i := n - 2; i >= 0; i-- {
        fromRight[i] = max(fromRight[i+1]+arr[i], arr[i])
    }

    res := fromLeft[0]
    for i := 1; i < n; i++ {
        res = max(res, fromLeft[i])
    }
    for i := 1; i < n-1; i++ {
        res = max(res, fromLeft[i-1]+fromRight[i+1])
    }

    return res
}
```

```kotlin
class Solution {
    fun maximumSum(arr: IntArray): Int {
        val n = arr.size
        val fromLeft = IntArray(n)
        val fromRight = IntArray(n)

        fromLeft[0] = arr[0]
        for (i in 1 until n) {
            fromLeft[i] = maxOf(fromLeft[i - 1] + arr[i], arr[i])
        }

        fromRight[n - 1] = arr[n - 1]
        for (i in n - 2 downTo 0) {
            fromRight[i] = maxOf(fromRight[i + 1] + arr[i], arr[i])
        }

        var res = fromLeft.max()
        for (i in 1 until n - 1) {
            res = maxOf(res, fromLeft[i - 1] + fromRight[i + 1])
        }

        return res
    }
}
```

```swift
class Solution {
    func maximumSum(_ arr: [Int]) -> Int {
        let n = arr.count
        var fromLeft = [Int](repeating: 0, count: n)
        var fromRight = [Int](repeating: 0, count: n)

        fromLeft[0] = arr[0]
        for i in 1..<n {
            fromLeft[i] = max(fromLeft[i - 1] + arr[i], arr[i])
        }

        fromRight[n - 1] = arr[n - 1]
        for i in stride(from: n - 2, through: 0, by: -1) {
            fromRight[i] = max(fromRight[i + 1] + arr[i], arr[i])
        }

        var res = fromLeft.max()!
        if n > 2 {
            for i in 1..<(n - 1) {
                res = max(res, fromLeft[i - 1] + fromRight[i + 1])
            }
        }

        return res
    }
}
```

```rust
impl Solution {
    pub fn maximum_sum(arr: Vec<i32>) -> i32 {
        let n = arr.len();
        let mut from_left = vec![0; n];
        let mut from_right = vec![0; n];

        from_left[0] = arr[0];
        for i in 1..n {
            from_left[i] = (from_left[i - 1] + arr[i]).max(arr[i]);
        }

        from_right[n - 1] = arr[n - 1];
        for i in (0..n - 1).rev() {
            from_right[i] = (from_right[i + 1] + arr[i]).max(arr[i]);
        }

        let mut res = *from_left.iter().max().unwrap();
        for i in 1..n.saturating_sub(1) {
            res = res.max(from_left[i - 1] + from_right[i + 1]);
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
    maximumSum(arr: number[]): number {
        const n = arr.length;
        const fromLeft: number[] = new Array(n).fill(0);
        const fromRight: number[] = new Array(n).fill(0);

        fromLeft[0] = arr[0];
        for (let i = 1; i < n; i++) {
            fromLeft[i] = Math.max(fromLeft[i - 1] + arr[i], arr[i]);
        }

        fromRight[n - 1] = arr[n - 1];
        for (let i = n - 2; i >= 0; i--) {
            fromRight[i] = Math.max(fromRight[i + 1] + arr[i], arr[i]);
        }

        let res = fromLeft[0];
        for (let i = 1; i < n; i++) {
            res = Math.max(res, fromLeft[i]);
        }
        for (let i = 1; i < n - 1; i++) {
            res = Math.max(res, fromLeft[i - 1] + fromRight[i + 1]);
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

## 2. Dynamic Programming (Space Optimized)

### Intuition

We can fold both cases into a single left-to-right pass by tracking two values for the subarray that ends at the current element:

- `noDelete`: the best sum when nothing has been deleted yet (this is plain Kadane).
- `oneDelete`: the best sum when one element has already been deleted.

When we move to a new element `x`, there are two ways to end up in the `oneDelete` state: either the deletion happened earlier and we simply append `x` (`oneDelete + x`), or `x` itself is the deleted element, so we keep the previous `noDelete` sum unchanged. `noDelete` is updated as in Kadane's algorithm. Since `oneDelete` must use the previous value of `noDelete`, it is updated first. The answer is the best of both values seen at any index.

### Algorithm

1. Initialize `noDelete = arr[0]`, `oneDelete = 0` and `res = arr[0]`.
2. For each remaining element `x`:
    - Update `oneDelete = max(oneDelete + x, noDelete)`.
    - Update `noDelete = max(noDelete + x, x)`.
    - Update `res = max(res, noDelete, oneDelete)`.
3. Return `res`.

::tabs-start

```python
class Solution:
    def maximumSum(self, arr: List[int]) -> int:
        no_delete = arr[0]
        one_delete = 0
        res = arr[0]

        for i in range(1, len(arr)):
            x = arr[i]
            one_delete = max(one_delete + x, no_delete)
            no_delete = max(no_delete + x, x)
            res = max(res, no_delete, one_delete)

        return res
```

```java
public class Solution {
    public int maximumSum(int[] arr) {
        int noDelete = arr[0];
        int oneDelete = 0;
        int res = arr[0];

        for (int i = 1; i < arr.length; i++) {
            int x = arr[i];
            oneDelete = Math.max(oneDelete + x, noDelete);
            noDelete = Math.max(noDelete + x, x);
            res = Math.max(res, Math.max(noDelete, oneDelete));
        }

        return res;
    }
}
```

```cpp
class Solution {
public:
    int maximumSum(vector<int>& arr) {
        int noDelete = arr[0];
        int oneDelete = 0;
        int res = arr[0];

        for (int i = 1; i < (int)arr.size(); i++) {
            int x = arr[i];
            oneDelete = max(oneDelete + x, noDelete);
            noDelete = max(noDelete + x, x);
            res = max({res, noDelete, oneDelete});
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
    maximumSum(arr) {
        let noDelete = arr[0];
        let oneDelete = 0;
        let res = arr[0];

        for (let i = 1; i < arr.length; i++) {
            const x = arr[i];
            oneDelete = Math.max(oneDelete + x, noDelete);
            noDelete = Math.max(noDelete + x, x);
            res = Math.max(res, noDelete, oneDelete);
        }

        return res;
    }
}
```

```csharp
public class Solution {
    public int MaximumSum(int[] arr) {
        int noDelete = arr[0];
        int oneDelete = 0;
        int res = arr[0];

        for (int i = 1; i < arr.Length; i++) {
            int x = arr[i];
            oneDelete = Math.Max(oneDelete + x, noDelete);
            noDelete = Math.Max(noDelete + x, x);
            res = Math.Max(res, Math.Max(noDelete, oneDelete));
        }

        return res;
    }
}
```

```go
func maximumSum(arr []int) int {
    noDelete := arr[0]
    oneDelete := 0
    res := arr[0]

    for i := 1; i < len(arr); i++ {
        x := arr[i]
        oneDelete = max(oneDelete+x, noDelete)
        noDelete = max(noDelete+x, x)
        res = max(res, max(noDelete, oneDelete))
    }

    return res
}
```

```kotlin
class Solution {
    fun maximumSum(arr: IntArray): Int {
        var noDelete = arr[0]
        var oneDelete = 0
        var res = arr[0]

        for (i in 1 until arr.size) {
            val x = arr[i]
            oneDelete = maxOf(oneDelete + x, noDelete)
            noDelete = maxOf(noDelete + x, x)
            res = maxOf(res, noDelete, oneDelete)
        }

        return res
    }
}
```

```swift
class Solution {
    func maximumSum(_ arr: [Int]) -> Int {
        var noDelete = arr[0]
        var oneDelete = 0
        var res = arr[0]

        for i in 1..<arr.count {
            let x = arr[i]
            oneDelete = max(oneDelete + x, noDelete)
            noDelete = max(noDelete + x, x)
            res = max(res, noDelete, oneDelete)
        }

        return res
    }
}
```

```rust
impl Solution {
    pub fn maximum_sum(arr: Vec<i32>) -> i32 {
        let mut no_delete = arr[0];
        let mut one_delete = 0;
        let mut res = arr[0];

        for &x in &arr[1..] {
            one_delete = (one_delete + x).max(no_delete);
            no_delete = (no_delete + x).max(x);
            res = res.max(no_delete).max(one_delete);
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
    maximumSum(arr: number[]): number {
        let noDelete = arr[0];
        let oneDelete = 0;
        let res = arr[0];

        for (let i = 1; i < arr.length; i++) {
            const x = arr[i];
            oneDelete = Math.max(oneDelete + x, noDelete);
            noDelete = Math.max(noDelete + x, x);
            res = Math.max(res, noDelete, oneDelete);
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

### Updating `noDelete` Before `oneDelete`

The `oneDelete` transition uses the previous `noDelete` value, which represents deleting the current element. If `noDelete` is overwritten first, `oneDelete` would pick up a sum that already includes the current element, so nothing would actually be deleted.

### Deleting an Element When Only One Remains

At least one element must stay in the subarray. For an array such as `[-1,-1,-1,-1]` the answer is `-1`, not `0`. Starting `res` from `0`, or allowing an empty subarray after a deletion, gives a wrong result for arrays that are all negative.

### Forgetting That the Deletion Is Optional

The deletion is optional, and the best subarray might not delete anything at all. In `[1,2,3,4,5]` the answer is `15`, while a forced deletion gives at most `14`, and in `[1,-2,0,3]` the deleted element `-2` is useful only because it joins two good parts. Always compare against the no-deletion case.
