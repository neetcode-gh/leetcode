## 1. Brute Force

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
