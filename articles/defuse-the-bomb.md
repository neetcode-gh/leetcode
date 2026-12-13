## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Circular Arrays & Modular Arithmetic** - Wrapping indices around both ends of an array using modulo `% n`
- **Prefix Sums** - Computing any contiguous subarray sum in $O(1)$ time by subtracting two prefix values
- **Fixed-Size Sliding Window** - Updating a running window sum in $O(1)$ per step as the window shifts by one position

---

## 1. Brute Force

### Intuition

For each position `i`, we can directly sum the required `|k|` neighboring elements in the circular array. When `k > 0`, we step forward `1` to `k` positions using `(i + j) % n`; when `k < 0`, we step backward `1` to `-k` positions using `(i - j + n) % n` so the index stays non-negative. When `k == 0`, the inner loop runs zero times and `res[i]` remains `0`.

### Algorithm

1. Initialize `res` as an array of `n` zeros.
2. For each index `i` from `0` to `n - 1`:
    - If `k > 0`, loop `j` from `1` to `k` and add `code[(i + j) % n]` to `res[i]`.
    - Otherwise, loop `j` from `1` to `-k` and add `code[(i - j + n) % n]` to `res[i]`.
3. Return `res`.

::tabs-start

```python
class Solution:
    def decrypt(self, code: List[int], k: int) -> List[int]:
        n = len(code)
        res = [0] * n
        for i in range(n):
            if k > 0:
                for j in range(1, k + 1):
                    res[i] += code[(i + j) % n]
            else:
                for j in range(1, -k + 1):
                    res[i] += code[(i - j + n) % n]
        return res
```

```java
public class Solution {
    public int[] decrypt(int[] code, int k) {
        int n = code.length;
        int[] res = new int[n];
        for (int i = 0; i < n; i++) {
            if (k > 0) {
                for (int j = 1; j <= k; j++) {
                    res[i] += code[(i + j) % n];
                }
            } else {
                for (int j = 1; j <= -k; j++) {
                    res[i] += code[(i - j + n) % n];
                }
            }
        }
        return res;
    }
}
```

```cpp
class Solution {
public:
    vector<int> decrypt(vector<int>& code, int k) {
        int n = code.size();
        vector<int> res(n, 0);
        for (int i = 0; i < n; i++) {
            if (k > 0) {
                for (int j = 1; j <= k; j++) {
                    res[i] += code[(i + j) % n];
                }
            } else {
                for (int j = 1; j <= -k; j++) {
                    res[i] += code[(i - j + n) % n];
                }
            }
        }
        return res;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[]} code
     * @param {number} k
     * @return {number[]}
     */
    decrypt(code, k) {
        const n = code.length;
        const res = new Array(n).fill(0);
        for (let i = 0; i < n; i++) {
            if (k > 0) {
                for (let j = 1; j <= k; j++) {
                    res[i] += code[(i + j) % n];
                }
            } else {
                for (let j = 1; j <= -k; j++) {
                    res[i] += code[(i - j + n) % n];
                }
            }
        }
        return res;
    }
}
```

```csharp
public class Solution {
    public int[] Decrypt(int[] code, int k) {
        int n = code.Length;
        int[] res = new int[n];
        for (int i = 0; i < n; i++) {
            if (k > 0) {
                for (int j = 1; j <= k; j++) {
                    res[i] += code[(i + j) % n];
                }
            } else {
                for (int j = 1; j <= -k; j++) {
                    res[i] += code[(i - j + n) % n];
                }
            }
        }
        return res;
    }
}
```

```go
func decrypt(code []int, k int) []int {
    n := len(code)
    res := make([]int, n)
    for i := 0; i < n; i++ {
        if k > 0 {
            for j := 1; j <= k; j++ {
                res[i] += code[(i+j)%n]
            }
        } else {
            for j := 1; j <= -k; j++ {
                res[i] += code[(i-j+n)%n]
            }
        }
    }
    return res
}
```

```kotlin
class Solution {
    fun decrypt(code: IntArray, k: Int): IntArray {
        val n = code.size
        val res = IntArray(n)
        for (i in 0 until n) {
            if (k > 0) {
                for (j in 1..k) {
                    res[i] += code[(i + j) % n]
                }
            } else {
                for (j in 1..-k) {
                    res[i] += code[(i - j + n) % n]
                }
            }
        }
        return res
    }
}
```

```swift
class Solution {
    func decrypt(_ code: [Int], _ k: Int) -> [Int] {
        let n = code.count
        var res = [Int](repeating: 0, count: n)
        for i in 0..<n {
            if k > 0 {
                for j in stride(from: 1, through: k, by: 1) {
                    res[i] += code[(i + j) % n]
                }
            } else {
                for j in stride(from: 1, through: -k, by: 1) {
                    res[i] += code[(i - j + n) % n]
                }
            }
        }
        return res
    }
}
```

```rust
impl Solution {
    pub fn decrypt(code: Vec<i32>, k: i32) -> Vec<i32> {
        let n = code.len();
        let mut res = vec![0; n];
        for i in 0..n {
            if k > 0 {
                for j in 1..=k as usize {
                    res[i] += code[(i + j) % n];
                }
            } else {
                for j in 1..=(-k) as usize {
                    res[i] += code[(i + n - j) % n];
                }
            }
        }
        res
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[]} code
     * @param {number} k
     * @return {number[]}
     */
    decrypt(code: number[], k: number): number[] {
        const n = code.length;
        const res: number[] = new Array(n).fill(0);
        for (let i = 0; i < n; i++) {
            if (k > 0) {
                for (let j = 1; j <= k; j++) {
                    res[i] += code[(i + j) % n];
                }
            } else {
                for (let j = 1; j <= -k; j++) {
                    res[i] += code[(i - j + n) % n];
                }
            }
        }
        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n * |k|)$
- Space complexity:
    - $O(1)$ extra space.
    - $O(n)$ space for the output array.

> Where $n$ is the length of the array $code$ and $k$ is the given integer.

---

## 2. Prefix Sum

### Intuition

To eliminate circular wrap-around logic during range queries, we can conceptually concatenate `code` with itself into a length-$2n$ array and build its prefix sum array `prefix` of size $2n + 1$. Every circular window of length `|k|` then becomes a single contiguous slice: for `k > 0`, the next `k` elements after `i` are indices `[i + 1, i + k]`; for `k < 0`, viewing index `i` in the second copy at `i + n`, the previous `-k` elements are `[i + n + k, i + n - 1]`.

### Algorithm

1. Initialize `res` as an array of `n` zeros. If `k == 0`, return `res` immediately.
2. Build `prefix` of length `2 * n + 1` with `prefix[0] = 0` and `prefix[i + 1] = prefix[i] + code[i % n]` for `i` from `0` to `2 * n - 1`.
3. For each index `i` from `0` to `n - 1`:
    - If `k > 0`, set `res[i] = prefix[i + k + 1] - prefix[i + 1]`.
    - Otherwise (`k < 0`), set `res[i] = prefix[i + n] - prefix[i + n + k]`.
4. Return `res`.

::tabs-start

```python
class Solution:
    def decrypt(self, code: List[int], k: int) -> List[int]:
        n = len(code)
        res = [0] * n
        if k == 0:
            return res

        prefix = [0] * (2 * n + 1)
        for i in range(2 * n):
            prefix[i + 1] = prefix[i] + code[i % n]

        for i in range(n):
            if k > 0:
                res[i] = prefix[i + k + 1] - prefix[i + 1]
            else:
                res[i] = prefix[i + n] - prefix[i + n + k]
        return res
```

```java
public class Solution {
    public int[] decrypt(int[] code, int k) {
        int n = code.length;
        int[] res = new int[n];
        if (k == 0) {
            return res;
        }

        int[] prefix = new int[2 * n + 1];
        for (int i = 0; i < 2 * n; i++) {
            prefix[i + 1] = prefix[i] + code[i % n];
        }

        for (int i = 0; i < n; i++) {
            if (k > 0) {
                res[i] = prefix[i + k + 1] - prefix[i + 1];
            } else {
                res[i] = prefix[i + n] - prefix[i + n + k];
            }
        }
        return res;
    }
}
```

```cpp
class Solution {
public:
    vector<int> decrypt(vector<int>& code, int k) {
        int n = code.size();
        vector<int> res(n, 0);
        if (k == 0) {
            return res;
        }

        vector<int> prefix(2 * n + 1, 0);
        for (int i = 0; i < 2 * n; i++) {
            prefix[i + 1] = prefix[i] + code[i % n];
        }

        for (int i = 0; i < n; i++) {
            if (k > 0) {
                res[i] = prefix[i + k + 1] - prefix[i + 1];
            } else {
                res[i] = prefix[i + n] - prefix[i + n + k];
            }
        }
        return res;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[]} code
     * @param {number} k
     * @return {number[]}
     */
    decrypt(code, k) {
        const n = code.length;
        const res = new Array(n).fill(0);
        if (k === 0) {
            return res;
        }

        const prefix = new Array(2 * n + 1).fill(0);
        for (let i = 0; i < 2 * n; i++) {
            prefix[i + 1] = prefix[i] + code[i % n];
        }

        for (let i = 0; i < n; i++) {
            if (k > 0) {
                res[i] = prefix[i + k + 1] - prefix[i + 1];
            } else {
                res[i] = prefix[i + n] - prefix[i + n + k];
            }
        }
        return res;
    }
}
```

```csharp
public class Solution {
    public int[] Decrypt(int[] code, int k) {
        int n = code.Length;
        int[] res = new int[n];
        if (k == 0) {
            return res;
        }

        int[] prefix = new int[2 * n + 1];
        for (int i = 0; i < 2 * n; i++) {
            prefix[i + 1] = prefix[i] + code[i % n];
        }

        for (int i = 0; i < n; i++) {
            if (k > 0) {
                res[i] = prefix[i + k + 1] - prefix[i + 1];
            } else {
                res[i] = prefix[i + n] - prefix[i + n + k];
            }
        }
        return res;
    }
}
```

```go
func decrypt(code []int, k int) []int {
    n := len(code)
    res := make([]int, n)
    if k == 0 {
        return res
    }

    prefix := make([]int, 2*n+1)
    for i := 0; i < 2*n; i++ {
        prefix[i+1] = prefix[i] + code[i%n]
    }

    for i := 0; i < n; i++ {
        if k > 0 {
            res[i] = prefix[i+k+1] - prefix[i+1]
        } else {
            res[i] = prefix[i+n] - prefix[i+n+k]
        }
    }
    return res
}
```

```kotlin
class Solution {
    fun decrypt(code: IntArray, k: Int): IntArray {
        val n = code.size
        val res = IntArray(n)
        if (k == 0) {
            return res
        }

        val prefix = IntArray(2 * n + 1)
        for (i in 0 until 2 * n) {
            prefix[i + 1] = prefix[i] + code[i % n]
        }

        for (i in 0 until n) {
            if (k > 0) {
                res[i] = prefix[i + k + 1] - prefix[i + 1]
            } else {
                res[i] = prefix[i + n] - prefix[i + n + k]
            }
        }
        return res
    }
}
```

```swift
class Solution {
    func decrypt(_ code: [Int], _ k: Int) -> [Int] {
        let n = code.count
        var res = [Int](repeating: 0, count: n)
        if k == 0 {
            return res
        }

        var prefix = [Int](repeating: 0, count: 2 * n + 1)
        for i in 0..<(2 * n) {
            prefix[i + 1] = prefix[i] + code[i % n]
        }

        for i in 0..<n {
            if k > 0 {
                res[i] = prefix[i + k + 1] - prefix[i + 1]
            } else {
                res[i] = prefix[i + n] - prefix[i + n + k]
            }
        }
        return res
    }
}
```

```rust
impl Solution {
    pub fn decrypt(code: Vec<i32>, k: i32) -> Vec<i32> {
        let n = code.len();
        let mut res = vec![0; n];
        if k == 0 {
            return res;
        }

        let mut prefix = vec![0; 2 * n + 1];
        for i in 0..2 * n {
            prefix[i + 1] = prefix[i] + code[i % n];
        }

        let n = n as i32;
        for i in 0..n {
            res[i as usize] = if k > 0 {
                prefix[(i + k + 1) as usize] - prefix[(i + 1) as usize]
            } else {
                prefix[(i + n) as usize] - prefix[(i + n + k) as usize]
            };
        }
        res
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[]} code
     * @param {number} k
     * @return {number[]}
     */
    decrypt(code: number[], k: number): number[] {
        const n = code.length;
        const res: number[] = new Array(n).fill(0);
        if (k === 0) {
            return res;
        }

        const prefix: number[] = new Array(2 * n + 1).fill(0);
        for (let i = 0; i < 2 * n; i++) {
            prefix[i + 1] = prefix[i] + code[i % n];
        }

        for (let i = 0; i < n; i++) {
            if (k > 0) {
                res[i] = prefix[i + k + 1] - prefix[i + 1];
            } else {
                res[i] = prefix[i + n] - prefix[i + n + k];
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

> Where $n$ is the length of the array $code$.

---

## 3. Sliding Window

### Intuition

Adjacent positions `i` and `i + 1` sum windows of the exact same length `|k|` that overlap in `|k| - 1` elements. Instead of recomputing the window sum from scratch or allocating a prefix sum array, we compute the initial window `[l, r]` for index `0` once, then slide both endpoints forward by one on each iteration—subtracting `code[l % n]` and adding `code[r % n]`—for $O(n)$ time and $O(1)$ extra space.

### Algorithm

1. Initialize `res` as an array of `n` zeros. If `k == 0`, return `res` immediately.
2. Set the initial window `[l, r]` for index `0`: `(1, k)` if `k > 0`, or `(n + k, n - 1)` if `k < 0`.
3. Compute `total` as the sum of `code[i]` for `i` from `l` to `r`.
4. For each index `i` from `0` to `n - 1`:
    - Store `res[i] = total`.
    - Subtract `code[l % n]` from `total`, increment `l` and `r`, and add `code[r % n]` to `total`.
5. Return `res`.

::tabs-start

```python
class Solution:
    def decrypt(self, code: List[int], k: int) -> List[int]:
        n = len(code)
        res = [0] * n
        if k == 0:
            return res

        l, r = (1, k) if k > 0 else (n + k, n - 1)
        total = 0
        for i in range(l, r + 1):
            total += code[i]

        for i in range(n):
            res[i] = total
            total -= code[l % n]
            l += 1
            r += 1
            total += code[r % n]
        return res
```

```java
public class Solution {
    public int[] decrypt(int[] code, int k) {
        int n = code.length;
        int[] res = new int[n];
        if (k == 0) {
            return res;
        }

        int l = k > 0 ? 1 : n + k;
        int r = k > 0 ? k : n - 1;
        int total = 0;
        for (int i = l; i <= r; i++) {
            total += code[i];
        }

        for (int i = 0; i < n; i++) {
            res[i] = total;
            total -= code[l % n];
            l++;
            r++;
            total += code[r % n];
        }
        return res;
    }
}
```

```cpp
class Solution {
public:
    vector<int> decrypt(vector<int>& code, int k) {
        int n = code.size();
        vector<int> res(n, 0);
        if (k == 0) {
            return res;
        }

        int l = k > 0 ? 1 : n + k;
        int r = k > 0 ? k : n - 1;
        int total = 0;
        for (int i = l; i <= r; i++) {
            total += code[i];
        }

        for (int i = 0; i < n; i++) {
            res[i] = total;
            total -= code[l % n];
            l++;
            r++;
            total += code[r % n];
        }
        return res;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[]} code
     * @param {number} k
     * @return {number[]}
     */
    decrypt(code, k) {
        const n = code.length;
        const res = new Array(n).fill(0);
        if (k === 0) {
            return res;
        }

        let l = k > 0 ? 1 : n + k;
        let r = k > 0 ? k : n - 1;
        let total = 0;
        for (let i = l; i <= r; i++) {
            total += code[i];
        }

        for (let i = 0; i < n; i++) {
            res[i] = total;
            total -= code[l % n];
            l++;
            r++;
            total += code[r % n];
        }
        return res;
    }
}
```

```csharp
public class Solution {
    public int[] Decrypt(int[] code, int k) {
        int n = code.Length;
        int[] res = new int[n];
        if (k == 0) {
            return res;
        }

        int l = k > 0 ? 1 : n + k;
        int r = k > 0 ? k : n - 1;
        int total = 0;
        for (int i = l; i <= r; i++) {
            total += code[i];
        }

        for (int i = 0; i < n; i++) {
            res[i] = total;
            total -= code[l % n];
            l++;
            r++;
            total += code[r % n];
        }
        return res;
    }
}
```

```go
func decrypt(code []int, k int) []int {
    n := len(code)
    res := make([]int, n)
    if k == 0 {
        return res
    }

    l, r := 1, k
    if k < 0 {
        l, r = n+k, n-1
    }
    total := 0
    for i := l; i <= r; i++ {
        total += code[i]
    }

    for i := 0; i < n; i++ {
        res[i] = total
        total -= code[l%n]
        l++
        r++
        total += code[r%n]
    }
    return res
}
```

```kotlin
class Solution {
    fun decrypt(code: IntArray, k: Int): IntArray {
        val n = code.size
        val res = IntArray(n)
        if (k == 0) {
            return res
        }

        var l = if (k > 0) 1 else n + k
        var r = if (k > 0) k else n - 1
        var total = 0
        for (i in l..r) {
            total += code[i]
        }

        for (i in 0 until n) {
            res[i] = total
            total -= code[l % n]
            l++
            r++
            total += code[r % n]
        }
        return res
    }
}
```

```swift
class Solution {
    func decrypt(_ code: [Int], _ k: Int) -> [Int] {
        let n = code.count
        var res = [Int](repeating: 0, count: n)
        if k == 0 {
            return res
        }

        var l = k > 0 ? 1 : n + k
        var r = k > 0 ? k : n - 1
        var total = 0
        for i in l...r {
            total += code[i]
        }

        for i in 0..<n {
            res[i] = total
            total -= code[l % n]
            l += 1
            r += 1
            total += code[r % n]
        }
        return res
    }
}
```

```rust
impl Solution {
    pub fn decrypt(code: Vec<i32>, k: i32) -> Vec<i32> {
        let n = code.len();
        let mut res = vec![0; n];
        if k == 0 {
            return res;
        }

        let (mut l, mut r) = if k > 0 {
            (1, k as usize)
        } else {
            ((n as i32 + k) as usize, n - 1)
        };
        let mut total = 0;
        for i in l..=r {
            total += code[i];
        }

        for i in 0..n {
            res[i] = total;
            total -= code[l % n];
            l += 1;
            r += 1;
            total += code[r % n];
        }
        res
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[]} code
     * @param {number} k
     * @return {number[]}
     */
    decrypt(code: number[], k: number): number[] {
        const n = code.length;
        const res: number[] = new Array(n).fill(0);
        if (k === 0) {
            return res;
        }

        let l = k > 0 ? 1 : n + k;
        let r = k > 0 ? k : n - 1;
        let total = 0;
        for (let i = l; i <= r; i++) {
            total += code[i];
        }

        for (let i = 0; i < n; i++) {
            res[i] = total;
            total -= code[l % n];
            l++;
            r++;
            total += code[r % n];
        }
        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n)$
- Space complexity:
    - $O(1)$ extra space.
    - $O(n)$ space for the output array.

> Where $n$ is the length of the array $code$.

---

## Common Pitfalls

### Mutating `code` In-Place

Every replacement must be computed from the original values of `code`. Overwriting `code[i]` in-place corrupts the values read by later indices; always write decrypted sums into a separate `res` array.

### Negative Modulo Results in Non-Python Languages

When `k < 0`, expressions like `(i - j) % n` produce negative indices in C++, Java, C#, Go, JavaScript, and Rust. Always add `n` before taking modulo (`(i - j + n) % n`) or use shifted/doubled indices to guarantee non-negative lookups.

### Off-by-One Errors in Window Boundaries

Element `code[i]` is never included in its own decrypted sum. For index `0`, the initial window is `[1, k]` when `k > 0` and `[n + k, n - 1]` when `k < 0`; shifting either endpoint by one includes `code[0]` and produces wrong answers.
