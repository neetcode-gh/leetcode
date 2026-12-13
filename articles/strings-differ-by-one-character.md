## Prerequisites

Before attempting this problem, you should be comfortable with:

- **String Manipulation** - Comparing characters across equal-length strings and constructing masked patterns
- **Hash Sets & Hash Maps** - Checking for duplicate patterns or grouping string indices by hash value in $O(1)$ average time
- **Polynomial Rolling Hash** - Encoding strings as base-$26$ numbers modulo a prime so a single character's contribution can be subtracted in $O(1)$ time
- **Modular Arithmetic** - Normalizing negative remainders and avoiding 32-bit integer overflow when computing hashes

---

## 1. Brute Force

### Intuition

Two strings of length $m$ differ by one character if and only if they disagree at exactly one index from $0$ to $m - 1$. The most direct approach is to inspect every unordered pair of strings in `dict` and count how many positions mismatch, stopping the inner scan early as soon as the mismatch count exceeds $1$.

### Algorithm

1. Let $n$ be the number of strings in `dict`. If $n < 2$, return `false`.
2. Let $m$ be the length of each string.
3. Loop over every pair of indices $(i, j)$ with $0 \le i < j < n$:
   - Initialize `diff = 0` and compare `dict[i][k]` and `dict[j][k]` for each $k$ from $0$ to $m - 1$, breaking early if `diff > 1`.
   - If `diff == 1` after the scan, return `true`.
4. If no valid pair is found, return `false`.

::tabs-start

```python
class Solution:
    def differByOne(self, dict: List[str]) -> bool:
        n = len(dict)
        if n < 2:
            return False
        m = len(dict[0])
        for i in range(n):
            for j in range(i + 1, n):
                diff = 0
                for k in range(m):
                    if dict[i][k] != dict[j][k]:
                        diff += 1
                        if diff > 1:
                            break
                if diff == 1:
                    return True
        return False
```

```java
public class Solution {
    public boolean differByOne(String[] dict) {
        int n = dict.length;
        if (n < 2) {
            return false;
        }
        int m = dict[0].length();
        for (int i = 0; i < n; i++) {
            for (int j = i + 1; j < n; j++) {
                int diff = 0;
                for (int k = 0; k < m && diff <= 1; k++) {
                    if (dict[i].charAt(k) != dict[j].charAt(k)) {
                        diff++;
                    }
                }
                if (diff == 1) {
                    return true;
                }
            }
        }
        return false;
    }
}
```

```cpp
class Solution {
public:
    bool differByOne(vector<string>& dict) {
        int n = dict.size();
        if (n < 2) {
            return false;
        }
        int m = dict[0].size();
        for (int i = 0; i < n; i++) {
            for (int j = i + 1; j < n; j++) {
                int diff = 0;
                for (int k = 0; k < m && diff <= 1; k++) {
                    if (dict[i][k] != dict[j][k]) {
                        diff++;
                    }
                }
                if (diff == 1) {
                    return true;
                }
            }
        }
        return false;
    }
};
```

```javascript
class Solution {
    /**
     * @param {string[]} dict
     * @return {boolean}
     */
    differByOne(dict) {
        const n = dict.length;
        if (n < 2) {
            return false;
        }
        const m = dict[0].length;
        for (let i = 0; i < n; i++) {
            for (let j = i + 1; j < n; j++) {
                let diff = 0;
                for (let k = 0; k < m && diff <= 1; k++) {
                    if (dict[i][k] !== dict[j][k]) {
                        diff++;
                    }
                }
                if (diff === 1) {
                    return true;
                }
            }
        }
        return false;
    }
}
```

```csharp
public class Solution {
    public bool DifferByOne(string[] dict) {
        int n = dict.Length;
        if (n < 2) {
            return false;
        }
        int m = dict[0].Length;
        for (int i = 0; i < n; i++) {
            for (int j = i + 1; j < n; j++) {
                int diff = 0;
                for (int k = 0; k < m && diff <= 1; k++) {
                    if (dict[i][k] != dict[j][k]) {
                        diff++;
                    }
                }
                if (diff == 1) {
                    return true;
                }
            }
        }
        return false;
    }
}
```

```go
func differByOne(dict []string) bool {
    n := len(dict)
    if n < 2 {
        return false
    }
    m := len(dict[0])
    for i := 0; i < n; i++ {
        for j := i + 1; j < n; j++ {
            diff := 0
            for k := 0; k < m && diff <= 1; k++ {
                if dict[i][k] != dict[j][k] {
                    diff++
                }
            }
            if diff == 1 {
                return true
            }
        }
    }
    return false
}
```

```kotlin
class Solution {
    fun differByOne(dict: Array<String>): Boolean {
        val n = dict.size
        if (n < 2) {
            return false
        }
        val m = dict[0].length
        for (i in 0 until n) {
            for (j in i + 1 until n) {
                var diff = 0
                var k = 0
                while (k < m && diff <= 1) {
                    if (dict[i][k] != dict[j][k]) {
                        diff++
                    }
                    k++
                }
                if (diff == 1) {
                    return true
                }
            }
        }
        return false
    }
}
```

```swift
class Solution {
    func differByOne(_ dict: [String]) -> Bool {
        let words = dict.map { Array($0.utf8) }
        let n = words.count
        if n < 2 {
            return false
        }
        let m = words[0].count
        for i in 0..<n {
            for j in (i + 1)..<n {
                var diff = 0
                var k = 0
                while k < m && diff <= 1 {
                    if words[i][k] != words[j][k] {
                        diff += 1
                    }
                    k += 1
                }
                if diff == 1 {
                    return true
                }
            }
        }
        return false
    }
}
```

```rust
impl Solution {
    pub fn differ_by_one(dict: Vec<String>) -> bool {
        let words: Vec<&[u8]> = dict.iter().map(|s| s.as_bytes()).collect();
        let n = words.len();
        if n < 2 {
            return false;
        }
        let m = words[0].len();
        for i in 0..n {
            for j in i + 1..n {
                let mut diff = 0;
                let mut k = 0;
                while k < m && diff <= 1 {
                    if words[i][k] != words[j][k] {
                        diff += 1;
                    }
                    k += 1;
                }
                if diff == 1 {
                    return true;
                }
            }
        }
        false
    }
}
```

```typescript
class Solution {
    /**
     * @param {string[]} dict
     * @return {boolean}
     */
    differByOne(dict: string[]): boolean {
        const n = dict.length;
        if (n < 2) {
            return false;
        }
        const m = dict[0].length;
        for (let i = 0; i < n; i++) {
            for (let j = i + 1; j < n; j++) {
                let diff = 0;
                for (let k = 0; k < m && diff <= 1; k++) {
                    if (dict[i][k] !== dict[j][k]) {
                        diff++;
                    }
                }
                if (diff === 1) {
                    return true;
                }
            }
        }
        return false;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n ^ 2 * m)$
- Space complexity: $O(1)$

> Where $n$ is the number of strings and $m$ is the length of each string.

---

## 2. Hash Set

### Intuition

Two distinct strings differ only at index $j$ if and only if replacing index $j$ with a wildcard character `'*'` produces the exact same masked pattern. Because all strings in `dict` are guaranteed to be distinct, any two strings that generate the same wildcard pattern must differ at that masked index and match everywhere else. Storing every generated pattern in a hash set lets us detect a match immediately.

### Algorithm

1. Initialize an empty hash set `seen`.
2. For each string `s` in `dict`:
   - For each index `j` from `0` to `len(s) - 1`:
     - Construct the wildcard pattern `s[:j] + "*" + s[j + 1:]`.
     - If `pattern` is already in `seen`, return `true`.
     - Insert `pattern` into `seen`.
3. Return `false` if all patterns are unique.

::tabs-start

```python
class Solution:
    def differByOne(self, dict: List[str]) -> bool:
        seen = set()
        for s in dict:
            for j in range(len(s)):
                pattern = s[:j] + "*" + s[j + 1 :]
                if pattern in seen:
                    return True
                seen.add(pattern)
        return False
```

```java
public class Solution {
    public boolean differByOne(String[] dict) {
        Set<String> seen = new HashSet<>();
        for (String s : dict) {
            for (int j = 0; j < s.length(); j++) {
                String pattern = s.substring(0, j) + "*" + s.substring(j + 1);
                if (!seen.add(pattern)) {
                    return true;
                }
            }
        }
        return false;
    }
}
```

```cpp
class Solution {
public:
    bool differByOne(vector<string>& dict) {
        unordered_set<string> seen;
        for (string s : dict) {
            for (int j = 0; j < s.size(); j++) {
                char c = s[j];
                s[j] = '*';
                if (!seen.insert(s).second) {
                    return true;
                }
                s[j] = c;
            }
        }
        return false;
    }
};
```

```javascript
class Solution {
    /**
     * @param {string[]} dict
     * @return {boolean}
     */
    differByOne(dict) {
        const seen = new Set();
        for (const s of dict) {
            for (let j = 0; j < s.length; j++) {
                const pattern = s.slice(0, j) + '*' + s.slice(j + 1);
                if (seen.has(pattern)) {
                    return true;
                }
                seen.add(pattern);
            }
        }
        return false;
    }
}
```

```csharp
public class Solution {
    public bool DifferByOne(string[] dict) {
        var seen = new HashSet<string>();
        foreach (string s in dict) {
            char[] chars = s.ToCharArray();
            for (int j = 0; j < chars.Length; j++) {
                char c = chars[j];
                chars[j] = '*';
                if (!seen.Add(new string(chars))) {
                    return true;
                }
                chars[j] = c;
            }
        }
        return false;
    }
}
```

```go
func differByOne(dict []string) bool {
    seen := map[string]bool{}
    for _, s := range dict {
        b := []byte(s)
        for j := range b {
            c := b[j]
            b[j] = '*'
            pattern := string(b)
            if seen[pattern] {
                return true
            }
            seen[pattern] = true
            b[j] = c
        }
    }
    return false
}
```

```kotlin
class Solution {
    fun differByOne(dict: Array<String>): Boolean {
        val seen = HashSet<String>()
        for (s in dict) {
            val chars = s.toCharArray()
            for (j in chars.indices) {
                val c = chars[j]
                chars[j] = '*'
                if (!seen.add(String(chars))) {
                    return true
                }
                chars[j] = c
            }
        }
        return false
    }
}
```

```swift
class Solution {
    func differByOne(_ dict: [String]) -> Bool {
        var seen = Set<[UInt8]>()
        for s in dict {
            var chars = Array(s.utf8)
            for j in 0..<chars.count {
                let c = chars[j]
                chars[j] = 42
                if !seen.insert(chars).inserted {
                    return true
                }
                chars[j] = c
            }
        }
        return false
    }
}
```

```rust
use std::collections::HashSet;

impl Solution {
    pub fn differ_by_one(dict: Vec<String>) -> bool {
        let mut seen: HashSet<Vec<u8>> = HashSet::new();
        for s in &dict {
            let mut chars = s.as_bytes().to_vec();
            for j in 0..chars.len() {
                let c = chars[j];
                chars[j] = b'*';
                if !seen.insert(chars.clone()) {
                    return true;
                }
                chars[j] = c;
            }
        }
        false
    }
}
```

```typescript
class Solution {
    /**
     * @param {string[]} dict
     * @return {boolean}
     */
    differByOne(dict: string[]): boolean {
        const seen = new Set<string>();
        for (const s of dict) {
            for (let j = 0; j < s.length; j++) {
                const pattern = s.slice(0, j) + '*' + s.slice(j + 1);
                if (seen.has(pattern)) {
                    return true;
                }
                seen.add(pattern);
            }
        }
        return false;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n * m ^ 2)$
- Space complexity: $O(n * m ^ 2)$

> Where $n$ is the number of strings and $m$ is the length of each string.

---

## 3. Rolling Hash

### Intuition

Building explicit wildcard strings takes $O(m)$ time and space per position, leading to $O(n \cdot m^2)$ overall. Instead, we can encode each string as a base-$26$ polynomial hash modulo $10^9 + 7$: removing character $j$'s contribution is just subtracting $(s[j] - \text{'a'}) \cdot 26^{m - 1 - j} \pmod{\text{MOD}}$ in $O(1)$ time. Processing one masked position $j$ at a time keeps memory usage at $O(n)$, and whenever two strings share the same masked hash, we verify they truly match at every position other than $j$ to eliminate hash collisions.

### Algorithm

1. Let $n$ be the number of strings. If $n < 2$, return `false`. Let $m$ be the length of each string and `MOD = 10^9 + 7`.
2. Precompute `hashes[i]` for every string `dict[i]` using `hashes[i] = (hashes[i] * 26 + ord(c) - ord('a')) % MOD`.
3. Initialize `power = 1` (representing $26^{m - 1 - j} \bmod \text{MOD}$) and iterate `j` from `m - 1` down to `0`:
   - Create an empty map `groups` mapping a masked hash value to a list of string indices.
   - For each string index `i`:
     - Compute the masked hash `h = ((hashes[i] - (dict[i][j] - 'a') * power) % MOD + MOD) % MOD`.
     - For each previously stored index `k` in `groups[h]`, check with `onlyDiffAt(dict[k], dict[i], j)` whether all characters except index `j` match; if so, return `true`.
     - Append `i` to `groups[h]`.
   - Update `power = (power * 26) % MOD`.
4. If no position produces a valid pair, return `false`.

::tabs-start

```python
class Solution:
    def differByOne(self, dict: List[str]) -> bool:
        MOD = 10**9 + 7
        n = len(dict)
        if n < 2:
            return False
        m = len(dict[0])
        hashes = [0] * n
        for i, s in enumerate(dict):
            for c in s:
                hashes[i] = (hashes[i] * 26 + ord(c) - ord("a")) % MOD

        def onlyDiffAt(a, b, j):
            for k in range(m):
                if k != j and a[k] != b[k]:
                    return False
            return True

        power = 1
        for j in range(m - 1, -1, -1):
            groups = {}
            for i, s in enumerate(dict):
                h = (hashes[i] - (ord(s[j]) - ord("a")) * power) % MOD
                for k in groups.get(h, []):
                    if onlyDiffAt(dict[k], s, j):
                        return True
                groups.setdefault(h, []).append(i)
            power = power * 26 % MOD
        return False
```

```java
public class Solution {
    public boolean differByOne(String[] dict) {
        long MOD = 1_000_000_007L;
        int n = dict.length;
        if (n < 2) {
            return false;
        }
        int m = dict[0].length();
        long[] hashes = new long[n];
        for (int i = 0; i < n; i++) {
            for (int k = 0; k < m; k++) {
                hashes[i] = (hashes[i] * 26 + dict[i].charAt(k) - 'a') % MOD;
            }
        }

        long power = 1;
        for (int j = m - 1; j >= 0; j--) {
            Map<Long, List<Integer>> groups = new HashMap<>();
            for (int i = 0; i < n; i++) {
                long h = ((hashes[i] - (dict[i].charAt(j) - 'a') * power) % MOD + MOD) % MOD;
                List<Integer> group = groups.computeIfAbsent(h, key -> new ArrayList<>());
                for (int k : group) {
                    if (onlyDiffAt(dict[k], dict[i], j)) {
                        return true;
                    }
                }
                group.add(i);
            }
            power = power * 26 % MOD;
        }
        return false;
    }

    private boolean onlyDiffAt(String a, String b, int j) {
        for (int k = 0; k < a.length(); k++) {
            if (k != j && a.charAt(k) != b.charAt(k)) {
                return false;
            }
        }
        return true;
    }
}
```

```cpp
class Solution {
    bool onlyDiffAt(const string& a, const string& b, int j) {
        for (int k = 0; k < a.size(); k++) {
            if (k != j && a[k] != b[k]) {
                return false;
            }
        }
        return true;
    }

public:
    bool differByOne(vector<string>& dict) {
        const long long MOD = 1e9 + 7;
        int n = dict.size();
        if (n < 2) {
            return false;
        }
        int m = dict[0].size();
        vector<long long> hashes(n, 0);
        for (int i = 0; i < n; i++) {
            for (char c : dict[i]) {
                hashes[i] = (hashes[i] * 26 + c - 'a') % MOD;
            }
        }

        long long power = 1;
        for (int j = m - 1; j >= 0; j--) {
            unordered_map<long long, vector<int>> groups;
            for (int i = 0; i < n; i++) {
                long long h = ((hashes[i] - (dict[i][j] - 'a') * power) % MOD + MOD) % MOD;
                for (int k : groups[h]) {
                    if (onlyDiffAt(dict[k], dict[i], j)) {
                        return true;
                    }
                }
                groups[h].push_back(i);
            }
            power = power * 26 % MOD;
        }
        return false;
    }
};
```

```javascript
class Solution {
    /**
     * @param {string[]} dict
     * @return {boolean}
     */
    differByOne(dict) {
        const MOD = 1e9 + 7;
        const n = dict.length;
        if (n < 2) {
            return false;
        }
        const m = dict[0].length;
        const hashes = new Array(n).fill(0);
        for (let i = 0; i < n; i++) {
            for (let k = 0; k < m; k++) {
                hashes[i] = (hashes[i] * 26 + dict[i].charCodeAt(k) - 97) % MOD;
            }
        }

        const onlyDiffAt = (a, b, j) => {
            for (let k = 0; k < m; k++) {
                if (k !== j && a[k] !== b[k]) {
                    return false;
                }
            }
            return true;
        };

        let power = 1;
        for (let j = m - 1; j >= 0; j--) {
            const groups = new Map();
            for (let i = 0; i < n; i++) {
                const c = dict[i].charCodeAt(j) - 97;
                const h = (((hashes[i] - c * power) % MOD) + MOD) % MOD;
                if (!groups.has(h)) {
                    groups.set(h, []);
                }
                for (const k of groups.get(h)) {
                    if (onlyDiffAt(dict[k], dict[i], j)) {
                        return true;
                    }
                }
                groups.get(h).push(i);
            }
            power = (power * 26) % MOD;
        }
        return false;
    }
}
```

```csharp
public class Solution {
    public bool DifferByOne(string[] dict) {
        long MOD = 1_000_000_007L;
        int n = dict.Length;
        if (n < 2) {
            return false;
        }
        int m = dict[0].Length;
        long[] hashes = new long[n];
        for (int i = 0; i < n; i++) {
            for (int k = 0; k < m; k++) {
                hashes[i] = (hashes[i] * 26 + dict[i][k] - 'a') % MOD;
            }
        }

        long power = 1;
        for (int j = m - 1; j >= 0; j--) {
            var groups = new Dictionary<long, List<int>>();
            for (int i = 0; i < n; i++) {
                long h = ((hashes[i] - (dict[i][j] - 'a') * power) % MOD + MOD) % MOD;
                if (!groups.TryGetValue(h, out var group)) {
                    group = new List<int>();
                    groups[h] = group;
                }
                foreach (int k in group) {
                    if (OnlyDiffAt(dict[k], dict[i], j)) {
                        return true;
                    }
                }
                group.Add(i);
            }
            power = power * 26 % MOD;
        }
        return false;
    }

    private bool OnlyDiffAt(string a, string b, int j) {
        for (int k = 0; k < a.Length; k++) {
            if (k != j && a[k] != b[k]) {
                return false;
            }
        }
        return true;
    }
}
```

```go
func differByOne(dict []string) bool {
    const MOD = 1_000_000_007
    n := len(dict)
    if n < 2 {
        return false
    }
    m := len(dict[0])
    hashes := make([]int, n)
    for i, s := range dict {
        for k := 0; k < m; k++ {
            hashes[i] = (hashes[i]*26 + int(s[k]-'a')) % MOD
        }
    }

    onlyDiffAt := func(a, b string, j int) bool {
        for k := 0; k < m; k++ {
            if k != j && a[k] != b[k] {
                return false
            }
        }
        return true
    }

    power := 1
    for j := m - 1; j >= 0; j-- {
        groups := map[int][]int{}
        for i, s := range dict {
            h := ((hashes[i]-int(s[j]-'a')*power)%MOD + MOD) % MOD
            for _, k := range groups[h] {
                if onlyDiffAt(dict[k], s, j) {
                    return true
                }
            }
            groups[h] = append(groups[h], i)
        }
        power = power * 26 % MOD
    }
    return false
}
```

```kotlin
class Solution {
    fun differByOne(dict: Array<String>): Boolean {
        val MOD = 1_000_000_007L
        val n = dict.size
        if (n < 2) {
            return false
        }
        val m = dict[0].length
        val hashes = LongArray(n)
        for (i in 0 until n) {
            for (k in 0 until m) {
                hashes[i] = (hashes[i] * 26 + (dict[i][k] - 'a')) % MOD
            }
        }

        var power = 1L
        for (j in m - 1 downTo 0) {
            val groups = HashMap<Long, MutableList<Int>>()
            for (i in 0 until n) {
                val h = ((hashes[i] - (dict[i][j] - 'a') * power) % MOD + MOD) % MOD
                val group = groups.getOrPut(h) { mutableListOf() }
                for (k in group) {
                    if (onlyDiffAt(dict[k], dict[i], j)) {
                        return true
                    }
                }
                group.add(i)
            }
            power = power * 26 % MOD
        }
        return false
    }

    private fun onlyDiffAt(a: String, b: String, j: Int): Boolean {
        for (k in a.indices) {
            if (k != j && a[k] != b[k]) {
                return false
            }
        }
        return true
    }
}
```

```swift
class Solution {
    func differByOne(_ dict: [String]) -> Bool {
        let MOD = 1_000_000_007
        let words = dict.map { Array($0.utf8) }
        let n = words.count
        if n < 2 {
            return false
        }
        let m = words[0].count
        var hashes = [Int](repeating: 0, count: n)
        for i in 0..<n {
            for c in words[i] {
                hashes[i] = (hashes[i] * 26 + Int(c) - 97) % MOD
            }
        }

        func onlyDiffAt(_ a: [UInt8], _ b: [UInt8], _ j: Int) -> Bool {
            for k in 0..<m {
                if k != j && a[k] != b[k] {
                    return false
                }
            }
            return true
        }

        var power = 1
        for j in stride(from: m - 1, through: 0, by: -1) {
            var groups = [Int: [Int]]()
            for i in 0..<n {
                let h = ((hashes[i] - (Int(words[i][j]) - 97) * power) % MOD + MOD) % MOD
                for k in groups[h, default: []] {
                    if onlyDiffAt(words[k], words[i], j) {
                        return true
                    }
                }
                groups[h, default: []].append(i)
            }
            power = power * 26 % MOD
        }
        return false
    }
}
```

```rust
use std::collections::HashMap;

impl Solution {
    pub fn differ_by_one(dict: Vec<String>) -> bool {
        const MOD: i64 = 1_000_000_007;
        let words: Vec<&[u8]> = dict.iter().map(|s| s.as_bytes()).collect();
        let n = words.len();
        if n < 2 {
            return false;
        }
        let m = words[0].len();
        let mut hashes = vec![0i64; n];
        for i in 0..n {
            for &c in words[i] {
                hashes[i] = (hashes[i] * 26 + (c - b'a') as i64) % MOD;
            }
        }

        let only_diff_at = |a: &[u8], b: &[u8], j: usize| -> bool {
            (0..m).all(|k| k == j || a[k] == b[k])
        };

        let mut power: i64 = 1;
        for j in (0..m).rev() {
            let mut groups: HashMap<i64, Vec<usize>> = HashMap::new();
            for i in 0..n {
                let c = (words[i][j] - b'a') as i64;
                let h = ((hashes[i] - c * power) % MOD + MOD) % MOD;
                let group = groups.entry(h).or_insert_with(Vec::new);
                for &k in group.iter() {
                    if only_diff_at(words[k], words[i], j) {
                        return true;
                    }
                }
                group.push(i);
            }
            power = power * 26 % MOD;
        }
        false
    }
}
```

```typescript
class Solution {
    /**
     * @param {string[]} dict
     * @return {boolean}
     */
    differByOne(dict: string[]): boolean {
        const MOD = 1e9 + 7;
        const n = dict.length;
        if (n < 2) {
            return false;
        }
        const m = dict[0].length;
        const hashes: number[] = new Array(n).fill(0);
        for (let i = 0; i < n; i++) {
            for (let k = 0; k < m; k++) {
                hashes[i] = (hashes[i] * 26 + dict[i].charCodeAt(k) - 97) % MOD;
            }
        }

        const onlyDiffAt = (a: string, b: string, j: number): boolean => {
            for (let k = 0; k < m; k++) {
                if (k !== j && a[k] !== b[k]) {
                    return false;
                }
            }
            return true;
        };

        let power = 1;
        for (let j = m - 1; j >= 0; j--) {
            const groups = new Map<number, number[]>();
            for (let i = 0; i < n; i++) {
                const c = dict[i].charCodeAt(j) - 97;
                const h = (((hashes[i] - c * power) % MOD) + MOD) % MOD;
                if (!groups.has(h)) {
                    groups.set(h, []);
                }
                const group = groups.get(h) as number[];
                for (const k of group) {
                    if (onlyDiffAt(dict[k], dict[i], j)) {
                        return true;
                    }
                }
                group.push(i);
            }
            power = (power * 26) % MOD;
        }
        return false;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n * m)$ on average.
- Space complexity: $O(n)$

> Where $n$ is the number of strings and $m$ is the length of each string.

---

## Common Pitfalls

### Ignoring Hash Collisions in Rolling Hash

Two completely different masked strings can map to the same remainder modulo $10^9 + 7$. Returning `true` as soon as two strings produce the same hash causes false positives on collision test cases. Always confirm a hash match by comparing the two strings directly at all positions other than $j$ (or use double hashing).

### Negative Remainders and 32-Bit Integer Overflow

Subtracting `(s[j] - 'a') * power` from `hashes[i]` can become negative, and `% MOD` yields negative remainders in C++, Java, C#, Go, Kotlin, Swift, Rust, and JavaScript, which breaks bucket matching unless normalized with `((val % MOD) + MOD) % MOD`. In addition, multiplying by `26` or `power` can overflow a 32-bit signed integer when `MOD` is $10^9 + 7$, so use 64-bit integer types.

### Not Checking for Fewer Than Two Strings

Reading `dict[0].length` without first checking `n < 2` causes an out-of-bounds error on an empty input array. Guarding with `if (n < 2) return false` safely handles both empty and single-element inputs.
