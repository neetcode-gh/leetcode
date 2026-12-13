## Prerequisites

Before attempting this problem, you should be comfortable with:

- **String Manipulation** - Extracting substrings and comparing prefixes of strings
- **Trie Data Structure** - Storing strings in a prefix tree to share common prefixes and count distinct paths
- **Sorting** - Ordering strings lexicographically to group similar prefixes together

---

## 1. Suffix Sorting + Longest Common Prefix

### Intuition

Every nonempty substring of `s` is a prefix of at least one suffix of `s`. A string of length `n` has `n * (n + 1) / 2` total nonempty substrings, including duplicates.

If we sort all `n` suffixes of `s` lexicographically, any duplicate substring appears as a shared prefix of consecutive suffixes in sorted order. Specifically, if two adjacent sorted suffixes share a longest common prefix (LCP) of length `k`, then those `k` prefixes were already counted by the previous suffix and must be subtracted to avoid double-counting.

### Algorithm

1. Generate all `n` suffixes of `s` (`s[0:]`, `s[1:]`, ..., `s[n-1:]`) and sort them lexicographically.
2. Initialize `res = n * (n + 1) / 2`, representing all possible substrings before removing duplicates.
3. For each adjacent pair of sorted suffixes `suffixes[i - 1]` and `suffixes[i]`:
   - Count their longest common prefix length `common`.
   - Subtract `common` from `res`.
4. Return `res`.

::tabs-start

```python
class Solution:
    def countDistinct(self, s: str) -> int:
        n = len(s)
        suffixes = sorted(s[i:] for i in range(n))
        res = n * (n + 1) // 2

        for i in range(1, n):
            a, b = suffixes[i - 1], suffixes[i]
            common = 0
            while common < min(len(a), len(b)) and a[common] == b[common]:
                common += 1
            res -= common

        return res
```

```java
public class Solution {
    public int countDistinct(String s) {
        int n = s.length();
        String[] suffixes = new String[n];
        for (int i = 0; i < n; i++) {
            suffixes[i] = s.substring(i);
        }
        Arrays.sort(suffixes);

        int res = n * (n + 1) / 2;
        for (int i = 1; i < n; i++) {
            String a = suffixes[i - 1];
            String b = suffixes[i];
            int common = 0;
            int limit = Math.min(a.length(), b.length());
            while (common < limit && a.charAt(common) == b.charAt(common)) {
                common++;
            }
            res -= common;
        }
        return res;
    }
}
```

```cpp
class Solution {
public:
    int countDistinct(string s) {
        int n = s.size();
        vector<string> suffixes;
        suffixes.reserve(n);
        for (int i = 0; i < n; i++) {
            suffixes.push_back(s.substr(i));
        }
        sort(suffixes.begin(), suffixes.end());

        int res = n * (n + 1) / 2;
        for (int i = 1; i < n; i++) {
            const string& a = suffixes[i - 1];
            const string& b = suffixes[i];
            int common = 0;
            int limit = min(a.size(), b.size());
            while (common < limit && a[common] == b[common]) {
                common++;
            }
            res -= common;
        }
        return res;
    }
};
```

```javascript
class Solution {
    /**
     * @param {string} s
     * @return {number}
     */
    countDistinct(s) {
        const n = s.length;
        const suffixes = [];
        for (let i = 0; i < n; i++) {
            suffixes.push(s.slice(i));
        }
        suffixes.sort();

        let res = (n * (n + 1)) / 2;
        for (let i = 1; i < n; i++) {
            const a = suffixes[i - 1];
            const b = suffixes[i];
            let common = 0;
            const limit = Math.min(a.length, b.length);
            while (common < limit && a[common] === b[common]) {
                common++;
            }
            res -= common;
        }
        return res;
    }
}
```

```csharp
public class Solution {
    public int CountDistinct(string s) {
        int n = s.Length;
        string[] suffixes = new string[n];
        for (int i = 0; i < n; i++) {
            suffixes[i] = s.Substring(i);
        }
        Array.Sort(suffixes, StringComparer.Ordinal);

        int res = n * (n + 1) / 2;
        for (int i = 1; i < n; i++) {
            string a = suffixes[i - 1];
            string b = suffixes[i];
            int common = 0;
            int limit = Math.Min(a.Length, b.Length);
            while (common < limit && a[common] == b[common]) {
                common++;
            }
            res -= common;
        }
        return res;
    }
}
```

```go
func countDistinct(s string) int {
    n := len(s)
    suffixes := make([]string, n)
    for i := 0; i < n; i++ {
        suffixes[i] = s[i:]
    }
    sort.Strings(suffixes)

    res := n * (n + 1) / 2
    for i := 1; i < n; i++ {
        a, b := suffixes[i-1], suffixes[i]
        common := 0
        for common < len(a) && common < len(b) && a[common] == b[common] {
            common++
        }
        res -= common
    }
    return res
}
```

```kotlin
class Solution {
    fun countDistinct(s: String): Int {
        val n = s.length
        val suffixes = Array(n) { s.substring(it) }
        suffixes.sort()

        var res = n * (n + 1) / 2
        for (i in 1 until n) {
            val a = suffixes[i - 1]
            val b = suffixes[i]
            var common = 0
            val limit = minOf(a.length, b.length)
            while (common < limit && a[common] == b[common]) {
                common++
            }
            res -= common
        }
        return res
    }
}
```

```swift
class Solution {
    func countDistinct(_ s: String) -> Int {
        let bytes = Array(s.utf8)
        let n = bytes.count
        let suffixes = (0..<n).map { Array(bytes[$0...]) }.sorted {
            $0.lexicographicallyPrecedes($1)
        }

        var res = n * (n + 1) / 2
        if n > 1 {
            for i in 1..<n {
                let a = suffixes[i - 1]
                let b = suffixes[i]
                var common = 0
                let limit = min(a.count, b.count)
                while common < limit && a[common] == b[common] {
                    common += 1
                }
                res -= common
            }
        }
        return res
    }
}
```

```rust
impl Solution {
    pub fn count_distinct(s: String) -> i32 {
        let bytes = s.as_bytes();
        let n = bytes.len();
        let mut suffixes: Vec<&[u8]> = (0..n).map(|i| &bytes[i..]).collect();
        suffixes.sort_unstable();

        let mut res = n * (n + 1) / 2;
        for pair in suffixes.windows(2) {
            let common = pair[0]
                .iter()
                .zip(pair[1].iter())
                .take_while(|(a, b)| a == b)
                .count();
            res -= common;
        }
        res as i32
    }
}
```

```typescript
class Solution {
    /**
     * @param {string} s
     * @return {number}
     */
    countDistinct(s: string): number {
        const n = s.length;
        const suffixes: string[] = [];
        for (let i = 0; i < n; i++) {
            suffixes.push(s.slice(i));
        }
        suffixes.sort();

        let res = (n * (n + 1)) / 2;
        for (let i = 1; i < n; i++) {
            const a = suffixes[i - 1];
            const b = suffixes[i];
            let common = 0;
            const limit = Math.min(a.length, b.length);
            while (common < limit && a[common] === b[common]) {
                common++;
            }
            res -= common;
        }
        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n ^ 2 \log n)$
- Space complexity: $O(n ^ 2)$

> Where $n$ is the length of the string `s`. Sorting $n$ suffixes of length up to $n$ takes $O(n ^ 2 \log n)$ time, and storing all suffix strings takes $O(n ^ 2)$ space (or $O(n)$ space when using slices/views).

---

## 2. Trie

### Intuition

A trie built from all suffixes of `s` merges every shared prefix into a single path from the root. Because every nonempty substring of `s` is a prefix of some suffix, each node in this suffix trie (other than the root) corresponds to exactly one distinct nonempty substring.

Therefore, we do not need to store substrings explicitly or use a hash set. We simply insert every suffix into the trie and increment our counter whenever a new node is created.

### Algorithm

1. Initialize an empty trie with a root node and `res = 0`.
2. For each starting index `i` from `0` to `n - 1`:
   - Start at the root node.
   - For each index `j` from `i` to `n - 1`:
     - If the current node has no child for `s[j]`, create one and increment `res`.
     - Move to that child node.
3. Return `res`.

::tabs-start

```python
class Solution:
    def countDistinct(self, s: str) -> int:
        root = {}
        res = 0
        n = len(s)

        for i in range(n):
            cur = root
            for j in range(i, n):
                ch = s[j]
                if ch not in cur:
                    cur[ch] = {}
                    res += 1
                cur = cur[ch]

        return res
```

```java
class TrieNode {
    TrieNode[] children = new TrieNode[26];
}

public class Solution {
    public int countDistinct(String s) {
        TrieNode root = new TrieNode();
        int res = 0;
        int n = s.length();

        for (int i = 0; i < n; i++) {
            TrieNode cur = root;
            for (int j = i; j < n; j++) {
                int idx = s.charAt(j) - 'a';
                if (cur.children[idx] == null) {
                    cur.children[idx] = new TrieNode();
                    res++;
                }
                cur = cur.children[idx];
            }
        }
        return res;
    }
}
```

```cpp
class Solution {
    struct TrieNode {
        int children[26] = {};
    };

public:
    int countDistinct(string s) {
        int n = s.size();
        vector<TrieNode> nodes(1);
        int res = 0;

        for (int i = 0; i < n; i++) {
            int cur = 0;
            for (int j = i; j < n; j++) {
                int idx = s[j] - 'a';
                if (nodes[cur].children[idx] == 0) {
                    nodes[cur].children[idx] = nodes.size();
                    nodes.emplace_back();
                    res++;
                }
                cur = nodes[cur].children[idx];
            }
        }
        return res;
    }
};
```

```javascript
class TrieNode {
    constructor() {
        this.children = new Array(26).fill(null);
    }
}

class Solution {
    /**
     * @param {string} s
     * @return {number}
     */
    countDistinct(s) {
        const root = new TrieNode();
        let res = 0;
        const n = s.length;

        for (let i = 0; i < n; i++) {
            let cur = root;
            for (let j = i; j < n; j++) {
                const idx = s.charCodeAt(j) - 97;
                if (cur.children[idx] === null) {
                    cur.children[idx] = new TrieNode();
                    res++;
                }
                cur = cur.children[idx];
            }
        }
        return res;
    }
}
```

```csharp
public class TrieNode {
    public TrieNode[] children = new TrieNode[26];
}

public class Solution {
    public int CountDistinct(string s) {
        TrieNode root = new TrieNode();
        int res = 0;
        int n = s.Length;

        for (int i = 0; i < n; i++) {
            TrieNode cur = root;
            for (int j = i; j < n; j++) {
                int idx = s[j] - 'a';
                if (cur.children[idx] == null) {
                    cur.children[idx] = new TrieNode();
                    res++;
                }
                cur = cur.children[idx];
            }
        }
        return res;
    }
}
```

```go
type TrieNode struct {
    children [26]*TrieNode
}

func countDistinct(s string) int {
    root := &TrieNode{}
    res := 0
    n := len(s)

    for i := 0; i < n; i++ {
        cur := root
        for j := i; j < n; j++ {
            idx := s[j] - 'a'
            if cur.children[idx] == nil {
                cur.children[idx] = &TrieNode{}
                res++
            }
            cur = cur.children[idx]
        }
    }
    return res
}
```

```kotlin
class TrieNode {
    val children = arrayOfNulls<TrieNode>(26)
}

class Solution {
    fun countDistinct(s: String): Int {
        val root = TrieNode()
        var res = 0
        val n = s.length

        for (i in 0 until n) {
            var cur = root
            for (j in i until n) {
                val idx = s[j] - 'a'
                if (cur.children[idx] == null) {
                    cur.children[idx] = TrieNode()
                    res++
                }
                cur = cur.children[idx]!!
            }
        }
        return res
    }
}
```

```swift
class Solution {
    func countDistinct(_ s: String) -> Int {
        let bytes = Array(s.utf8)
        let n = bytes.count
        var nodes = [[Int]](repeating: [Int](repeating: 0, count: 26), count: 1)
        var res = 0

        for i in 0..<n {
            var cur = 0
            for j in i..<n {
                let idx = Int(bytes[j]) - 97
                if nodes[cur][idx] == 0 {
                    nodes[cur][idx] = nodes.count
                    nodes.append([Int](repeating: 0, count: 26))
                    res += 1
                }
                cur = nodes[cur][idx]
            }
        }
        return res
    }
}
```

```rust
impl Solution {
    pub fn count_distinct(s: String) -> i32 {
        let bytes = s.as_bytes();
        let n = bytes.len();
        let mut nodes = vec![[0usize; 26]];
        let mut res = 0;

        for i in 0..n {
            let mut cur = 0;
            for j in i..n {
                let idx = (bytes[j] - b'a') as usize;
                if nodes[cur][idx] == 0 {
                    nodes[cur][idx] = nodes.len();
                    nodes.push([0usize; 26]);
                    res += 1;
                }
                cur = nodes[cur][idx];
            }
        }
        res
    }
}
```

```typescript
class TrieNode {
    children: (TrieNode | null)[];

    constructor() {
        this.children = new Array(26).fill(null);
    }
}

class Solution {
    /**
     * @param {string} s
     * @return {number}
     */
    countDistinct(s: string): number {
        const root = new TrieNode();
        let res = 0;
        const n = s.length;

        for (let i = 0; i < n; i++) {
            let cur = root;
            for (let j = i; j < n; j++) {
                const idx = s.charCodeAt(j) - 97;
                if (cur.children[idx] === null) {
                    cur.children[idx] = new TrieNode();
                    res++;
                }
                cur = cur.children[idx]!;
            }
        }
        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n ^ 2)$
- Space complexity: $O(n ^ 2)$

> Where $n$ is the length of the string `s`. In the worst case (when all characters are distinct), the trie creates $n * (n + 1) / 2$ nodes.

---

## 3. Suffix Automaton

### Intuition

To solve the linear-time follow-up, we can compress the suffix trie into a **Suffix Automaton (SAM)**. A suffix automaton is a minimal deterministic finite automaton that recognizes all substrings of `s` using at most `2n - 1` states.

Each state `v` represents an equivalence class of substrings that occur at the exact same set of ending positions in `s`. The lengths of substrings represented by state `v` form a contiguous interval `(len[link[v]], len[v]]`, where `len[v]` is the longest substring in `v` and `link[v]` is its suffix link. Summing `len[v] - len[link[v]]` over all non-initial states directly yields the total number of distinct nonempty substrings in $O(n)$ time.

### Algorithm

1. Initialize the automaton with a single root state `0` having `len = 0`, `link = -1`, and empty transitions, and set `last = 0`.
2. For each character `ch` in `s`:
   - Create a new state `cur` with `len[cur] = len[last] + 1`.
   - Follow suffix links from `p = last` while `p != -1` and `p` has no transition on `ch`, setting `next[p][ch] = cur`.
   - If `p == -1`, set `link[cur] = 0`.
   - Otherwise, let `q = next[p][ch]`. If `len[p] + 1 == len[q]`, set `link[cur] = q`.
   - Otherwise, create a `clone` state copying `q`'s transitions and suffix link with `len[clone] = len[p] + 1`, redirect transitions to `q` along suffix links from `p` to `clone`, and set `link[q] = link[cur] = clone`.
   - Update `last = cur`.
3. Sum `len[v] - len[link[v]]` for every state `v >= 1` and return the total.

::tabs-start

```python
class Solution:
    def countDistinct(self, s: str) -> int:
        next_state = [{}]
        length = [0]
        link = [-1]
        last = 0

        for ch in s:
            cur = len(length)
            next_state.append({})
            length.append(length[last] + 1)
            link.append(0)

            p = last
            while p != -1 and ch not in next_state[p]:
                next_state[p][ch] = cur
                p = link[p]

            if p == -1:
                link[cur] = 0
            else:
                q = next_state[p][ch]
                if length[p] + 1 == length[q]:
                    link[cur] = q
                else:
                    clone = len(length)
                    next_state.append(next_state[q].copy())
                    length.append(length[p] + 1)
                    link.append(link[q])
                    while p != -1 and next_state[p].get(ch) == q:
                        next_state[p][ch] = clone
                        p = link[p]
                    link[q] = link[cur] = clone
            last = cur

        res = 0
        for v in range(1, len(length)):
            res += length[v] - length[link[v]]
        return res
```

```java
public class Solution {
    public int countDistinct(String s) {
        int n = s.length();
        int maxStates = 2 * n;
        int[][] next = new int[maxStates][26];
        for (int i = 0; i < maxStates; i++) {
            Arrays.fill(next[i], -1);
        }
        int[] len = new int[maxStates];
        int[] link = new int[maxStates];
        link[0] = -1;

        int size = 1;
        int last = 0;

        for (int i = 0; i < n; i++) {
            int c = s.charAt(i) - 'a';
            int cur = size++;
            len[cur] = len[last] + 1;

            int p = last;
            while (p != -1 && next[p][c] == -1) {
                next[p][c] = cur;
                p = link[p];
            }

            if (p == -1) {
                link[cur] = 0;
            } else {
                int q = next[p][c];
                if (len[p] + 1 == len[q]) {
                    link[cur] = q;
                } else {
                    int clone = size++;
                    len[clone] = len[p] + 1;
                    link[clone] = link[q];
                    System.arraycopy(next[q], 0, next[clone], 0, 26);
                    while (p != -1 && next[p][c] == q) {
                        next[p][c] = clone;
                        p = link[p];
                    }
                    link[q] = clone;
                    link[cur] = clone;
                }
            }
            last = cur;
        }

        int res = 0;
        for (int v = 1; v < size; v++) {
            res += len[v] - len[link[v]];
        }
        return res;
    }
}
```

```cpp
class Solution {
    struct State {
        int len = 0;
        int link = -1;
        int next[26];
        State() {
            fill(begin(next), end(next), -1);
        }
    };

public:
    int countDistinct(string s) {
        int n = s.size();
        vector<State> states;
        states.reserve(2 * n);
        states.emplace_back();
        int last = 0;

        for (char ch : s) {
            int c = ch - 'a';
            int cur = states.size();
            states.emplace_back();
            states[cur].len = states[last].len + 1;

            int p = last;
            while (p != -1 && states[p].next[c] == -1) {
                states[p].next[c] = cur;
                p = states[p].link;
            }

            if (p == -1) {
                states[cur].link = 0;
            } else {
                int q = states[p].next[c];
                if (states[p].len + 1 == states[q].len) {
                    states[cur].link = q;
                } else {
                    int clone = states.size();
                    State cloned = states[q];
                    cloned.len = states[p].len + 1;
                    states.push_back(cloned);
                    while (p != -1 && states[p].next[c] == q) {
                        states[p].next[c] = clone;
                        p = states[p].link;
                    }
                    states[q].link = clone;
                    states[cur].link = clone;
                }
            }
            last = cur;
        }

        int res = 0;
        for (int v = 1; v < (int)states.size(); v++) {
            res += states[v].len - states[states[v].link].len;
        }
        return res;
    }
};
```

```javascript
class Solution {
    /**
     * @param {string} s
     * @return {number}
     */
    countDistinct(s) {
        const next = [new Int32Array(26).fill(-1)];
        const len = [0];
        const link = [-1];
        let last = 0;

        for (let i = 0; i < s.length; i++) {
            const c = s.charCodeAt(i) - 97;
            const cur = len.length;
            next.push(new Int32Array(26).fill(-1));
            len.push(len[last] + 1);
            link.push(0);

            let p = last;
            while (p !== -1 && next[p][c] === -1) {
                next[p][c] = cur;
                p = link[p];
            }

            if (p === -1) {
                link[cur] = 0;
            } else {
                const q = next[p][c];
                if (len[p] + 1 === len[q]) {
                    link[cur] = q;
                } else {
                    const clone = len.length;
                    next.push(new Int32Array(next[q]));
                    len.push(len[p] + 1);
                    link.push(link[q]);
                    while (p !== -1 && next[p][c] === q) {
                        next[p][c] = clone;
                        p = link[p];
                    }
                    link[q] = clone;
                    link[cur] = clone;
                }
            }
            last = cur;
        }

        let res = 0;
        for (let v = 1; v < len.length; v++) {
            res += len[v] - len[link[v]];
        }
        return res;
    }
}
```

```csharp
public class Solution {
    public int CountDistinct(string s) {
        int n = s.Length;
        int maxStates = 2 * n;
        int[][] next = new int[maxStates][];
        for (int i = 0; i < maxStates; i++) {
            next[i] = new int[26];
            Array.Fill(next[i], -1);
        }
        int[] len = new int[maxStates];
        int[] link = new int[maxStates];
        link[0] = -1;

        int size = 1;
        int last = 0;

        foreach (char ch in s) {
            int c = ch - 'a';
            int cur = size++;
            len[cur] = len[last] + 1;

            int p = last;
            while (p != -1 && next[p][c] == -1) {
                next[p][c] = cur;
                p = link[p];
            }

            if (p == -1) {
                link[cur] = 0;
            } else {
                int q = next[p][c];
                if (len[p] + 1 == len[q]) {
                    link[cur] = q;
                } else {
                    int clone = size++;
                    len[clone] = len[p] + 1;
                    link[clone] = link[q];
                    Array.Copy(next[q], next[clone], 26);
                    while (p != -1 && next[p][c] == q) {
                        next[p][c] = clone;
                        p = link[p];
                    }
                    link[q] = clone;
                    link[cur] = clone;
                }
            }
            last = cur;
        }

        int res = 0;
        for (int v = 1; v < size; v++) {
            res += len[v] - len[link[v]];
        }
        return res;
    }
}
```

```go
type samState struct {
    length int
    link   int
    next   [26]int
}

func newSamState() samState {
    st := samState{link: -1}
    for i := range st.next {
        st.next[i] = -1
    }
    return st
}

func countDistinct(s string) int {
    states := make([]samState, 1, 2*len(s))
    states[0] = newSamState()
    last := 0

    for i := 0; i < len(s); i++ {
        c := int(s[i] - 'a')
        cur := len(states)
        st := newSamState()
        st.length = states[last].length + 1
        states = append(states, st)

        p := last
        for p != -1 && states[p].next[c] == -1 {
            states[p].next[c] = cur
            p = states[p].link
        }

        if p == -1 {
            states[cur].link = 0
        } else {
            q := states[p].next[c]
            if states[p].length+1 == states[q].length {
                states[cur].link = q
            } else {
                clone := len(states)
                cloned := states[q]
                cloned.length = states[p].length + 1
                states = append(states, cloned)
                for p != -1 && states[p].next[c] == q {
                    states[p].next[c] = clone
                    p = states[p].link
                }
                states[q].link = clone
                states[cur].link = clone
            }
        }
        last = cur
    }

    res := 0
    for v := 1; v < len(states); v++ {
        res += states[v].length - states[states[v].link].length
    }
    return res
}
```

```kotlin
class Solution {
    fun countDistinct(s: String): Int {
        val n = s.length
        val maxStates = 2 * n
        val next = Array(maxStates) { IntArray(26) { -1 } }
        val len = IntArray(maxStates)
        val link = IntArray(maxStates)
        link[0] = -1

        var size = 1
        var last = 0

        for (ch in s) {
            val c = ch - 'a'
            val cur = size++
            len[cur] = len[last] + 1

            var p = last
            while (p != -1 && next[p][c] == -1) {
                next[p][c] = cur
                p = link[p]
            }

            if (p == -1) {
                link[cur] = 0
            } else {
                val q = next[p][c]
                if (len[p] + 1 == len[q]) {
                    link[cur] = q
                } else {
                    val clone = size++
                    len[clone] = len[p] + 1
                    link[clone] = link[q]
                    next[q].copyInto(next[clone])
                    while (p != -1 && next[p][c] == q) {
                        next[p][c] = clone
                        p = link[p]
                    }
                    link[q] = clone
                    link[cur] = clone
                }
            }
            last = cur
        }

        var res = 0
        for (v in 1 until size) {
            res += len[v] - len[link[v]]
        }
        return res
    }
}
```

```swift
class Solution {
    func countDistinct(_ s: String) -> Int {
        let bytes = Array(s.utf8)
        let n = bytes.count
        var next = [[Int]](repeating: [Int](repeating: -1, count: 26), count: 1)
        var length = [0]
        var link = [-1]
        var last = 0

        for b in bytes {
            let c = Int(b) - 97
            let cur = length.count
            next.append([Int](repeating: -1, count: 26))
            length.append(length[last] + 1)
            link.append(0)

            var p = last
            while p != -1 && next[p][c] == -1 {
                next[p][c] = cur
                p = link[p]
            }

            if p == -1 {
                link[cur] = 0
            } else {
                let q = next[p][c]
                if length[p] + 1 == length[q] {
                    link[cur] = q
                } else {
                    let clone = length.count
                    next.append(next[q])
                    length.append(length[p] + 1)
                    link.append(link[q])
                    while p != -1 && next[p][c] == q {
                        next[p][c] = clone
                        p = link[p]
                    }
                    link[q] = clone
                    link[cur] = clone
                }
            }
            last = cur
        }

        var res = 0
        if length.count > 1 {
            for v in 1..<length.count {
                res += length[v] - length[link[v]]
            }
        }
        return res
    }
}
```

```rust
#[derive(Clone)]
struct SamState {
    len: usize,
    link: i32,
    next: [i32; 26],
}

impl SamState {
    fn new() -> Self {
        SamState {
            len: 0,
            link: -1,
            next: [-1; 26],
        }
    }
}

impl Solution {
    pub fn count_distinct(s: String) -> i32 {
        let bytes = s.as_bytes();
        let mut states = Vec::with_capacity(2 * bytes.len());
        states.push(SamState::new());
        let mut last: usize = 0;

        for &b in bytes {
            let c = (b - b'a') as usize;
            let cur = states.len();
            let mut st = SamState::new();
            st.len = states[last].len + 1;
            states.push(st);

            let mut p = last as i32;
            while p != -1 && states[p as usize].next[c] == -1 {
                states[p as usize].next[c] = cur as i32;
                p = states[p as usize].link;
            }

            if p == -1 {
                states[cur].link = 0;
            } else {
                let q = states[p as usize].next[c] as usize;
                if states[p as usize].len + 1 == states[q].len {
                    states[cur].link = q as i32;
                } else {
                    let clone = states.len();
                    let mut cloned = states[q].clone();
                    cloned.len = states[p as usize].len + 1;
                    states.push(cloned);
                    while p != -1 && states[p as usize].next[c] == q as i32 {
                        states[p as usize].next[c] = clone as i32;
                        p = states[p as usize].link;
                    }
                    states[q].link = clone as i32;
                    states[cur].link = clone as i32;
                }
            }
            last = cur;
        }

        let mut res = 0;
        for v in 1..states.len() {
            let link_len = states[states[v].link as usize].len;
            res += states[v].len - link_len;
        }
        res as i32
    }
}
```

```typescript
class Solution {
    /**
     * @param {string} s
     * @return {number}
     */
    countDistinct(s: string): number {
        const next: Int32Array[] = [new Int32Array(26).fill(-1)];
        const len: number[] = [0];
        const link: number[] = [-1];
        let last = 0;

        for (let i = 0; i < s.length; i++) {
            const c = s.charCodeAt(i) - 97;
            const cur = len.length;
            next.push(new Int32Array(26).fill(-1));
            len.push(len[last] + 1);
            link.push(0);

            let p = last;
            while (p !== -1 && next[p][c] === -1) {
                next[p][c] = cur;
                p = link[p];
            }

            if (p === -1) {
                link[cur] = 0;
            } else {
                const q = next[p][c];
                if (len[p] + 1 === len[q]) {
                    link[cur] = q;
                } else {
                    const clone = len.length;
                    next.push(new Int32Array(next[q]));
                    len.push(len[p] + 1);
                    link.push(link[q]);
                    while (p !== -1 && next[p][c] === q) {
                        next[p][c] = clone;
                        p = link[p];
                    }
                    link[q] = clone;
                    link[cur] = clone;
                }
            }
            last = cur;
        }

        let res = 0;
        for (let v = 1; v < len.length; v++) {
            res += len[v] - len[link[v]];
        }
        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n)$
- Space complexity: $O(n)$

> Where $n$ is the length of the string `s`. Because the alphabet size is fixed at 26, extending the automaton takes amortized $O(1)$ time per character and creates at most $2n - 1$ states.

---

## Common Pitfalls

### Counting the Empty Substring

The problem asks for **nonempty** substrings only. In a trie or suffix automaton, remember to exclude the root/initial state when counting nodes or summing `len[v] - len[link[v]]`, otherwise your answer will be off by one.

### Aliasing Transition Tables When Cloning a SAM State

In the Suffix Automaton approach, the cloned state must receive an independent **copy** of `next[q]`, not a reference to the same array or map. Sharing the reference corrupts future transitions added to either `q` or `clone`.

### Using Culture-Sensitive String Sorting

When sorting suffixes in languages like C# (`Array.Sort(suffixes)`), default string comparison can be locale-dependent rather than byte-order lexicographical. Always use ordinal comparison (such as `StringComparer.Ordinal`) so suffixes with identical prefixes are guaranteed to be adjacent.
