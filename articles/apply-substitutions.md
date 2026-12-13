## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Hash Maps** - Mapping each single-letter key to its replacement string and caching expanded values.
- **Recursion & Memoization (DFS)** - Expanding nested placeholders recursively while avoiding redundant work on shared dependencies.
- **Directed Acyclic Graphs (DAGs)** - Modeling placeholder references as an acyclic dependency graph.
- **Topological Sort (Kahn's Algorithm)** - Resolving keys in bottom-up dependency order using indegrees and a queue.

---

## 1. Simulation

### Intuition

Because replacement values can themselves contain placeholders, a single pass over `text` may leave newly introduced placeholders unexpanded. Since there are guaranteed to be no cyclic dependencies, repeatedly applying every `[key, value]` replacement across `text` resolves at least one level of nesting per iteration. Once `text` no longer contains any `'%'` character, all placeholders have been fully substituted.

### Algorithm

1. While `'%'` is present in `text`:
   - Iterate through every `[key, value]` pair in `replacements`.
   - Replace all occurrences of `"%" + key + "%"` in `text` with `value`.
2. Return `text`.

::tabs-start

```python
class Solution:
    def applySubstitutions(self, replacements: List[List[str]], text: str) -> str:
        while "%" in text:
            for key, value in replacements:
                text = text.replace("%" + key + "%", value)
        return text
```

```java
public class Solution {
    public String applySubstitutions(List<List<String>> replacements, String text) {
        while (text.contains("%")) {
            for (List<String> r : replacements) {
                text = text.replace("%" + r.get(0) + "%", r.get(1));
            }
        }
        return text;
    }
}
```

```cpp
class Solution {
public:
    string applySubstitutions(vector<vector<string>>& replacements, string text) {
        while (text.find('%') != string::npos) {
            for (auto& r : replacements) {
                string placeholder = "%" + r[0] + "%";
                size_t pos = text.find(placeholder);
                while (pos != string::npos) {
                    text.replace(pos, placeholder.size(), r[1]);
                    pos = text.find(placeholder, pos + r[1].size());
                }
            }
        }
        return text;
    }
};
```

```javascript
class Solution {
    /**
     * @param {string[][]} replacements
     * @param {string} text
     * @return {string}
     */
    applySubstitutions(replacements, text) {
        while (text.includes('%')) {
            for (const [key, value] of replacements) {
                text = text.split('%' + key + '%').join(value);
            }
        }
        return text;
    }
}
```

```csharp
public class Solution {
    public string ApplySubstitutions(IList<IList<string>> replacements, string text) {
        while (text.Contains('%')) {
            foreach (var r in replacements) {
                text = text.Replace("%" + r[0] + "%", r[1]);
            }
        }
        return text;
    }
}
```

```go
func applySubstitutions(replacements [][]string, text string) string {
    for strings.Contains(text, "%") {
        for _, r := range replacements {
            text = strings.ReplaceAll(text, "%"+r[0]+"%", r[1])
        }
    }
    return text
}
```

```kotlin
class Solution {
    fun applySubstitutions(replacements: List<List<String>>, text: String): String {
        var res = text
        while ('%' in res) {
            for (r in replacements) {
                res = res.replace("%" + r[0] + "%", r[1])
            }
        }
        return res
    }
}
```

```swift
class Solution {
    func applySubstitutions(_ replacements: [[String]], _ text: String) -> String {
        var res = text
        while res.contains("%") {
            for r in replacements {
                res = res.replacingOccurrences(of: "%" + r[0] + "%", with: r[1])
            }
        }
        return res
    }
}
```

```rust
impl Solution {
    pub fn apply_substitutions(replacements: Vec<Vec<String>>, text: String) -> String {
        let mut res = text;
        while res.contains('%') {
            for r in &replacements {
                res = res.replace(&format!("%{}%", r[0]), &r[1]);
            }
        }
        res
    }
}
```

```typescript
class Solution {
    /**
     * @param {string[][]} replacements
     * @param {string} text
     * @return {string}
     */
    applySubstitutions(replacements: string[][], text: string): string {
        while (text.includes('%')) {
            for (const [key, value] of replacements) {
                text = text.split('%' + key + '%').join(value);
            }
        }
        return text;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n ^ 2 * L)$
- Space complexity: $O(L)$

> Where $n$ is the number of replacements and $L$ is the length of the final string.

---

## 2. Brute Force (Recursion)

### Intuition

Each key is a single uppercase letter, so every placeholder has the exact 3-character format `%X%`. By storing `replacements` in a hash map, we can scan a string left to right and recursively expand `mp[s[i + 1]]` whenever we encounter `'%'`, skipping ahead by `3` characters. Without memoization, however, keys referenced multiple times get re-expanded from scratch each time they appear.

### Algorithm

1. Build a hash map `mp` mapping each single-character key to its replacement string.
2. Define a recursive helper `expand(s)` that initializes a mutable string buffer `res` and index `i = 0`:
   - If `s[i] == '%'`, append `expand(mp[s[i + 1]])` to `res` and increment `i` by `3`.
   - Otherwise, append `s[i]` to `res` and increment `i` by `1`.
3. Return `expand(text)`.

::tabs-start

```python
class Solution:
    def applySubstitutions(self, replacements: List[List[str]], text: str) -> str:
        mp = {key: value for key, value in replacements}

        def expand(s):
            res = []
            i = 0
            while i < len(s):
                if s[i] == "%":
                    res.append(expand(mp[s[i + 1]]))
                    i += 3
                else:
                    res.append(s[i])
                    i += 1
            return "".join(res)

        return expand(text)
```

```java
public class Solution {
    private Map<Character, String> mp = new HashMap<>();

    public String applySubstitutions(List<List<String>> replacements, String text) {
        for (List<String> r : replacements) {
            mp.put(r.get(0).charAt(0), r.get(1));
        }
        return expand(text);
    }

    private String expand(String s) {
        StringBuilder res = new StringBuilder();
        int i = 0;
        while (i < s.length()) {
            if (s.charAt(i) == '%') {
                res.append(expand(mp.get(s.charAt(i + 1))));
                i += 3;
            } else {
                res.append(s.charAt(i));
                i++;
            }
        }
        return res.toString();
    }
}
```

```cpp
class Solution {
    unordered_map<char, string> mp;

    string expand(const string& s) {
        string res;
        int i = 0;
        while (i < s.size()) {
            if (s[i] == '%') {
                res += expand(mp[s[i + 1]]);
                i += 3;
            } else {
                res += s[i];
                i++;
            }
        }
        return res;
    }

public:
    string applySubstitutions(vector<vector<string>>& replacements, string text) {
        for (auto& r : replacements) {
            mp[r[0][0]] = r[1];
        }
        return expand(text);
    }
};
```

```javascript
class Solution {
    /**
     * @param {string[][]} replacements
     * @param {string} text
     * @return {string}
     */
    applySubstitutions(replacements, text) {
        const mp = new Map(replacements);

        const expand = (s) => {
            let res = '';
            let i = 0;
            while (i < s.length) {
                if (s[i] === '%') {
                    res += expand(mp.get(s[i + 1]));
                    i += 3;
                } else {
                    res += s[i];
                    i++;
                }
            }
            return res;
        };

        return expand(text);
    }
}
```

```csharp
public class Solution {
    private Dictionary<char, string> mp = new Dictionary<char, string>();

    public string ApplySubstitutions(IList<IList<string>> replacements, string text) {
        foreach (var r in replacements) {
            mp[r[0][0]] = r[1];
        }
        return Expand(text);
    }

    private string Expand(string s) {
        var res = new StringBuilder();
        int i = 0;
        while (i < s.Length) {
            if (s[i] == '%') {
                res.Append(Expand(mp[s[i + 1]]));
                i += 3;
            } else {
                res.Append(s[i]);
                i++;
            }
        }
        return res.ToString();
    }
}
```

```go
func applySubstitutions(replacements [][]string, text string) string {
    mp := map[byte]string{}
    for _, r := range replacements {
        mp[r[0][0]] = r[1]
    }

    var expand func(s string) string
    expand = func(s string) string {
        var res strings.Builder
        i := 0
        for i < len(s) {
            if s[i] == '%' {
                res.WriteString(expand(mp[s[i+1]]))
                i += 3
            } else {
                res.WriteByte(s[i])
                i++
            }
        }
        return res.String()
    }

    return expand(text)
}
```

```kotlin
class Solution {
    private val mp = HashMap<Char, String>()

    fun applySubstitutions(replacements: List<List<String>>, text: String): String {
        for (r in replacements) {
            mp[r[0][0]] = r[1]
        }
        return expand(text)
    }

    private fun expand(s: String): String {
        val res = StringBuilder()
        var i = 0
        while (i < s.length) {
            if (s[i] == '%') {
                res.append(expand(mp[s[i + 1]]!!))
                i += 3
            } else {
                res.append(s[i])
                i++
            }
        }
        return res.toString()
    }
}
```

```swift
class Solution {
    private var mp = [Character: String]()

    func applySubstitutions(_ replacements: [[String]], _ text: String) -> String {
        for r in replacements {
            mp[r[0].first!] = r[1]
        }
        return expand(text)
    }

    private func expand(_ s: String) -> String {
        let chars = Array(s)
        var res = ""
        var i = 0
        while i < chars.count {
            if chars[i] == "%" {
                res += expand(mp[chars[i + 1]]!)
                i += 3
            } else {
                res.append(chars[i])
                i += 1
            }
        }
        return res
    }
}
```

```rust
use std::collections::HashMap;

impl Solution {
    pub fn apply_substitutions(replacements: Vec<Vec<String>>, text: String) -> String {
        let mut mp = HashMap::new();
        for r in &replacements {
            mp.insert(r[0].as_bytes()[0], r[1].clone());
        }
        Self::expand(&text, &mp)
    }

    fn expand(s: &str, mp: &HashMap<u8, String>) -> String {
        let bytes = s.as_bytes();
        let mut res = String::new();
        let mut i = 0;
        while i < bytes.len() {
            if bytes[i] == b'%' {
                res.push_str(&Self::expand(&mp[&bytes[i + 1]], mp));
                i += 3;
            } else {
                let start = i;
                while i < bytes.len() && bytes[i] != b'%' {
                    i += 1;
                }
                res.push_str(&s[start..i]);
            }
        }
        res
    }
}
```

```typescript
class Solution {
    /**
     * @param {string[][]} replacements
     * @param {string} text
     * @return {string}
     */
    applySubstitutions(replacements: string[][], text: string): string {
        const mp = new Map<string, string>();
        for (const [key, value] of replacements) {
            mp.set(key, value);
        }

        const expand = (s: string): string => {
            let res = '';
            let i = 0;
            while (i < s.length) {
                if (s[i] === '%') {
                    res += expand(mp.get(s[i + 1])!);
                    i += 3;
                } else {
                    res += s[i];
                    i++;
                }
            }
            return res;
        };

        return expand(text);
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n * L)$
- Space complexity: $O(n * L)$

> Where $n$ is the number of replacements and $L$ is the length of the final string.

---

## 3. Depth First Search

### Intuition

The replacement rules form a Directed Acyclic Graph (DAG) where a key depends on any placeholders inside its value. If multiple keys share a common dependency, plain recursion recomputes that dependency's expanded string repeatedly. Caching each key's fully expanded value in a `memo` hash map ensures every key is expanded at most once, reducing the work to linear in the final output length.

### Algorithm

1. Build a hash map `mp` mapping each key to its raw replacement string, and initialize an empty `memo` map.
2. Define `dfs(key)`:
   - If `key` is already in `memo`, return `memo[key]`.
   - Compute `memo[key] = expand(mp[key])` and return it.
3. Define `expand(s)` to scan `s` left to right:
   - When `s[i] == '%'`, append `dfs(s[i + 1])` and advance `i` by `3`.
   - Otherwise, append `s[i]` and advance `i` by `1`.
4. Return `expand(text)`.

::tabs-start

```python
class Solution:
    def applySubstitutions(self, replacements: List[List[str]], text: str) -> str:
        mp = {key: value for key, value in replacements}
        memo = {}

        def dfs(key):
            if key in memo:
                return memo[key]
            memo[key] = expand(mp[key])
            return memo[key]

        def expand(s):
            res = []
            i = 0
            while i < len(s):
                if s[i] == "%":
                    res.append(dfs(s[i + 1]))
                    i += 3
                else:
                    res.append(s[i])
                    i += 1
            return "".join(res)

        return expand(text)
```

```java
public class Solution {
    private Map<Character, String> mp = new HashMap<>();
    private Map<Character, String> memo = new HashMap<>();

    public String applySubstitutions(List<List<String>> replacements, String text) {
        for (List<String> r : replacements) {
            mp.put(r.get(0).charAt(0), r.get(1));
        }
        return expand(text);
    }

    private String dfs(char key) {
        if (memo.containsKey(key)) {
            return memo.get(key);
        }
        String res = expand(mp.get(key));
        memo.put(key, res);
        return res;
    }

    private String expand(String s) {
        StringBuilder res = new StringBuilder();
        int i = 0;
        while (i < s.length()) {
            if (s.charAt(i) == '%') {
                res.append(dfs(s.charAt(i + 1)));
                i += 3;
            } else {
                res.append(s.charAt(i));
                i++;
            }
        }
        return res.toString();
    }
}
```

```cpp
class Solution {
    unordered_map<char, string> mp, memo;

    string dfs(char key) {
        if (memo.count(key)) {
            return memo[key];
        }
        return memo[key] = expand(mp[key]);
    }

    string expand(const string& s) {
        string res;
        int i = 0;
        while (i < s.size()) {
            if (s[i] == '%') {
                res += dfs(s[i + 1]);
                i += 3;
            } else {
                res += s[i];
                i++;
            }
        }
        return res;
    }

public:
    string applySubstitutions(vector<vector<string>>& replacements, string text) {
        for (auto& r : replacements) {
            mp[r[0][0]] = r[1];
        }
        return expand(text);
    }
};
```

```javascript
class Solution {
    /**
     * @param {string[][]} replacements
     * @param {string} text
     * @return {string}
     */
    applySubstitutions(replacements, text) {
        const mp = new Map(replacements);
        const memo = new Map();

        const dfs = (key) => {
            if (memo.has(key)) {
                return memo.get(key);
            }
            const res = expand(mp.get(key));
            memo.set(key, res);
            return res;
        };

        const expand = (s) => {
            let res = '';
            let i = 0;
            while (i < s.length) {
                if (s[i] === '%') {
                    res += dfs(s[i + 1]);
                    i += 3;
                } else {
                    res += s[i];
                    i++;
                }
            }
            return res;
        };

        return expand(text);
    }
}
```

```csharp
public class Solution {
    private Dictionary<char, string> mp = new Dictionary<char, string>();
    private Dictionary<char, string> memo = new Dictionary<char, string>();

    public string ApplySubstitutions(IList<IList<string>> replacements, string text) {
        foreach (var r in replacements) {
            mp[r[0][0]] = r[1];
        }
        return Expand(text);
    }

    private string Dfs(char key) {
        if (memo.ContainsKey(key)) {
            return memo[key];
        }
        string res = Expand(mp[key]);
        memo[key] = res;
        return res;
    }

    private string Expand(string s) {
        var res = new StringBuilder();
        int i = 0;
        while (i < s.Length) {
            if (s[i] == '%') {
                res.Append(Dfs(s[i + 1]));
                i += 3;
            } else {
                res.Append(s[i]);
                i++;
            }
        }
        return res.ToString();
    }
}
```

```go
func applySubstitutions(replacements [][]string, text string) string {
    mp := map[byte]string{}
    for _, r := range replacements {
        mp[r[0][0]] = r[1]
    }
    memo := map[byte]string{}

    var expand func(s string) string
    dfs := func(key byte) string {
        if val, ok := memo[key]; ok {
            return val
        }
        res := expand(mp[key])
        memo[key] = res
        return res
    }

    expand = func(s string) string {
        var res strings.Builder
        i := 0
        for i < len(s) {
            if s[i] == '%' {
                res.WriteString(dfs(s[i+1]))
                i += 3
            } else {
                res.WriteByte(s[i])
                i++
            }
        }
        return res.String()
    }

    return expand(text)
}
```

```kotlin
class Solution {
    private val mp = HashMap<Char, String>()
    private val memo = HashMap<Char, String>()

    fun applySubstitutions(replacements: List<List<String>>, text: String): String {
        for (r in replacements) {
            mp[r[0][0]] = r[1]
        }
        return expand(text)
    }

    private fun dfs(key: Char): String {
        memo[key]?.let { return it }
        val res = expand(mp[key]!!)
        memo[key] = res
        return res
    }

    private fun expand(s: String): String {
        val res = StringBuilder()
        var i = 0
        while (i < s.length) {
            if (s[i] == '%') {
                res.append(dfs(s[i + 1]))
                i += 3
            } else {
                res.append(s[i])
                i++
            }
        }
        return res.toString()
    }
}
```

```swift
class Solution {
    private var mp = [Character: String]()
    private var memo = [Character: String]()

    func applySubstitutions(_ replacements: [[String]], _ text: String) -> String {
        for r in replacements {
            mp[r[0].first!] = r[1]
        }
        return expand(text)
    }

    private func dfs(_ key: Character) -> String {
        if let val = memo[key] {
            return val
        }
        let res = expand(mp[key]!)
        memo[key] = res
        return res
    }

    private func expand(_ s: String) -> String {
        let chars = Array(s)
        var res = ""
        var i = 0
        while i < chars.count {
            if chars[i] == "%" {
                res += dfs(chars[i + 1])
                i += 3
            } else {
                res.append(chars[i])
                i += 1
            }
        }
        return res
    }
}
```

```rust
use std::collections::HashMap;

impl Solution {
    pub fn apply_substitutions(replacements: Vec<Vec<String>>, text: String) -> String {
        let mut mp = HashMap::new();
        for r in &replacements {
            mp.insert(r[0].as_bytes()[0], r[1].clone());
        }
        let mut memo = HashMap::new();
        Self::expand(&text, &mp, &mut memo)
    }

    fn dfs(key: u8, mp: &HashMap<u8, String>, memo: &mut HashMap<u8, String>) -> String {
        if let Some(val) = memo.get(&key) {
            return val.clone();
        }
        let res = Self::expand(&mp[&key], mp, memo);
        memo.insert(key, res.clone());
        res
    }

    fn expand(s: &str, mp: &HashMap<u8, String>, memo: &mut HashMap<u8, String>) -> String {
        let bytes = s.as_bytes();
        let mut res = String::new();
        let mut i = 0;
        while i < bytes.len() {
            if bytes[i] == b'%' {
                res.push_str(&Self::dfs(bytes[i + 1], mp, memo));
                i += 3;
            } else {
                let start = i;
                while i < bytes.len() && bytes[i] != b'%' {
                    i += 1;
                }
                res.push_str(&s[start..i]);
            }
        }
        res
    }
}
```

```typescript
class Solution {
    /**
     * @param {string[][]} replacements
     * @param {string} text
     * @return {string}
     */
    applySubstitutions(replacements: string[][], text: string): string {
        const mp = new Map<string, string>();
        for (const [key, value] of replacements) {
            mp.set(key, value);
        }
        const memo = new Map<string, string>();

        const dfs = (key: string): string => {
            if (memo.has(key)) {
                return memo.get(key)!;
            }
            const res = expand(mp.get(key)!);
            memo.set(key, res);
            return res;
        };

        const expand = (s: string): string => {
            let res = '';
            let i = 0;
            while (i < s.length) {
                if (s[i] === '%') {
                    res += dfs(s[i + 1]);
                    i += 3;
                } else {
                    res += s[i];
                    i++;
                }
            }
            return res;
        };

        return expand(text);
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(L)$
- Space complexity: $O(L)$

> Where $L$ is the length of the final string.

---

## 4. Topological Sort (Kahn's Algorithm)

### Intuition

Instead of resolving dependencies top-down with recursion, we can resolve them bottom-up in topological order. If `key`'s replacement value contains `%dep%`, then `dep` must be fully expanded before `key`, forming a directed edge `dep -> key`. Processing keys with `indegree == 0` first via a queue guarantees that whenever we expand a key, all placeholders inside its value are already present in `resolved` and can be substituted via direct hash map lookups.

### Algorithm

1. Build `mp` from `replacements`, initialize `indegree[key] = 0` and an empty adjacency list `adj[key]` for every key.
2. For each `[key, value]` in `replacements`, scan `value` for `'%'`:
   - For each placeholder `%dep%` at `i`, add `key` to `adj[dep]`, increment `indegree[key]`, and advance `i` by `3` (otherwise advance `i` by `1`).
3. Push all keys with `indegree == 0` into a queue `q`, and initialize an empty map `resolved`.
4. While `q` is not empty:
   - Pop `key` and set `resolved[key] = expand(mp[key])`, where `expand` replaces each `%X%` directly with `resolved[X]`.
   - For each `nei` in `adj[key]`, decrement `indegree[nei]`; if it becomes `0`, push `nei` into `q`.
5. Return `expand(text)`.

::tabs-start

```python
class Solution:
    def applySubstitutions(self, replacements: List[List[str]], text: str) -> str:
        mp = {key: value for key, value in replacements}
        indegree = {key: 0 for key in mp}
        adj = defaultdict(list)
        for key, value in replacements:
            i = 0
            while i < len(value):
                if value[i] == "%":
                    adj[value[i + 1]].append(key)
                    indegree[key] += 1
                    i += 3
                else:
                    i += 1

        resolved = {}

        def expand(s):
            res = []
            i = 0
            while i < len(s):
                if s[i] == "%":
                    res.append(resolved[s[i + 1]])
                    i += 3
                else:
                    res.append(s[i])
                    i += 1
            return "".join(res)

        q = deque(key for key in mp if indegree[key] == 0)
        while q:
            key = q.popleft()
            resolved[key] = expand(mp[key])
            for nei in adj[key]:
                indegree[nei] -= 1
                if indegree[nei] == 0:
                    q.append(nei)

        return expand(text)
```

```java
public class Solution {
    private Map<Character, String> resolved = new HashMap<>();

    public String applySubstitutions(List<List<String>> replacements, String text) {
        Map<Character, String> mp = new HashMap<>();
        Map<Character, Integer> indegree = new HashMap<>();
        Map<Character, List<Character>> adj = new HashMap<>();
        for (List<String> r : replacements) {
            char key = r.get(0).charAt(0);
            mp.put(key, r.get(1));
            indegree.put(key, 0);
            adj.put(key, new ArrayList<>());
        }
        for (List<String> r : replacements) {
            char key = r.get(0).charAt(0);
            String value = r.get(1);
            int i = 0;
            while (i < value.length()) {
                if (value.charAt(i) == '%') {
                    adj.get(value.charAt(i + 1)).add(key);
                    indegree.put(key, indegree.get(key) + 1);
                    i += 3;
                } else {
                    i++;
                }
            }
        }

        Queue<Character> q = new LinkedList<>();
        for (char key : mp.keySet()) {
            if (indegree.get(key) == 0) {
                q.offer(key);
            }
        }
        while (!q.isEmpty()) {
            char key = q.poll();
            resolved.put(key, expand(mp.get(key)));
            for (char nei : adj.get(key)) {
                indegree.put(nei, indegree.get(nei) - 1);
                if (indegree.get(nei) == 0) {
                    q.offer(nei);
                }
            }
        }

        return expand(text);
    }

    private String expand(String s) {
        StringBuilder res = new StringBuilder();
        int i = 0;
        while (i < s.length()) {
            if (s.charAt(i) == '%') {
                res.append(resolved.get(s.charAt(i + 1)));
                i += 3;
            } else {
                res.append(s.charAt(i));
                i++;
            }
        }
        return res.toString();
    }
}
```

```cpp
class Solution {
    unordered_map<char, string> resolved;

    string expand(const string& s) {
        string res;
        int i = 0;
        while (i < s.size()) {
            if (s[i] == '%') {
                res += resolved[s[i + 1]];
                i += 3;
            } else {
                res += s[i];
                i++;
            }
        }
        return res;
    }

public:
    string applySubstitutions(vector<vector<string>>& replacements, string text) {
        unordered_map<char, string> mp;
        unordered_map<char, int> indegree;
        unordered_map<char, vector<char>> adj;
        for (auto& r : replacements) {
            mp[r[0][0]] = r[1];
            indegree[r[0][0]] = 0;
        }
        for (auto& r : replacements) {
            char key = r[0][0];
            const string& value = r[1];
            int i = 0;
            while (i < value.size()) {
                if (value[i] == '%') {
                    adj[value[i + 1]].push_back(key);
                    indegree[key]++;
                    i += 3;
                } else {
                    i++;
                }
            }
        }

        queue<char> q;
        for (auto& [key, deg] : indegree) {
            if (deg == 0) {
                q.push(key);
            }
        }
        while (!q.empty()) {
            char key = q.front();
            q.pop();
            resolved[key] = expand(mp[key]);
            for (char nei : adj[key]) {
                if (--indegree[nei] == 0) {
                    q.push(nei);
                }
            }
        }

        return expand(text);
    }
};
```

```javascript
class Solution {
    /**
     * @param {string[][]} replacements
     * @param {string} text
     * @return {string}
     */
    applySubstitutions(replacements, text) {
        const mp = new Map(replacements);
        const indegree = new Map();
        const adj = new Map();
        for (const [key] of replacements) {
            indegree.set(key, 0);
            adj.set(key, []);
        }
        for (const [key, value] of replacements) {
            let i = 0;
            while (i < value.length) {
                if (value[i] === '%') {
                    adj.get(value[i + 1]).push(key);
                    indegree.set(key, indegree.get(key) + 1);
                    i += 3;
                } else {
                    i++;
                }
            }
        }

        const resolved = new Map();
        const expand = (s) => {
            let res = '';
            let i = 0;
            while (i < s.length) {
                if (s[i] === '%') {
                    res += resolved.get(s[i + 1]);
                    i += 3;
                } else {
                    res += s[i];
                    i++;
                }
            }
            return res;
        };

        const q = new Queue();
        for (const [key, deg] of indegree) {
            if (deg === 0) {
                q.push(key);
            }
        }
        while (!q.isEmpty()) {
            const key = q.pop();
            resolved.set(key, expand(mp.get(key)));
            for (const nei of adj.get(key)) {
                indegree.set(nei, indegree.get(nei) - 1);
                if (indegree.get(nei) === 0) {
                    q.push(nei);
                }
            }
        }

        return expand(text);
    }
}
```

```csharp
public class Solution {
    private Dictionary<char, string> resolved = new Dictionary<char, string>();

    public string ApplySubstitutions(IList<IList<string>> replacements, string text) {
        var mp = new Dictionary<char, string>();
        var indegree = new Dictionary<char, int>();
        var adj = new Dictionary<char, List<char>>();
        foreach (var r in replacements) {
            mp[r[0][0]] = r[1];
            indegree[r[0][0]] = 0;
            adj[r[0][0]] = new List<char>();
        }
        foreach (var r in replacements) {
            char key = r[0][0];
            string value = r[1];
            int i = 0;
            while (i < value.Length) {
                if (value[i] == '%') {
                    adj[value[i + 1]].Add(key);
                    indegree[key]++;
                    i += 3;
                } else {
                    i++;
                }
            }
        }

        var q = new Queue<char>();
        foreach (var key in mp.Keys) {
            if (indegree[key] == 0) {
                q.Enqueue(key);
            }
        }
        while (q.Count > 0) {
            char key = q.Dequeue();
            resolved[key] = Expand(mp[key]);
            foreach (char nei in adj[key]) {
                indegree[nei]--;
                if (indegree[nei] == 0) {
                    q.Enqueue(nei);
                }
            }
        }

        return Expand(text);
    }

    private string Expand(string s) {
        var res = new StringBuilder();
        int i = 0;
        while (i < s.Length) {
            if (s[i] == '%') {
                res.Append(resolved[s[i + 1]]);
                i += 3;
            } else {
                res.Append(s[i]);
                i++;
            }
        }
        return res.ToString();
    }
}
```

```go
func applySubstitutions(replacements [][]string, text string) string {
    mp := map[byte]string{}
    indegree := map[byte]int{}
    adj := map[byte][]byte{}
    for _, r := range replacements {
        mp[r[0][0]] = r[1]
        indegree[r[0][0]] = 0
    }
    for _, r := range replacements {
        key, value := r[0][0], r[1]
        i := 0
        for i < len(value) {
            if value[i] == '%' {
                adj[value[i+1]] = append(adj[value[i+1]], key)
                indegree[key]++
                i += 3
            } else {
                i++
            }
        }
    }

    resolved := map[byte]string{}
    expand := func(s string) string {
        var res strings.Builder
        i := 0
        for i < len(s) {
            if s[i] == '%' {
                res.WriteString(resolved[s[i+1]])
                i += 3
            } else {
                res.WriteByte(s[i])
                i++
            }
        }
        return res.String()
    }

    q := []byte{}
    for key, deg := range indegree {
        if deg == 0 {
            q = append(q, key)
        }
    }
    for len(q) > 0 {
        key := q[0]
        q = q[1:]
        resolved[key] = expand(mp[key])
        for _, nei := range adj[key] {
            indegree[nei]--
            if indegree[nei] == 0 {
                q = append(q, nei)
            }
        }
    }

    return expand(text)
}
```

```kotlin
class Solution {
    private val resolved = HashMap<Char, String>()

    fun applySubstitutions(replacements: List<List<String>>, text: String): String {
        val mp = HashMap<Char, String>()
        val indegree = HashMap<Char, Int>()
        val adj = HashMap<Char, MutableList<Char>>()
        for (r in replacements) {
            mp[r[0][0]] = r[1]
            indegree[r[0][0]] = 0
            adj[r[0][0]] = mutableListOf()
        }
        for (r in replacements) {
            val key = r[0][0]
            val value = r[1]
            var i = 0
            while (i < value.length) {
                if (value[i] == '%') {
                    adj[value[i + 1]]!!.add(key)
                    indegree[key] = indegree[key]!! + 1
                    i += 3
                } else {
                    i++
                }
            }
        }

        val q = mutableListOf<Char>()
        for ((key, deg) in indegree) {
            if (deg == 0) {
                q.add(key)
            }
        }
        while (q.isNotEmpty()) {
            val key = q.removeAt(0)
            resolved[key] = expand(mp[key]!!)
            for (nei in adj[key]!!) {
                indegree[nei] = indegree[nei]!! - 1
                if (indegree[nei] == 0) {
                    q.add(nei)
                }
            }
        }

        return expand(text)
    }

    private fun expand(s: String): String {
        val res = StringBuilder()
        var i = 0
        while (i < s.length) {
            if (s[i] == '%') {
                res.append(resolved[s[i + 1]])
                i += 3
            } else {
                res.append(s[i])
                i++
            }
        }
        return res.toString()
    }
}
```

```swift
class Solution {
    private var resolved = [Character: String]()

    func applySubstitutions(_ replacements: [[String]], _ text: String) -> String {
        var mp = [Character: String]()
        var indegree = [Character: Int]()
        var adj = [Character: [Character]]()
        for r in replacements {
            let key = r[0].first!
            mp[key] = r[1]
            indegree[key] = 0
            adj[key] = []
        }
        for r in replacements {
            let key = r[0].first!
            let value = Array(r[1])
            var i = 0
            while i < value.count {
                if value[i] == "%" {
                    adj[value[i + 1]]!.append(key)
                    indegree[key]! += 1
                    i += 3
                } else {
                    i += 1
                }
            }
        }

        var q = [Character]()
        for (key, deg) in indegree {
            if deg == 0 {
                q.append(key)
            }
        }
        while !q.isEmpty {
            let key = q.removeFirst()
            resolved[key] = expand(mp[key]!)
            for nei in adj[key]! {
                indegree[nei]! -= 1
                if indegree[nei] == 0 {
                    q.append(nei)
                }
            }
        }

        return expand(text)
    }

    private func expand(_ s: String) -> String {
        let chars = Array(s)
        var res = ""
        var i = 0
        while i < chars.count {
            if chars[i] == "%" {
                res += resolved[chars[i + 1]]!
                i += 3
            } else {
                res.append(chars[i])
                i += 1
            }
        }
        return res
    }
}
```

```rust
use std::collections::{HashMap, VecDeque};

impl Solution {
    pub fn apply_substitutions(replacements: Vec<Vec<String>>, text: String) -> String {
        let mut mp = HashMap::new();
        let mut indegree: HashMap<u8, i32> = HashMap::new();
        let mut adj: HashMap<u8, Vec<u8>> = HashMap::new();
        for r in &replacements {
            let key = r[0].as_bytes()[0];
            mp.insert(key, r[1].clone());
            indegree.insert(key, 0);
            adj.insert(key, vec![]);
        }
        for r in &replacements {
            let key = r[0].as_bytes()[0];
            let value = r[1].as_bytes();
            let mut i = 0;
            while i < value.len() {
                if value[i] == b'%' {
                    adj.get_mut(&value[i + 1]).unwrap().push(key);
                    *indegree.get_mut(&key).unwrap() += 1;
                    i += 3;
                } else {
                    i += 1;
                }
            }
        }

        let mut resolved = HashMap::new();
        let mut q = VecDeque::new();
        for (&key, &deg) in &indegree {
            if deg == 0 {
                q.push_back(key);
            }
        }
        while let Some(key) = q.pop_front() {
            let res = Self::expand(&mp[&key], &resolved);
            resolved.insert(key, res);
            for &nei in &adj[&key] {
                let deg = indegree.get_mut(&nei).unwrap();
                *deg -= 1;
                if *deg == 0 {
                    q.push_back(nei);
                }
            }
        }

        Self::expand(&text, &resolved)
    }

    fn expand(s: &str, resolved: &HashMap<u8, String>) -> String {
        let bytes = s.as_bytes();
        let mut res = String::new();
        let mut i = 0;
        while i < bytes.len() {
            if bytes[i] == b'%' {
                res.push_str(&resolved[&bytes[i + 1]]);
                i += 3;
            } else {
                let start = i;
                while i < bytes.len() && bytes[i] != b'%' {
                    i += 1;
                }
                res.push_str(&s[start..i]);
            }
        }
        res
    }
}
```

```typescript
class Solution {
    /**
     * @param {string[][]} replacements
     * @param {string} text
     * @return {string}
     */
    applySubstitutions(replacements: string[][], text: string): string {
        const mp = new Map<string, string>();
        const indegree = new Map<string, number>();
        const adj = new Map<string, string[]>();
        for (const [key, value] of replacements) {
            mp.set(key, value);
            indegree.set(key, 0);
            adj.set(key, []);
        }
        for (const [key, value] of replacements) {
            let i = 0;
            while (i < value.length) {
                if (value[i] === '%') {
                    adj.get(value[i + 1])!.push(key);
                    indegree.set(key, indegree.get(key)! + 1);
                    i += 3;
                } else {
                    i++;
                }
            }
        }

        const resolved = new Map<string, string>();
        const expand = (s: string): string => {
            let res = '';
            let i = 0;
            while (i < s.length) {
                if (s[i] === '%') {
                    res += resolved.get(s[i + 1])!;
                    i += 3;
                } else {
                    res += s[i];
                    i++;
                }
            }
            return res;
        };

        const q = new Queue();
        for (const [key, deg] of indegree) {
            if (deg === 0) {
                q.push(key);
            }
        }
        while (!q.isEmpty()) {
            const key = q.pop() as string;
            resolved.set(key, expand(mp.get(key)!));
            for (const nei of adj.get(key)!) {
                indegree.set(nei, indegree.get(nei)! - 1);
                if (indegree.get(nei) === 0) {
                    q.push(nei);
                }
            }
        }

        return expand(text);
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(L)$
- Space complexity: $O(L)$

> Where $L$ is the length of the final string.

---

## Common Pitfalls

### Performing Only a Single Pass of Substitutions

A replacement string can itself contain placeholders that expand to other keys several levels deep. Substituting placeholders in `text` only once leaves nested `%...%` markers unresolved; you must either expand recursively, resolve dependencies in topological order, or repeat passes until no `'%'` remains.

### Advancing the Index by the Wrong Step Size

Because each key is a single uppercase letter, every placeholder `%X%` occupies 3 characters (`i`, `i + 1`, and `i + 2`). Advancing `i` by `2` instead of `3` causes the closing `'%'` to be parsed as the start of a new placeholder, leading to corrupted output or out-of-bounds access.

### Reversing Dependency Edges in Topological Sort

When `key`'s value contains `%dep%`, `dep` must be resolved *before* `key`, so the directed edge runs from `dep` to `key` and `indegree[key]` is incremented. Reversing this edge direction visits dependent keys before their prerequisites exist in `resolved`.
