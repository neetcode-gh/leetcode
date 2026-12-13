## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Backtracking** - Exploring all valid ways to partition a string by choosing a prefix, recursing on the suffix, and undoing the choice
- **Hash Sets** - Tracking which substrings have already been used in the current partition
- **Pruning & Tries** - Bounding the remaining possible splits to cut off unproductive branches and matching substrings incrementally without repeated slicing

---

## 1. Backtracking

### Intuition

At any starting index `start` in `s`, we can cut the next piece `s[start..end]` for any `end` from `start` to `n - 1`. If that substring has not been used yet in the current split, we add it to a `seen` hash set, recurse from `end + 1`, and remove it from `seen` upon backtracking.

Only when `start` reaches `n` have we successfully partitioned the entire string into valid unique pieces, at which point we update our maximum count. Because `n <= 16`, there are at most $2^{n - 1} = 32768$ possible ways to split the string.

### Algorithm

1. Initialize an empty hash set `seen` and an integer `res = 0`.
2. Define a recursive function `backtrack(start)`:
   - If `start == len(s)`, update `res = max(res, len(seen))` and return.
   - For each ending index `end` from `start` to `len(s) - 1`:
     - Extract `sub = s[start..end]`.
     - If `sub` is not in `seen`:
       - Add `sub` to `seen`.
       - Call `backtrack(end + 1)`.
       - Remove `sub` from `seen`.
3. Call `backtrack(0)` and return `res`.

::tabs-start

```python
class Solution:
    def maxUniqueSplit(self, s: str) -> int:
        seen = set()
        res = 0

        def backtrack(start: int) -> None:
            nonlocal res
            if start == len(s):
                res = max(res, len(seen))
                return
            for end in range(start + 1, len(s) + 1):
                sub = s[start:end]
                if sub not in seen:
                    seen.add(sub)
                    backtrack(end)
                    seen.remove(sub)

        backtrack(0)
        return res
```

```java
public class Solution {
    public int maxUniqueSplit(String s) {
        Set<String> seen = new HashSet<>();
        int[] res = new int[1];
        backtrack(s, 0, seen, res);
        return res[0];
    }

    private void backtrack(String s, int start, Set<String> seen, int[] res) {
        if (start == s.length()) {
            res[0] = Math.max(res[0], seen.size());
            return;
        }
        for (int end = start + 1; end <= s.length(); end++) {
            String sub = s.substring(start, end);
            if (seen.add(sub)) {
                backtrack(s, end, seen, res);
                seen.remove(sub);
            }
        }
    }
}
```

```cpp
class Solution {
public:
    int maxUniqueSplit(string s) {
        unordered_set<string> seen;
        int res = 0;
        backtrack(s, 0, seen, res);
        return res;
    }

private:
    void backtrack(const string& s, int start, unordered_set<string>& seen, int& res) {
        if (start == (int)s.size()) {
            res = max(res, (int)seen.size());
            return;
        }
        for (int end = start + 1; end <= (int)s.size(); end++) {
            string sub = s.substr(start, end - start);
            if (seen.insert(sub).second) {
                backtrack(s, end, seen, res);
                seen.erase(sub);
            }
        }
    }
};
```

```javascript
class Solution {
    /**
     * @param {string} s
     * @return {number}
     */
    maxUniqueSplit(s) {
        const seen = new Set();
        let res = 0;

        const backtrack = (start) => {
            if (start === s.length) {
                res = Math.max(res, seen.size);
                return;
            }
            for (let end = start + 1; end <= s.length; end++) {
                const sub = s.slice(start, end);
                if (!seen.has(sub)) {
                    seen.add(sub);
                    backtrack(end);
                    seen.delete(sub);
                }
            }
        };

        backtrack(0);
        return res;
    }
}
```

```csharp
public class Solution {
    public int MaxUniqueSplit(string s) {
        var seen = new HashSet<string>();
        int res = 0;

        void Backtrack(int start) {
            if (start == s.Length) {
                res = Math.Max(res, seen.Count);
                return;
            }
            for (int end = start + 1; end <= s.Length; end++) {
                string sub = s.Substring(start, end - start);
                if (seen.Add(sub)) {
                    Backtrack(end);
                    seen.Remove(sub);
                }
            }
        }

        Backtrack(0);
        return res;
    }
}
```

```go
func maxUniqueSplit(s string) int {
    seen := make(map[string]bool)
    res := 0

    var backtrack func(start int)
    backtrack = func(start int) {
        if start == len(s) {
            if len(seen) > res {
                res = len(seen)
            }
            return
        }
        for end := start + 1; end <= len(s); end++ {
            sub := s[start:end]
            if !seen[sub] {
                seen[sub] = true
                backtrack(end)
                delete(seen, sub)
            }
        }
    }

    backtrack(0)
    return res
}
```

```kotlin
class Solution {
    fun maxUniqueSplit(s: String): Int {
        val seen = HashSet<String>()
        var res = 0

        fun backtrack(start: Int) {
            if (start == s.length) {
                res = maxOf(res, seen.size)
                return
            }
            for (end in start + 1..s.length) {
                val sub = s.substring(start, end)
                if (seen.add(sub)) {
                    backtrack(end)
                    seen.remove(sub)
                }
            }
        }

        backtrack(0)
        return res
    }
}
```

```swift
class Solution {
    func maxUniqueSplit(_ s: String) -> Int {
        let chars = Array(s)
        var seen = Set<String>()
        var res = 0

        func backtrack(_ start: Int) {
            if start == chars.count {
                res = max(res, seen.count)
                return
            }
            for end in (start + 1)...chars.count {
                let sub = String(chars[start..<end])
                if seen.insert(sub).inserted {
                    backtrack(end)
                    seen.remove(sub)
                }
            }
        }

        backtrack(0)
        return res
    }
}
```

```rust
impl Solution {
    pub fn max_unique_split(s: String) -> i32 {
        fn backtrack<'a>(
            s: &'a str,
            start: usize,
            seen: &mut std::collections::HashSet<&'a str>,
            res: &mut i32,
        ) {
            if start == s.len() {
                *res = (*res).max(seen.len() as i32);
                return;
            }
            for end in (start + 1)..=s.len() {
                let sub = &s[start..end];
                if seen.insert(sub) {
                    backtrack(s, end, seen, res);
                    seen.remove(sub);
                }
            }
        }

        let mut seen = std::collections::HashSet::new();
        let mut res = 0;
        backtrack(&s, 0, &mut seen, &mut res);
        res
    }
}
```

```typescript
class Solution {
    /**
     * @param {string} s
     * @return {number}
     */
    maxUniqueSplit(s: string): number {
        const seen = new Set<string>();
        let res = 0;

        const backtrack = (start: number): void => {
            if (start === s.length) {
                res = Math.max(res, seen.size);
                return;
            }
            for (let end = start + 1; end <= s.length; end++) {
                const sub = s.slice(start, end);
                if (!seen.has(sub)) {
                    seen.add(sub);
                    backtrack(end);
                    seen.delete(sub);
                }
            }
        };

        backtrack(0);
        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n \cdot 2^n)$
- Space complexity: $O(n)$

> Where $n$ is the length of `s`. There are at most $2^{n - 1}$ partitions and slicing/hashing substrings adds up to $O(n)$ work per partition. Because the substrings in `seen` always form a disjoint prefix of `s`, their combined length is at most $n$, matching the $O(n)$ recursion depth.

---

## 2. Backtracking with Pruning

### Intuition

When we are at index `start` with `seen.size` substrings already chosen, there are only `n - start` characters left in `s`. Even in the best possible case where every single remaining character becomes its own unique substring, we can obtain at most `seen.size + (n - start)` pieces from this state.

If `seen.size + (n - start) <= res`, this branch can never improve on our current best answer `res`, so we can prune it immediately. Since we try shorter prefixes first (`end = start + 1, start + 2, ...`), `res` reaches a high value very early, allowing large portions of the search tree to be skipped.

### Algorithm

1. Initialize an empty hash set `seen` and `res = 0`.
2. Define `backtrack(start)`:
   - If `len(seen) + (len(s) - start) <= res`, return immediately (pruning).
   - If `start == len(s)`, update `res = max(res, len(seen))` and return.
   - For each `end` from `start + 1` to `len(s)`:
     - Extract `sub = s[start:end]`.
     - If `sub` is not in `seen`, insert it, recurse on `end`, and remove it afterward.
3. Call `backtrack(0)` and return `res`.

::tabs-start

```python
class Solution:
    def maxUniqueSplit(self, s: str) -> int:
        seen = set()
        res = 0
        n = len(s)

        def backtrack(start: int) -> None:
            nonlocal res
            if len(seen) + (n - start) <= res:
                return
            if start == n:
                res = max(res, len(seen))
                return
            for end in range(start + 1, n + 1):
                sub = s[start:end]
                if sub not in seen:
                    seen.add(sub)
                    backtrack(end)
                    seen.remove(sub)

        backtrack(0)
        return res
```

```java
public class Solution {
    public int maxUniqueSplit(String s) {
        Set<String> seen = new HashSet<>();
        int[] res = new int[1];
        backtrack(s, 0, seen, res);
        return res[0];
    }

    private void backtrack(String s, int start, Set<String> seen, int[] res) {
        int n = s.length();
        if (seen.size() + (n - start) <= res[0]) {
            return;
        }
        if (start == n) {
            res[0] = Math.max(res[0], seen.size());
            return;
        }
        for (int end = start + 1; end <= n; end++) {
            String sub = s.substring(start, end);
            if (seen.add(sub)) {
                backtrack(s, end, seen, res);
                seen.remove(sub);
            }
        }
    }
}
```

```cpp
class Solution {
public:
    int maxUniqueSplit(string s) {
        unordered_set<string> seen;
        int res = 0;
        backtrack(s, 0, seen, res);
        return res;
    }

private:
    void backtrack(const string& s, int start, unordered_set<string>& seen, int& res) {
        int n = s.size();
        if ((int)seen.size() + (n - start) <= res) {
            return;
        }
        if (start == n) {
            res = max(res, (int)seen.size());
            return;
        }
        for (int end = start + 1; end <= n; end++) {
            string sub = s.substr(start, end - start);
            if (seen.insert(sub).second) {
                backtrack(s, end, seen, res);
                seen.erase(sub);
            }
        }
    }
};
```

```javascript
class Solution {
    /**
     * @param {string} s
     * @return {number}
     */
    maxUniqueSplit(s) {
        const seen = new Set();
        const n = s.length;
        let res = 0;

        const backtrack = (start) => {
            if (seen.size + (n - start) <= res) {
                return;
            }
            if (start === n) {
                res = Math.max(res, seen.size);
                return;
            }
            for (let end = start + 1; end <= n; end++) {
                const sub = s.slice(start, end);
                if (!seen.has(sub)) {
                    seen.add(sub);
                    backtrack(end);
                    seen.delete(sub);
                }
            }
        };

        backtrack(0);
        return res;
    }
}
```

```csharp
public class Solution {
    public int MaxUniqueSplit(string s) {
        var seen = new HashSet<string>();
        int n = s.Length;
        int res = 0;

        void Backtrack(int start) {
            if (seen.Count + (n - start) <= res) {
                return;
            }
            if (start == n) {
                res = Math.Max(res, seen.Count);
                return;
            }
            for (int end = start + 1; end <= n; end++) {
                string sub = s.Substring(start, end - start);
                if (seen.Add(sub)) {
                    Backtrack(end);
                    seen.Remove(sub);
                }
            }
        }

        Backtrack(0);
        return res;
    }
}
```

```go
func maxUniqueSplit(s string) int {
    seen := make(map[string]bool)
    n := len(s)
    res := 0

    var backtrack func(start int)
    backtrack = func(start int) {
        if len(seen)+(n-start) <= res {
            return
        }
        if start == n {
            if len(seen) > res {
                res = len(seen)
            }
            return
        }
        for end := start + 1; end <= n; end++ {
            sub := s[start:end]
            if !seen[sub] {
                seen[sub] = true
                backtrack(end)
                delete(seen, sub)
            }
        }
    }

    backtrack(0)
    return res
}
```

```kotlin
class Solution {
    fun maxUniqueSplit(s: String): Int {
        val seen = HashSet<String>()
        val n = s.length
        var res = 0

        fun backtrack(start: Int) {
            if (seen.size + (n - start) <= res) {
                return
            }
            if (start == n) {
                res = maxOf(res, seen.size)
                return
            }
            for (end in start + 1..n) {
                val sub = s.substring(start, end)
                if (seen.add(sub)) {
                    backtrack(end)
                    seen.remove(sub)
                }
            }
        }

        backtrack(0)
        return res
    }
}
```

```swift
class Solution {
    func maxUniqueSplit(_ s: String) -> Int {
        let chars = Array(s)
        let n = chars.count
        var seen = Set<String>()
        var res = 0

        func backtrack(_ start: Int) {
            if seen.count + (n - start) <= res {
                return
            }
            if start == n {
                res = max(res, seen.count)
                return
            }
            for end in (start + 1)...n {
                let sub = String(chars[start..<end])
                if seen.insert(sub).inserted {
                    backtrack(end)
                    seen.remove(sub)
                }
            }
        }

        backtrack(0)
        return res
    }
}
```

```rust
impl Solution {
    pub fn max_unique_split(s: String) -> i32 {
        fn backtrack<'a>(
            s: &'a str,
            start: usize,
            seen: &mut std::collections::HashSet<&'a str>,
            res: &mut i32,
        ) {
            let n = s.len();
            if (seen.len() + n - start) as i32 <= *res {
                return;
            }
            if start == n {
                *res = (*res).max(seen.len() as i32);
                return;
            }
            for end in (start + 1)..=n {
                let sub = &s[start..end];
                if seen.insert(sub) {
                    backtrack(s, end, seen, res);
                    seen.remove(sub);
                }
            }
        }

        let mut seen = std::collections::HashSet::new();
        let mut res = 0;
        backtrack(&s, 0, &mut seen, &mut res);
        res
    }
}
```

```typescript
class Solution {
    /**
     * @param {string} s
     * @return {number}
     */
    maxUniqueSplit(s: string): number {
        const seen = new Set<string>();
        const n = s.length;
        let res = 0;

        const backtrack = (start: number): void => {
            if (seen.size + (n - start) <= res) {
                return;
            }
            if (start === n) {
                res = Math.max(res, seen.size);
                return;
            }
            for (let end = start + 1; end <= n; end++) {
                const sub = s.slice(start, end);
                if (!seen.has(sub)) {
                    seen.add(sub);
                    backtrack(end);
                    seen.delete(sub);
                }
            }
        };

        backtrack(0);
        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n \cdot 2^n)$
- Space complexity: $O(n)$

> Where $n$ is the length of `s`. The asymptotic worst case remains $O(n \cdot 2^n)$, though upper-bound pruning eliminates most branches in practice.

---

## 3. Backtracking with Trie and Pruning

### Intuition

In the previous approaches, each loop iteration allocates and hashes a new substring `s[start..end]`, costing $O(end - start)$ per choice. Because we extend `end` one character at a time starting from `start`, all candidate substrings share the same growing prefix.

We can replace the hash set with a Trie where each node stores a `used` flag. As `end` advances from `start` to `n - 1`, we step down one child edge in $O(1)$ time, creating the child node lazily if it does not exist yet. Checking uniqueness, marking a substring as used, and unmarking it on backtrack all become $O(1)$ operations with zero substring allocations.

### Algorithm

1. Define a Trie node with child links for `'a'`–`'z'` and a boolean `used` flag, and initialize a `root` node and `res = 0`.
2. Define `backtrack(start, count)`:
   - If `count + (n - start) <= res`, return immediately.
   - If `start == n`, update `res = max(res, count)` and return.
   - Start `node = root` and loop `end` from `start` to `n - 1`:
     - Advance `node` along character `s[end]`, creating the child node if missing.
     - If `!node.used`:
       - Set `node.used = true`.
       - Call `backtrack(end + 1, count + 1)`.
       - Set `node.used = false`.
3. Call `backtrack(0, 0)` and return `res`.

::tabs-start

```python
class Solution:
    def maxUniqueSplit(self, s: str) -> int:
        class TrieNode:
            def __init__(self):
                self.children = {}
                self.used = False

        root = TrieNode()
        n = len(s)
        res = 0

        def backtrack(start: int, count: int) -> None:
            nonlocal res
            if count + (n - start) <= res:
                return
            if start == n:
                res = max(res, count)
                return
            node = root
            for end in range(start, n):
                c = s[end]
                if c not in node.children:
                    node.children[c] = TrieNode()
                node = node.children[c]
                if not node.used:
                    node.used = True
                    backtrack(end + 1, count + 1)
                    node.used = False

        backtrack(0, 0)
        return res
```

```java
public class Solution {
    private class TrieNode {
        TrieNode[] children = new TrieNode[26];
        boolean used;
    }

    public int maxUniqueSplit(String s) {
        TrieNode root = new TrieNode();
        int[] res = new int[1];
        backtrack(s, 0, 0, root, res);
        return res[0];
    }

    private void backtrack(String s, int start, int count, TrieNode root, int[] res) {
        int n = s.length();
        if (count + (n - start) <= res[0]) {
            return;
        }
        if (start == n) {
            res[0] = Math.max(res[0], count);
            return;
        }
        TrieNode node = root;
        for (int end = start; end < n; end++) {
            int idx = s.charAt(end) - 'a';
            if (node.children[idx] == null) {
                node.children[idx] = new TrieNode();
            }
            node = node.children[idx];
            if (!node.used) {
                node.used = true;
                backtrack(s, end + 1, count + 1, root, res);
                node.used = false;
            }
        }
    }
}
```

```cpp
class Solution {
    struct TrieNode {
        int children[26];
        bool used = false;
        TrieNode() {
            fill(begin(children), end(children), -1);
        }
    };

public:
    int maxUniqueSplit(string s) {
        vector<TrieNode> nodes(1);
        int res = 0;
        backtrack(s, 0, 0, nodes, res);
        return res;
    }

private:
    void backtrack(const string& s, int start, int count, vector<TrieNode>& nodes, int& res) {
        int n = s.size();
        if (count + (n - start) <= res) {
            return;
        }
        if (start == n) {
            res = max(res, count);
            return;
        }
        int cur = 0;
        for (int end = start; end < n; end++) {
            int idx = s[end] - 'a';
            if (nodes[cur].children[idx] == -1) {
                nodes[cur].children[idx] = nodes.size();
                nodes.emplace_back();
            }
            cur = nodes[cur].children[idx];
            if (!nodes[cur].used) {
                nodes[cur].used = true;
                backtrack(s, end + 1, count + 1, nodes, res);
                nodes[cur].used = false;
            }
        }
    }
};
```

```javascript
class Solution {
    /**
     * @param {string} s
     * @return {number}
     */
    maxUniqueSplit(s) {
        const createNode = () => ({ children: {}, used: false });
        const root = createNode();
        const n = s.length;
        let res = 0;

        const backtrack = (start, count) => {
            if (count + (n - start) <= res) {
                return;
            }
            if (start === n) {
                res = Math.max(res, count);
                return;
            }
            let node = root;
            for (let end = start; end < n; end++) {
                const c = s[end];
                if (!node.children[c]) {
                    node.children[c] = createNode();
                }
                node = node.children[c];
                if (!node.used) {
                    node.used = true;
                    backtrack(end + 1, count + 1);
                    node.used = false;
                }
            }
        };

        backtrack(0, 0);
        return res;
    }
}
```

```csharp
public class Solution {
    private class TrieNode {
        public TrieNode[] Children = new TrieNode[26];
        public bool Used;
    }

    public int MaxUniqueSplit(string s) {
        var root = new TrieNode();
        int n = s.Length;
        int res = 0;

        void Backtrack(int start, int count) {
            if (count + (n - start) <= res) {
                return;
            }
            if (start == n) {
                res = Math.Max(res, count);
                return;
            }
            TrieNode node = root;
            for (int end = start; end < n; end++) {
                int idx = s[end] - 'a';
                if (node.Children[idx] == null) {
                    node.Children[idx] = new TrieNode();
                }
                node = node.Children[idx];
                if (!node.Used) {
                    node.Used = true;
                    Backtrack(end + 1, count + 1);
                    node.Used = false;
                }
            }
        }

        Backtrack(0, 0);
        return res;
    }
}
```

```go
func maxUniqueSplit(s string) int {
    type trieNode struct {
        children [26]*trieNode
        used     bool
    }

    root := &trieNode{}
    n := len(s)
    res := 0

    var backtrack func(start, count int)
    backtrack = func(start, count int) {
        if count+(n-start) <= res {
            return
        }
        if start == n {
            if count > res {
                res = count
            }
            return
        }
        node := root
        for end := start; end < n; end++ {
            idx := s[end] - 'a'
            if node.children[idx] == nil {
                node.children[idx] = &trieNode{}
            }
            node = node.children[idx]
            if !node.used {
                node.used = true
                backtrack(end+1, count+1)
                node.used = false
            }
        }
    }

    backtrack(0, 0)
    return res
}
```

```kotlin
class Solution {
    fun maxUniqueSplit(s: String): Int {
        class TrieNode {
            val children = arrayOfNulls<TrieNode>(26)
            var used = false
        }

        val root = TrieNode()
        val n = s.length
        var res = 0

        fun backtrack(start: Int, count: Int) {
            if (count + (n - start) <= res) {
                return
            }
            if (start == n) {
                res = maxOf(res, count)
                return
            }
            var node = root
            for (end in start until n) {
                val idx = s[end] - 'a'
                if (node.children[idx] == null) {
                    node.children[idx] = TrieNode()
                }
                node = node.children[idx]!!
                if (!node.used) {
                    node.used = true
                    backtrack(end + 1, count + 1)
                    node.used = false
                }
            }
        }

        backtrack(0, 0)
        return res
    }
}
```

```swift
class Solution {
    func maxUniqueSplit(_ s: String) -> Int {
        class TrieNode {
            var children = [TrieNode?](repeating: nil, count: 26)
            var used = false
        }

        let codes = Array(s.utf8).map { Int($0 - 97) }
        let n = codes.count
        let root = TrieNode()
        var res = 0

        func backtrack(_ start: Int, _ count: Int) {
            if count + (n - start) <= res {
                return
            }
            if start == n {
                res = max(res, count)
                return
            }
            var node = root
            for end in start..<n {
                let idx = codes[end]
                if node.children[idx] == nil {
                    node.children[idx] = TrieNode()
                }
                node = node.children[idx]!
                if !node.used {
                    node.used = true
                    backtrack(end + 1, count + 1)
                    node.used = false
                }
            }
        }

        backtrack(0, 0)
        return res
    }
}
```

```rust
impl Solution {
    pub fn max_unique_split(s: String) -> i32 {
        struct TrieNode {
            children: [usize; 26],
            used: bool,
        }

        fn backtrack(
            bytes: &[u8],
            start: usize,
            count: i32,
            nodes: &mut Vec<TrieNode>,
            res: &mut i32,
        ) {
            let n = bytes.len();
            if count + (n - start) as i32 <= *res {
                return;
            }
            if start == n {
                *res = (*res).max(count);
                return;
            }
            let mut cur = 0;
            for end in start..n {
                let idx = (bytes[end] - b'a') as usize;
                if nodes[cur].children[idx] == 0 {
                    let next_id = nodes.len();
                    nodes[cur].children[idx] = next_id;
                    nodes.push(TrieNode {
                        children: [0; 26],
                        used: false,
                    });
                }
                cur = nodes[cur].children[idx];
                if !nodes[cur].used {
                    nodes[cur].used = true;
                    backtrack(bytes, end + 1, count + 1, nodes, res);
                    nodes[cur].used = false;
                }
            }
        }

        let mut nodes = vec![TrieNode {
            children: [0; 26],
            used: false,
        }];
        let mut res = 0;
        backtrack(s.as_bytes(), 0, 0, &mut nodes, &mut res);
        res
    }
}
```

```typescript
class Solution {
    /**
     * @param {string} s
     * @return {number}
     */
    maxUniqueSplit(s: string): number {
        interface TrieNode {
            children: Record<string, TrieNode>;
            used: boolean;
        }

        const root: TrieNode = { children: {}, used: false };
        const n = s.length;
        let res = 0;

        const backtrack = (start: number, count: number): void => {
            if (count + (n - start) <= res) {
                return;
            }
            if (start === n) {
                res = Math.max(res, count);
                return;
            }
            let node = root;
            for (let end = start; end < n; end++) {
                const c = s[end];
                if (!node.children[c]) {
                    node.children[c] = { children: {}, used: false };
                }
                node = node.children[c];
                if (!node.used) {
                    node.used = true;
                    backtrack(end + 1, count + 1);
                    node.used = false;
                }
            }
        };

        backtrack(0, 0);
        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(2^n)$
- Space complexity: $O(n^2)$

> Where $n$ is the length of `s`. Each transition in the recursion tree takes $O(1)$ time using the Trie instead of $O(n)$ substring slicing and hashing. At most all $\frac{n(n + 1)}{2}$ distinct substrings of `s` are allocated as Trie nodes.

---

## Common Pitfalls

### Counting Invalid Dead-End Partitions

If you return `0` from a recursive helper when no valid split exists for the remaining suffix and blindly compute `1 + dfs(end)`, you will mistakenly count incomplete partitions that never consumed the end of `s` (for example, returning `3` instead of `2` on `"aaaa"` via `"a"`, `"aa"`, and a stuck `"a"`). Either update the global maximum only when `start == len(s)` or return $-\infty$ (such as `-len(s)`) from dead-end states.

### Trying a Greedy Shortest-First Split

Greedily taking the shortest unseen substring at each step fails on inputs such as `"wwwzfvedwfvhsww"`. Taking `"w"` early can block a longer unique partition later, so backtracking across all valid cut positions is required.
