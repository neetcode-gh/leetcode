## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Modular Arithmetic** - Two numbers sum to a multiple of `k` exactly when their remainders add up to `0` or `k`
- **Negative Remainders** - Handling the sign of `%` for negative numbers in each language
- **Frequency Counting** - Counting how many elements fall into each remainder class

---

## 1. Brute Force (Greedy Matching)

### Intuition

Only the remainder of a number modulo `k` matters for whether a pair's sum is divisible by `k`. So every element with remainder `r` can be paired with any other unused element whose remainder is `(k - r) % k`, and all such partners are interchangeable. That means a greedy strategy is safe: take the first unused element, look for any unused partner that works, and pair them. If one element ever has no partner, no valid split exists.

Searching for a partner by scanning the array each time costs $O(n)$ per element, so the whole thing is quadratic.

### Algorithm

1. Create a boolean array `used` of length `n`, all `false`.
2. For each index `i` from `0` to `n - 1` that is not yet used:
    - Scan indices `j` from `i + 1` to `n - 1` for one that is unused and has `(arr[i] + arr[j]) % k == 0`.
    - If none is found, return `false`.
    - Otherwise mark both `i` and `j` as used.
3. Return `true`.

::tabs-start

```python
class Solution:
    def canArrange(self, arr: List[int], k: int) -> bool:
        n = len(arr)
        used = [False] * n

        for i in range(n):
            if used[i]:
                continue
            used[i] = True
            found = False
            for j in range(i + 1, n):
                if not used[j] and (arr[i] + arr[j]) % k == 0:
                    used[j] = True
                    found = True
                    break
            if not found:
                return False

        return True
```

```java
public class Solution {
    public boolean canArrange(int[] arr, int k) {
        int n = arr.length;
        boolean[] used = new boolean[n];

        for (int i = 0; i < n; i++) {
            if (used[i]) {
                continue;
            }
            used[i] = true;
            boolean found = false;
            for (int j = i + 1; j < n; j++) {
                if (!used[j] && ((long) arr[i] + arr[j]) % k == 0) {
                    used[j] = true;
                    found = true;
                    break;
                }
            }
            if (!found) {
                return false;
            }
        }

        return true;
    }
}
```

```cpp
class Solution {
public:
    bool canArrange(vector<int>& arr, int k) {
        int n = arr.size();
        vector<bool> used(n, false);

        for (int i = 0; i < n; i++) {
            if (used[i]) {
                continue;
            }
            used[i] = true;
            bool found = false;
            for (int j = i + 1; j < n; j++) {
                if (!used[j] && ((long long)arr[i] + arr[j]) % k == 0) {
                    used[j] = true;
                    found = true;
                    break;
                }
            }
            if (!found) {
                return false;
            }
        }

        return true;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[]} arr
     * @param {number} k
     * @return {boolean}
     */
    canArrange(arr, k) {
        const n = arr.length;
        const used = new Array(n).fill(false);

        for (let i = 0; i < n; i++) {
            if (used[i]) {
                continue;
            }
            used[i] = true;
            let found = false;
            for (let j = i + 1; j < n; j++) {
                if (!used[j] && (arr[i] + arr[j]) % k === 0) {
                    used[j] = true;
                    found = true;
                    break;
                }
            }
            if (!found) {
                return false;
            }
        }

        return true;
    }
}
```

```csharp
public class Solution {
    public bool CanArrange(int[] arr, int k) {
        int n = arr.Length;
        bool[] used = new bool[n];

        for (int i = 0; i < n; i++) {
            if (used[i]) {
                continue;
            }
            used[i] = true;
            bool found = false;
            for (int j = i + 1; j < n; j++) {
                if (!used[j] && ((long)arr[i] + arr[j]) % k == 0) {
                    used[j] = true;
                    found = true;
                    break;
                }
            }
            if (!found) {
                return false;
            }
        }

        return true;
    }
}
```

```go
func canArrange(arr []int, k int) bool {
    n := len(arr)
    used := make([]bool, n)

    for i := 0; i < n; i++ {
        if used[i] {
            continue
        }
        used[i] = true
        found := false
        for j := i + 1; j < n; j++ {
            if !used[j] && (arr[i]+arr[j])%k == 0 {
                used[j] = true
                found = true
                break
            }
        }
        if !found {
            return false
        }
    }

    return true
}
```

```kotlin
class Solution {
    fun canArrange(arr: IntArray, k: Int): Boolean {
        val n = arr.size
        val used = BooleanArray(n)

        for (i in 0 until n) {
            if (used[i]) {
                continue
            }
            used[i] = true
            var found = false
            for (j in i + 1 until n) {
                if (!used[j] && (arr[i].toLong() + arr[j]) % k == 0L) {
                    used[j] = true
                    found = true
                    break
                }
            }
            if (!found) {
                return false
            }
        }

        return true
    }
}
```

```swift
class Solution {
    func canArrange(_ arr: [Int], _ k: Int) -> Bool {
        let n = arr.count
        var used = [Bool](repeating: false, count: n)

        for i in 0..<n {
            if used[i] {
                continue
            }
            used[i] = true
            var found = false
            var j = i + 1
            while j < n {
                if !used[j] && (arr[i] + arr[j]) % k == 0 {
                    used[j] = true
                    found = true
                    break
                }
                j += 1
            }
            if !found {
                return false
            }
        }

        return true
    }
}
```

```rust
impl Solution {
    pub fn can_arrange(arr: Vec<i32>, k: i32) -> bool {
        let n = arr.len();
        let mut used = vec![false; n];

        for i in 0..n {
            if used[i] {
                continue;
            }
            used[i] = true;
            let mut found = false;
            for j in (i + 1)..n {
                if !used[j] && (arr[i] as i64 + arr[j] as i64) % k as i64 == 0 {
                    used[j] = true;
                    found = true;
                    break;
                }
            }
            if !found {
                return false;
            }
        }

        true
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[]} arr
     * @param {number} k
     * @return {boolean}
     */
    canArrange(arr: number[], k: number): boolean {
        const n = arr.length;
        const used: boolean[] = new Array(n).fill(false);

        for (let i = 0; i < n; i++) {
            if (used[i]) {
                continue;
            }
            used[i] = true;
            let found = false;
            for (let j = i + 1; j < n; j++) {
                if (!used[j] && (arr[i] + arr[j]) % k === 0) {
                    used[j] = true;
                    found = true;
                    break;
                }
            }
            if (!found) {
                return false;
            }
        }

        return true;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n^2)$
- Space complexity: $O(n)$

> Where $n$ is the length of `arr`.

---

## 2. Remainder Frequency Count

### Intuition

Instead of searching for partners one at a time, count how many elements have each remainder. Let `cnt[r]` be the number of elements with remainder `r` after normalizing negatives into `[0, k - 1]`.

Elements with remainder `r` must pair with elements of remainder `k - r`, so for `r` and `k - r` to be fully matched we need `cnt[r] == cnt[k - r]`. Two classes pair with themselves instead: remainder `0` (since `0 + 0` is divisible by `k`) and, when `k` is even, remainder `k / 2` (since `k / 2 + k / 2 = k`). Those classes need an even count. The condition `r == k - r` picks out `k / 2`, the only other self-paired remainder.

### Algorithm

1. Create `cnt` of size `k`. For each `x` in `arr`, increment `cnt[((x % k) + k) % k]`.
2. If `cnt[0]` is odd, return `false`.
3. For each `r` from `1` to `k - 1`:
    - If `r == k - r`, return `false` when `cnt[r]` is odd.
    - Otherwise, return `false` when `cnt[r] != cnt[k - r]`.
4. Return `true`.

::tabs-start

```python
class Solution:
    def canArrange(self, arr: List[int], k: int) -> bool:
        cnt = [0] * k
        for x in arr:
            cnt[x % k] += 1

        if cnt[0] % 2 != 0:
            return False

        for r in range(1, k):
            if r == k - r:
                if cnt[r] % 2 != 0:
                    return False
            elif cnt[r] != cnt[k - r]:
                return False

        return True
```

```java
public class Solution {
    public boolean canArrange(int[] arr, int k) {
        int[] cnt = new int[k];
        for (int x : arr) {
            cnt[((x % k) + k) % k]++;
        }

        if (cnt[0] % 2 != 0) {
            return false;
        }

        for (int r = 1; r < k; r++) {
            if (r == k - r) {
                if (cnt[r] % 2 != 0) {
                    return false;
                }
            } else if (cnt[r] != cnt[k - r]) {
                return false;
            }
        }

        return true;
    }
}
```

```cpp
class Solution {
public:
    bool canArrange(vector<int>& arr, int k) {
        vector<int> cnt(k, 0);
        for (int x : arr) {
            cnt[((x % k) + k) % k]++;
        }

        if (cnt[0] % 2 != 0) {
            return false;
        }

        for (int r = 1; r < k; r++) {
            if (r == k - r) {
                if (cnt[r] % 2 != 0) {
                    return false;
                }
            } else if (cnt[r] != cnt[k - r]) {
                return false;
            }
        }

        return true;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[]} arr
     * @param {number} k
     * @return {boolean}
     */
    canArrange(arr, k) {
        const cnt = new Array(k).fill(0);
        for (const x of arr) {
            cnt[((x % k) + k) % k]++;
        }

        if (cnt[0] % 2 !== 0) {
            return false;
        }

        for (let r = 1; r < k; r++) {
            if (r === k - r) {
                if (cnt[r] % 2 !== 0) {
                    return false;
                }
            } else if (cnt[r] !== cnt[k - r]) {
                return false;
            }
        }

        return true;
    }
}
```

```csharp
public class Solution {
    public bool CanArrange(int[] arr, int k) {
        int[] cnt = new int[k];
        foreach (int x in arr) {
            cnt[((x % k) + k) % k]++;
        }

        if (cnt[0] % 2 != 0) {
            return false;
        }

        for (int r = 1; r < k; r++) {
            if (r == k - r) {
                if (cnt[r] % 2 != 0) {
                    return false;
                }
            } else if (cnt[r] != cnt[k - r]) {
                return false;
            }
        }

        return true;
    }
}
```

```go
func canArrange(arr []int, k int) bool {
    cnt := make([]int, k)
    for _, x := range arr {
        cnt[((x%k)+k)%k]++
    }

    if cnt[0]%2 != 0 {
        return false
    }

    for r := 1; r < k; r++ {
        if r == k-r {
            if cnt[r]%2 != 0 {
                return false
            }
        } else if cnt[r] != cnt[k-r] {
            return false
        }
    }

    return true
}
```

```kotlin
class Solution {
    fun canArrange(arr: IntArray, k: Int): Boolean {
        val cnt = IntArray(k)
        for (x in arr) {
            cnt[((x % k) + k) % k]++
        }

        if (cnt[0] % 2 != 0) {
            return false
        }

        for (r in 1 until k) {
            if (r == k - r) {
                if (cnt[r] % 2 != 0) {
                    return false
                }
            } else if (cnt[r] != cnt[k - r]) {
                return false
            }
        }

        return true
    }
}
```

```swift
class Solution {
    func canArrange(_ arr: [Int], _ k: Int) -> Bool {
        var cnt = [Int](repeating: 0, count: k)
        for x in arr {
            cnt[((x % k) + k) % k] += 1
        }

        if cnt[0] % 2 != 0 {
            return false
        }

        for r in stride(from: 1, to: k, by: 1) {
            if r == k - r {
                if cnt[r] % 2 != 0 {
                    return false
                }
            } else if cnt[r] != cnt[k - r] {
                return false
            }
        }

        return true
    }
}
```

```rust
impl Solution {
    pub fn can_arrange(arr: Vec<i32>, k: i32) -> bool {
        let k = k as usize;
        let mut cnt = vec![0; k];
        for &x in &arr {
            cnt[(((x % k as i32) + k as i32) % k as i32) as usize] += 1;
        }

        if cnt[0] % 2 != 0 {
            return false;
        }

        for r in 1..k {
            if r == k - r {
                if cnt[r] % 2 != 0 {
                    return false;
                }
            } else if cnt[r] != cnt[k - r] {
                return false;
            }
        }

        true
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[]} arr
     * @param {number} k
     * @return {boolean}
     */
    canArrange(arr: number[], k: number): boolean {
        const cnt: number[] = new Array(k).fill(0);
        for (const x of arr) {
            cnt[((x % k) + k) % k]++;
        }

        if (cnt[0] % 2 !== 0) {
            return false;
        }

        for (let r = 1; r < k; r++) {
            if (r === k - r) {
                if (cnt[r] % 2 !== 0) {
                    return false;
                }
            } else if (cnt[r] !== cnt[k - r]) {
                return false;
            }
        }

        return true;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n + k)$
- Space complexity: $O(k)$

> Where $n$ is the length of `arr` and $k$ is the given divisor.

---

## Common Pitfalls

### Using Negative Remainders Directly

In most languages `-3 % 5` is `-3`, not `2`. Using it as an array index crashes, and comparing it against `k - r` gives wrong matches. Normalize with `((x % k) + k) % k` so every remainder lies in `[0, k - 1]`.

### Forgetting the Self-Paired Remainders

Elements with remainder `0` pair with each other, and so do elements with remainder `k / 2` when `k` is even. Requiring `cnt[r] == cnt[k - r]` is trivially true for them, so it proves nothing. They need an **even** count instead; with an odd count, one element is always left over.

### Checking Only the Total Sum

If every pair sums to a multiple of `k`, the whole array does too, but the reverse is false. For `arr = [1,1,1,3]` and `k = 3`, the total `6` is divisible by `3`, yet no pairing works: the remainders are `1, 1, 1, 0`, and a remainder `1` needs a partner with remainder `2`. Count the remainders and match them instead.
