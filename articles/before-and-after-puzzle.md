## Prerequisites

Before attempting this problem, you should be comfortable with:

- **String Splitting & Slicing** - Extracting the first and last words of each phrase and slicing off the overlapping prefix when merging.
- **Hash Maps** - Grouping phrase indices by their first word to avoid scanning non-matching pairs.
- **Hash Sets / Ordered Sets** - Deduplicating merged phrases that can be formed by multiple distinct index pairs.
- **Sorting** - Returning the distinct merged phrases in lexicographical order.

---

## 1. Brute Force

### Intuition

Two phrases `phrases[i]` and `phrases[j]` with `i != j` can be combined whenever the last word of `phrases[i]` equals the first word of `phrases[j]`. Pre-extracting the first and last word of every phrase lets us test all ordered pairs `(i, j)` directly. When they match, slicing off the leading `first[j]` characters from `phrases[j]` and appending the remainder to `phrases[i]` keeps the shared word once and naturally preserves the separating space (or appends nothing if `phrases[j]` is a single word).

### Algorithm

1. For each phrase `i` from `0` to `n - 1`, extract and store its first word `first[i]` and last word `last[i]`.
2. Initialize a set (or ordered set) `res` to store unique merged strings.
3. For every pair of indices `i` and `j` from `0` to `n - 1`:
   - If `i != j` and `last[i] == first[j]`, insert `phrases[i] + phrases[j][len(first[j]):]` into `res`.
4. Return the elements of `res` sorted in lexicographical order.

::tabs-start

```python
class Solution:
    def beforeAndAfterPuzzles(self, phrases: List[str]) -> List[str]:
        n = len(phrases)
        first = [p.split(" ")[0] for p in phrases]
        last = [p.split(" ")[-1] for p in phrases]

        res = set()
        for i in range(n):
            for j in range(n):
                if i != j and last[i] == first[j]:
                    res.add(phrases[i] + phrases[j][len(first[j]) :])
        return sorted(res)
```

```java
public class Solution {
    public String[] beforeAndAfterPuzzles(String[] phrases) {
        int n = phrases.length;
        String[] first = new String[n], last = new String[n];
        for (int i = 0; i < n; i++) {
            String[] words = phrases[i].split(" ");
            first[i] = words[0];
            last[i] = words[words.length - 1];
        }

        TreeSet<String> res = new TreeSet<>();
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < n; j++) {
                if (i != j && last[i].equals(first[j])) {
                    res.add(phrases[i] + phrases[j].substring(first[j].length()));
                }
            }
        }
        return res.toArray(new String[0]);
    }
}
```

```cpp
class Solution {
public:
    vector<string> beforeAndAfterPuzzles(vector<string>& phrases) {
        int n = phrases.size();
        vector<string> first(n), last(n);
        for (int i = 0; i < n; i++) {
            first[i] = phrases[i].substr(0, phrases[i].find(' '));
            last[i] = phrases[i].substr(phrases[i].rfind(' ') + 1);
        }

        set<string> res;
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < n; j++) {
                if (i != j && last[i] == first[j]) {
                    res.insert(phrases[i] + phrases[j].substr(first[j].size()));
                }
            }
        }
        return vector<string>(res.begin(), res.end());
    }
};
```

```javascript
class Solution {
    /**
     * @param {string[]} phrases
     * @return {string[]}
     */
    beforeAndAfterPuzzles(phrases) {
        const n = phrases.length;
        const first = phrases.map((p) => p.split(' ')[0]);
        const last = phrases.map((p) => p.split(' ').pop());

        const res = new Set();
        for (let i = 0; i < n; i++) {
            for (let j = 0; j < n; j++) {
                if (i !== j && last[i] === first[j]) {
                    res.add(phrases[i] + phrases[j].slice(first[j].length));
                }
            }
        }
        return [...res].sort();
    }
}
```

```csharp
public class Solution {
    public string[] BeforeAndAfterPuzzles(string[] phrases) {
        int n = phrases.Length;
        string[] first = new string[n], last = new string[n];
        for (int i = 0; i < n; i++) {
            string[] words = phrases[i].Split(' ');
            first[i] = words[0];
            last[i] = words[words.Length - 1];
        }

        var res = new SortedSet<string>(StringComparer.Ordinal);
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < n; j++) {
                if (i != j && last[i] == first[j]) {
                    res.Add(phrases[i] + phrases[j].Substring(first[j].Length));
                }
            }
        }
        return res.ToArray();
    }
}
```

```go
func beforeAndAfterPuzzles(phrases []string) []string {
    n := len(phrases)
    first := make([]string, n)
    last := make([]string, n)
    for i, p := range phrases {
        words := strings.Split(p, " ")
        first[i] = words[0]
        last[i] = words[len(words)-1]
    }

    seen := map[string]bool{}
    for i := 0; i < n; i++ {
        for j := 0; j < n; j++ {
            if i != j && last[i] == first[j] {
                seen[phrases[i]+phrases[j][len(first[j]):]] = true
            }
        }
    }

    res := make([]string, 0, len(seen))
    for s := range seen {
        res = append(res, s)
    }
    sort.Strings(res)
    return res
}
```

```kotlin
class Solution {
    fun beforeAndAfterPuzzles(phrases: Array<String>): Array<String> {
        val n = phrases.size
        val first = phrases.map { it.substringBefore(' ') }
        val last = phrases.map { it.substringAfterLast(' ') }

        val res = sortedSetOf<String>()
        for (i in 0 until n) {
            for (j in 0 until n) {
                if (i != j && last[i] == first[j]) {
                    res.add(phrases[i] + phrases[j].substring(first[j].length))
                }
            }
        }
        return res.toTypedArray()
    }
}
```

```swift
class Solution {
    func beforeAndAfterPuzzles(_ phrases: [String]) -> [String] {
        let n = phrases.count
        let words = phrases.map { $0.split(separator: " ").map(String.init) }
        let first = words.map { $0[0] }
        let last = words.map { $0[$0.count - 1] }

        var res = Set<String>()
        for i in 0..<n {
            for j in 0..<n {
                if i != j && last[i] == first[j] {
                    res.insert(phrases[i] + phrases[j].dropFirst(first[j].count))
                }
            }
        }
        return res.sorted()
    }
}
```

```rust
use std::collections::BTreeSet;

impl Solution {
    pub fn before_and_after_puzzles(phrases: Vec<String>) -> Vec<String> {
        let n = phrases.len();
        let first: Vec<&str> = phrases.iter().map(|p| p.split(' ').next().unwrap()).collect();
        let last: Vec<&str> = phrases.iter().map(|p| p.split(' ').last().unwrap()).collect();

        let mut res = BTreeSet::new();
        for i in 0..n {
            for j in 0..n {
                if i != j && last[i] == first[j] {
                    res.insert(format!("{}{}", phrases[i], &phrases[j][first[j].len()..]));
                }
            }
        }
        res.into_iter().collect()
    }
}
```

```typescript
class Solution {
    /**
     * @param {string[]} phrases
     * @return {string[]}
     */
    beforeAndAfterPuzzles(phrases: string[]): string[] {
        const n = phrases.length;
        const first = phrases.map((p) => p.split(' ')[0]);
        const last = phrases.map((p) => p.split(' ').pop() as string);

        const res = new Set<string>();
        for (let i = 0; i < n; i++) {
            for (let j = 0; j < n; j++) {
                if (i !== j && last[i] === first[j]) {
                    res.add(phrases[i] + phrases[j].slice(first[j].length));
                }
            }
        }
        return [...res].sort();
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n ^ 2 * L + k * L \log k)$
- Space complexity: $O(n * L + k * L)$

> Where $n$ is the number of phrases, $L$ is the maximum length of a phrase, and $k$ is the number of distinct results.

---

## 2. Hash Map

### Intuition

Checking every pair `(i, j)` compares many phrases whose boundary words do not match. By grouping phrase indices in a hash map `byFirst` keyed by their first word, we can look up only the phrases `j` whose `first[j]` matches `last[i]`. This skips non-matching pairs entirely while still guaranteeing we never pair an index with itself (`i != j`).

### Algorithm

1. Extract `first[i]` and `last[i]` for every phrase `i`, and populate a hash map `byFirst` mapping each first word to the list of phrase indices starting with that word.
2. Initialize a set (or ordered set) `res`.
3. For each index `i` from `0` to `n - 1`:
   - Iterate through every index `j` in `byFirst[last[i]]` (if present).
   - If `i != j`, insert `phrases[i] + phrases[j][len(first[j]):]` into `res`.
4. Return the elements of `res` sorted in lexicographical order.

::tabs-start

```python
class Solution:
    def beforeAndAfterPuzzles(self, phrases: List[str]) -> List[str]:
        n = len(phrases)
        first = [p.split(" ")[0] for p in phrases]
        last = [p.split(" ")[-1] for p in phrases]

        byFirst = {}
        for j in range(n):
            byFirst.setdefault(first[j], []).append(j)

        res = set()
        for i in range(n):
            for j in byFirst.get(last[i], []):
                if i != j:
                    res.add(phrases[i] + phrases[j][len(first[j]) :])
        return sorted(res)
```

```java
public class Solution {
    public String[] beforeAndAfterPuzzles(String[] phrases) {
        int n = phrases.length;
        String[] first = new String[n], last = new String[n];
        Map<String, List<Integer>> byFirst = new HashMap<>();
        for (int i = 0; i < n; i++) {
            String[] words = phrases[i].split(" ");
            first[i] = words[0];
            last[i] = words[words.length - 1];
            byFirst.computeIfAbsent(first[i], k -> new ArrayList<>()).add(i);
        }

        TreeSet<String> res = new TreeSet<>();
        for (int i = 0; i < n; i++) {
            for (int j : byFirst.getOrDefault(last[i], new ArrayList<>())) {
                if (i != j) {
                    res.add(phrases[i] + phrases[j].substring(first[j].length()));
                }
            }
        }
        return res.toArray(new String[0]);
    }
}
```

```cpp
class Solution {
public:
    vector<string> beforeAndAfterPuzzles(vector<string>& phrases) {
        int n = phrases.size();
        vector<string> first(n), last(n);
        unordered_map<string, vector<int>> byFirst;
        for (int i = 0; i < n; i++) {
            first[i] = phrases[i].substr(0, phrases[i].find(' '));
            last[i] = phrases[i].substr(phrases[i].rfind(' ') + 1);
            byFirst[first[i]].push_back(i);
        }

        set<string> res;
        for (int i = 0; i < n; i++) {
            auto it = byFirst.find(last[i]);
            if (it == byFirst.end()) {
                continue;
            }
            for (int j : it->second) {
                if (i != j) {
                    res.insert(phrases[i] + phrases[j].substr(first[j].size()));
                }
            }
        }
        return vector<string>(res.begin(), res.end());
    }
};
```

```javascript
class Solution {
    /**
     * @param {string[]} phrases
     * @return {string[]}
     */
    beforeAndAfterPuzzles(phrases) {
        const n = phrases.length;
        const first = phrases.map((p) => p.split(' ')[0]);
        const last = phrases.map((p) => p.split(' ').pop());

        const byFirst = new Map();
        for (let j = 0; j < n; j++) {
            if (!byFirst.has(first[j])) {
                byFirst.set(first[j], []);
            }
            byFirst.get(first[j]).push(j);
        }

        const res = new Set();
        for (let i = 0; i < n; i++) {
            for (const j of byFirst.get(last[i]) || []) {
                if (i !== j) {
                    res.add(phrases[i] + phrases[j].slice(first[j].length));
                }
            }
        }
        return [...res].sort();
    }
}
```

```csharp
public class Solution {
    public string[] BeforeAndAfterPuzzles(string[] phrases) {
        int n = phrases.Length;
        string[] first = new string[n], last = new string[n];
        var byFirst = new Dictionary<string, List<int>>();
        for (int i = 0; i < n; i++) {
            string[] words = phrases[i].Split(' ');
            first[i] = words[0];
            last[i] = words[words.Length - 1];
            if (!byFirst.ContainsKey(first[i])) {
                byFirst[first[i]] = new List<int>();
            }
            byFirst[first[i]].Add(i);
        }

        var res = new SortedSet<string>(StringComparer.Ordinal);
        for (int i = 0; i < n; i++) {
            if (!byFirst.TryGetValue(last[i], out var group)) {
                continue;
            }
            foreach (int j in group) {
                if (i != j) {
                    res.Add(phrases[i] + phrases[j].Substring(first[j].Length));
                }
            }
        }
        return res.ToArray();
    }
}
```

```go
func beforeAndAfterPuzzles(phrases []string) []string {
    n := len(phrases)
    first := make([]string, n)
    last := make([]string, n)
    byFirst := map[string][]int{}
    for i, p := range phrases {
        words := strings.Split(p, " ")
        first[i] = words[0]
        last[i] = words[len(words)-1]
        byFirst[first[i]] = append(byFirst[first[i]], i)
    }

    seen := map[string]bool{}
    for i := 0; i < n; i++ {
        for _, j := range byFirst[last[i]] {
            if i != j {
                seen[phrases[i]+phrases[j][len(first[j]):]] = true
            }
        }
    }

    res := make([]string, 0, len(seen))
    for s := range seen {
        res = append(res, s)
    }
    sort.Strings(res)
    return res
}
```

```kotlin
class Solution {
    fun beforeAndAfterPuzzles(phrases: Array<String>): Array<String> {
        val n = phrases.size
        val first = phrases.map { it.substringBefore(' ') }
        val last = phrases.map { it.substringAfterLast(' ') }

        val byFirst = HashMap<String, MutableList<Int>>()
        for (j in 0 until n) {
            byFirst.getOrPut(first[j]) { mutableListOf() }.add(j)
        }

        val res = sortedSetOf<String>()
        for (i in 0 until n) {
            for (j in byFirst[last[i]] ?: emptyList<Int>()) {
                if (i != j) {
                    res.add(phrases[i] + phrases[j].substring(first[j].length))
                }
            }
        }
        return res.toTypedArray()
    }
}
```

```swift
class Solution {
    func beforeAndAfterPuzzles(_ phrases: [String]) -> [String] {
        let n = phrases.count
        let words = phrases.map { $0.split(separator: " ").map(String.init) }
        let first = words.map { $0[0] }
        let last = words.map { $0[$0.count - 1] }

        var byFirst = [String: [Int]]()
        for j in 0..<n {
            byFirst[first[j], default: []].append(j)
        }

        var res = Set<String>()
        for i in 0..<n {
            for j in byFirst[last[i], default: []] {
                if i != j {
                    res.insert(phrases[i] + phrases[j].dropFirst(first[j].count))
                }
            }
        }
        return res.sorted()
    }
}
```

```rust
use std::collections::{BTreeSet, HashMap};

impl Solution {
    pub fn before_and_after_puzzles(phrases: Vec<String>) -> Vec<String> {
        let n = phrases.len();
        let first: Vec<&str> = phrases.iter().map(|p| p.split(' ').next().unwrap()).collect();
        let last: Vec<&str> = phrases.iter().map(|p| p.split(' ').last().unwrap()).collect();

        let mut by_first: HashMap<&str, Vec<usize>> = HashMap::new();
        for j in 0..n {
            by_first.entry(first[j]).or_insert_with(Vec::new).push(j);
        }

        let mut res = BTreeSet::new();
        for i in 0..n {
            if let Some(group) = by_first.get(last[i]) {
                for &j in group {
                    if i != j {
                        res.insert(format!("{}{}", phrases[i], &phrases[j][first[j].len()..]));
                    }
                }
            }
        }
        res.into_iter().collect()
    }
}
```

```typescript
class Solution {
    /**
     * @param {string[]} phrases
     * @return {string[]}
     */
    beforeAndAfterPuzzles(phrases: string[]): string[] {
        const n = phrases.length;
        const first = phrases.map((p) => p.split(' ')[0]);
        const last = phrases.map((p) => p.split(' ').pop() as string);

        const byFirst = new Map<string, number[]>();
        for (let j = 0; j < n; j++) {
            if (!byFirst.has(first[j])) {
                byFirst.set(first[j], []);
            }
            (byFirst.get(first[j]) as number[]).push(j);
        }

        const res = new Set<string>();
        for (let i = 0; i < n; i++) {
            for (const j of byFirst.get(last[i]) || []) {
                if (i !== j) {
                    res.add(phrases[i] + phrases[j].slice(first[j].length));
                }
            }
        }
        return [...res].sort();
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n * L + p * L + k * L \log k)$
- Space complexity: $O(n * L + k * L)$

> Where $n$ is the number of phrases, $L$ is the maximum length of a phrase, $p$ is the number of matching pairs, and $k$ is the number of distinct results.

---

## Common Pitfalls

### Pairing a Phrase with Itself

A single-word phrase such as `"solo"` or a phrase whose first and last words are identical satisfies `last[i] == first[i]`, yet the problem requires choosing two different indices. Always enforce `i != j` before merging.

### Adding a Trailing Space for Single-Word Second Phrases

When `phrases[j]` consists of only one word (for example, `phrases[i] = "blue sky"` and `phrases[j] = "sky"`), removing `first[j]` leaves an empty string. Manually concatenating `phrases[i] + " " + remainder` produces an unintended trailing space (`"blue sky "`). Instead, slice `phrases[j]` starting at index `len(first[j])` so the existing space is preserved when `phrases[j]` has multiple words and nothing extra is added when it has one word.

### Forgetting Deduplication or Lexicographical Sorting

Different index pairs can produce the same merged phrase (for instance, `["echo", "echo"]` generates `"echo"` from both `(0, 1)` and `(1, 0)`). Collect results in a set (or ordered set) and ensure the returned list is sorted lexicographically.
