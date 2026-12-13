## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Trie Data Structure** - Storing strings in a prefix tree and tracking word-end counts at each node
- **Z-Algorithm** - Computing the Z-array of a string in linear time to identify prefixes that also appear as suffixes
- **64-bit Integers** - Preventing overflow when counting up to $n * (n - 1) / 2$ pairs for $n = 10 ^ 5$

---

## 1. Z-Algorithm + Trie

### Intuition

For a word `w` of length `L`, an earlier word `p` of length `k <= L` forms a valid pair with `w` if and only if:
1. `p` is a prefix of `w` (meaning `p` lies on the path of `w` in a standard prefix trie), and
2. The length-`k` prefix of `w` equals the length-`k` suffix of `w`.

The **Z-algorithm** lets us test condition (2) for every prefix length `k` of `w` in $O(L)$ total time: `z[i]` stores the length of the longest common prefix of `w` and `w[i:]`, so the prefix of length `k` matches the suffix of length `k` if and only if `k == L` or `z[L - k] == k`. As we walk `w` through a standard trie, whenever a prefix length `k` passes this check, we add the number of earlier words ending at that trie node to our answer, then increment the end-count at `w`'s final node.

### Algorithm

1. Initialize a standard 26-branch trie where each node stores `count`, the number of previously processed words ending at that node, and set `res = 0` (64-bit integer).
2. For each `word` of length `L` in `words`:
   - Compute its Z-array `z` of length `L` in $O(L)$ time.
   - Walk `word` from index `0` to `L - 1` starting at the trie root, creating child nodes as needed.
   - At index `i` (representing prefix length `k = i + 1`), if `k == L` or `z[L - k] == k`, add `cur.count` to `res`.
   - After finishing `word`, increment `cur.count` by `1`.
3. Return `res`.

::tabs-start

```python
class Solution:
    def countPrefixSuffixPairs(self, words: List[str]) -> int:
        children = [{}]
        counts = [0]
        res = 0

        for word in words:
            n = len(word)
            z = [0] * n
            l = r = 0
            for i in range(1, n):
                if i <= r:
                    z[i] = min(r - i + 1, z[i - l])
                while i + z[i] < n and word[z[i]] == word[i + z[i]]:
                    z[i] += 1
                if i + z[i] - 1 > r:
                    l, r = i, i + z[i] - 1

            cur = 0
            for i, ch in enumerate(word):
                if ch not in children[cur]:
                    children[cur][ch] = len(counts)
                    children.append({})
                    counts.append(0)
                cur = children[cur][ch]
                k = i + 1
                if k == n or z[n - k] == k:
                    res += counts[cur]
            counts[cur] += 1

        return res
```

```java
class TrieNode {
    TrieNode[] children = new TrieNode[26];
    int count = 0;
}

public class Solution {
    public long countPrefixSuffixPairs(String[] words) {
        TrieNode root = new TrieNode();
        long res = 0;

        for (String word : words) {
            int n = word.length();
            int[] z = new int[n];
            int l = 0, r = 0;
            for (int i = 1; i < n; i++) {
                if (i <= r) {
                    z[i] = Math.min(r - i + 1, z[i - l]);
                }
                while (i + z[i] < n && word.charAt(z[i]) == word.charAt(i + z[i])) {
                    z[i]++;
                }
                if (i + z[i] - 1 > r) {
                    l = i;
                    r = i + z[i] - 1;
                }
            }

            TrieNode cur = root;
            for (int i = 0; i < n; i++) {
                int idx = word.charAt(i) - 'a';
                if (cur.children[idx] == null) {
                    cur.children[idx] = new TrieNode();
                }
                cur = cur.children[idx];
                int k = i + 1;
                if (k == n || z[n - k] == k) {
                    res += cur.count;
                }
            }
            cur.count++;
        }

        return res;
    }
}
```

```cpp
class Solution {
    struct TrieNode {
        int children[26] = {};
        int count = 0;
    };

public:
    long long countPrefixSuffixPairs(vector<string>& words) {
        vector<TrieNode> nodes(1);
        long long res = 0;

        for (const string& word : words) {
            int n = word.size();
            vector<int> z(n, 0);
            int l = 0, r = 0;
            for (int i = 1; i < n; i++) {
                if (i <= r) {
                    z[i] = min(r - i + 1, z[i - l]);
                }
                while (i + z[i] < n && word[z[i]] == word[i + z[i]]) {
                    z[i]++;
                }
                if (i + z[i] - 1 > r) {
                    l = i;
                    r = i + z[i] - 1;
                }
            }

            int cur = 0;
            for (int i = 0; i < n; i++) {
                int idx = word[i] - 'a';
                if (nodes[cur].children[idx] == 0) {
                    nodes[cur].children[idx] = nodes.size();
                    nodes.emplace_back();
                }
                cur = nodes[cur].children[idx];
                int k = i + 1;
                if (k == n || z[n - k] == k) {
                    res += nodes[cur].count;
                }
            }
            nodes[cur].count++;
        }

        return res;
    }
};
```

```javascript
class TrieNode {
    constructor() {
        this.children = new Map();
        this.count = 0;
    }
}

class Solution {
    /**
     * @param {string[]} words
     * @return {number}
     */
    countPrefixSuffixPairs(words) {
        const root = new TrieNode();
        let res = 0;

        for (const word of words) {
            const n = word.length;
            const z = new Int32Array(n);
            let l = 0,
                r = 0;
            for (let i = 1; i < n; i++) {
                if (i <= r) {
                    z[i] = Math.min(r - i + 1, z[i - l]);
                }
                while (i + z[i] < n && word[z[i]] === word[i + z[i]]) {
                    z[i]++;
                }
                if (i + z[i] - 1 > r) {
                    l = i;
                    r = i + z[i] - 1;
                }
            }

            let cur = root;
            for (let i = 0; i < n; i++) {
                const ch = word[i];
                if (!cur.children.has(ch)) {
                    cur.children.set(ch, new TrieNode());
                }
                cur = cur.children.get(ch);
                const k = i + 1;
                if (k === n || z[n - k] === k) {
                    res += cur.count;
                }
            }
            cur.count++;
        }

        return res;
    }
}
```

```csharp
public class TrieNode {
    public TrieNode[] children = new TrieNode[26];
    public int count = 0;
}

public class Solution {
    public long CountPrefixSuffixPairs(string[] words) {
        TrieNode root = new TrieNode();
        long res = 0;

        foreach (string word in words) {
            int n = word.Length;
            int[] z = new int[n];
            int l = 0, r = 0;
            for (int i = 1; i < n; i++) {
                if (i <= r) {
                    z[i] = Math.Min(r - i + 1, z[i - l]);
                }
                while (i + z[i] < n && word[z[i]] == word[i + z[i]]) {
                    z[i]++;
                }
                if (i + z[i] - 1 > r) {
                    l = i;
                    r = i + z[i] - 1;
                }
            }

            TrieNode cur = root;
            for (int i = 0; i < n; i++) {
                int idx = word[i] - 'a';
                if (cur.children[idx] == null) {
                    cur.children[idx] = new TrieNode();
                }
                cur = cur.children[idx];
                int k = i + 1;
                if (k == n || z[n - k] == k) {
                    res += cur.count;
                }
            }
            cur.count++;
        }

        return res;
    }
}
```

```go
type TrieNode struct {
    children [26]*TrieNode
    count    int
}

func countPrefixSuffixPairs(words []string) int64 {
    root := &TrieNode{}
    var res int64 = 0

    for _, word := range words {
        n := len(word)
        z := make([]int, n)
        l, r := 0, 0
        for i := 1; i < n; i++ {
            if i <= r {
                z[i] = r - i + 1
                if z[i-l] < z[i] {
                    z[i] = z[i-l]
                }
            }
            for i+z[i] < n && word[z[i]] == word[i+z[i]] {
                z[i]++
            }
            if i+z[i]-1 > r {
                l = i
                r = i + z[i] - 1
            }
        }

        cur := root
        for i := 0; i < n; i++ {
            idx := word[i] - 'a'
            if cur.children[idx] == nil {
                cur.children[idx] = &TrieNode{}
            }
            cur = cur.children[idx]
            k := i + 1
            if k == n || z[n-k] == k {
                res += int64(cur.count)
            }
        }
        cur.count++
    }

    return res
}
```

```kotlin
class TrieNode {
    val children = arrayOfNulls<TrieNode>(26)
    var count = 0
}

class Solution {
    fun countPrefixSuffixPairs(words: Array<String>): Long {
        val root = TrieNode()
        var res = 0L

        for (word in words) {
            val n = word.length
            val z = IntArray(n)
            var l = 0
            var r = 0
            for (i in 1 until n) {
                if (i <= r) {
                    z[i] = minOf(r - i + 1, z[i - l])
                }
                while (i + z[i] < n && word[z[i]] == word[i + z[i]]) {
                    z[i]++
                }
                if (i + z[i] - 1 > r) {
                    l = i
                    r = i + z[i] - 1
                }
            }

            var cur = root
            for (i in 0 until n) {
                val idx = word[i] - 'a'
                if (cur.children[idx] == null) {
                    cur.children[idx] = TrieNode()
                }
                cur = cur.children[idx]!!
                val k = i + 1
                if (k == n || z[n - k] == k) {
                    res += cur.count
                }
            }
            cur.count++
        }

        return res
    }
}
```

```swift
class Solution {
    func countPrefixSuffixPairs(_ words: [String]) -> Int {
        var children = [[Int]](repeating: [Int](repeating: 0, count: 26), count: 1)
        var counts = [0]
        var res = 0

        for word in words {
            let bytes = Array(word.utf8)
            let n = bytes.count
            var z = [Int](repeating: 0, count: n)
            var l = 0
            var r = 0
            if n > 1 {
                for i in 1..<n {
                    if i <= r {
                        z[i] = min(r - i + 1, z[i - l])
                    }
                    while i + z[i] < n && bytes[z[i]] == bytes[i + z[i]] {
                        z[i] += 1
                    }
                    if i + z[i] - 1 > r {
                        l = i
                        r = i + z[i] - 1
                    }
                }
            }

            var cur = 0
            for i in 0..<n {
                let idx = Int(bytes[i]) - 97
                if children[cur][idx] == 0 {
                    children[cur][idx] = counts.count
                    children.append([Int](repeating: 0, count: 26))
                    counts.append(0)
                }
                cur = children[cur][idx]
                let k = i + 1
                if k == n || z[n - k] == k {
                    res += counts[cur]
                }
            }
            counts[cur] += 1
        }

        return res
    }
}
```

```rust
impl Solution {
    pub fn count_prefix_suffix_pairs(words: Vec<String>) -> i64 {
        let mut children = vec![[0usize; 26]];
        let mut counts = vec![0i64];
        let mut res = 0i64;

        for word in &words {
            let bytes = word.as_bytes();
            let n = bytes.len();
            let mut z = vec![0usize; n];
            let (mut l, mut r) = (0usize, 0usize);
            for i in 1..n {
                if i <= r {
                    z[i] = (r - i + 1).min(z[i - l]);
                }
                while i + z[i] < n && bytes[z[i]] == bytes[i + z[i]] {
                    z[i] += 1;
                }
                if i + z[i] > 0 && i + z[i] - 1 > r {
                    l = i;
                    r = i + z[i] - 1;
                }
            }

            let mut cur = 0usize;
            for i in 0..n {
                let idx = (bytes[i] - b'a') as usize;
                if children[cur][idx] == 0 {
                    children[cur][idx] = counts.len();
                    children.push([0usize; 26]);
                    counts.push(0);
                }
                cur = children[cur][idx];
                let k = i + 1;
                if k == n || z[n - k] == k {
                    res += counts[cur];
                }
            }
            counts[cur] += 1;
        }

        res
    }
}
```

```typescript
class TrieNode {
    children: Map<string, TrieNode>;
    count: number;

    constructor() {
        this.children = new Map();
        this.count = 0;
    }
}

class Solution {
    /**
     * @param {string[]} words
     * @return {number}
     */
    countPrefixSuffixPairs(words: string[]): number {
        const root = new TrieNode();
        let res = 0;

        for (const word of words) {
            const n = word.length;
            const z = new Int32Array(n);
            let l = 0,
                r = 0;
            for (let i = 1; i < n; i++) {
                if (i <= r) {
                    z[i] = Math.min(r - i + 1, z[i - l]);
                }
                while (i + z[i] < n && word[z[i]] === word[i + z[i]]) {
                    z[i]++;
                }
                if (i + z[i] - 1 > r) {
                    l = i;
                    r = i + z[i] - 1;
                }
            }

            let cur = root;
            for (let i = 0; i < n; i++) {
                const ch = word[i];
                if (!cur.children.has(ch)) {
                    cur.children.set(ch, new TrieNode());
                }
                cur = cur.children.get(ch)!;
                const k = i + 1;
                if (k === n || z[n - k] === k) {
                    res += cur.count;
                }
            }
            cur.count++;
        }

        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(N)$
- Space complexity: $O(N)$

> Where $N$ is the total number of characters across all words in `words`. Computing the Z-array and traversing the trie both process each character in $O(1)$ amortized time.

---

## 2. Paired-Character Trie

### Intuition

We can check both the prefix and suffix conditions simultaneously without running the Z-algorithm at all. Notice that a word `w1` of length `k` is both a prefix and a suffix of `w2` of length `L` if and only if for every index `i` from `0` to `k - 1`:
- `w1[i] == w2[i]` (prefix match), and
- `w1[k - 1 - i] == w2[L - 1 - i]` (suffix match).

If we transform every word `w` into the sequence of character pairs `(w[i], w[L - 1 - i])` for `i = 0..L - 1`, then `w1` is both a prefix and a suffix of `w2` if and only if `w1`'s pair sequence is a **prefix** of `w2`'s pair sequence. Storing these pair sequences in a single trie (encoding each pair `(c1, c2)` as an integer `(c1 - 'a') * 26 + (c2 - 'a')` in `[0, 675]`) lets us count all matching earlier words in a single pass.

### Algorithm

1. Initialize an empty trie whose edges are keyed by encoded character pairs `(w[i] - 'a') * 26 + (w[L - 1 - i] - 'a')`, and each node tracks `count` (how many earlier words end at that node).
2. Initialize `res = 0` as a 64-bit integer.
3. For each `word` of length `L` in `words`:
   - Start at the root node.
   - For `i` from `0` to `L - 1`:
     - Compute `pairKey = (word[i] - 'a') * 26 + (word[L - 1 - i] - 'a')`.
     - Move to the child for `pairKey`, creating it if absent.
     - Add `cur.count` to `res`, because any earlier word ending here matches both the first `i + 1` and last `i + 1` characters of `word`.
   - Increment `cur.count` by `1`.
4. Return `res`.

::tabs-start

```python
class Solution:
    def countPrefixSuffixPairs(self, words: List[str]) -> int:
        edges = {}
        counts = [0]
        res = 0

        for word in words:
            n = len(word)
            cur = 0
            for i in range(n):
                key = cur * 676 + (ord(word[i]) - 97) * 26 + (ord(word[n - 1 - i]) - 97)
                if key not in edges:
                    edges[key] = len(counts)
                    counts.append(0)
                cur = edges[key]
                res += counts[cur]
            counts[cur] += 1

        return res
```

```java
public class Solution {
    public long countPrefixSuffixPairs(String[] words) {
        Map<Long, Integer> edges = new HashMap<>();
        List<Integer> counts = new ArrayList<>();
        counts.add(0);
        long res = 0;

        for (String word : words) {
            int n = word.length();
            int cur = 0;
            for (int i = 0; i < n; i++) {
                int pair = (word.charAt(i) - 'a') * 26 + (word.charAt(n - 1 - i) - 'a');
                long key = (long) cur * 676 + pair;
                Integer next = edges.get(key);
                if (next == null) {
                    next = counts.size();
                    edges.put(key, next);
                    counts.add(0);
                }
                cur = next;
                res += counts.get(cur);
            }
            counts.set(cur, counts.get(cur) + 1);
        }

        return res;
    }
}
```

```cpp
class Solution {
public:
    long long countPrefixSuffixPairs(vector<string>& words) {
        unordered_map<long long, int> edges;
        vector<int> counts(1, 0);
        long long res = 0;

        for (const string& word : words) {
            int n = word.size();
            int cur = 0;
            for (int i = 0; i < n; i++) {
                int pair = (word[i] - 'a') * 26 + (word[n - 1 - i] - 'a');
                long long key = (long long)cur * 676 + pair;
                auto it = edges.find(key);
                if (it == edges.end()) {
                    int next = counts.size();
                    edges[key] = next;
                    counts.push_back(0);
                    cur = next;
                } else {
                    cur = it->second;
                }
                res += counts[cur];
            }
            counts[cur]++;
        }

        return res;
    }
};
```

```javascript
class Solution {
    /**
     * @param {string[]} words
     * @return {number}
     */
    countPrefixSuffixPairs(words) {
        const edges = new Map();
        const counts = [0];
        let res = 0;

        for (const word of words) {
            const n = word.length;
            let cur = 0;
            for (let i = 0; i < n; i++) {
                const pair =
                    (word.charCodeAt(i) - 97) * 26 +
                    (word.charCodeAt(n - 1 - i) - 97);
                const key = cur * 676 + pair;
                let next = edges.get(key);
                if (next === undefined) {
                    next = counts.length;
                    edges.set(key, next);
                    counts.push(0);
                }
                cur = next;
                res += counts[cur];
            }
            counts[cur]++;
        }

        return res;
    }
}
```

```csharp
public class Solution {
    public long CountPrefixSuffixPairs(string[] words) {
        var edges = new Dictionary<long, int>();
        var counts = new List<int> { 0 };
        long res = 0;

        foreach (string word in words) {
            int n = word.Length;
            int cur = 0;
            for (int i = 0; i < n; i++) {
                int pair = (word[i] - 'a') * 26 + (word[n - 1 - i] - 'a');
                long key = (long)cur * 676 + pair;
                if (!edges.TryGetValue(key, out int next)) {
                    next = counts.Count;
                    edges[key] = next;
                    counts.Add(0);
                }
                cur = next;
                res += counts[cur];
            }
            counts[cur]++;
        }

        return res;
    }
}
```

```go
func countPrefixSuffixPairs(words []string) int64 {
    edges := make(map[int64]int)
    counts := []int{0}
    var res int64 = 0

    for _, word := range words {
        n := len(word)
        cur := 0
        for i := 0; i < n; i++ {
            pair := int64(word[i]-'a')*26 + int64(word[n-1-i]-'a')
            key := int64(cur)*676 + pair
            next, ok := edges[key]
            if !ok {
                next = len(counts)
                edges[key] = next
                counts = append(counts, 0)
            }
            cur = next
            res += int64(counts[cur])
        }
        counts[cur]++
    }

    return res
}
```

```kotlin
class Solution {
    fun countPrefixSuffixPairs(words: Array<String>): Long {
        val edges = HashMap<Long, Int>()
        val counts = ArrayList<Int>()
        counts.add(0)
        var res = 0L

        for (word in words) {
            val n = word.length
            var cur = 0
            for (i in 0 until n) {
                val pair = (word[i] - 'a') * 26 + (word[n - 1 - i] - 'a')
                val key = cur.toLong() * 676L + pair
                var next = edges[key]
                if (next == null) {
                    next = counts.size
                    edges[key] = next
                    counts.add(0)
                }
                cur = next
                res += counts[cur]
            }
            counts[cur]++
        }

        return res
    }
}
```

```swift
class Solution {
    func countPrefixSuffixPairs(_ words: [String]) -> Int {
        var edges = [Int: Int]()
        var counts = [0]
        var res = 0

        for word in words {
            let bytes = Array(word.utf8)
            let n = bytes.count
            var cur = 0
            for i in 0..<n {
                let pair = (Int(bytes[i]) - 97) * 26 + (Int(bytes[n - 1 - i]) - 97)
                let key = cur * 676 + pair
                if let next = edges[key] {
                    cur = next
                } else {
                    let next = counts.count
                    edges[key] = next
                    counts.append(0)
                    cur = next
                }
                res += counts[cur]
            }
            counts[cur] += 1
        }

        return res
    }
}
```

```rust
use std::collections::HashMap;

impl Solution {
    pub fn count_prefix_suffix_pairs(words: Vec<String>) -> i64 {
        let mut edges: HashMap<u64, usize> = HashMap::new();
        let mut counts = vec![0i64];
        let mut res = 0i64;

        for word in &words {
            let bytes = word.as_bytes();
            let n = bytes.len();
            let mut cur = 0usize;
            for i in 0..n {
                let pair = (bytes[i] - b'a') as u64 * 26 + (bytes[n - 1 - i] - b'a') as u64;
                let key = cur as u64 * 676 + pair;
                cur = *edges.entry(key).or_insert_with(|| {
                    counts.push(0);
                    counts.len() - 1
                });
                res += counts[cur];
            }
            counts[cur] += 1;
        }

        res
    }
}
```

```typescript
class Solution {
    /**
     * @param {string[]} words
     * @return {number}
     */
    countPrefixSuffixPairs(words: string[]): number {
        const edges = new Map<number, number>();
        const counts: number[] = [0];
        let res = 0;

        for (const word of words) {
            const n = word.length;
            let cur = 0;
            for (let i = 0; i < n; i++) {
                const pair =
                    (word.charCodeAt(i) - 97) * 26 +
                    (word.charCodeAt(n - 1 - i) - 97);
                const key = cur * 676 + pair;
                let next = edges.get(key);
                if (next === undefined) {
                    next = counts.length;
                    edges.set(key, next);
                    counts.push(0);
                }
                cur = next;
                res += counts[cur];
            }
            counts[cur]++;
        }

        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(N)$
- Space complexity: $O(N)$

> Where $N$ is the total number of characters across all words in `words`. Each character position performs one hash-table lookup and insertion in $O(1)$ expected time, and at most $N$ trie nodes are created.

---

## Common Pitfalls

### 32-bit Integer Overflow on the Result

When `words` contains $10 ^ 5$ identical strings (such as `["a", "a", ..., "a"]`), the number of valid pairs is $10 ^ 5 * (10 ^ 5 - 1) / 2 = 4,999,950,000$, which exceeds the 32-bit signed integer limit ($2,147,483,647$). Always accumulate the answer in a 64-bit integer (`long`, `long long`, `int64`, `i64`).

### Stack Overflow from Deep Recursive Trie Cleanup

A single word can have length up to $10 ^ 5$, creating a trie chain of depth $10 ^ 5$. In languages with deterministic recursive destruction (like Rust's default `Drop` or Swift's ARC on reference-type nodes), freeing a deeply nested tree of heap nodes can overflow the call stack. Storing trie nodes in a flat index-based array or edge map completely eliminates this risk.

### Reusing Brute-Force Pair Comparison from Part I

In Part I, $n \le 50$ allowed checking all $O(n ^ 2)$ pairs directly. Here $n \le 10 ^ 5$, so any nested loop over pairs will immediately hit Time Limit Exceeded.
