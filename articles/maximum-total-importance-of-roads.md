## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Graph Representation (Degree Counting)** - Counting how many edges are incident to each vertex
- **Greedy Algorithms** - Pairing larger weights with larger multipliers to maximize a weighted sum
- **Sorting & Counting Sort** - Ordering bounded integer frequencies in linear or log-linear time

---

## 1. Sorting

### Intuition

Every time a city with assigned value $v$ is an endpoint of a road, its value $v$ is added once to the total importance. Therefore, if city $i$ is connected to $d_i$ roads (its degree), it contributes $d_i \cdot v_i$ to the overall sum, and the total importance across all roads is $\sum_{i=0}^{n-1} d_i \cdot v_i$.

To maximize this sum of products, we should assign the largest values (`n`, `n - 1`, ...) to the cities with the highest degrees and the smallest values (`1`, `2`, ...) to the cities with the lowest degrees (including isolated cities with degree `0`). Sorting the degree array in ascending order lets us directly pair the $i$-th smallest degree with value `i + 1`.

### Algorithm

1. Initialize an array `degree` of size `n` filled with `0`.
2. For each road `[u, v]` in `roads`, increment both `degree[u]` and `degree[v]`.
3. Sort `degree` in ascending order.
4. Initialize a 64-bit accumulator `res = 0`.
5. For `i` from `0` to `n - 1`, add `(i + 1) * degree[i]` (using 64-bit arithmetic) to `res`.
6. Return `res`.

::tabs-start

```python
class Solution:
    def maximumImportance(self, n: int, roads: List[List[int]]) -> int:
        degree = [0] * n
        for u, v in roads:
            degree[u] += 1
            degree[v] += 1

        degree.sort()
        res = 0
        for i, d in enumerate(degree):
            res += (i + 1) * d
        return res
```

```java
public class Solution {
    public long maximumImportance(int n, int[][] roads) {
        int[] degree = new int[n];
        for (int[] road : roads) {
            degree[road[0]]++;
            degree[road[1]]++;
        }

        Arrays.sort(degree);
        long res = 0;
        for (int i = 0; i < n; i++) {
            res += (long) (i + 1) * degree[i];
        }
        return res;
    }
}
```

```cpp
class Solution {
public:
    long long maximumImportance(int n, vector<vector<int>>& roads) {
        vector<int> degree(n, 0);
        for (const auto& road : roads) {
            degree[road[0]]++;
            degree[road[1]]++;
        }

        sort(degree.begin(), degree.end());
        long long res = 0;
        for (int i = 0; i < n; i++) {
            res += (long long)(i + 1) * degree[i];
        }
        return res;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number} n
     * @param {number[][]} roads
     * @return {number}
     */
    maximumImportance(n, roads) {
        const degree = Array(n).fill(0);
        for (const [u, v] of roads) {
            degree[u]++;
            degree[v]++;
        }

        degree.sort((a, b) => a - b);
        let res = 0;
        for (let i = 0; i < n; i++) {
            res += (i + 1) * degree[i];
        }
        return res;
    }
}
```

```csharp
public class Solution {
    public long MaximumImportance(int n, int[][] roads) {
        int[] degree = new int[n];
        foreach (int[] road in roads) {
            degree[road[0]]++;
            degree[road[1]]++;
        }

        Array.Sort(degree);
        long res = 0;
        for (int i = 0; i < n; i++) {
            res += (long)(i + 1) * degree[i];
        }
        return res;
    }
}
```

```go
func maximumImportance(n int, roads [][]int) int64 {
    degree := make([]int, n)
    for _, road := range roads {
        degree[road[0]]++
        degree[road[1]]++
    }

    sort.Ints(degree)
    var res int64
    for i, d := range degree {
        res += int64(i+1) * int64(d)
    }
    return res
}
```

```kotlin
class Solution {
    fun maximumImportance(n: Int, roads: Array<IntArray>): Long {
        val degree = IntArray(n)
        for (road in roads) {
            degree[road[0]]++
            degree[road[1]]++
        }

        degree.sort()
        var res = 0L
        for (i in 0 until n) {
            res += (i + 1).toLong() * degree[i]
        }
        return res
    }
}
```

```swift
class Solution {
    func maximumImportance(_ n: Int, _ roads: [[Int]]) -> Int64 {
        var degree = Array(repeating: 0, count: n)
        for road in roads {
            degree[road[0]] += 1
            degree[road[1]] += 1
        }

        degree.sort()
        var res: Int64 = 0
        for i in 0..<n {
            res += Int64(i + 1) * Int64(degree[i])
        }
        return res
    }
}
```

```rust
impl Solution {
    pub fn maximum_importance(n: i32, roads: Vec<Vec<i32>>) -> i64 {
        let mut degree = vec![0i64; n as usize];
        for road in roads {
            degree[road[0] as usize] += 1;
            degree[road[1] as usize] += 1;
        }

        degree.sort_unstable();
        let mut res = 0i64;
        for (i, &d) in degree.iter().enumerate() {
            res += (i as i64 + 1) * d;
        }
        res
    }
}
```

```typescript
class Solution {
    /**
     * @param {number} n
     * @param {number[][]} roads
     * @return {number}
     */
    maximumImportance(n: number, roads: number[][]): number {
        const degree: number[] = Array(n).fill(0);
        for (const [u, v] of roads) {
            degree[u]++;
            degree[v]++;
        }

        degree.sort((a, b) => a - b);
        let res = 0;
        for (let i = 0; i < n; i++) {
            res += (i + 1) * degree[i];
        }
        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(m + n \log n)$
- Space complexity: $O(n)$

> Where $n$ is the number of cities and $m$ is the number of roads.

---

## 2. Counting Sort

### Intuition

Since roads are distinct and never connect a city to itself, every city has a degree between `0` and `n - 1`. Because the degrees lie in a small, known integer range, we can replace the $O(n \log n)$ comparison sort with counting sort.

We count how many cities have each possible degree in an array `freq` of size `n`. Iterating through degrees from `0` to `n - 1` naturally visits all cities in non-decreasing order of degree, allowing us to assign values `1` through `n` in linear time.

### Algorithm

1. Compute the degree of each city in an array `degree` of size `n`.
2. Build a frequency array `freq` of size `n`, where `freq[d]` is the number of cities with degree `d`.
3. Initialize `res = 0` (64-bit) and `val = 1`.
4. For each degree `d` from `0` to `n - 1`:
    - Repeat `freq[d]` times: add `val * d` to `res` and increment `val`.
5. Return `res`.

::tabs-start

```python
class Solution:
    def maximumImportance(self, n: int, roads: List[List[int]]) -> int:
        degree = [0] * n
        for u, v in roads:
            degree[u] += 1
            degree[v] += 1

        freq = [0] * n
        for d in degree:
            freq[d] += 1

        res = 0
        val = 1
        for d in range(n):
            for _ in range(freq[d]):
                res += val * d
                val += 1
        return res
```

```java
public class Solution {
    public long maximumImportance(int n, int[][] roads) {
        int[] degree = new int[n];
        for (int[] road : roads) {
            degree[road[0]]++;
            degree[road[1]]++;
        }

        int[] freq = new int[n];
        for (int d : degree) {
            freq[d]++;
        }

        long res = 0;
        long val = 1;
        for (int d = 0; d < n; d++) {
            for (int c = 0; c < freq[d]; c++) {
                res += val * d;
                val++;
            }
        }
        return res;
    }
}
```

```cpp
class Solution {
public:
    long long maximumImportance(int n, vector<vector<int>>& roads) {
        vector<int> degree(n, 0);
        for (const auto& road : roads) {
            degree[road[0]]++;
            degree[road[1]]++;
        }

        vector<int> freq(n, 0);
        for (int d : degree) {
            freq[d]++;
        }

        long long res = 0;
        long long val = 1;
        for (int d = 0; d < n; d++) {
            for (int c = 0; c < freq[d]; c++) {
                res += val * d;
                val++;
            }
        }
        return res;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number} n
     * @param {number[][]} roads
     * @return {number}
     */
    maximumImportance(n, roads) {
        const degree = Array(n).fill(0);
        for (const [u, v] of roads) {
            degree[u]++;
            degree[v]++;
        }

        const freq = Array(n).fill(0);
        for (const d of degree) {
            freq[d]++;
        }

        let res = 0;
        let val = 1;
        for (let d = 0; d < n; d++) {
            for (let c = 0; c < freq[d]; c++) {
                res += val * d;
                val++;
            }
        }
        return res;
    }
}
```

```csharp
public class Solution {
    public long MaximumImportance(int n, int[][] roads) {
        int[] degree = new int[n];
        foreach (int[] road in roads) {
            degree[road[0]]++;
            degree[road[1]]++;
        }

        int[] freq = new int[n];
        foreach (int d in degree) {
            freq[d]++;
        }

        long res = 0;
        long val = 1;
        for (int d = 0; d < n; d++) {
            for (int c = 0; c < freq[d]; c++) {
                res += val * d;
                val++;
            }
        }
        return res;
    }
}
```

```go
func maximumImportance(n int, roads [][]int) int64 {
    degree := make([]int, n)
    for _, road := range roads {
        degree[road[0]]++
        degree[road[1]]++
    }

    freq := make([]int, n)
    for _, d := range degree {
        freq[d]++
    }

    var res int64
    var val int64 = 1
    for d := 0; d < n; d++ {
        for c := 0; c < freq[d]; c++ {
            res += val * int64(d)
            val++
        }
    }
    return res
}
```

```kotlin
class Solution {
    fun maximumImportance(n: Int, roads: Array<IntArray>): Long {
        val degree = IntArray(n)
        for (road in roads) {
            degree[road[0]]++
            degree[road[1]]++
        }

        val freq = IntArray(n)
        for (d in degree) {
            freq[d]++
        }

        var res = 0L
        var valNum = 1L
        for (d in 0 until n) {
            repeat(freq[d]) {
                res += valNum * d
                valNum++
            }
        }
        return res
    }
}
```

```swift
class Solution {
    func maximumImportance(_ n: Int, _ roads: [[Int]]) -> Int64 {
        var degree = Array(repeating: 0, count: n)
        for road in roads {
            degree[road[0]] += 1
            degree[road[1]] += 1
        }

        var freq = Array(repeating: 0, count: n)
        for d in degree {
            freq[d] += 1
        }

        var res: Int64 = 0
        var val: Int64 = 1
        for d in 0..<n {
            for _ in 0..<freq[d] {
                res += val * Int64(d)
                val += 1
            }
        }
        return res
    }
}
```

```rust
impl Solution {
    pub fn maximum_importance(n: i32, roads: Vec<Vec<i32>>) -> i64 {
        let n = n as usize;
        let mut degree = vec![0usize; n];
        for road in roads {
            degree[road[0] as usize] += 1;
            degree[road[1] as usize] += 1;
        }

        let mut freq = vec![0usize; n];
        for d in degree {
            freq[d] += 1;
        }

        let mut res = 0i64;
        let mut val = 1i64;
        for d in 0..n {
            for _ in 0..freq[d] {
                res += val * d as i64;
                val += 1;
            }
        }
        res
    }
}
```

```typescript
class Solution {
    /**
     * @param {number} n
     * @param {number[][]} roads
     * @return {number}
     */
    maximumImportance(n: number, roads: number[][]): number {
        const degree: number[] = Array(n).fill(0);
        for (const [u, v] of roads) {
            degree[u]++;
            degree[v]++;
        }

        const freq: number[] = Array(n).fill(0);
        for (const d of degree) {
            freq[d]++;
        }

        let res = 0;
        let val = 1;
        for (let d = 0; d < n; d++) {
            for (let c = 0; c < freq[d]; c++) {
                res += val * d;
                val++;
            }
        }
        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n + m)$
- Space complexity: $O(n)$

> Where $n$ is the number of cities and $m$ is the number of roads.

---

## Common Pitfalls

### Integer Overflow in 32-Bit Multiplication

Even when the accumulator `res` is a 64-bit integer (`long`, `long long`, `int64`), computing `(i + 1) * degree[i]` with two 32-bit `int` operands overflows before the value is added to `res`. Always cast at least one operand to a 64-bit integer before multiplying.

### Ignoring Isolated Cities When Assigning Values

Cities with degree `0` still receive distinct values from `1` to `n`. Skipping them and assigning `1, 2, ...` starting at the first connected city under-assigns every connected city and produces a suboptimal total.
