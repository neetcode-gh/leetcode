## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Strings and Substrings** - Enumerating every substring of a string by its start and end positions
- **Hash Maps / Hash Sets** - Counting how many different strings contain each substring
- **Lexicographic Comparison** - Breaking ties between candidates of the same length

---

## 1. Brute Force

### Intuition

For each string, we can look at every one of its substrings and ask: does it appear in any other string of the array? A substring that appears in none of them is a valid candidate.

Among all valid candidates of `arr[i]`, we want the shortest, and among equally short ones the lexicographically smallest. So while scanning, we keep the best candidate so far and replace it whenever a new candidate is shorter, or has the same length and compares smaller. If no candidate is ever found, the answer stays `""`.

### Algorithm

1. For each index `i`, set `best = ""`.
2. For every start `a` and end `b` of a substring `sub = arr[i][a..b]`:
    - Check every other string `arr[j]` with `j != i`. If any of them contains `sub`, skip it.
    - Otherwise `sub` is a candidate. If `best` is empty, or `sub` is shorter than `best`, or it has the same length and is lexicographically smaller, set `best = sub`.
3. Append `best` to the answer and move on to the next index.
4. Return the answer.

::tabs-start

```python
class Solution:
    def shortestSubstrings(self, arr: List[str]) -> List[str]:
        res = []

        for i, w in enumerate(arr):
            best = ""
            for a in range(len(w)):
                for b in range(a + 1, len(w) + 1):
                    sub = w[a:b]
                    if any(sub in arr[j] for j in range(len(arr)) if j != i):
                        continue
                    if not best or len(sub) < len(best) or (
                        len(sub) == len(best) and sub < best
                    ):
                        best = sub
            res.append(best)

        return res
```

```java
public class Solution {
    public String[] shortestSubstrings(String[] arr) {
        int n = arr.length;
        String[] res = new String[n];

        for (int i = 0; i < n; i++) {
            String w = arr[i];
            String best = "";
            for (int a = 0; a < w.length(); a++) {
                for (int b = a + 1; b <= w.length(); b++) {
                    String sub = w.substring(a, b);
                    boolean found = false;
                    for (int j = 0; j < n && !found; j++) {
                        if (j != i && arr[j].contains(sub)) {
                            found = true;
                        }
                    }
                    if (found) {
                        continue;
                    }
                    if (best.isEmpty() || sub.length() < best.length()
                        || (sub.length() == best.length() && sub.compareTo(best) < 0)) {
                        best = sub;
                    }
                }
            }
            res[i] = best;
        }

        return res;
    }
}
```

```cpp
class Solution {
public:
    vector<string> shortestSubstrings(vector<string>& arr) {
        int n = arr.size();
        vector<string> res;

        for (int i = 0; i < n; i++) {
            const string& w = arr[i];
            string best = "";
            for (int a = 0; a < (int)w.size(); a++) {
                for (int len = 1; a + len <= (int)w.size(); len++) {
                    string sub = w.substr(a, len);
                    bool found = false;
                    for (int j = 0; j < n && !found; j++) {
                        if (j != i && arr[j].find(sub) != string::npos) {
                            found = true;
                        }
                    }
                    if (found) {
                        continue;
                    }
                    if (best.empty() || sub.size() < best.size() ||
                        (sub.size() == best.size() && sub < best)) {
                        best = sub;
                    }
                }
            }
            res.push_back(best);
        }

        return res;
    }
};
```

```javascript
class Solution {
    /**
     * @param {string[]} arr
     * @return {string[]}
     */
    shortestSubstrings(arr) {
        const n = arr.length;
        const res = [];

        for (let i = 0; i < n; i++) {
            const w = arr[i];
            let best = '';
            for (let a = 0; a < w.length; a++) {
                for (let b = a + 1; b <= w.length; b++) {
                    const sub = w.substring(a, b);
                    let found = false;
                    for (let j = 0; j < n && !found; j++) {
                        if (j !== i && arr[j].includes(sub)) {
                            found = true;
                        }
                    }
                    if (found) {
                        continue;
                    }
                    if (
                        best === '' ||
                        sub.length < best.length ||
                        (sub.length === best.length && sub < best)
                    ) {
                        best = sub;
                    }
                }
            }
            res.push(best);
        }

        return res;
    }
}
```

```csharp
public class Solution {
    public string[] ShortestSubstrings(string[] arr) {
        int n = arr.Length;
        string[] res = new string[n];

        for (int i = 0; i < n; i++) {
            string w = arr[i];
            string best = "";
            for (int a = 0; a < w.Length; a++) {
                for (int b = a + 1; b <= w.Length; b++) {
                    string sub = w.Substring(a, b - a);
                    bool found = false;
                    for (int j = 0; j < n && !found; j++) {
                        if (j != i && arr[j].Contains(sub)) {
                            found = true;
                        }
                    }
                    if (found) {
                        continue;
                    }
                    if (best.Length == 0 || sub.Length < best.Length
                        || (sub.Length == best.Length && string.CompareOrdinal(sub, best) < 0)) {
                        best = sub;
                    }
                }
            }
            res[i] = best;
        }

        return res;
    }
}
```

```go
func shortestSubstrings(arr []string) []string {
    n := len(arr)
    res := make([]string, n)

    for i, w := range arr {
        best := ""
        for a := 0; a < len(w); a++ {
            for b := a + 1; b <= len(w); b++ {
                sub := w[a:b]
                found := false
                for j := 0; j < n && !found; j++ {
                    if j != i && strings.Contains(arr[j], sub) {
                        found = true
                    }
                }
                if found {
                    continue
                }
                if best == "" || len(sub) < len(best) ||
                    (len(sub) == len(best) && sub < best) {
                    best = sub
                }
            }
        }
        res[i] = best
    }

    return res
}
```

```kotlin
class Solution {
    fun shortestSubstrings(arr: Array<String>): Array<String> {
        val n = arr.size
        val res = Array(n) { "" }

        for (i in 0 until n) {
            val w = arr[i]
            var best = ""
            for (a in w.indices) {
                for (b in a + 1..w.length) {
                    val sub = w.substring(a, b)
                    var found = false
                    for (j in 0 until n) {
                        if (j != i && arr[j].contains(sub)) {
                            found = true
                            break
                        }
                    }
                    if (found) {
                        continue
                    }
                    if (best.isEmpty() || sub.length < best.length ||
                        (sub.length == best.length && sub < best)) {
                        best = sub
                    }
                }
            }
            res[i] = best
        }

        return res
    }
}
```

```swift
class Solution {
    func shortestSubstrings(_ arr: [String]) -> [String] {
        let n = arr.count
        var res: [String] = []

        for i in 0..<n {
            let w = Array(arr[i])
            var best = ""
            for a in 0..<w.count {
                for b in (a + 1)...w.count {
                    let sub = String(w[a..<b])
                    var found = false
                    for j in 0..<n where j != i {
                        if arr[j].contains(sub) {
                            found = true
                            break
                        }
                    }
                    if found {
                        continue
                    }
                    if best.isEmpty || sub.count < best.count
                        || (sub.count == best.count && sub < best) {
                        best = sub
                    }
                }
            }
            res.append(best)
        }

        return res
    }
}
```

```rust
impl Solution {
    pub fn shortest_substrings(arr: Vec<String>) -> Vec<String> {
        let n = arr.len();
        let mut res = Vec::new();

        for i in 0..n {
            let w = &arr[i];
            let mut best = String::new();
            for a in 0..w.len() {
                for b in a + 1..=w.len() {
                    let sub = &w[a..b];
                    let found = (0..n).any(|j| j != i && arr[j].contains(sub));
                    if found {
                        continue;
                    }
                    if best.is_empty()
                        || sub.len() < best.len()
                        || (sub.len() == best.len() && sub < best.as_str())
                    {
                        best = sub.to_string();
                    }
                }
            }
            res.push(best);
        }

        res
    }
}
```

```typescript
class Solution {
    /**
     * @param {string[]} arr
     * @return {string[]}
     */
    shortestSubstrings(arr: string[]): string[] {
        const n = arr.length;
        const res: string[] = [];

        for (let i = 0; i < n; i++) {
            const w = arr[i];
            let best = '';
            for (let a = 0; a < w.length; a++) {
                for (let b = a + 1; b <= w.length; b++) {
                    const sub = w.substring(a, b);
                    let found = false;
                    for (let j = 0; j < n && !found; j++) {
                        if (j !== i && arr[j].includes(sub)) {
                            found = true;
                        }
                    }
                    if (found) {
                        continue;
                    }
                    if (
                        best === '' ||
                        sub.length < best.length ||
                        (sub.length === best.length && sub < best)
                    ) {
                        best = sub;
                    }
                }
            }
            res.push(best);
        }

        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n^2 \cdot m^4)$
- Space complexity: $O(m)$ extra, excluding the output

> Where $n$ is the length of `arr` and $m$ is the maximum length of a string in `arr`.

---

## 2. Hash Map of Substring Counts

### Intuition

The brute force repeats the same "does another string contain this?" search many times. Instead, we can answer that question for every substring at once.

First, for every string, collect its set of distinct substrings (a set, so a substring that repeats inside one string is counted once). Then add one to a global counter for each substring in the set. Afterward, `count[sub]` is the number of strings of `arr` that contain `sub`.

A substring of `arr[i]` is uncommon exactly when `count[sub] == 1`, because the only string containing it is `arr[i]` itself. We then scan the substrings of each string once more, keeping the shortest and, on ties, the lexicographically smallest one with count `1`.

### Algorithm

1. Create an empty map `count` from substring to number of strings containing it.
2. For each string, build the set of its distinct substrings, then add one to `count[sub]` for every substring in that set.
3. For each string `arr[i]`, set `best = ""`.
    - For every substring `sub` of `arr[i]`, if `count[sub] == 1` and `sub` is shorter than `best` (or `best` is empty, or equal length and smaller), set `best = sub`.
    - Append `best` to the answer.
4. Return the answer.

::tabs-start

```python
class Solution:
    def shortestSubstrings(self, arr: List[str]) -> List[str]:
        count = {}
        for w in arr:
            subs = set()
            for a in range(len(w)):
                for b in range(a + 1, len(w) + 1):
                    subs.add(w[a:b])
            for sub in subs:
                count[sub] = count.get(sub, 0) + 1

        res = []
        for w in arr:
            best = ""
            for a in range(len(w)):
                for b in range(a + 1, len(w) + 1):
                    sub = w[a:b]
                    if count[sub] == 1 and (
                        not best
                        or len(sub) < len(best)
                        or (len(sub) == len(best) and sub < best)
                    ):
                        best = sub
            res.append(best)

        return res
```

```java
public class Solution {
    public String[] shortestSubstrings(String[] arr) {
        Map<String, Integer> count = new HashMap<>();
        for (String w : arr) {
            Set<String> subs = new HashSet<>();
            for (int a = 0; a < w.length(); a++) {
                for (int b = a + 1; b <= w.length(); b++) {
                    subs.add(w.substring(a, b));
                }
            }
            for (String sub : subs) {
                count.merge(sub, 1, Integer::sum);
            }
        }

        String[] res = new String[arr.length];
        for (int i = 0; i < arr.length; i++) {
            String w = arr[i];
            String best = "";
            for (int a = 0; a < w.length(); a++) {
                for (int b = a + 1; b <= w.length(); b++) {
                    String sub = w.substring(a, b);
                    if (count.get(sub) == 1 && (best.isEmpty()
                        || sub.length() < best.length()
                        || (sub.length() == best.length() && sub.compareTo(best) < 0))) {
                        best = sub;
                    }
                }
            }
            res[i] = best;
        }

        return res;
    }
}
```

```cpp
class Solution {
public:
    vector<string> shortestSubstrings(vector<string>& arr) {
        unordered_map<string, int> count;
        for (const string& w : arr) {
            unordered_set<string> subs;
            for (int a = 0; a < (int)w.size(); a++) {
                for (int len = 1; a + len <= (int)w.size(); len++) {
                    subs.insert(w.substr(a, len));
                }
            }
            for (const string& sub : subs) {
                count[sub]++;
            }
        }

        vector<string> res;
        for (const string& w : arr) {
            string best = "";
            for (int a = 0; a < (int)w.size(); a++) {
                for (int len = 1; a + len <= (int)w.size(); len++) {
                    string sub = w.substr(a, len);
                    if (count[sub] == 1 && (best.empty() ||
                        sub.size() < best.size() ||
                        (sub.size() == best.size() && sub < best))) {
                        best = sub;
                    }
                }
            }
            res.push_back(best);
        }

        return res;
    }
};
```

```javascript
class Solution {
    /**
     * @param {string[]} arr
     * @return {string[]}
     */
    shortestSubstrings(arr) {
        const count = new Map();
        for (const w of arr) {
            const subs = new Set();
            for (let a = 0; a < w.length; a++) {
                for (let b = a + 1; b <= w.length; b++) {
                    subs.add(w.substring(a, b));
                }
            }
            for (const sub of subs) {
                count.set(sub, (count.get(sub) || 0) + 1);
            }
        }

        const res = [];
        for (const w of arr) {
            let best = '';
            for (let a = 0; a < w.length; a++) {
                for (let b = a + 1; b <= w.length; b++) {
                    const sub = w.substring(a, b);
                    if (
                        count.get(sub) === 1 &&
                        (best === '' ||
                            sub.length < best.length ||
                            (sub.length === best.length && sub < best))
                    ) {
                        best = sub;
                    }
                }
            }
            res.push(best);
        }

        return res;
    }
}
```

```csharp
public class Solution {
    public string[] ShortestSubstrings(string[] arr) {
        Dictionary<string, int> count = new Dictionary<string, int>();
        foreach (string w in arr) {
            HashSet<string> subs = new HashSet<string>();
            for (int a = 0; a < w.Length; a++) {
                for (int b = a + 1; b <= w.Length; b++) {
                    subs.Add(w.Substring(a, b - a));
                }
            }
            foreach (string sub in subs) {
                count[sub] = count.GetValueOrDefault(sub, 0) + 1;
            }
        }

        string[] res = new string[arr.Length];
        for (int i = 0; i < arr.Length; i++) {
            string w = arr[i];
            string best = "";
            for (int a = 0; a < w.Length; a++) {
                for (int b = a + 1; b <= w.Length; b++) {
                    string sub = w.Substring(a, b - a);
                    if (count[sub] == 1 && (best.Length == 0
                        || sub.Length < best.Length
                        || (sub.Length == best.Length && string.CompareOrdinal(sub, best) < 0))) {
                        best = sub;
                    }
                }
            }
            res[i] = best;
        }

        return res;
    }
}
```

```go
func shortestSubstrings(arr []string) []string {
    count := make(map[string]int)
    for _, w := range arr {
        subs := make(map[string]bool)
        for a := 0; a < len(w); a++ {
            for b := a + 1; b <= len(w); b++ {
                subs[w[a:b]] = true
            }
        }
        for sub := range subs {
            count[sub]++
        }
    }

    res := make([]string, len(arr))
    for i, w := range arr {
        best := ""
        for a := 0; a < len(w); a++ {
            for b := a + 1; b <= len(w); b++ {
                sub := w[a:b]
                if count[sub] == 1 && (best == "" || len(sub) < len(best) ||
                    (len(sub) == len(best) && sub < best)) {
                    best = sub
                }
            }
        }
        res[i] = best
    }

    return res
}
```

```kotlin
class Solution {
    fun shortestSubstrings(arr: Array<String>): Array<String> {
        val count = HashMap<String, Int>()
        for (w in arr) {
            val subs = HashSet<String>()
            for (a in w.indices) {
                for (b in a + 1..w.length) {
                    subs.add(w.substring(a, b))
                }
            }
            for (sub in subs) {
                count[sub] = (count[sub] ?: 0) + 1
            }
        }

        val res = Array(arr.size) { "" }
        for (i in arr.indices) {
            val w = arr[i]
            var best = ""
            for (a in w.indices) {
                for (b in a + 1..w.length) {
                    val sub = w.substring(a, b)
                    if (count[sub] == 1 && (best.isEmpty() ||
                        sub.length < best.length ||
                        (sub.length == best.length && sub < best))) {
                        best = sub
                    }
                }
            }
            res[i] = best
        }

        return res
    }
}
```

```swift
class Solution {
    func shortestSubstrings(_ arr: [String]) -> [String] {
        let letters = arr.map { Array($0) }
        var count: [String: Int] = [:]
        for w in letters {
            var subs = Set<String>()
            for a in 0..<w.count {
                for b in (a + 1)...w.count {
                    subs.insert(String(w[a..<b]))
                }
            }
            for sub in subs {
                count[sub, default: 0] += 1
            }
        }

        var res: [String] = []
        for w in letters {
            var best = ""
            for a in 0..<w.count {
                for b in (a + 1)...w.count {
                    let sub = String(w[a..<b])
                    if count[sub] == 1 && (best.isEmpty || sub.count < best.count
                        || (sub.count == best.count && sub < best)) {
                        best = sub
                    }
                }
            }
            res.append(best)
        }

        return res
    }
}
```

```rust
impl Solution {
    pub fn shortest_substrings(arr: Vec<String>) -> Vec<String> {
        let mut count: HashMap<&str, i32> = HashMap::new();
        for w in &arr {
            let mut subs: HashSet<&str> = HashSet::new();
            for a in 0..w.len() {
                for b in a + 1..=w.len() {
                    subs.insert(&w[a..b]);
                }
            }
            for sub in subs {
                *count.entry(sub).or_insert(0) += 1;
            }
        }

        let mut res = Vec::new();
        for w in &arr {
            let mut best = "";
            for a in 0..w.len() {
                for b in a + 1..=w.len() {
                    let sub = &w[a..b];
                    if count[sub] == 1
                        && (best.is_empty()
                            || sub.len() < best.len()
                            || (sub.len() == best.len() && sub < best))
                    {
                        best = sub;
                    }
                }
            }
            res.push(best.to_string());
        }

        res
    }
}
```

```typescript
class Solution {
    /**
     * @param {string[]} arr
     * @return {string[]}
     */
    shortestSubstrings(arr: string[]): string[] {
        const count = new Map<string, number>();
        for (const w of arr) {
            const subs = new Set<string>();
            for (let a = 0; a < w.length; a++) {
                for (let b = a + 1; b <= w.length; b++) {
                    subs.add(w.substring(a, b));
                }
            }
            for (const sub of subs) {
                count.set(sub, (count.get(sub) || 0) + 1);
            }
        }

        const res: string[] = [];
        for (const w of arr) {
            let best = '';
            for (let a = 0; a < w.length; a++) {
                for (let b = a + 1; b <= w.length; b++) {
                    const sub = w.substring(a, b);
                    if (
                        count.get(sub) === 1 &&
                        (best === '' ||
                            sub.length < best.length ||
                            (sub.length === best.length && sub < best))
                    ) {
                        best = sub;
                    }
                }
            }
            res.push(best);
        }

        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n \cdot m^3)$
- Space complexity: $O(n \cdot m^3)$

> Where $n$ is the length of `arr` and $m$ is the maximum length of a string in `arr`.

---

## Common Pitfalls

### Counting a Substring Twice Within One String

A substring that occurs several times in the same string, such as `"a"` in `"aba"`, must add only one to its count. Without a per-string set, the count can reach `2` from a single string, and a substring that is truly unique to that string gets rejected.

### Forgetting the Lexicographic Tie-Break

Several substrings can share the shortest length (for `"abcab"` in the third example, both `"bc"` and `"ca"` qualify). The leftmost candidate is not always the smallest: for `arr = ["cab","xyz"]`, every letter of `"cab"` is uncommon and a left-to-right scan meets `"c"` first, but the answer is `"a"`. Compare candidates of equal length and keep the smaller.

### Returning the Wrong Value When Nothing Qualifies

If every substring of `arr[i]` appears in another string, the answer for that index is the empty string `""`, not a missing entry or the whole string. Start `best` as `""` and treat the empty value as "no candidate yet".
