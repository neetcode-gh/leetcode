## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Bitwise XOR** - Using `row[c] ^ row[0]` to normalize binary patterns relative to their first element
- **Hash Maps / Dictionaries** - Counting occurrences of normalized row patterns in $O(1)$ average lookup time
- **Tries (Prefix Trees)** - Storing binary sequences in a 2-branch tree to count duplicate patterns without string hashing

---

## 1. Brute Force

### Intuition

Suppose we choose a set of column flips that makes row `i` uniform (either all `0`s or all `1`s). Any other row `j` becomes uniform under those exact same column flips if and only if row `j` is either **identical** to row `i` (so it becomes uniform with the same bit) or the exact **bitwise complement** of row `i` (so it becomes uniform with the opposite bit).

This lets us avoid searching over all $2^n$ subsets of columns: we simply pick each row as a candidate target and count how many rows in `matrix` match either that row or its complement.

### Algorithm

1. Initialize `res = 0`.
2. For each row `row` in `matrix`:
    - Construct its bitwise complement `inverted` where `inverted[c] = 1 - row[c]`.
    - Count how many rows `other` in `matrix` equal either `row` or `inverted`.
    - Update `res = max(res, count)`.
3. Return `res`.

::tabs-start

```python
class Solution:
    def maxEqualRowsAfterFlips(self, matrix: List[List[int]]) -> int:
        res = 0
        for row in matrix:
            inverted = [1 - v for v in row]
            count = 0
            for other in matrix:
                if other == row or other == inverted:
                    count += 1
            res = max(res, count)
        return res
```

```java
public class Solution {
    public int maxEqualRowsAfterFlips(int[][] matrix) {
        int n = matrix[0].length;
        int res = 0;

        for (int[] row : matrix) {
            int[] inverted = new int[n];
            for (int c = 0; c < n; c++) {
                inverted[c] = 1 - row[c];
            }

            int count = 0;
            for (int[] other : matrix) {
                if (Arrays.equals(other, row) || Arrays.equals(other, inverted)) {
                    count++;
                }
            }
            res = Math.max(res, count);
        }

        return res;
    }
}
```

```cpp
class Solution {
public:
    int maxEqualRowsAfterFlips(vector<vector<int>>& matrix) {
        int n = matrix[0].size();
        int res = 0;

        for (const auto& row : matrix) {
            vector<int> inverted(n);
            for (int c = 0; c < n; c++) {
                inverted[c] = 1 - row[c];
            }

            int count = 0;
            for (const auto& other : matrix) {
                if (other == row || other == inverted) {
                    count++;
                }
            }
            res = max(res, count);
        }

        return res;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[][]} matrix
     * @return {number}
     */
    maxEqualRowsAfterFlips(matrix) {
        const n = matrix[0].length;
        let res = 0;

        for (const row of matrix) {
            let count = 0;
            for (const other of matrix) {
                let same = true;
                let complement = true;
                for (let c = 0; c < n; c++) {
                    if (other[c] !== row[c]) same = false;
                    if (other[c] === row[c]) complement = false;
                    if (!same && !complement) break;
                }
                if (same || complement) {
                    count++;
                }
            }
            res = Math.max(res, count);
        }

        return res;
    }
}
```

```csharp
public class Solution {
    public int MaxEqualRowsAfterFlips(int[][] matrix) {
        int n = matrix[0].Length;
        int res = 0;

        foreach (int[] row in matrix) {
            int count = 0;
            foreach (int[] other in matrix) {
                bool same = true;
                bool complement = true;
                for (int c = 0; c < n; c++) {
                    if (other[c] != row[c]) same = false;
                    if (other[c] == row[c]) complement = false;
                    if (!same && !complement) break;
                }
                if (same || complement) {
                    count++;
                }
            }
            res = Math.Max(res, count);
        }

        return res;
    }
}
```

```go
func maxEqualRowsAfterFlips(matrix [][]int) int {
    n := len(matrix[0])
    res := 0

    for _, row := range matrix {
        count := 0
        for _, other := range matrix {
            same, complement := true, true
            for c := 0; c < n; c++ {
                if other[c] != row[c] {
                    same = false
                }
                if other[c] == row[c] {
                    complement = false
                }
                if !same && !complement {
                    break
                }
            }
            if same || complement {
                count++
            }
        }
        if count > res {
            res = count
        }
    }

    return res
}
```

```kotlin
class Solution {
    fun maxEqualRowsAfterFlips(matrix: Array<IntArray>): Int {
        val n = matrix[0].size
        var res = 0

        for (row in matrix) {
            val inverted = IntArray(n) { 1 - row[it] }
            var count = 0
            for (other in matrix) {
                if (other.contentEquals(row) || other.contentEquals(inverted)) {
                    count++
                }
            }
            res = maxOf(res, count)
        }

        return res
    }
}
```

```swift
class Solution {
    func maxEqualRowsAfterFlips(_ matrix: [[Int]]) -> Int {
        var res = 0

        for row in matrix {
            let inverted = row.map { 1 - $0 }
            var count = 0
            for other in matrix {
                if other == row || other == inverted {
                    count += 1
                }
            }
            res = max(res, count)
        }

        return res
    }
}
```

```rust
impl Solution {
    pub fn max_equal_rows_after_flips(matrix: Vec<Vec<i32>>) -> i32 {
        let mut res = 0;

        for row in &matrix {
            let inverted: Vec<i32> = row.iter().map(|&v| 1 - v).collect();
            let mut count = 0;
            for other in &matrix {
                if other == row || other == &inverted {
                    count += 1;
                }
            }
            res = res.max(count);
        }

        res
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[][]} matrix
     * @return {number}
     */
    maxEqualRowsAfterFlips(matrix: number[][]): number {
        const n = matrix[0].length;
        let res = 0;

        for (const row of matrix) {
            let count = 0;
            for (const other of matrix) {
                let same = true;
                let complement = true;
                for (let c = 0; c < n; c++) {
                    if (other[c] !== row[c]) same = false;
                    if (other[c] === row[c]) complement = false;
                    if (!same && !complement) break;
                }
                if (same || complement) {
                    count++;
                }
            }
            res = Math.max(res, count);
        }

        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(m^2 \cdot n)$
- Space complexity: $O(n)$ (or $O(1)$ when comparing in place without allocating an inverted row)

> Where $m$ is the number of rows and $n$ is the number of columns in `matrix`.

---

## 2. Hash Map (Row Normalization)

### Intuition

Instead of comparing every pair of rows, we can map every row and its bitwise complement to the exact same canonical pattern. Look at the first element `row[0]`: if `row[0] == 0`, keep the row as is; if `row[0] == 1`, flip every bit in the row. Equivalently, replace each element `v` with `v ^ row[0]`.

For example, `[1, 0, 1]` and `[0, 1, 0]` both normalize to `"010"`. Two rows can simultaneously become uniform after a single set of column flips if and only if they normalize to the same pattern, so the answer is simply the highest frequency of any normalized pattern in a hash map.

### Algorithm

1. Initialize an empty hash map `counts` mapping each normalized row pattern to its frequency, and `res = 0`.
2. For each `row` in `matrix`:
    - Build the normalized pattern by computing `v ^ row[0]` for every entry `v` in `row`.
    - Increment `counts[pattern]` and update `res = max(res, counts[pattern])`.
3. Return `res`.

::tabs-start

```python
class Solution:
    def maxEqualRowsAfterFlips(self, matrix: List[List[int]]) -> int:
        counts = {}
        res = 0

        for row in matrix:
            first = row[0]
            key = tuple(v ^ first for v in row)
            counts[key] = counts.get(key, 0) + 1
            res = max(res, counts[key])

        return res
```

```java
public class Solution {
    public int maxEqualRowsAfterFlips(int[][] matrix) {
        Map<String, Integer> counts = new HashMap<>();
        int res = 0;

        for (int[] row : matrix) {
            StringBuilder sb = new StringBuilder(row.length);
            int first = row[0];
            for (int v : row) {
                sb.append(v ^ first);
            }
            String key = sb.toString();
            int count = counts.getOrDefault(key, 0) + 1;
            counts.put(key, count);
            res = Math.max(res, count);
        }

        return res;
    }
}
```

```cpp
class Solution {
public:
    int maxEqualRowsAfterFlips(vector<vector<int>>& matrix) {
        unordered_map<string, int> counts;
        int res = 0;

        for (const auto& row : matrix) {
            string key;
            key.reserve(row.size());
            int first = row[0];
            for (int v : row) {
                key.push_back(static_cast<char>('0' + (v ^ first)));
            }
            res = max(res, ++counts[key]);
        }

        return res;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[][]} matrix
     * @return {number}
     */
    maxEqualRowsAfterFlips(matrix) {
        const counts = new Map();
        let res = 0;

        for (const row of matrix) {
            const first = row[0];
            const key = row.map((v) => v ^ first).join('');
            const count = (counts.get(key) || 0) + 1;
            counts.set(key, count);
            res = Math.max(res, count);
        }

        return res;
    }
}
```

```csharp
public class Solution {
    public int MaxEqualRowsAfterFlips(int[][] matrix) {
        var counts = new Dictionary<string, int>();
        int res = 0;

        foreach (int[] row in matrix) {
            char[] chars = new char[row.Length];
            int first = row[0];
            for (int c = 0; c < row.Length; c++) {
                chars[c] = (char)('0' + (row[c] ^ first));
            }
            string key = new string(chars);
            int count = counts.TryGetValue(key, out int prev) ? prev + 1 : 1;
            counts[key] = count;
            res = Math.Max(res, count);
        }

        return res;
    }
}
```

```go
func maxEqualRowsAfterFlips(matrix [][]int) int {
    counts := make(map[string]int, len(matrix))
    res := 0

    for _, row := range matrix {
        key := make([]byte, len(row))
        first := row[0]
        for c, v := range row {
            key[c] = byte('0' + (v ^ first))
        }
        s := string(key)
        counts[s]++
        if counts[s] > res {
            res = counts[s]
        }
    }

    return res
}
```

```kotlin
class Solution {
    fun maxEqualRowsAfterFlips(matrix: Array<IntArray>): Int {
        val counts = HashMap<String, Int>()
        var res = 0

        for (row in matrix) {
            val sb = StringBuilder(row.size)
            val first = row[0]
            for (v in row) {
                sb.append(v xor first)
            }
            val key = sb.toString()
            val count = (counts[key] ?: 0) + 1
            counts[key] = count
            res = maxOf(res, count)
        }

        return res
    }
}
```

```swift
class Solution {
    func maxEqualRowsAfterFlips(_ matrix: [[Int]]) -> Int {
        var counts = [String: Int]()
        var res = 0

        for row in matrix {
            let first = row[0]
            let key = String(row.map { ($0 ^ first) == 0 ? Character("0") : Character("1") })
            let count = counts[key, default: 0] + 1
            counts[key] = count
            res = max(res, count)
        }

        return res
    }
}
```

```rust
impl Solution {
    pub fn max_equal_rows_after_flips(matrix: Vec<Vec<i32>>) -> i32 {
        let mut counts = std::collections::HashMap::new();
        let mut res = 0;

        for row in matrix {
            let first = row[0];
            let key: Vec<u8> = row.iter().map(|&v| (v ^ first) as u8).collect();
            let count = counts.entry(key).or_insert(0);
            *count += 1;
            res = res.max(*count);
        }

        res
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[][]} matrix
     * @return {number}
     */
    maxEqualRowsAfterFlips(matrix: number[][]): number {
        const counts = new Map<string, number>();
        let res = 0;

        for (const row of matrix) {
            const first = row[0];
            const key = row.map((v) => v ^ first).join('');
            const count = (counts.get(key) ?? 0) + 1;
            counts.set(key, count);
            res = Math.max(res, count);
        }

        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(m \cdot n)$
- Space complexity: $O(m \cdot n)$

> Where $m$ is the number of rows and $n$ is the number of columns in `matrix`.

---

## 3. Binary Trie

### Intuition

Every normalized row is a binary sequence of length `n` starting with `0`. Instead of constructing a string or tuple and hashing it for each row, we can insert each normalized row directly into a binary trie where each node has at most two children (`0` and `1`). Walking down the trie along `row[c] ^ row[0]` leads identical normalized patterns to the exact same leaf node, where we increment a frequency counter and track the maximum.

### Algorithm

1. Create a binary trie root node where each node holds two child references (`0` and `1`) and a `count`.
2. Initialize `res = 0`.
3. For each `row` in `matrix`:
    - Start at the root node and set `first = row[0]`.
    - For each entry `v` in `row`:
        - Compute `bit = v ^ first`.
        - Create the child node for `bit` if it does not exist, and move to it.
    - Increment the leaf node's `count` and update `res = max(res, node.count)`.
4. Return `res`.

::tabs-start

```python
class Solution:
    def maxEqualRowsAfterFlips(self, matrix: List[List[int]]) -> int:
        children = [[-1, -1]]
        counts = [0]
        res = 0

        for row in matrix:
            node = 0
            first = row[0]
            for v in row:
                bit = v ^ first
                nxt = children[node][bit]
                if nxt == -1:
                    nxt = len(children)
                    children[node][bit] = nxt
                    children.append([-1, -1])
                    counts.append(0)
                node = nxt
            counts[node] += 1
            if counts[node] > res:
                res = counts[node]

        return res
```

```java
public class Solution {
    private class TrieNode {
        TrieNode[] children = new TrieNode[2];
        int count = 0;
    }

    public int maxEqualRowsAfterFlips(int[][] matrix) {
        TrieNode root = new TrieNode();
        int res = 0;

        for (int[] row : matrix) {
            TrieNode curr = root;
            int first = row[0];
            for (int v : row) {
                int bit = v ^ first;
                if (curr.children[bit] == null) {
                    curr.children[bit] = new TrieNode();
                }
                curr = curr.children[bit];
            }
            curr.count++;
            res = Math.max(res, curr.count);
        }

        return res;
    }
}
```

```cpp
class Solution {
public:
    int maxEqualRowsAfterFlips(vector<vector<int>>& matrix) {
        vector<array<int, 2>> children = {{-1, -1}};
        vector<int> counts = {0};
        int res = 0;

        for (const auto& row : matrix) {
            int node = 0;
            int first = row[0];
            for (int v : row) {
                int bit = v ^ first;
                if (children[node][bit] == -1) {
                    children[node][bit] = static_cast<int>(children.size());
                    children.push_back({-1, -1});
                    counts.push_back(0);
                }
                node = children[node][bit];
            }
            res = max(res, ++counts[node]);
        }

        return res;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[][]} matrix
     * @return {number}
     */
    maxEqualRowsAfterFlips(matrix) {
        const root = { children: [null, null], count: 0 };
        let res = 0;

        for (const row of matrix) {
            let curr = root;
            const first = row[0];
            for (const v of row) {
                const bit = v ^ first;
                if (curr.children[bit] === null) {
                    curr.children[bit] = { children: [null, null], count: 0 };
                }
                curr = curr.children[bit];
            }
            curr.count++;
            res = Math.max(res, curr.count);
        }

        return res;
    }
}
```

```csharp
public class Solution {
    private class TrieNode {
        public TrieNode[] Children = new TrieNode[2];
        public int Count;
    }

    public int MaxEqualRowsAfterFlips(int[][] matrix) {
        TrieNode root = new TrieNode();
        int res = 0;

        foreach (int[] row in matrix) {
            TrieNode curr = root;
            int first = row[0];
            foreach (int v in row) {
                int bit = v ^ first;
                if (curr.Children[bit] == null) {
                    curr.Children[bit] = new TrieNode();
                }
                curr = curr.Children[bit];
            }
            curr.Count++;
            res = Math.Max(res, curr.Count);
        }

        return res;
    }
}
```

```go
type trieNode struct {
    children [2]*trieNode
    count    int
}

func maxEqualRowsAfterFlips(matrix [][]int) int {
    root := &trieNode{}
    res := 0

    for _, row := range matrix {
        curr := root
        first := row[0]
        for _, v := range row {
            bit := v ^ first
            if curr.children[bit] == nil {
                curr.children[bit] = &trieNode{}
            }
            curr = curr.children[bit]
        }
        curr.count++
        if curr.count > res {
            res = curr.count
        }
    }

    return res
}
```

```kotlin
class Solution {
    private class TrieNode {
        val children = arrayOfNulls<TrieNode>(2)
        var count = 0
    }

    fun maxEqualRowsAfterFlips(matrix: Array<IntArray>): Int {
        val root = TrieNode()
        var res = 0

        for (row in matrix) {
            var curr = root
            val first = row[0]
            for (v in row) {
                val bit = v xor first
                if (curr.children[bit] == null) {
                    curr.children[bit] = TrieNode()
                }
                curr = curr.children[bit]!!
            }
            curr.count++
            res = maxOf(res, curr.count)
        }

        return res
    }
}
```

```swift
class Solution {
    private class TrieNode {
        var children: [TrieNode?] = [nil, nil]
        var count = 0
    }

    func maxEqualRowsAfterFlips(_ matrix: [[Int]]) -> Int {
        let root = TrieNode()
        var res = 0

        for row in matrix {
            var curr = root
            let first = row[0]
            for v in row {
                let bit = v ^ first
                if curr.children[bit] == nil {
                    curr.children[bit] = TrieNode()
                }
                curr = curr.children[bit]!
            }
            curr.count += 1
            res = max(res, curr.count)
        }

        return res
    }
}
```

```rust
impl Solution {
    pub fn max_equal_rows_after_flips(matrix: Vec<Vec<i32>>) -> i32 {
        let mut children = vec![[0usize; 2]];
        let mut counts = vec![0i32];
        let mut res = 0;

        for row in matrix {
            let mut node = 0;
            let first = row[0];
            for v in row {
                let bit = (v ^ first) as usize;
                if children[node][bit] == 0 {
                    let next = children.len();
                    children[node][bit] = next;
                    children.push([0, 0]);
                    counts.push(0);
                }
                node = children[node][bit];
            }
            counts[node] += 1;
            res = res.max(counts[node]);
        }

        res
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[][]} matrix
     * @return {number}
     */
    maxEqualRowsAfterFlips(matrix: number[][]): number {
        type TrieNode = {
            children: [TrieNode | null, TrieNode | null];
            count: number;
        };

        const root: TrieNode = { children: [null, null], count: 0 };
        let res = 0;

        for (const row of matrix) {
            let curr = root;
            const first = row[0];
            for (const v of row) {
                const bit = v ^ first;
                if (curr.children[bit] === null) {
                    curr.children[bit] = { children: [null, null], count: 0 };
                }
                curr = curr.children[bit]!;
            }
            curr.count++;
            res = Math.max(res, curr.count);
        }

        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(m \cdot n)$
- Space complexity: $O(m \cdot n)$

> Where $m$ is the number of rows and $n$ is the number of columns in `matrix`.

---

## Common Pitfalls

### Counting Only Identical Rows Without Complement Rows

Counting frequencies of raw rows misses pairs like `[1, 0, 1]` and `[0, 1, 0]`: flipping the middle column turns them into `[1, 1, 1]` and `[0, 0, 0]`, both of which are uniform. Always normalize each row relative to its first bit (`v ^ row[0]`) so complementary rows map to the same group.

### Trying to Pack a Row Into a Fixed-Width Integer Bitmask

Because a row can have up to `300` columns, encoding a normalized row as a 32-bit or 64-bit integer overflows. Represent the normalized pattern as a string, byte/integer sequence, tuple, or trie path instead.
