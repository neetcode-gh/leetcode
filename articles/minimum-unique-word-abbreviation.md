## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Bit Manipulation** - Encoding character positions and word differences as bitmasks for fast set operations.
- **Backtracking & Branch-and-Bound Pruning** - Exploring candidate subsets recursively and cutting off branches that cannot beat the current best length.
- **Word Abbreviations** - Understanding how runs of abbreviated characters collapse into counts and how abbreviation length is measured.

---

## 1. Bitmask Backtracking with Pruning

### Intuition

An abbreviation of `target` of length $m$ can be represented by an $m$-bit integer `mask`, where bit $i$ is `1` if we keep `target[i]` as a literal character and `0` if we abbreviate it. Only words in `dictionary` that have the exact same length $m$ can ever collide with an abbreviation of `target`. For each such word $w$, we precompute a difference bitmask `d` whose $i$-th bit is `1` wherever `w[i] != target[i]`. An abbreviation `mask` rules out $w$ if and only if `(mask & d) != 0` — meaning it keeps at least one position where `target` and $w$ differ.

Two key observations make backtracking fast:
1. Only bit positions appearing in `candidate` (the bitwise OR of all unique difference masks) can ever help separate `target` from a dictionary word.
2. Every adjacent pair of `0`-bits merges into the same numeric run, reducing the abbreviation length by `1` from $m$. Thus `abbrLen(mask)` equals $m$ minus the number of adjacent `00` bit pairs, and setting additional bits in `mask` can never decrease this length. Whenever `abbrLen(mask) >= bestLen`, we can prune the entire subtree.

### Algorithm

1. Let $m$ be the length of `target`. For every word in `dictionary` of length $m$, compute its difference bitmask against `target` and store unique masks in `diffs`.
2. If `diffs` is empty, return the string representation of $m$ immediately.
3. Compute `candidate` as the bitwise OR of all masks in `diffs`. Initialize `bestMask` to `(1 << m) - 1` (the full word `target`, which is guaranteed unique) and `bestLen` to $m$.
4. Define `abbrLen(mask)` as $m$ minus the count of indices $i \in [0, m - 2]$ where `(mask & (3 << i)) == 0`.
5. Run recursive DFS `dfs(idx, mask)`:
   - Compute `curLen = abbrLen(mask)`. If `curLen >= bestLen`, return immediately.
   - If `(mask & d) != 0` for every `d` in `diffs`, update `bestLen = curLen`, `bestMask = mask`, and return (adding more bits cannot shorten the abbreviation).
   - Otherwise, for each index $i$ from `idx` to $m - 1$ where bit $i$ is set in `candidate`, recurse with `dfs(i + 1, mask | (1 << i))`.
6. Reconstruct and return the abbreviation string corresponding to `bestMask`.

::tabs-start

```python
class Solution:
    def minAbbreviation(self, target: str, dictionary: List[str]) -> str:
        m = len(target)
        diff_set = set()
        for word in dictionary:
            if len(word) == m:
                d = 0
                for i in range(m):
                    if word[i] != target[i]:
                        d |= 1 << i
                diff_set.add(d)

        if not diff_set:
            return str(m)

        diffs = list(diff_set)
        candidate = 0
        for d in diffs:
            candidate |= d

        best_mask = (1 << m) - 1
        best_len = m

        def abbr_len(mask: int) -> int:
            length = m
            for i in range(m - 1):
                if (mask & (3 << i)) == 0:
                    length -= 1
            return length

        def dfs(idx: int, mask: int) -> None:
            nonlocal best_mask, best_len
            cur_len = abbr_len(mask)
            if cur_len >= best_len:
                return
            if all(mask & d for d in diffs):
                best_len = cur_len
                best_mask = mask
                return
            for i in range(idx, m):
                if candidate & (1 << i):
                    dfs(i + 1, mask | (1 << i))

        dfs(0, 0)

        parts = []
        run = 0
        for i, c in enumerate(target):
            if best_mask & (1 << i):
                if run:
                    parts.append(str(run))
                    run = 0
                parts.append(c)
            else:
                run += 1
        if run:
            parts.append(str(run))
        return "".join(parts)
```

```java
class Solution {
    private int m;
    private int candidate;
    private int bestMask;
    private int bestLen;
    private int[] diffs;

    public String minAbbreviation(String target, String[] dictionary) {
        m = target.length();
        Set<Integer> diffSet = new HashSet<>();
        for (String word : dictionary) {
            if (word.length() == m) {
                int d = 0;
                for (int i = 0; i < m; i++) {
                    if (word.charAt(i) != target.charAt(i)) {
                        d |= 1 << i;
                    }
                }
                diffSet.add(d);
            }
        }

        if (diffSet.isEmpty()) {
            return String.valueOf(m);
        }

        diffs = new int[diffSet.size()];
        candidate = 0;
        int idx = 0;
        for (int d : diffSet) {
            diffs[idx++] = d;
            candidate |= d;
        }

        bestMask = (1 << m) - 1;
        bestLen = m;
        dfs(0, 0);

        return buildAbbr(target, bestMask);
    }

    private int abbrLen(int mask) {
        int len = m;
        for (int i = 0; i < m - 1; i++) {
            if ((mask & (3 << i)) == 0) {
                len--;
            }
        }
        return len;
    }

    private void dfs(int idx, int mask) {
        int curLen = abbrLen(mask);
        if (curLen >= bestLen) {
            return;
        }
        boolean unique = true;
        for (int d : diffs) {
            if ((mask & d) == 0) {
                unique = false;
                break;
            }
        }
        if (unique) {
            bestLen = curLen;
            bestMask = mask;
            return;
        }
        for (int i = idx; i < m; i++) {
            if ((candidate & (1 << i)) != 0) {
                dfs(i + 1, mask | (1 << i));
            }
        }
    }

    private String buildAbbr(String target, int mask) {
        StringBuilder sb = new StringBuilder();
        int run = 0;
        for (int i = 0; i < m; i++) {
            if ((mask & (1 << i)) != 0) {
                if (run > 0) {
                    sb.append(run);
                    run = 0;
                }
                sb.append(target.charAt(i));
            } else {
                run++;
            }
        }
        if (run > 0) {
            sb.append(run);
        }
        return sb.toString();
    }
}
```

```cpp
class Solution {
public:
    string minAbbreviation(string target, vector<string>& dictionary) {
        int m = target.size();
        unordered_set<int> diffSet;
        for (const string& word : dictionary) {
            if ((int)word.size() == m) {
                int d = 0;
                for (int i = 0; i < m; i++) {
                    if (word[i] != target[i]) {
                        d |= 1 << i;
                    }
                }
                diffSet.insert(d);
            }
        }

        if (diffSet.empty()) {
            return to_string(m);
        }

        vector<int> diffs(diffSet.begin(), diffSet.end());
        int candidate = 0;
        for (int d : diffs) {
            candidate |= d;
        }

        int bestMask = (1 << m) - 1;
        int bestLen = m;

        auto abbrLen = [&](int mask) {
            int len = m;
            for (int i = 0; i < m - 1; i++) {
                if ((mask & (3 << i)) == 0) {
                    len--;
                }
            }
            return len;
        };

        function<void(int, int)> dfs = [&](int idx, int mask) {
            int curLen = abbrLen(mask);
            if (curLen >= bestLen) {
                return;
            }
            bool unique = true;
            for (int d : diffs) {
                if ((mask & d) == 0) {
                    unique = false;
                    break;
                }
            }
            if (unique) {
                bestLen = curLen;
                bestMask = mask;
                return;
            }
            for (int i = idx; i < m; i++) {
                if (candidate & (1 << i)) {
                    dfs(i + 1, mask | (1 << i));
                }
            }
        };

        dfs(0, 0);

        string res;
        int run = 0;
        for (int i = 0; i < m; i++) {
            if (bestMask & (1 << i)) {
                if (run > 0) {
                    res += to_string(run);
                    run = 0;
                }
                res += target[i];
            } else {
                run++;
            }
        }
        if (run > 0) {
            res += to_string(run);
        }
        return res;
    }
};
```

```javascript
class Solution {
    /**
     * @param {string} target
     * @param {string[]} dictionary
     * @return {string}
     */
    minAbbreviation(target, dictionary) {
        const m = target.length;
        const diffSet = new Set();
        for (const word of dictionary) {
            if (word.length === m) {
                let d = 0;
                for (let i = 0; i < m; i++) {
                    if (word[i] !== target[i]) {
                        d |= 1 << i;
                    }
                }
                diffSet.add(d);
            }
        }

        if (diffSet.size === 0) {
            return String(m);
        }

        const diffs = Array.from(diffSet);
        let candidate = 0;
        for (const d of diffs) {
            candidate |= d;
        }

        let bestMask = (1 << m) - 1;
        let bestLen = m;

        const abbrLen = (mask) => {
            let len = m;
            for (let i = 0; i < m - 1; i++) {
                if ((mask & (3 << i)) === 0) {
                    len--;
                }
            }
            return len;
        };

        const dfs = (idx, mask) => {
            const curLen = abbrLen(mask);
            if (curLen >= bestLen) {
                return;
            }
            let unique = true;
            for (const d of diffs) {
                if ((mask & d) === 0) {
                    unique = false;
                    break;
                }
            }
            if (unique) {
                bestLen = curLen;
                bestMask = mask;
                return;
            }
            for (let i = idx; i < m; i++) {
                if ((candidate & (1 << i)) !== 0) {
                    dfs(i + 1, mask | (1 << i));
                }
            }
        };

        dfs(0, 0);

        const parts = [];
        let run = 0;
        for (let i = 0; i < m; i++) {
            if ((bestMask & (1 << i)) !== 0) {
                if (run > 0) {
                    parts.push(String(run));
                    run = 0;
                }
                parts.push(target[i]);
            } else {
                run++;
            }
        }
        if (run > 0) {
            parts.push(String(run));
        }
        return parts.join('');
    }
}
```

```csharp
public class Solution {
    private int m;
    private int candidate;
    private int bestMask;
    private int bestLen;
    private int[] diffs;

    public string MinAbbreviation(string target, string[] dictionary) {
        m = target.Length;
        var diffSet = new HashSet<int>();
        foreach (string word in dictionary) {
            if (word.Length == m) {
                int d = 0;
                for (int i = 0; i < m; i++) {
                    if (word[i] != target[i]) {
                        d |= 1 << i;
                    }
                }
                diffSet.Add(d);
            }
        }

        if (diffSet.Count == 0) {
            return m.ToString();
        }

        diffs = new int[diffSet.Count];
        diffSet.CopyTo(diffs);
        candidate = 0;
        foreach (int d in diffs) {
            candidate |= d;
        }

        bestMask = (1 << m) - 1;
        bestLen = m;
        Dfs(0, 0);

        return BuildAbbr(target, bestMask);
    }

    private int AbbrLen(int mask) {
        int len = m;
        for (int i = 0; i < m - 1; i++) {
            if ((mask & (3 << i)) == 0) {
                len--;
            }
        }
        return len;
    }

    private void Dfs(int idx, int mask) {
        int curLen = AbbrLen(mask);
        if (curLen >= bestLen) {
            return;
        }
        bool unique = true;
        foreach (int d in diffs) {
            if ((mask & d) == 0) {
                unique = false;
                break;
            }
        }
        if (unique) {
            bestLen = curLen;
            bestMask = mask;
            return;
        }
        for (int i = idx; i < m; i++) {
            if ((candidate & (1 << i)) != 0) {
                Dfs(i + 1, mask | (1 << i));
            }
        }
    }

    private string BuildAbbr(string target, int mask) {
        var sb = new System.Text.StringBuilder();
        int run = 0;
        for (int i = 0; i < m; i++) {
            if ((mask & (1 << i)) != 0) {
                if (run > 0) {
                    sb.Append(run);
                    run = 0;
                }
                sb.Append(target[i]);
            } else {
                run++;
            }
        }
        if (run > 0) {
            sb.Append(run);
        }
        return sb.ToString();
    }
}
```

```go
func minAbbreviation(target string, dictionary []string) string {
    m := len(target)
    diffSet := make(map[int]bool)
    for _, word := range dictionary {
        if len(word) == m {
            d := 0
            for i := 0; i < m; i++ {
                if word[i] != target[i] {
                    d |= 1 << i
                }
            }
            diffSet[d] = true
        }
    }

    if len(diffSet) == 0 {
        return strconv.Itoa(m)
    }

    diffs := make([]int, 0, len(diffSet))
    candidate := 0
    for d := range diffSet {
        diffs = append(diffs, d)
        candidate |= d
    }

    bestMask := (1 << m) - 1
    bestLen := m

    abbrLen := func(mask int) int {
        length := m
        for i := 0; i < m-1; i++ {
            if mask&(3<<i) == 0 {
                length--
            }
        }
        return length
    }

    var dfs func(idx, mask int)
    dfs = func(idx, mask int) {
        curLen := abbrLen(mask)
        if curLen >= bestLen {
            return
        }
        unique := true
        for _, d := range diffs {
            if mask&d == 0 {
                unique = false
                break
            }
        }
        if unique {
            bestLen = curLen
            bestMask = mask
            return
        }
        for i := idx; i < m; i++ {
            if candidate&(1<<i) != 0 {
                dfs(i+1, mask|(1<<i))
            }
        }
    }

    dfs(0, 0)

    var sb strings.Builder
    run := 0
    for i := 0; i < m; i++ {
        if bestMask&(1<<i) != 0 {
            if run > 0 {
                sb.WriteString(strconv.Itoa(run))
                run = 0
            }
            sb.WriteByte(target[i])
        } else {
            run++
        }
    }
    if run > 0 {
        sb.WriteString(strconv.Itoa(run))
    }
    return sb.String()
}
```

```kotlin
class Solution {
    fun minAbbreviation(target: String, dictionary: Array<String>): String {
        val m = target.length
        val diffSet = HashSet<Int>()
        for (word in dictionary) {
            if (word.length == m) {
                var d = 0
                for (i in 0 until m) {
                    if (word[i] != target[i]) {
                        d = d or (1 shl i)
                    }
                }
                diffSet.add(d)
            }
        }

        if (diffSet.isEmpty()) {
            return m.toString()
        }

        val diffs = diffSet.toIntArray()
        var candidate = 0
        for (d in diffs) {
            candidate = candidate or d
        }

        var bestMask = (1 shl m) - 1
        var bestLen = m

        fun abbrLen(mask: Int): Int {
            var len = m
            for (i in 0 until m - 1) {
                if ((mask and (3 shl i)) == 0) {
                    len--
                }
            }
            return len
        }

        fun dfs(idx: Int, mask: Int) {
            val curLen = abbrLen(mask)
            if (curLen >= bestLen) return
            var unique = true
            for (d in diffs) {
                if ((mask and d) == 0) {
                    unique = false
                    break
                }
            }
            if (unique) {
                bestLen = curLen
                bestMask = mask
                return
            }
            for (i in idx until m) {
                if ((candidate and (1 shl i)) != 0) {
                    dfs(i + 1, mask or (1 shl i))
                }
            }
        }

        dfs(0, 0)

        val sb = StringBuilder()
        var run = 0
        for (i in 0 until m) {
            if ((bestMask and (1 shl i)) != 0) {
                if (run > 0) {
                    sb.append(run)
                    run = 0
                }
                sb.append(target[i])
            } else {
                run++
            }
        }
        if (run > 0) {
            sb.append(run)
        }
        return sb.toString()
    }
}
```

```swift
class Solution {
    func minAbbreviation(_ target: String, _ dictionary: [String]) -> String {
        let chars = Array(target)
        let m = chars.count
        var diffSet = Set<Int>()
        for word in dictionary {
            let w = Array(word)
            if w.count == m {
                var d = 0
                for i in 0..<m {
                    if w[i] != chars[i] {
                        d |= 1 << i
                    }
                }
                diffSet.insert(d)
            }
        }

        if diffSet.isEmpty {
            return String(m)
        }

        let diffs = Array(diffSet)
        var candidate = 0
        for d in diffs {
            candidate |= d
        }

        var bestMask = (1 << m) - 1
        var bestLen = m

        func abbrLen(_ mask: Int) -> Int {
            var len = m
            if m >= 2 {
                for i in 0..<(m - 1) {
                    if (mask & (3 << i)) == 0 {
                        len -= 1
                    }
                }
            }
            return len
        }

        func dfs(_ idx: Int, _ mask: Int) {
            let curLen = abbrLen(mask)
            if curLen >= bestLen { return }
            var unique = true
            for d in diffs {
                if (mask & d) == 0 {
                    unique = false
                    break
                }
            }
            if unique {
                bestLen = curLen
                bestMask = mask
                return
            }
            for i in idx..<m {
                if (candidate & (1 << i)) != 0 {
                    dfs(i + 1, mask | (1 << i))
                }
            }
        }

        dfs(0, 0)

        var res = ""
        var run = 0
        for i in 0..<m {
            if (bestMask & (1 << i)) != 0 {
                if run > 0 {
                    res += String(run)
                    run = 0
                }
                res.append(chars[i])
            } else {
                run += 1
            }
        }
        if run > 0 {
            res += String(run)
        }
        return res
    }
}
```

```rust
impl Solution {
    pub fn min_abbreviation(target: String, dictionary: Vec<String>) -> String {
        let t = target.as_bytes();
        let m = t.len();
        let mut diff_set = std::collections::HashSet::new();
        for word in &dictionary {
            let w = word.as_bytes();
            if w.len() == m {
                let mut d = 0u32;
                for i in 0..m {
                    if w[i] != t[i] {
                        d |= 1 << i;
                    }
                }
                diff_set.insert(d);
            }
        }

        if diff_set.is_empty() {
            return m.to_string();
        }

        let diffs: Vec<u32> = diff_set.into_iter().collect();
        let mut candidate = 0u32;
        for &d in &diffs {
            candidate |= d;
        }

        fn abbr_len(mask: u32, m: usize) -> usize {
            let mut len = m;
            if m >= 2 {
                for i in 0..(m - 1) {
                    if (mask & (3 << i)) == 0 {
                        len -= 1;
                    }
                }
            }
            len
        }

        fn dfs(
            idx: usize,
            mask: u32,
            m: usize,
            candidate: u32,
            diffs: &[u32],
            best_mask: &mut u32,
            best_len: &mut usize,
        ) {
            let cur_len = abbr_len(mask, m);
            if cur_len >= *best_len {
                return;
            }
            if diffs.iter().all(|&d| (mask & d) != 0) {
                *best_len = cur_len;
                *best_mask = mask;
                return;
            }
            for i in idx..m {
                if (candidate & (1 << i)) != 0 {
                    dfs(i + 1, mask | (1 << i), m, candidate, diffs, best_mask, best_len);
                }
            }
        }

        let mut best_mask = (1u32 << m) - 1;
        let mut best_len = m;
        dfs(0, 0, m, candidate, &diffs, &mut best_mask, &mut best_len);

        let mut res = String::new();
        let mut run = 0usize;
        for (i, &c) in t.iter().enumerate() {
            if (best_mask & (1 << i)) != 0 {
                if run > 0 {
                    res.push_str(&run.to_string());
                    run = 0;
                }
                res.push(c as char);
            } else {
                run += 1;
            }
        }
        if run > 0 {
            res.push_str(&run.to_string());
        }
        res
    }
}
```

```typescript
class Solution {
    /**
     * @param {string} target
     * @param {string[]} dictionary
     * @return {string}
     */
    minAbbreviation(target: string, dictionary: string[]): string {
        const m = target.length;
        const diffSet = new Set<number>();
        for (const word of dictionary) {
            if (word.length === m) {
                let d = 0;
                for (let i = 0; i < m; i++) {
                    if (word[i] !== target[i]) {
                        d |= 1 << i;
                    }
                }
                diffSet.add(d);
            }
        }

        if (diffSet.size === 0) {
            return String(m);
        }

        const diffs = Array.from(diffSet);
        let candidate = 0;
        for (const d of diffs) {
            candidate |= d;
        }

        let bestMask = (1 << m) - 1;
        let bestLen = m;

        const abbrLen = (mask: number): number => {
            let len = m;
            for (let i = 0; i < m - 1; i++) {
                if ((mask & (3 << i)) === 0) {
                    len--;
                }
            }
            return len;
        };

        const dfs = (idx: number, mask: number): void => {
            const curLen = abbrLen(mask);
            if (curLen >= bestLen) {
                return;
            }
            let unique = true;
            for (const d of diffs) {
                if ((mask & d) === 0) {
                    unique = false;
                    break;
                }
            }
            if (unique) {
                bestLen = curLen;
                bestMask = mask;
                return;
            }
            for (let i = idx; i < m; i++) {
                if ((candidate & (1 << i)) !== 0) {
                    dfs(i + 1, mask | (1 << i));
                }
            }
        };

        dfs(0, 0);

        const parts: string[] = [];
        let run = 0;
        for (let i = 0; i < m; i++) {
            if ((bestMask & (1 << i)) !== 0) {
                if (run > 0) {
                    parts.push(String(run));
                    run = 0;
                }
                parts.push(target[i]);
            } else {
                run++;
            }
        }
        if (run > 0) {
            parts.push(String(run));
        }
        return parts.join('');
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n \cdot m + 2^m \cdot (k + m))$ in the worst case, though branch-and-bound pruning dramatically reduces explored states.
- Space complexity: $O(k + m)$ for storing the unique difference masks and the recursion stack.

> Where $m$ is the length of `target`, $n$ is the number of words in `dictionary`, and $k \le n$ is the number of unique same-length difference bitmasks.

---

## 2. Conflict-Driven Backtracking (Hitting Set + Memoization)

### Intuition

Instead of blindly trying every candidate bit from left to right, we can view the problem as finding a minimum-cost hitting set over `diffs`. Given our current kept-character mask `keep`, we look for the first dictionary difference mask `conflict` that still satisfies `(conflict & keep) == 0`. Any valid completion of `keep` **must** set at least one bit belonging to `conflict`.

By branching exclusively on the set bits of `conflict` (extracting the lowest set bit via `conflict & -conflict`), every recursive step is guaranteed to eliminate at least one conflicting word. Since different conflict orders can reach the same `keep` mask, we record visited masks in a `seen` hash set so each state is evaluated at most once, while still pruning whenever `abbrLen(keep) >= bestLen`.

### Algorithm

1. Build the deduplicated list `diffs` of difference bitmasks for all dictionary words of length $m$. If `diffs` is empty, return the string representation of $m$.
2. Initialize `bestMask = (1 << m) - 1`, `bestLen = m`, and an empty hash set `seen`.
3. Define `dfs(keep)`:
   - If `keep` is already in `seen`, return; otherwise insert `keep` into `seen`.
   - Compute `curLen = abbrLen(keep)`. If `curLen >= bestLen`, return.
   - Scan `diffs` for the first `d` such that `(d & keep) == 0`.
   - If no such `conflict` exists, `keep` distinguishes `target` from every dictionary word: update `bestLen = curLen`, `bestMask = keep`, and return.
   - Otherwise, loop while `conflict != 0`: extract `bit = conflict & -conflict`, recurse on `dfs(keep | bit)`, and clear that bit with `conflict -= bit`.
4. Call `dfs(0)` and build the final abbreviation string once from `bestMask`.

::tabs-start

```python
class Solution:
    def minAbbreviation(self, target: str, dictionary: List[str]) -> str:
        m = len(target)
        diff_set = set()
        for word in dictionary:
            if len(word) == m:
                d = 0
                for i in range(m):
                    if word[i] != target[i]:
                        d |= 1 << i
                diff_set.add(d)

        if not diff_set:
            return str(m)

        diffs = list(diff_set)
        best_mask = (1 << m) - 1
        best_len = m
        seen = set()

        def abbr_len(mask: int) -> int:
            length = m
            for i in range(m - 1):
                if (mask & (3 << i)) == 0:
                    length -= 1
            return length

        def dfs(keep: int) -> None:
            nonlocal best_mask, best_len
            if keep in seen:
                return
            seen.add(keep)

            cur_len = abbr_len(keep)
            if cur_len >= best_len:
                return

            conflict = 0
            for d in diffs:
                if (d & keep) == 0:
                    conflict = d
                    break

            if conflict == 0:
                best_len = cur_len
                best_mask = keep
                return

            while conflict:
                bit = conflict & -conflict
                dfs(keep | bit)
                conflict -= bit

        dfs(0)

        parts = []
        run = 0
        for i, c in enumerate(target):
            if best_mask & (1 << i):
                if run:
                    parts.append(str(run))
                    run = 0
                parts.append(c)
            else:
                run += 1
        if run:
            parts.append(str(run))
        return "".join(parts)
```

```java
class Solution {
    private int m;
    private int bestMask;
    private int bestLen;
    private int[] diffs;
    private Set<Integer> seen;

    public String minAbbreviation(String target, String[] dictionary) {
        m = target.length();
        Set<Integer> diffSet = new HashSet<>();
        for (String word : dictionary) {
            if (word.length() == m) {
                int d = 0;
                for (int i = 0; i < m; i++) {
                    if (word.charAt(i) != target.charAt(i)) {
                        d |= 1 << i;
                    }
                }
                diffSet.add(d);
            }
        }

        if (diffSet.isEmpty()) {
            return String.valueOf(m);
        }

        diffs = new int[diffSet.size()];
        int idx = 0;
        for (int d : diffSet) {
            diffs[idx++] = d;
        }

        bestMask = (1 << m) - 1;
        bestLen = m;
        seen = new HashSet<>();
        dfs(0);

        return buildAbbr(target, bestMask);
    }

    private int abbrLen(int mask) {
        int len = m;
        for (int i = 0; i < m - 1; i++) {
            if ((mask & (3 << i)) == 0) {
                len--;
            }
        }
        return len;
    }

    private void dfs(int keep) {
        if (!seen.add(keep)) {
            return;
        }
        int curLen = abbrLen(keep);
        if (curLen >= bestLen) {
            return;
        }
        int conflict = 0;
        for (int d : diffs) {
            if ((d & keep) == 0) {
                conflict = d;
                break;
            }
        }
        if (conflict == 0) {
            bestLen = curLen;
            bestMask = keep;
            return;
        }
        while (conflict != 0) {
            int bit = conflict & -conflict;
            dfs(keep | bit);
            conflict -= bit;
        }
    }

    private String buildAbbr(String target, int mask) {
        StringBuilder sb = new StringBuilder();
        int run = 0;
        for (int i = 0; i < m; i++) {
            if ((mask & (1 << i)) != 0) {
                if (run > 0) {
                    sb.append(run);
                    run = 0;
                }
                sb.append(target.charAt(i));
            } else {
                run++;
            }
        }
        if (run > 0) {
            sb.append(run);
        }
        return sb.toString();
    }
}
```

```cpp
class Solution {
public:
    string minAbbreviation(string target, vector<string>& dictionary) {
        int m = target.size();
        unordered_set<int> diffSet;
        for (const string& word : dictionary) {
            if ((int)word.size() == m) {
                int d = 0;
                for (int i = 0; i < m; i++) {
                    if (word[i] != target[i]) {
                        d |= 1 << i;
                    }
                }
                diffSet.insert(d);
            }
        }

        if (diffSet.empty()) {
            return to_string(m);
        }

        vector<int> diffs(diffSet.begin(), diffSet.end());
        int bestMask = (1 << m) - 1;
        int bestLen = m;
        unordered_set<int> seen;

        auto abbrLen = [&](int mask) {
            int len = m;
            for (int i = 0; i < m - 1; i++) {
                if ((mask & (3 << i)) == 0) {
                    len--;
                }
            }
            return len;
        };

        function<void(int)> dfs = [&](int keep) {
            if (!seen.insert(keep).second) {
                return;
            }
            int curLen = abbrLen(keep);
            if (curLen >= bestLen) {
                return;
            }
            int conflict = 0;
            for (int d : diffs) {
                if ((d & keep) == 0) {
                    conflict = d;
                    break;
                }
            }
            if (conflict == 0) {
                bestLen = curLen;
                bestMask = keep;
                return;
            }
            while (conflict != 0) {
                int bit = conflict & -conflict;
                dfs(keep | bit);
                conflict -= bit;
            }
        };

        dfs(0);

        string res;
        int run = 0;
        for (int i = 0; i < m; i++) {
            if (bestMask & (1 << i)) {
                if (run > 0) {
                    res += to_string(run);
                    run = 0;
                }
                res += target[i];
            } else {
                run++;
            }
        }
        if (run > 0) {
            res += to_string(run);
        }
        return res;
    }
};
```

```javascript
class Solution {
    /**
     * @param {string} target
     * @param {string[]} dictionary
     * @return {string}
     */
    minAbbreviation(target, dictionary) {
        const m = target.length;
        const diffSet = new Set();
        for (const word of dictionary) {
            if (word.length === m) {
                let d = 0;
                for (let i = 0; i < m; i++) {
                    if (word[i] !== target[i]) {
                        d |= 1 << i;
                    }
                }
                diffSet.add(d);
            }
        }

        if (diffSet.size === 0) {
            return String(m);
        }

        const diffs = Array.from(diffSet);
        let bestMask = (1 << m) - 1;
        let bestLen = m;
        const seen = new Set();

        const abbrLen = (mask) => {
            let len = m;
            for (let i = 0; i < m - 1; i++) {
                if ((mask & (3 << i)) === 0) {
                    len--;
                }
            }
            return len;
        };

        const dfs = (keep) => {
            if (seen.has(keep)) {
                return;
            }
            seen.add(keep);

            const curLen = abbrLen(keep);
            if (curLen >= bestLen) {
                return;
            }

            let conflict = 0;
            for (const d of diffs) {
                if ((d & keep) === 0) {
                    conflict = d;
                    break;
                }
            }
            if (conflict === 0) {
                bestLen = curLen;
                bestMask = keep;
                return;
            }
            while (conflict !== 0) {
                const bit = conflict & -conflict;
                dfs(keep | bit);
                conflict -= bit;
            }
        };

        dfs(0);

        const parts = [];
        let run = 0;
        for (let i = 0; i < m; i++) {
            if ((bestMask & (1 << i)) !== 0) {
                if (run > 0) {
                    parts.push(String(run));
                    run = 0;
                }
                parts.push(target[i]);
            } else {
                run++;
            }
        }
        if (run > 0) {
            parts.push(String(run));
        }
        return parts.join('');
    }
}
```

```csharp
public class Solution {
    private int m;
    private int bestMask;
    private int bestLen;
    private int[] diffs;
    private HashSet<int> seen;

    public string MinAbbreviation(string target, string[] dictionary) {
        m = target.Length;
        var diffSet = new HashSet<int>();
        foreach (string word in dictionary) {
            if (word.Length == m) {
                int d = 0;
                for (int i = 0; i < m; i++) {
                    if (word[i] != target[i]) {
                        d |= 1 << i;
                    }
                }
                diffSet.Add(d);
            }
        }

        if (diffSet.Count == 0) {
            return m.ToString();
        }

        diffs = new int[diffSet.Count];
        diffSet.CopyTo(diffs);
        bestMask = (1 << m) - 1;
        bestLen = m;
        seen = new HashSet<int>();
        Dfs(0);

        return BuildAbbr(target, bestMask);
    }

    private int AbbrLen(int mask) {
        int len = m;
        for (int i = 0; i < m - 1; i++) {
            if ((mask & (3 << i)) == 0) {
                len--;
            }
        }
        return len;
    }

    private void Dfs(int keep) {
        if (!seen.Add(keep)) {
            return;
        }
        int curLen = AbbrLen(keep);
        if (curLen >= bestLen) {
            return;
        }
        int conflict = 0;
        foreach (int d in diffs) {
            if ((d & keep) == 0) {
                conflict = d;
                break;
            }
        }
        if (conflict == 0) {
            bestLen = curLen;
            bestMask = keep;
            return;
        }
        while (conflict != 0) {
            int bit = conflict & -conflict;
            Dfs(keep | bit);
            conflict -= bit;
        }
    }

    private string BuildAbbr(string target, int mask) {
        var sb = new System.Text.StringBuilder();
        int run = 0;
        for (int i = 0; i < m; i++) {
            if ((mask & (1 << i)) != 0) {
                if (run > 0) {
                    sb.Append(run);
                    run = 0;
                }
                sb.Append(target[i]);
            } else {
                run++;
            }
        }
        if (run > 0) {
            sb.Append(run);
        }
        return sb.ToString();
    }
}
```

```go
func minAbbreviation(target string, dictionary []string) string {
    m := len(target)
    diffSet := make(map[int]bool)
    for _, word := range dictionary {
        if len(word) == m {
            d := 0
            for i := 0; i < m; i++ {
                if word[i] != target[i] {
                    d |= 1 << i
                }
            }
            diffSet[d] = true
        }
    }

    if len(diffSet) == 0 {
        return strconv.Itoa(m)
    }

    diffs := make([]int, 0, len(diffSet))
    for d := range diffSet {
        diffs = append(diffs, d)
    }

    bestMask := (1 << m) - 1
    bestLen := m
    seen := make(map[int]bool)

    abbrLen := func(mask int) int {
        length := m
        for i := 0; i < m-1; i++ {
            if mask&(3<<i) == 0 {
                length--
            }
        }
        return length
    }

    var dfs func(keep int)
    dfs = func(keep int) {
        if seen[keep] {
            return
        }
        seen[keep] = true

        curLen := abbrLen(keep)
        if curLen >= bestLen {
            return
        }

        conflict := 0
        for _, d := range diffs {
            if d&keep == 0 {
                conflict = d
                break
            }
        }
        if conflict == 0 {
            bestLen = curLen
            bestMask = keep
            return
        }
        for conflict != 0 {
            bit := conflict & -conflict
            dfs(keep | bit)
            conflict -= bit
        }
    }

    dfs(0)

    var sb strings.Builder
    run := 0
    for i := 0; i < m; i++ {
        if bestMask&(1<<i) != 0 {
            if run > 0 {
                sb.WriteString(strconv.Itoa(run))
                run = 0
            }
            sb.WriteByte(target[i])
        } else {
            run++
        }
    }
    if run > 0 {
        sb.WriteString(strconv.Itoa(run))
    }
    return sb.String()
}
```

```kotlin
class Solution {
    fun minAbbreviation(target: String, dictionary: Array<String>): String {
        val m = target.length
        val diffSet = HashSet<Int>()
        for (word in dictionary) {
            if (word.length == m) {
                var d = 0
                for (i in 0 until m) {
                    if (word[i] != target[i]) {
                        d = d or (1 shl i)
                    }
                }
                diffSet.add(d)
            }
        }

        if (diffSet.isEmpty()) {
            return m.toString()
        }

        val diffs = diffSet.toIntArray()
        var bestMask = (1 shl m) - 1
        var bestLen = m
        val seen = HashSet<Int>()

        fun abbrLen(mask: Int): Int {
            var len = m
            for (i in 0 until m - 1) {
                if ((mask and (3 shl i)) == 0) {
                    len--
                }
            }
            return len
        }

        fun dfs(keep: Int) {
            if (!seen.add(keep)) return
            val curLen = abbrLen(keep)
            if (curLen >= bestLen) return

            var conflict = 0
            for (d in diffs) {
                if ((d and keep) == 0) {
                    conflict = d
                    break
                }
            }
            if (conflict == 0) {
                bestLen = curLen
                bestMask = keep
                return
            }
            while (conflict != 0) {
                val bit = conflict and -conflict
                dfs(keep or bit)
                conflict -= bit
            }
        }

        dfs(0)

        val sb = StringBuilder()
        var run = 0
        for (i in 0 until m) {
            if ((bestMask and (1 shl i)) != 0) {
                if (run > 0) {
                    sb.append(run)
                    run = 0
                }
                sb.append(target[i])
            } else {
                run++
            }
        }
        if (run > 0) {
            sb.append(run)
        }
        return sb.toString()
    }
}
```

```swift
class Solution {
    func minAbbreviation(_ target: String, _ dictionary: [String]) -> String {
        let chars = Array(target)
        let m = chars.count
        var diffSet = Set<Int>()
        for word in dictionary {
            let w = Array(word)
            if w.count == m {
                var d = 0
                for i in 0..<m {
                    if w[i] != chars[i] {
                        d |= 1 << i
                    }
                }
                diffSet.insert(d)
            }
        }

        if diffSet.isEmpty {
            return String(m)
        }

        let diffs = Array(diffSet)
        var bestMask = (1 << m) - 1
        var bestLen = m
        var seen = Set<Int>()

        func abbrLen(_ mask: Int) -> Int {
            var len = m
            if m >= 2 {
                for i in 0..<(m - 1) {
                    if (mask & (3 << i)) == 0 {
                        len -= 1
                    }
                }
            }
            return len
        }

        func dfs(_ keep: Int) {
            if !seen.insert(keep).inserted { return }
            let curLen = abbrLen(keep)
            if curLen >= bestLen { return }

            var conflict = 0
            for d in diffs {
                if (d & keep) == 0 {
                    conflict = d
                    break
                }
            }
            if conflict == 0 {
                bestLen = curLen
                bestMask = keep
                return
            }
            while conflict != 0 {
                let bit = conflict & -conflict
                dfs(keep | bit)
                conflict -= bit
            }
        }

        dfs(0)

        var res = ""
        var run = 0
        for i in 0..<m {
            if (bestMask & (1 << i)) != 0 {
                if run > 0 {
                    res += String(run)
                    run = 0
                }
                res.append(chars[i])
            } else {
                run += 1
            }
        }
        if run > 0 {
            res += String(run)
        }
        return res
    }
}
```

```rust
impl Solution {
    pub fn min_abbreviation(target: String, dictionary: Vec<String>) -> String {
        let t = target.as_bytes();
        let m = t.len();
        let mut diff_set = std::collections::HashSet::new();
        for word in &dictionary {
            let w = word.as_bytes();
            if w.len() == m {
                let mut d = 0u32;
                for i in 0..m {
                    if w[i] != t[i] {
                        d |= 1 << i;
                    }
                }
                diff_set.insert(d);
            }
        }

        if diff_set.is_empty() {
            return m.to_string();
        }

        let diffs: Vec<u32> = diff_set.into_iter().collect();

        fn abbr_len(mask: u32, m: usize) -> usize {
            let mut len = m;
            if m >= 2 {
                for i in 0..(m - 1) {
                    if (mask & (3 << i)) == 0 {
                        len -= 1;
                    }
                }
            }
            len
        }

        fn dfs(
            keep: u32,
            m: usize,
            diffs: &[u32],
            seen: &mut std::collections::HashSet<u32>,
            best_mask: &mut u32,
            best_len: &mut usize,
        ) {
            if !seen.insert(keep) {
                return;
            }
            let cur_len = abbr_len(keep, m);
            if cur_len >= *best_len {
                return;
            }
            let mut conflict = 0u32;
            for &d in diffs {
                if (d & keep) == 0 {
                    conflict = d;
                    break;
                }
            }
            if conflict == 0 {
                *best_len = cur_len;
                *best_mask = keep;
                return;
            }
            while conflict != 0 {
                let bit = conflict & conflict.wrapping_neg();
                dfs(keep | bit, m, diffs, seen, best_mask, best_len);
                conflict -= bit;
            }
        }

        let mut best_mask = (1u32 << m) - 1;
        let mut best_len = m;
        let mut seen = std::collections::HashSet::new();
        dfs(0, m, &diffs, &mut seen, &mut best_mask, &mut best_len);

        let mut res = String::new();
        let mut run = 0usize;
        for (i, &c) in t.iter().enumerate() {
            if (best_mask & (1 << i)) != 0 {
                if run > 0 {
                    res.push_str(&run.to_string());
                    run = 0;
                }
                res.push(c as char);
            } else {
                run += 1;
            }
        }
        if run > 0 {
            res.push_str(&run.to_string());
        }
        res
    }
}
```

```typescript
class Solution {
    /**
     * @param {string} target
     * @param {string[]} dictionary
     * @return {string}
     */
    minAbbreviation(target: string, dictionary: string[]): string {
        const m = target.length;
        const diffSet = new Set<number>();
        for (const word of dictionary) {
            if (word.length === m) {
                let d = 0;
                for (let i = 0; i < m; i++) {
                    if (word[i] !== target[i]) {
                        d |= 1 << i;
                    }
                }
                diffSet.add(d);
            }
        }

        if (diffSet.size === 0) {
            return String(m);
        }

        const diffs = Array.from(diffSet);
        let bestMask = (1 << m) - 1;
        let bestLen = m;
        const seen = new Set<number>();

        const abbrLen = (mask: number): number => {
            let len = m;
            for (let i = 0; i < m - 1; i++) {
                if ((mask & (3 << i)) === 0) {
                    len--;
                }
            }
            return len;
        };

        const dfs = (keep: number): void => {
            if (seen.has(keep)) {
                return;
            }
            seen.add(keep);

            const curLen = abbrLen(keep);
            if (curLen >= bestLen) {
                return;
            }

            let conflict = 0;
            for (const d of diffs) {
                if ((d & keep) === 0) {
                    conflict = d;
                    break;
                }
            }
            if (conflict === 0) {
                bestLen = curLen;
                bestMask = keep;
                return;
            }
            while (conflict !== 0) {
                const bit = conflict & -conflict;
                dfs(keep | bit);
                conflict -= bit;
            }
        };

        dfs(0);

        const parts: string[] = [];
        let run = 0;
        for (let i = 0; i < m; i++) {
            if ((bestMask & (1 << i)) !== 0) {
                if (run > 0) {
                    parts.push(String(run));
                    run = 0;
                }
                parts.push(target[i]);
            } else {
                run++;
            }
        }
        if (run > 0) {
            parts.push(String(run));
        }
        return parts.join('');
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n \cdot m + |V| \cdot (k + m))$ where $|V| \le 2^m$ is the number of distinct masks explored before pruning.
- Space complexity: $O(k + |V|)$ for storing the unique difference masks, memoized `seen` masks, and the recursion stack.

> Where $m$ is the length of `target`, $n$ is the number of words in `dictionary`, and $k \le n$ is the number of unique same-length difference bitmasks.

---

## Common Pitfalls

### Counting Character Length Instead of Abbreviation Length

A common mistake is minimizing `abbr.length` (string length) rather than the abbreviation length defined by the problem. Multi-digit numbers like `10` or `20` count as a **single** item, so `"a10b"` has abbreviation length `3`, not `4`. Always count each numeric run as `1` regardless of how many digits it has.

### Forgetting to Filter by Length or Deduplicate Dictionary Words

Dictionary words with a different length than `target` can never match any abbreviation of `target` and must be ignored up front. Additionally, failing to deduplicate identical difference masks causes unnecessary repeated work when `dictionary` contains hundreds of identical or equivalent words.
