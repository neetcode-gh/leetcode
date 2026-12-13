## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Prefix Sums** - Precomputing cumulative values so range queries can be answered in $O(1)$ time
- **Bitwise XOR Properties** - Understanding that XOR is its own inverse ($a \oplus a = 0$) and has identity $a \oplus 0 = a$
- **Array Indexing** - Handling inclusive `[left, right]` range bounds and avoiding off-by-one errors

---

## 1. Prefix XOR Array

### Intuition

Just like range sum queries can be answered in $O(1)$ time with a prefix sum array using subtraction, range XOR queries can be answered in $O(1)$ time with a prefix XOR array because XOR is its own inverse ($x \oplus x = 0$).

Define `prefix[0] = 0` and `prefix[i + 1] = arr[0] ^ arr[1] ^ ... ^ arr[i]`. For any inclusive range `[left, right]`, XORing `prefix[right + 1]` with `prefix[left]` cancels every element before index `left`, leaving `arr[left] ^ ... ^ arr[right]`. The leading `0` at `prefix[0]` eliminates special-case branching when `left == 0`.

### Algorithm

1. Allocate an integer array `prefix` of length `len(arr) + 1` initialized with `prefix[0] = 0`.
2. For each index `i` from `0` to `len(arr) - 1`, set `prefix[i + 1] = prefix[i] ^ arr[i]`.
3. Create an output array `res` of length `len(queries)`.
4. For each query `[left, right]`, store `prefix[right + 1] ^ prefix[left]` in `res`.
5. Return `res`.

::tabs-start

```python
class Solution:
    def xorQueries(self, arr: List[int], queries: List[List[int]]) -> List[int]:
        prefix = [0] * (len(arr) + 1)
        for i, num in enumerate(arr):
            prefix[i + 1] = prefix[i] ^ num

        return [prefix[right + 1] ^ prefix[left] for left, right in queries]
```

```java
public class Solution {
    public int[] xorQueries(int[] arr, int[][] queries) {
        int[] prefix = new int[arr.length + 1];
        for (int i = 0; i < arr.length; i++) {
            prefix[i + 1] = prefix[i] ^ arr[i];
        }

        int[] res = new int[queries.length];
        for (int i = 0; i < queries.length; i++) {
            int left = queries[i][0];
            int right = queries[i][1];
            res[i] = prefix[right + 1] ^ prefix[left];
        }
        return res;
    }
}
```

```cpp
class Solution {
public:
    vector<int> xorQueries(vector<int>& arr, vector<vector<int>>& queries) {
        vector<int> prefix(arr.size() + 1, 0);
        for (int i = 0; i < arr.size(); i++) {
            prefix[i + 1] = prefix[i] ^ arr[i];
        }

        vector<int> res;
        res.reserve(queries.size());
        for (const auto& q : queries) {
            res.push_back(prefix[q[1] + 1] ^ prefix[q[0]]);
        }
        return res;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[]} arr
     * @param {number[][]} queries
     * @return {number[]}
     */
    xorQueries(arr, queries) {
        const prefix = new Array(arr.length + 1).fill(0);
        for (let i = 0; i < arr.length; i++) {
            prefix[i + 1] = prefix[i] ^ arr[i];
        }

        const res = new Array(queries.length);
        for (let i = 0; i < queries.length; i++) {
            const [left, right] = queries[i];
            res[i] = prefix[right + 1] ^ prefix[left];
        }
        return res;
    }
}
```

```csharp
public class Solution {
    public int[] XorQueries(int[] arr, int[][] queries) {
        int[] prefix = new int[arr.Length + 1];
        for (int i = 0; i < arr.Length; i++) {
            prefix[i + 1] = prefix[i] ^ arr[i];
        }

        int[] res = new int[queries.Length];
        for (int i = 0; i < queries.Length; i++) {
            int left = queries[i][0];
            int right = queries[i][1];
            res[i] = prefix[right + 1] ^ prefix[left];
        }
        return res;
    }
}
```

```go
func xorQueries(arr []int, queries [][]int) []int {
    prefix := make([]int, len(arr)+1)
    for i, num := range arr {
        prefix[i+1] = prefix[i] ^ num
    }

    res := make([]int, len(queries))
    for i, q := range queries {
        res[i] = prefix[q[1]+1] ^ prefix[q[0]]
    }
    return res
}
```

```kotlin
class Solution {
    fun xorQueries(arr: IntArray, queries: Array<IntArray>): IntArray {
        val prefix = IntArray(arr.size + 1)
        for (i in arr.indices) {
            prefix[i + 1] = prefix[i] xor arr[i]
        }

        return IntArray(queries.size) { i ->
            val left = queries[i][0]
            val right = queries[i][1]
            prefix[right + 1] xor prefix[left]
        }
    }
}
```

```swift
class Solution {
    func xorQueries(_ arr: [Int], _ queries: [[Int]]) -> [Int] {
        var prefix = Array(repeating: 0, count: arr.count + 1)
        for i in arr.indices {
            prefix[i + 1] = prefix[i] ^ arr[i]
        }

        return queries.map { q in
            prefix[q[1] + 1] ^ prefix[q[0]]
        }
    }
}
```

```rust
impl Solution {
    pub fn xor_queries(arr: Vec<i32>, queries: Vec<Vec<i32>>) -> Vec<i32> {
        let mut prefix = vec![0; arr.len() + 1];
        for i in 0..arr.len() {
            prefix[i + 1] = prefix[i] ^ arr[i];
        }

        queries
            .iter()
            .map(|q| prefix[q[1] as usize + 1] ^ prefix[q[0] as usize])
            .collect()
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[]} arr
     * @param {number[][]} queries
     * @return {number[]}
     */
    xorQueries(arr: number[], queries: number[][]): number[] {
        const prefix: number[] = new Array(arr.length + 1).fill(0);
        for (let i = 0; i < arr.length; i++) {
            prefix[i + 1] = prefix[i] ^ arr[i];
        }

        const res: number[] = new Array(queries.length);
        for (let i = 0; i < queries.length; i++) {
            const [left, right] = queries[i];
            res[i] = prefix[right + 1] ^ prefix[left];
        }
        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n + q)$
- Space complexity:
  - $O(n)$ auxiliary space for the prefix array, excluding the returned output.
  - $O(n + q)$ total space if the output array is counted.

> Where $n$ is the length of `arr` and $q$ is the number of `queries`.

---

## 2. In-Place Prefix XOR

### Intuition

If mutating the input array `arr` is allowed, we can transform `arr` itself into the prefix XOR array so that `arr[i]` stores the XOR of elements from index `0` through `i`. Then each query `[left, right]` is answered directly as `arr[right]` when `left == 0`, or `arr[right] ^ arr[left - 1]` when `left > 0`, eliminating the auxiliary `prefix` array.

### Algorithm

1. For each index `i` from `1` to `len(arr) - 1`, update `arr[i] ^= arr[i - 1]`.
2. Create an output array `res` of length `len(queries)`.
3. For each query `[left, right]`:
   - If `left == 0`, set the answer to `arr[right]`.
   - Otherwise, set the answer to `arr[right] ^ arr[left - 1]`.
4. Return `res`.

::tabs-start

```python
class Solution:
    def xorQueries(self, arr: List[int], queries: List[List[int]]) -> List[int]:
        for i in range(1, len(arr)):
            arr[i] ^= arr[i - 1]

        res = []
        for left, right in queries:
            if left == 0:
                res.append(arr[right])
            else:
                res.append(arr[right] ^ arr[left - 1])
        return res
```

```java
public class Solution {
    public int[] xorQueries(int[] arr, int[][] queries) {
        for (int i = 1; i < arr.length; i++) {
            arr[i] ^= arr[i - 1];
        }

        int[] res = new int[queries.length];
        for (int i = 0; i < queries.length; i++) {
            int left = queries[i][0];
            int right = queries[i][1];
            res[i] = left == 0 ? arr[right] : arr[right] ^ arr[left - 1];
        }
        return res;
    }
}
```

```cpp
class Solution {
public:
    vector<int> xorQueries(vector<int>& arr, vector<vector<int>>& queries) {
        for (int i = 1; i < arr.size(); i++) {
            arr[i] ^= arr[i - 1];
        }

        vector<int> res;
        res.reserve(queries.size());
        for (const auto& q : queries) {
            int left = q[0], right = q[1];
            res.push_back(left == 0 ? arr[right] : arr[right] ^ arr[left - 1]);
        }
        return res;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[]} arr
     * @param {number[][]} queries
     * @return {number[]}
     */
    xorQueries(arr, queries) {
        for (let i = 1; i < arr.length; i++) {
            arr[i] ^= arr[i - 1];
        }

        const res = new Array(queries.length);
        for (let i = 0; i < queries.length; i++) {
            const [left, right] = queries[i];
            res[i] = left === 0 ? arr[right] : arr[right] ^ arr[left - 1];
        }
        return res;
    }
}
```

```csharp
public class Solution {
    public int[] XorQueries(int[] arr, int[][] queries) {
        for (int i = 1; i < arr.Length; i++) {
            arr[i] ^= arr[i - 1];
        }

        int[] res = new int[queries.Length];
        for (int i = 0; i < queries.Length; i++) {
            int left = queries[i][0];
            int right = queries[i][1];
            res[i] = left == 0 ? arr[right] : arr[right] ^ arr[left - 1];
        }
        return res;
    }
}
```

```go
func xorQueries(arr []int, queries [][]int) []int {
    for i := 1; i < len(arr); i++ {
        arr[i] ^= arr[i-1]
    }

    res := make([]int, len(queries))
    for i, q := range queries {
        left, right := q[0], q[1]
        if left == 0 {
            res[i] = arr[right]
        } else {
            res[i] = arr[right] ^ arr[left-1]
        }
    }
    return res
}
```

```kotlin
class Solution {
    fun xorQueries(arr: IntArray, queries: Array<IntArray>): IntArray {
        for (i in 1 until arr.size) {
            arr[i] = arr[i] xor arr[i - 1]
        }

        return IntArray(queries.size) { i ->
            val left = queries[i][0]
            val right = queries[i][1]
            if (left == 0) arr[right] else arr[right] xor arr[left - 1]
        }
    }
}
```

```swift
class Solution {
    func xorQueries(_ arr: [Int], _ queries: [[Int]]) -> [Int] {
        var prefix = arr
        for i in 1..<prefix.count {
            prefix[i] ^= prefix[i - 1]
        }

        return queries.map { q in
            let left = q[0], right = q[1]
            return left == 0 ? prefix[right] : prefix[right] ^ prefix[left - 1]
        }
    }
}
```

```rust
impl Solution {
    pub fn xor_queries(mut arr: Vec<i32>, queries: Vec<Vec<i32>>) -> Vec<i32> {
        for i in 1..arr.len() {
            arr[i] ^= arr[i - 1];
        }

        queries
            .iter()
            .map(|q| {
                let left = q[0] as usize;
                let right = q[1] as usize;
                if left == 0 {
                    arr[right]
                } else {
                    arr[right] ^ arr[left - 1]
                }
            })
            .collect()
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[]} arr
     * @param {number[][]} queries
     * @return {number[]}
     */
    xorQueries(arr: number[], queries: number[][]): number[] {
        for (let i = 1; i < arr.length; i++) {
            arr[i] ^= arr[i - 1];
        }

        const res: number[] = new Array(queries.length);
        for (let i = 0; i < queries.length; i++) {
            const [left, right] = queries[i];
            res[i] = left === 0 ? arr[right] : arr[right] ^ arr[left - 1];
        }
        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n + q)$
- Space complexity:
  - $O(1)$ auxiliary space, excluding the returned output (note that Swift copies value-type arrays on local mutation).
  - $O(q)$ total space if the output array is counted.

> Where $n$ is the length of `arr` and $q$ is the number of `queries`.

---

## Common Pitfalls

### Off-by-One Errors on Inclusive Bounds

Because queries are inclusive (`[left, right]`), using `prefix[right] ^ prefix[left]` on a `len(arr) + 1` prefix array omits `arr[right]`, and using `arr[right] ^ arr[left]` on an in-place prefix array omits `arr[left]`. With a leading-zero `prefix` array of size `n + 1`, always query `prefix[right + 1] ^ prefix[left]`; with an in-place `n`-element prefix array, query `arr[right] ^ arr[left - 1]` (or `arr[right]` when `left == 0`).

### Recomputing Each Query with a Loop

Iterating from `left` to `right` for every query takes $O(n \cdot q)$ time. With `n` and `q` up to `30,000`, repeated full-range queries require up to $9 \times 10^8$ iterations and will exceed the time limit; precomputing prefix XORs brings each query down to $O(1)$.
