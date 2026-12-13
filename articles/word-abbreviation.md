## Prerequisites

Before attempting this problem, you should be comfortable with:

- **String Manipulation** - Computing longest common prefixes and formatting abbreviated strings
- **Hash Maps** - Grouping words that can collide by their length and boundary characters
- **Trie Data Structure** - Counting how many words share each prefix to locate the shortest unique prefix in linear time

---

## 1. Pairwise Longest Common Prefix

### Intuition

Two distinct words `w` and `v` can only produce the same abbreviation if they have the **same length** and the **same last character**. If they also share a longest common prefix of length `k`, then any abbreviation of `w` keeping `k` or fewer prefix characters will collide with `v`, so `w` must keep at least `k + 1` prefix characters.

Therefore, the shortest valid prefix length for `w` is simply `max(1, 1 + max(LCP(w, v)))` across all other words `v` with the same length and last character. Finally, an abbreviation keeping `prefix` leading characters omits `len(w) - prefix - 1` middle characters; this is strictly shorter than `w` if and only if at least `2` characters are omitted (`prefix < len(w) - 2`).

### Algorithm

1. Initialize an output list `res`.
2. For each word `w` at index `i`:
   - If `len(w) <= 3`, no abbreviation can be strictly shorter, so append `w` unchanged and continue.
   - Set `prefix = 1`.
   - For every other word `v` at index `j != i`:
     - Skip `v` if `len(v) != len(w)`, `v[-1] != w[-1]`, or `v` does not match `w` on the first `prefix` characters (since its LCP with `w` cannot increase `prefix`).
     - Extend `k` from `prefix` while `w[k] == v[k]`, and update `prefix = k + 1`.
     - If `prefix >= len(w) - 2`, break early because `w` will not be abbreviated.
   - If `prefix >= len(w) - 2`, append `w` unchanged; otherwise append `w[:prefix] + str(len(w) - prefix - 1) + w[-1]`.
3. Return `res`.

::tabs-start

```python
class Solution:
    def wordsAbbreviation(self, words: List[str]) -> List[str]:
        res = []
        for i, w in enumerate(words):
            lw = len(w)
            if lw <= 3:
                res.append(w)
                continue
            prefix = 1
            for j, v in enumerate(words):
                if i == j or lw != len(v) or w[-1] != v[-1] or w[:prefix] != v[:prefix]:
                    continue
                k = prefix
                while w[k] == v[k]:
                    k += 1
                prefix = k + 1
                if prefix >= lw - 2:
                    break
            if prefix >= lw - 2:
                res.append(w)
            else:
                res.append(w[:prefix] + str(lw - prefix - 1) + w[-1])
        return res
```

```java
public class Solution {
    public List<String> wordsAbbreviation(List<String> words) {
        List<String> res = new ArrayList<>();
        int n = words.size();

        for (int i = 0; i < n; i++) {
            String w = words.get(i);
            int len = w.length();
            if (len <= 3) {
                res.add(w);
                continue;
            }
            int prefix = 1;

            for (int j = 0; j < n; j++) {
                if (i == j) continue;
                String v = words.get(j);
                if (v.length() != len || v.charAt(len - 1) != w.charAt(len - 1)
                        || !w.regionMatches(0, v, 0, prefix)) {
                    continue;
                }
                int k = prefix;
                while (w.charAt(k) == v.charAt(k)) {
                    k++;
                }
                prefix = k + 1;
                if (prefix >= len - 2) {
                    break;
                }
            }

            if (prefix >= len - 2) {
                res.add(w);
            } else {
                res.add(w.substring(0, prefix) + (len - prefix - 1) + w.charAt(len - 1));
            }
        }
        return res;
    }
}
```

```cpp
class Solution {
public:
    vector<string> wordsAbbreviation(vector<string>& words) {
        int n = words.size();
        vector<string> res;
        res.reserve(n);

        for (int i = 0; i < n; i++) {
            const string& w = words[i];
            int len = w.size();
            if (len <= 3) {
                res.push_back(w);
                continue;
            }
            int prefix = 1;

            for (int j = 0; j < n; j++) {
                if (i == j) continue;
                const string& v = words[j];
                if ((int)v.size() != len || v.back() != w.back()
                        || w.compare(0, prefix, v, 0, prefix) != 0) {
                    continue;
                }
                int k = prefix;
                while (w[k] == v[k]) {
                    k++;
                }
                prefix = k + 1;
                if (prefix >= len - 2) {
                    break;
                }
            }

            if (prefix >= len - 2) {
                res.push_back(w);
            } else {
                res.push_back(w.substr(0, prefix) + to_string(len - prefix - 1) + w.back());
            }
        }
        return res;
    }
};
```

```javascript
class Solution {
    /**
     * @param {string[]} words
     * @return {string[]}
     */
    wordsAbbreviation(words) {
        const n = words.length;
        const res = [];

        for (let i = 0; i < n; i++) {
            const w = words[i];
            const len = w.length;
            if (len <= 3) {
                res.push(w);
                continue;
            }
            let prefix = 1;

            for (let j = 0; j < n; j++) {
                if (i === j) continue;
                const v = words[j];
                if (
                    v.length !== len ||
                    v[len - 1] !== w[len - 1] ||
                    w.slice(0, prefix) !== v.slice(0, prefix)
                ) {
                    continue;
                }
                let k = prefix;
                while (w[k] === v[k]) {
                    k++;
                }
                prefix = k + 1;
                if (prefix >= len - 2) {
                    break;
                }
            }

            if (prefix >= len - 2) {
                res.push(w);
            } else {
                res.push(w.slice(0, prefix) + (len - prefix - 1) + w[len - 1]);
            }
        }
        return res;
    }
}
```

```csharp
public class Solution {
    public IList<string> WordsAbbreviation(IList<string> words) {
        int n = words.Count;
        var res = new List<string>(n);

        for (int i = 0; i < n; i++) {
            string w = words[i];
            int len = w.Length;
            if (len <= 3) {
                res.Add(w);
                continue;
            }
            int prefix = 1;

            for (int j = 0; j < n; j++) {
                if (i == j) continue;
                string v = words[j];
                if (v.Length != len || v[len - 1] != w[len - 1]
                        || string.CompareOrdinal(w, 0, v, 0, prefix) != 0) {
                    continue;
                }
                int k = prefix;
                while (w[k] == v[k]) {
                    k++;
                }
                prefix = k + 1;
                if (prefix >= len - 2) {
                    break;
                }
            }

            if (prefix >= len - 2) {
                res.Add(w);
            } else {
                res.Add(w.Substring(0, prefix) + (len - prefix - 1) + w[len - 1]);
            }
        }
        return res;
    }
}
```

```go
func wordsAbbreviation(words []string) []string {
    n := len(words)
    res := make([]string, n)

    for i, w := range words {
        length := len(w)
        if length <= 3 {
            res[i] = w
            continue
        }
        prefix := 1
        for j, v := range words {
            if i == j || len(v) != length || v[length-1] != w[length-1] || w[:prefix] != v[:prefix] {
                continue
            }
            k := prefix
            for w[k] == v[k] {
                k++
            }
            prefix = k + 1
            if prefix >= length-2 {
                break
            }
        }
        if prefix >= length-2 {
            res[i] = w
        } else {
            res[i] = w[:prefix] + strconv.Itoa(length-prefix-1) + w[length-1:]
        }
    }
    return res
}
```

```kotlin
class Solution {
    fun wordsAbbreviation(words: List<String>): List<String> {
        val n = words.size
        val res = ArrayList<String>(n)

        for (i in 0 until n) {
            val w = words[i]
            val len = w.length
            if (len <= 3) {
                res.add(w)
                continue
            }
            var prefix = 1

            for (j in 0 until n) {
                if (i == j) continue
                val v = words[j]
                if (v.length != len || v[len - 1] != w[len - 1] || !w.regionMatches(0, v, 0, prefix)) {
                    continue
                }
                var k = prefix
                while (w[k] == v[k]) {
                    k++
                }
                prefix = k + 1
                if (prefix >= len - 2) {
                    break
                }
            }

            if (prefix >= len - 2) {
                res.add(w)
            } else {
                res.add(w.substring(0, prefix) + (len - prefix - 1) + w[len - 1])
            }
        }
        return res
    }
}
```

```swift
class Solution {
    func wordsAbbreviation(_ words: [String]) -> [String] {
        let chars = words.map { Array($0) }
        let n = words.count
        var res = [String]()
        res.reserveCapacity(n)

        for i in 0..<n {
            let w = chars[i]
            let len = w.count
            if len <= 3 {
                res.append(words[i])
                continue
            }
            var prefix = 1

            for j in 0..<n {
                if i == j { continue }
                let v = chars[j]
                if v.count != len || v[len - 1] != w[len - 1] || w[0..<prefix] != v[0..<prefix] {
                    continue
                }
                var k = prefix
                while w[k] == v[k] {
                    k += 1
                }
                prefix = k + 1
                if prefix >= len - 2 {
                    break
                }
            }

            if prefix >= len - 2 {
                res.append(words[i])
            } else {
                res.append(String(w[0..<prefix]) + String(len - prefix - 1) + String(w[len - 1]))
            }
        }
        return res
    }
}
```

```rust
impl Solution {
    pub fn words_abbreviation(words: Vec<String>) -> Vec<String> {
        let n = words.len();
        let mut res = Vec::with_capacity(n);

        for i in 0..n {
            let w = words[i].as_bytes();
            let len = w.len();
            if len <= 3 {
                res.push(words[i].clone());
                continue;
            }
            let mut prefix = 1;

            for j in 0..n {
                if i == j {
                    continue;
                }
                let v = words[j].as_bytes();
                if v.len() != len || v[len - 1] != w[len - 1] || w[..prefix] != v[..prefix] {
                    continue;
                }
                let extra = w[prefix..]
                    .iter()
                    .zip(v[prefix..].iter())
                    .take_while(|(a, b)| a == b)
                    .count();
                prefix += extra + 1;
                if prefix >= len - 2 {
                    break;
                }
            }

            if prefix >= len - 2 {
                res.push(words[i].clone());
            } else {
                res.push(format!(
                    "{}{}{}",
                    &words[i][..prefix],
                    len - prefix - 1,
                    &words[i][len - 1..]
                ));
            }
        }
        res
    }
}
```

```typescript
class Solution {
    /**
     * @param {string[]} words
     * @return {string[]}
     */
    wordsAbbreviation(words: string[]): string[] {
        const n = words.length;
        const res: string[] = [];

        for (let i = 0; i < n; i++) {
            const w = words[i];
            const len = w.length;
            if (len <= 3) {
                res.push(w);
                continue;
            }
            let prefix = 1;

            for (let j = 0; j < n; j++) {
                if (i === j) continue;
                const v = words[j];
                if (
                    v.length !== len ||
                    v[len - 1] !== w[len - 1] ||
                    w.slice(0, prefix) !== v.slice(0, prefix)
                ) {
                    continue;
                }
                let k = prefix;
                while (w[k] === v[k]) {
                    k++;
                }
                prefix = k + 1;
                if (prefix >= len - 2) {
                    break;
                }
            }

            if (prefix >= len - 2) {
                res.push(w);
            } else {
                res.push(w.slice(0, prefix) + (len - prefix - 1) + w[len - 1]);
            }
        }
        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n ^ 2 * m)$
- Space complexity: $O(1)$ extra space

> Where $n$ is the number of words in `words` and $m$ is the maximum length of a word. Space complexity excludes the output list.

---

## 2. Grouping + Sorting

### Intuition

Instead of comparing every pair of words, we first partition word indices into buckets keyed by `(length, firstChar, lastChar)`. Words in different buckets can never collide because their initial abbreviations already differ.

Within each bucket, if we sort the words lexicographically, any word's longest common prefix with all other words in the bucket must occur with either its immediate predecessor or its immediate successor in sorted order. Computing the LCP against at most two neighbors gives each word's exact minimum prefix length without quadratic comparisons.

### Algorithm

1. Group each word's original index by the key `(len(w), w[0], w[-1])`.
2. Prepare an answer array `res` of size `words.length`.
3. For each group of indices:
   - Sort the group lexicographically by `words[idx]`.
   - For each position `p` in the sorted group:
     - Compute the LCP with `group[p - 1]` (if `p > 0`) and `group[p + 1]` (if `p + 1 < group.size`).
     - Let `prefix = max(1, maxLcp + 1)`.
     - Set `res[idx]` to `w` if `prefix >= len(w) - 2`, otherwise `w[:prefix] + str(len(w) - prefix - 1) + w[-1]`.
4. Return `res`.

::tabs-start

```python
class Solution:
    def wordsAbbreviation(self, words: List[str]) -> List[str]:
        groups = {}
        for i, w in enumerate(words):
            groups.setdefault((len(w), w[0], w[-1]), []).append(i)

        res = [""] * len(words)

        def lcp(a: str, b: str) -> int:
            k = 0
            while k < len(a) and a[k] == b[k]:
                k += 1
            return k

        for group in groups.values():
            group.sort(key=lambda idx: words[idx])
            m = len(group)
            for p, idx in enumerate(group):
                w = words[idx]
                common = 0
                if p > 0:
                    common = max(common, lcp(w, words[group[p - 1]]))
                if p + 1 < m:
                    common = max(common, lcp(w, words[group[p + 1]]))
                prefix = max(1, common + 1)
                if prefix >= len(w) - 2:
                    res[idx] = w
                else:
                    res[idx] = w[:prefix] + str(len(w) - prefix - 1) + w[-1]

        return res
```

```java
public class Solution {
    public List<String> wordsAbbreviation(List<String> words) {
        int n = words.size();
        Map<String, List<Integer>> groups = new HashMap<>();
        for (int i = 0; i < n; i++) {
            String w = words.get(i);
            String key = w.length() + "#" + w.charAt(0) + w.charAt(w.length() - 1);
            groups.computeIfAbsent(key, k -> new ArrayList<>()).add(i);
        }

        String[] res = new String[n];
        for (List<Integer> group : groups.values()) {
            group.sort((a, b) -> words.get(a).compareTo(words.get(b)));
            int m = group.size();
            for (int p = 0; p < m; p++) {
                int idx = group.get(p);
                String w = words.get(idx);
                int common = 0;
                if (p > 0) {
                    common = Math.max(common, lcp(w, words.get(group.get(p - 1))));
                }
                if (p + 1 < m) {
                    common = Math.max(common, lcp(w, words.get(group.get(p + 1))));
                }
                int prefix = Math.max(1, common + 1);
                if (prefix >= w.length() - 2) {
                    res[idx] = w;
                } else {
                    res[idx] = w.substring(0, prefix) + (w.length() - prefix - 1) + w.charAt(w.length() - 1);
                }
            }
        }
        return Arrays.asList(res);
    }

    private int lcp(String a, String b) {
        int k = 0;
        while (k < a.length() && a.charAt(k) == b.charAt(k)) {
            k++;
        }
        return k;
    }
}
```

```cpp
class Solution {
    int lcp(const string& a, const string& b) {
        int k = 0;
        while (k < (int)a.size() && a[k] == b[k]) {
            k++;
        }
        return k;
    }

public:
    vector<string> wordsAbbreviation(vector<string>& words) {
        int n = words.size();
        unordered_map<int, vector<int>> groups;
        for (int i = 0; i < n; i++) {
            const string& w = words[i];
            int key = ((int)w.size() << 10) | ((w.front() - 'a') << 5) | (w.back() - 'a');
            groups[key].push_back(i);
        }

        vector<string> res(n);
        for (auto& [key, group] : groups) {
            sort(group.begin(), group.end(), [&](int a, int b) {
                return words[a] < words[b];
            });
            int m = group.size();
            for (int p = 0; p < m; p++) {
                int idx = group[p];
                const string& w = words[idx];
                int common = 0;
                if (p > 0) {
                    common = max(common, lcp(w, words[group[p - 1]]));
                }
                if (p + 1 < m) {
                    common = max(common, lcp(w, words[group[p + 1]]));
                }
                int prefix = max(1, common + 1);
                if (prefix >= (int)w.size() - 2) {
                    res[idx] = w;
                } else {
                    res[idx] = w.substr(0, prefix) + to_string(w.size() - prefix - 1) + w.back();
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
     * @param {string[]} words
     * @return {string[]}
     */
    wordsAbbreviation(words) {
        const n = words.length;
        const groups = new Map();

        for (let i = 0; i < n; i++) {
            const w = words[i];
            const key = `${w.length}#${w[0]}${w[w.length - 1]}`;
            if (!groups.has(key)) {
                groups.set(key, []);
            }
            groups.get(key).push(i);
        }

        const lcp = (a, b) => {
            let k = 0;
            while (k < a.length && a[k] === b[k]) {
                k++;
            }
            return k;
        };

        const res = new Array(n);
        for (const group of groups.values()) {
            group.sort((a, b) =>
                words[a] < words[b] ? -1 : words[a] > words[b] ? 1 : 0,
            );
            const m = group.length;
            for (let p = 0; p < m; p++) {
                const idx = group[p];
                const w = words[idx];
                let common = 0;
                if (p > 0) {
                    common = Math.max(common, lcp(w, words[group[p - 1]]));
                }
                if (p + 1 < m) {
                    common = Math.max(common, lcp(w, words[group[p + 1]]));
                }
                const prefix = Math.max(1, common + 1);
                if (prefix >= w.length - 2) {
                    res[idx] = w;
                } else {
                    res[idx] =
                        w.slice(0, prefix) +
                        (w.length - prefix - 1) +
                        w[w.length - 1];
                }
            }
        }
        return res;
    }
}
```

```csharp
public class Solution {
    public IList<string> WordsAbbreviation(IList<string> words) {
        int n = words.Count;
        var groups = new Dictionary<int, List<int>>();
        for (int i = 0; i < n; i++) {
            string w = words[i];
            int key = (w.Length << 10) | ((w[0] - 'a') << 5) | (w[w.Length - 1] - 'a');
            if (!groups.ContainsKey(key)) {
                groups[key] = new List<int>();
            }
            groups[key].Add(i);
        }

        string[] res = new string[n];
        foreach (var group in groups.Values) {
            group.Sort((a, b) => string.CompareOrdinal(words[a], words[b]));
            int m = group.Count;
            for (int p = 0; p < m; p++) {
                int idx = group[p];
                string w = words[idx];
                int common = 0;
                if (p > 0) {
                    common = Math.Max(common, Lcp(w, words[group[p - 1]]));
                }
                if (p + 1 < m) {
                    common = Math.Max(common, Lcp(w, words[group[p + 1]]));
                }
                int prefix = Math.Max(1, common + 1);
                if (prefix >= w.Length - 2) {
                    res[idx] = w;
                } else {
                    res[idx] = w.Substring(0, prefix) + (w.Length - prefix - 1) + w[w.Length - 1];
                }
            }
        }
        return res;
    }

    private int Lcp(string a, string b) {
        int k = 0;
        while (k < a.Length && a[k] == b[k]) {
            k++;
        }
        return k;
    }
}
```

```go
func wordsAbbreviation(words []string) []string {
    type groupKey struct {
        length int
        first  byte
        last   byte
    }

    n := len(words)
    groups := make(map[groupKey][]int)
    for i, w := range words {
        k := groupKey{len(w), w[0], w[len(w)-1]}
        groups[k] = append(groups[k], i)
    }

    lcp := func(a, b string) int {
        k := 0
        for k < len(a) && a[k] == b[k] {
            k++
        }
        return k
    }

    res := make([]string, n)
    var sortGroup func(g, buf []int, lo, hi int)
    sortGroup = func(g, buf []int, lo, hi int) {
        if hi-lo <= 1 {
            return
        }
        mid := lo + (hi-lo)/2
        sortGroup(g, buf, lo, mid)
        sortGroup(g, buf, mid, hi)
        i, j, k := lo, mid, lo
        for i < mid && j < hi {
            if words[g[i]] <= words[g[j]] {
                buf[k] = g[i]
                i++
            } else {
                buf[k] = g[j]
                j++
            }
            k++
        }
        for i < mid {
            buf[k] = g[i]
            i++
            k++
        }
        for j < hi {
            buf[k] = g[j]
            j++
            k++
        }
        copy(g[lo:hi], buf[lo:hi])
    }

    for _, group := range groups {
        buf := make([]int, len(group))
        sortGroup(group, buf, 0, len(group))
        m := len(group)
        for p, idx := range group {
            w := words[idx]
            common := 0
            if p > 0 {
                if c := lcp(w, words[group[p-1]]); c > common {
                    common = c
                }
            }
            if p+1 < m {
                if c := lcp(w, words[group[p+1]]); c > common {
                    common = c
                }
            }
            prefix := common + 1
            if prefix < 1 {
                prefix = 1
            }
            if prefix >= len(w)-2 {
                res[idx] = w
            } else {
                res[idx] = w[:prefix] + strconv.Itoa(len(w)-prefix-1) + w[len(w)-1:]
            }
        }
    }
    return res
}
```

```kotlin
class Solution {
    fun wordsAbbreviation(words: List<String>): List<String> {
        val n = words.size
        val groups = HashMap<Int, MutableList<Int>>()
        for (i in 0 until n) {
            val w = words[i]
            val key = (w.length shl 10) or ((w[0] - 'a') shl 5) or (w[w.length - 1] - 'a')
            groups.getOrPut(key) { ArrayList() }.add(i)
        }

        val res = arrayOfNulls<String>(n)
        for (group in groups.values) {
            group.sortWith(compareBy { words[it] })
            val m = group.size
            for (p in 0 until m) {
                val idx = group[p]
                val w = words[idx]
                var common = 0
                if (p > 0) {
                    common = maxOf(common, lcp(w, words[group[p - 1]]))
                }
                if (p + 1 < m) {
                    common = maxOf(common, lcp(w, words[group[p + 1]]))
                }
                val prefix = maxOf(1, common + 1)
                res[idx] = if (prefix >= w.length - 2) {
                    w
                } else {
                    w.substring(0, prefix) + (w.length - prefix - 1) + w[w.length - 1]
                }
            }
        }
        return res.map { it!! }
    }

    private fun lcp(a: String, b: String): Int {
        var k = 0
        while (k < a.length && a[k] == b[k]) {
            k++
        }
        return k
    }
}
```

```swift
class Solution {
    func wordsAbbreviation(_ words: [String]) -> [String] {
        let n = words.count
        let bytes = words.map { Array($0.utf8) }
        var groups = [Int: [Int]]()

        for i in 0..<n {
            let b = bytes[i]
            let key = (b.count << 10) | (Int(b[0] - 97) << 5) | Int(b[b.count - 1] - 97)
            groups[key, default: []].append(i)
        }

        func lcp(_ a: [UInt8], _ b: [UInt8]) -> Int {
            var k = 0
            while k < a.count && a[k] == b[k] {
                k += 1
            }
            return k
        }

        var res = [String](repeating: "", count: n)
        for var group in groups.values {
            group.sort { bytes[$0].lexicographicallyPrecedes(bytes[$1]) }
            let m = group.count
            for p in 0..<m {
                let idx = group[p]
                let w = bytes[idx]
                var common = 0
                if p > 0 {
                    common = max(common, lcp(w, bytes[group[p - 1]]))
                }
                if p + 1 < m {
                    common = max(common, lcp(w, bytes[group[p + 1]]))
                }
                let prefix = max(1, common + 1)
                if prefix >= w.count - 2 {
                    res[idx] = words[idx]
                } else {
                    let s = words[idx]
                    let endIdx = s.index(s.startIndex, offsetBy: prefix)
                    res[idx] = String(s[..<endIdx]) + String(w.count - prefix - 1) + String(s.last!)
                }
            }
        }
        return res
    }
}
```

```rust
use std::collections::HashMap;

impl Solution {
    pub fn words_abbreviation(words: Vec<String>) -> Vec<String> {
        let n = words.len();
        let mut groups: HashMap<(usize, u8, u8), Vec<usize>> = HashMap::new();
        for (i, w) in words.iter().enumerate() {
            let b = w.as_bytes();
            groups.entry((b.len(), b[0], b[b.len() - 1])).or_default().push(i);
        }

        let mut res = vec![String::new(); n];
        for mut group in groups.into_values() {
            group.sort_unstable_by(|&a, &b| words[a].cmp(&words[b]));
            let m = group.len();
            for p in 0..m {
                let idx = group[p];
                let w = words[idx].as_bytes();
                let mut common = 0;
                if p > 0 {
                    let prev = words[group[p - 1]].as_bytes();
                    common = common.max(w.iter().zip(prev.iter()).take_while(|(x, y)| x == y).count());
                }
                if p + 1 < m {
                    let next = words[group[p + 1]].as_bytes();
                    common = common.max(w.iter().zip(next.iter()).take_while(|(x, y)| x == y).count());
                }
                let prefix = (common + 1).max(1);
                if prefix >= w.len() - 2 {
                    res[idx] = words[idx].clone();
                } else {
                    res[idx] = format!(
                        "{}{}{}",
                        &words[idx][..prefix],
                        w.len() - prefix - 1,
                        &words[idx][w.len() - 1..]
                    );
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
     * @param {string[]} words
     * @return {string[]}
     */
    wordsAbbreviation(words: string[]): string[] {
        const n = words.length;
        const groups = new Map<string, number[]>();

        for (let i = 0; i < n; i++) {
            const w = words[i];
            const key = `${w.length}#${w[0]}${w[w.length - 1]}`;
            if (!groups.has(key)) {
                groups.set(key, []);
            }
            groups.get(key)!.push(i);
        }

        const lcp = (a: string, b: string): number => {
            let k = 0;
            while (k < a.length && a[k] === b[k]) {
                k++;
            }
            return k;
        };

        const res: string[] = new Array(n);
        for (const group of groups.values()) {
            group.sort((a, b) =>
                words[a] < words[b] ? -1 : words[a] > words[b] ? 1 : 0,
            );
            const m = group.length;
            for (let p = 0; p < m; p++) {
                const idx = group[p];
                const w = words[idx];
                let common = 0;
                if (p > 0) {
                    common = Math.max(common, lcp(w, words[group[p - 1]]));
                }
                if (p + 1 < m) {
                    common = Math.max(common, lcp(w, words[group[p + 1]]));
                }
                const prefix = Math.max(1, common + 1);
                if (prefix >= w.length - 2) {
                    res[idx] = w;
                } else {
                    res[idx] =
                        w.slice(0, prefix) +
                        (w.length - prefix - 1) +
                        w[w.length - 1];
                }
            }
        }
        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(C \log n)$
- Space complexity: $O(n)$ extra space

> Where $C$ is the total number of characters across all strings in `words` and $n$ is the number of words. Sorting words within each group takes at most $O(C \log n)$ time, while LCP checks touch each character at most twice.

---

## 3. Grouping + Trie

### Intuition

We can eliminate the sorting factor and achieve strict linear time in the total number of characters by building a **trie** for each `(length, firstChar, lastChar)` group. As we insert all words of a group into its trie, we increment a `count` on every visited node.

Once the group's trie is built, a prefix uniquely identifies a word within that group if and only if its corresponding node has `count == 1`. Walking each word down the trie until `cur.count == 1` immediately reveals the shortest unambiguous prefix length in $O(|w|)$ time.

### Algorithm

1. Group word indices by `(len(w), w[0], w[-1])`.
2. Initialize an answer array `res` of size `words.length`.
3. For each group:
   - If the group contains only one word, its required prefix length is `1`.
   - Otherwise, build a trie from all words in the group, incrementing `node.count` at each character step.
   - For each word index `idx` in the group, traverse the trie from the root along `words[idx]`, incrementing `prefix` until reaching a node with `count == 1`.
   - Set `res[idx]` to `w` if `prefix >= len(w) - 2`, else `w[:prefix] + str(len(w) - prefix - 1) + w[-1]`.
4. Return `res`.

::tabs-start

```python
class TrieNode:
    def __init__(self):
        self.children = {}
        self.count = 0


class Solution:
    def wordsAbbreviation(self, words: List[str]) -> List[str]:
        groups = {}
        for i, w in enumerate(words):
            groups.setdefault((len(w), w[0], w[-1]), []).append(i)

        res = [""] * len(words)

        for group in groups.values():
            if len(group) == 1:
                idx = group[0]
                w = words[idx]
                res[idx] = w if len(w) <= 3 else w[0] + str(len(w) - 2) + w[-1]
                continue

            root = TrieNode()
            for idx in group:
                cur = root
                for ch in words[idx]:
                    if ch not in cur.children:
                        cur.children[ch] = TrieNode()
                    cur = cur.children[ch]
                    cur.count += 1

            for idx in group:
                w = words[idx]
                cur = root
                prefix = 0
                for ch in w:
                    cur = cur.children[ch]
                    prefix += 1
                    if cur.count == 1:
                        break
                if prefix >= len(w) - 2:
                    res[idx] = w
                else:
                    res[idx] = w[:prefix] + str(len(w) - prefix - 1) + w[-1]

        return res
```

```java
class TrieNode {
    TrieNode[] children = new TrieNode[26];
    int count = 0;
}

public class Solution {
    public List<String> wordsAbbreviation(List<String> words) {
        int n = words.size();
        Map<String, List<Integer>> groups = new HashMap<>();
        for (int i = 0; i < n; i++) {
            String w = words.get(i);
            String key = w.length() + "#" + w.charAt(0) + w.charAt(w.length() - 1);
            groups.computeIfAbsent(key, k -> new ArrayList<>()).add(i);
        }

        String[] res = new String[n];
        for (List<Integer> group : groups.values()) {
            if (group.size() == 1) {
                int idx = group.get(0);
                String w = words.get(idx);
                res[idx] = w.length() <= 3 ? w : w.charAt(0) + String.valueOf(w.length() - 2) + w.charAt(w.length() - 1);
                continue;
            }

            TrieNode root = new TrieNode();
            for (int idx : group) {
                TrieNode cur = root;
                String w = words.get(idx);
                for (int i = 0; i < w.length(); i++) {
                    int c = w.charAt(i) - 'a';
                    if (cur.children[c] == null) {
                        cur.children[c] = new TrieNode();
                    }
                    cur = cur.children[c];
                    cur.count++;
                }
            }

            for (int idx : group) {
                String w = words.get(idx);
                TrieNode cur = root;
                int prefix = 0;
                for (int i = 0; i < w.length(); i++) {
                    cur = cur.children[w.charAt(i) - 'a'];
                    prefix++;
                    if (cur.count == 1) {
                        break;
                    }
                }
                if (prefix >= w.length() - 2) {
                    res[idx] = w;
                } else {
                    res[idx] = w.substring(0, prefix) + (w.length() - prefix - 1) + w.charAt(w.length() - 1);
                }
            }
        }
        return Arrays.asList(res);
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
    vector<string> wordsAbbreviation(vector<string>& words) {
        int n = words.size();
        unordered_map<int, vector<int>> groups;
        for (int i = 0; i < n; i++) {
            const string& w = words[i];
            int key = ((int)w.size() << 10) | ((w.front() - 'a') << 5) | (w.back() - 'a');
            groups[key].push_back(i);
        }

        vector<string> res(n);
        for (auto& [key, group] : groups) {
            if (group.size() == 1) {
                int idx = group[0];
                const string& w = words[idx];
                res[idx] = w.size() <= 3 ? w : w.substr(0, 1) + to_string(w.size() - 2) + w.back();
                continue;
            }

            vector<TrieNode> nodes(1);
            for (int idx : group) {
                int cur = 0;
                for (char ch : words[idx]) {
                    int c = ch - 'a';
                    if (nodes[cur].children[c] == 0) {
                        nodes[cur].children[c] = nodes.size();
                        nodes.emplace_back();
                    }
                    cur = nodes[cur].children[c];
                    nodes[cur].count++;
                }
            }

            for (int idx : group) {
                const string& w = words[idx];
                int cur = 0;
                int prefix = 0;
                for (char ch : w) {
                    cur = nodes[cur].children[ch - 'a'];
                    prefix++;
                    if (nodes[cur].count == 1) {
                        break;
                    }
                }
                if (prefix >= (int)w.size() - 2) {
                    res[idx] = w;
                } else {
                    res[idx] = w.substr(0, prefix) + to_string(w.size() - prefix - 1) + w.back();
                }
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
        this.count = 0;
    }
}

class Solution {
    /**
     * @param {string[]} words
     * @return {string[]}
     */
    wordsAbbreviation(words) {
        const n = words.length;
        const groups = new Map();
        for (let i = 0; i < n; i++) {
            const w = words[i];
            const key = `${w.length}#${w[0]}${w[w.length - 1]}`;
            if (!groups.has(key)) {
                groups.set(key, []);
            }
            groups.get(key).push(i);
        }

        const res = new Array(n);
        for (const group of groups.values()) {
            if (group.length === 1) {
                const idx = group[0];
                const w = words[idx];
                res[idx] =
                    w.length <= 3 ? w : w[0] + (w.length - 2) + w[w.length - 1];
                continue;
            }

            const root = new TrieNode();
            for (const idx of group) {
                let cur = root;
                const w = words[idx];
                for (let i = 0; i < w.length; i++) {
                    const c = w.charCodeAt(i) - 97;
                    if (cur.children[c] === null) {
                        cur.children[c] = new TrieNode();
                    }
                    cur = cur.children[c];
                    cur.count++;
                }
            }

            for (const idx of group) {
                const w = words[idx];
                let cur = root;
                let prefix = 0;
                for (let i = 0; i < w.length; i++) {
                    cur = cur.children[w.charCodeAt(i) - 97];
                    prefix++;
                    if (cur.count === 1) {
                        break;
                    }
                }
                if (prefix >= w.length - 2) {
                    res[idx] = w;
                } else {
                    res[idx] =
                        w.slice(0, prefix) +
                        (w.length - prefix - 1) +
                        w[w.length - 1];
                }
            }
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
    public IList<string> WordsAbbreviation(IList<string> words) {
        int n = words.Count;
        var groups = new Dictionary<int, List<int>>();
        for (int i = 0; i < n; i++) {
            string w = words[i];
            int key = (w.Length << 10) | ((w[0] - 'a') << 5) | (w[w.Length - 1] - 'a');
            if (!groups.ContainsKey(key)) {
                groups[key] = new List<int>();
            }
            groups[key].Add(i);
        }

        string[] res = new string[n];
        foreach (var group in groups.Values) {
            if (group.Count == 1) {
                int idx = group[0];
                string w = words[idx];
                res[idx] = w.Length <= 3 ? w : w[0].ToString() + (w.Length - 2) + w[w.Length - 1];
                continue;
            }

            TrieNode root = new TrieNode();
            foreach (int idx in group) {
                TrieNode cur = root;
                foreach (char ch in words[idx]) {
                    int c = ch - 'a';
                    if (cur.children[c] == null) {
                        cur.children[c] = new TrieNode();
                    }
                    cur = cur.children[c];
                    cur.count++;
                }
            }

            foreach (int idx in group) {
                string w = words[idx];
                TrieNode cur = root;
                int prefix = 0;
                foreach (char ch in w) {
                    cur = cur.children[ch - 'a'];
                    prefix++;
                    if (cur.count == 1) {
                        break;
                    }
                }
                if (prefix >= w.Length - 2) {
                    res[idx] = w;
                } else {
                    res[idx] = w.Substring(0, prefix) + (w.Length - prefix - 1) + w[w.Length - 1];
                }
            }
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

func wordsAbbreviation(words []string) []string {
    type groupKey struct {
        length int
        first  byte
        last   byte
    }

    n := len(words)
    groups := make(map[groupKey][]int)
    for i, w := range words {
        k := groupKey{len(w), w[0], w[len(w)-1]}
        groups[k] = append(groups[k], i)
    }

    res := make([]string, n)
    for _, group := range groups {
        if len(group) == 1 {
            idx := group[0]
            w := words[idx]
            if len(w) <= 3 {
                res[idx] = w
            } else {
                res[idx] = w[:1] + strconv.Itoa(len(w)-2) + w[len(w)-1:]
            }
            continue
        }

        root := &TrieNode{}
        for _, idx := range group {
            cur := root
            w := words[idx]
            for i := 0; i < len(w); i++ {
                c := w[i] - 'a'
                if cur.children[c] == nil {
                    cur.children[c] = &TrieNode{}
                }
                cur = cur.children[c]
                cur.count++
            }
        }

        for _, idx := range group {
            w := words[idx]
            cur := root
            prefix := 0
            for i := 0; i < len(w); i++ {
                cur = cur.children[w[i]-'a']
                prefix++
                if cur.count == 1 {
                    break
                }
            }
            if prefix >= len(w)-2 {
                res[idx] = w
            } else {
                res[idx] = w[:prefix] + strconv.Itoa(len(w)-prefix-1) + w[len(w)-1:]
            }
        }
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
    fun wordsAbbreviation(words: List<String>): List<String> {
        val n = words.size
        val groups = HashMap<Int, MutableList<Int>>()
        for (i in 0 until n) {
            val w = words[i]
            val key = (w.length shl 10) or ((w[0] - 'a') shl 5) or (w[w.length - 1] - 'a')
            groups.getOrPut(key) { ArrayList() }.add(i)
        }

        val res = arrayOfNulls<String>(n)
        for (group in groups.values) {
            if (group.size == 1) {
                val idx = group[0]
                val w = words[idx]
                res[idx] = if (w.length <= 3) w else "${w[0]}${w.length - 2}${w[w.length - 1]}"
                continue
            }

            val root = TrieNode()
            for (idx in group) {
                var cur = root
                for (ch in words[idx]) {
                    val c = ch - 'a'
                    if (cur.children[c] == null) {
                        cur.children[c] = TrieNode()
                    }
                    cur = cur.children[c]!!
                    cur.count++
                }
            }

            for (idx in group) {
                val w = words[idx]
                var cur = root
                var prefix = 0
                for (ch in w) {
                    cur = cur.children[ch - 'a']!!
                    prefix++
                    if (cur.count == 1) {
                        break
                    }
                }
                res[idx] = if (prefix >= w.length - 2) {
                    w
                } else {
                    w.substring(0, prefix) + (w.length - prefix - 1) + w[w.length - 1]
                }
            }
        }
        return res.map { it!! }
    }
}
```

```swift
class Solution {
    func wordsAbbreviation(_ words: [String]) -> [String] {
        let n = words.count
        let bytes = words.map { Array($0.utf8) }
        var groups = [Int: [Int]]()

        for i in 0..<n {
            let b = bytes[i]
            let key = (b.count << 10) | (Int(b[0] - 97) << 5) | Int(b[b.count - 1] - 97)
            groups[key, default: []].append(i)
        }

        var res = [String](repeating: "", count: n)
        for group in groups.values {
            if group.count == 1 {
                let idx = group[0]
                let s = words[idx]
                if bytes[idx].count <= 3 {
                    res[idx] = s
                } else {
                    res[idx] = String(s.first!) + String(bytes[idx].count - 2) + String(s.last!)
                }
                continue
            }

            var children = [[Int]](repeating: [Int](repeating: 0, count: 26), count: 1)
            var counts = [0]

            for idx in group {
                var cur = 0
                for b in bytes[idx] {
                    let c = Int(b) - 97
                    if children[cur][c] == 0 {
                        children[cur][c] = counts.count
                        children.append([Int](repeating: 0, count: 26))
                        counts.append(0)
                    }
                    cur = children[cur][c]
                    counts[cur] += 1
                }
            }

            for idx in group {
                let w = bytes[idx]
                var cur = 0
                var prefix = 0
                for b in w {
                    cur = children[cur][Int(b) - 97]
                    prefix += 1
                    if counts[cur] == 1 {
                        break
                    }
                }
                if prefix >= w.count - 2 {
                    res[idx] = words[idx]
                } else {
                    let s = words[idx]
                    let endIdx = s.index(s.startIndex, offsetBy: prefix)
                    res[idx] = String(s[..<endIdx]) + String(w.count - prefix - 1) + String(s.last!)
                }
            }
        }
        return res
    }
}
```

```rust
use std::collections::HashMap;

impl Solution {
    pub fn words_abbreviation(words: Vec<String>) -> Vec<String> {
        let n = words.len();
        let mut groups: HashMap<(usize, u8, u8), Vec<usize>> = HashMap::new();
        for (i, w) in words.iter().enumerate() {
            let b = w.as_bytes();
            groups.entry((b.len(), b[0], b[b.len() - 1])).or_default().push(i);
        }

        let mut res = vec![String::new(); n];
        for group in groups.into_values() {
            if group.len() == 1 {
                let idx = group[0];
                let w = &words[idx];
                if w.len() <= 3 {
                    res[idx] = w.clone();
                } else {
                    res[idx] = format!("{}{}{}", &w[..1], w.len() - 2, &w[w.len() - 1..]);
                }
                continue;
            }

            let mut children = vec![[0usize; 26]];
            let mut counts = vec![0i32];

            for &idx in &group {
                let mut cur = 0;
                for &b in words[idx].as_bytes() {
                    let c = (b - b'a') as usize;
                    if children[cur][c] == 0 {
                        children[cur][c] = counts.len();
                        children.push([0usize; 26]);
                        counts.push(0);
                    }
                    cur = children[cur][c];
                    counts[cur] += 1;
                }
            }

            for &idx in &group {
                let w = &words[idx];
                let mut cur = 0;
                let mut prefix = 0;
                for &b in w.as_bytes() {
                    cur = children[cur][(b - b'a') as usize];
                    prefix += 1;
                    if counts[cur] == 1 {
                        break;
                    }
                }
                if prefix >= w.len() - 2 {
                    res[idx] = w.clone();
                } else {
                    res[idx] = format!("{}{}{}", &w[..prefix], w.len() - prefix - 1, &w[w.len() - 1..]);
                }
            }
        }
        res
    }
}
```

```typescript
class TrieNode {
    children: (TrieNode | null)[];
    count: number;

    constructor() {
        this.children = new Array(26).fill(null);
        this.count = 0;
    }
}

class Solution {
    /**
     * @param {string[]} words
     * @return {string[]}
     */
    wordsAbbreviation(words: string[]): string[] {
        const n = words.length;
        const groups = new Map<string, number[]>();
        for (let i = 0; i < n; i++) {
            const w = words[i];
            const key = `${w.length}#${w[0]}${w[w.length - 1]}`;
            if (!groups.has(key)) {
                groups.set(key, []);
            }
            groups.get(key)!.push(i);
        }

        const res: string[] = new Array(n);
        for (const group of groups.values()) {
            if (group.length === 1) {
                const idx = group[0];
                const w = words[idx];
                res[idx] =
                    w.length <= 3 ? w : w[0] + (w.length - 2) + w[w.length - 1];
                continue;
            }

            const root = new TrieNode();
            for (const idx of group) {
                let cur = root;
                const w = words[idx];
                for (let i = 0; i < w.length; i++) {
                    const c = w.charCodeAt(i) - 97;
                    if (cur.children[c] === null) {
                        cur.children[c] = new TrieNode();
                    }
                    cur = cur.children[c]!;
                    cur.count++;
                }
            }

            for (const idx of group) {
                const w = words[idx];
                let cur = root;
                let prefix = 0;
                for (let i = 0; i < w.length; i++) {
                    cur = cur.children[w.charCodeAt(i) - 97]!;
                    prefix++;
                    if (cur.count === 1) {
                        break;
                    }
                }
                if (prefix >= w.length - 2) {
                    res[idx] = w;
                } else {
                    res[idx] =
                        w.slice(0, prefix) +
                        (w.length - prefix - 1) +
                        w[w.length - 1];
                }
            }
        }
        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(C)$
- Space complexity: $O(C)$

> Where $C$ is the total number of characters across all strings in `words`. Every character is inserted into its group's trie once and queried at most once.

---

## Common Pitfalls

### Keeping Abbreviations That Are Not Strictly Shorter

An abbreviation is only valid if it is **strictly shorter** than the original word. Replacing a single middle letter with `"1"` keeps the same length (for example, `"god"` to `"g1d"` or `"intern1l"` for `"internal"`), so whenever `prefix >= len(w) - 2`, you must return the original word `w` unchanged.

### Grouping Words Without Checking Length and Last Character

Inserting all words into a single global trie causes unnecessary prefix expansion for words that would never collide in their abbreviations (for example, `"apple"` and `"apply"` differ in their last letter, and `"apple"` and `"apples"` differ in length). Always group by `(length, firstChar, lastChar)` before building each trie or sorting.

### Losing the Original Input Order

Sorting or grouping words rearranges them, while the output must match the original order of `words`. Track each word's original index alongside its group and write each abbreviation directly into `res[idx]`.
