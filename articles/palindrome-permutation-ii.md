## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Character Frequency Counting** - Determining whether a string can be rearranged into a palindrome based on odd character counts
- **Backtracking (Unique Permutations)** - Generating all distinct permutations of a multiset without producing duplicates
- **String Manipulation** - Mirroring half-strings or filling character buffers symmetrically from both ends

---

## 1. Backtracking (Half Permutations with Used Array)

### Intuition

A string can be rearranged into a palindrome if and only if at most one character appears an odd number of times. If more than one character has an odd count, no palindrome exists and we can immediately return an empty list.

Otherwise, every valid palindrome is uniquely determined by its first half of length $\lfloor n / 2 \rfloor$, followed by the optional odd-count middle character, followed by the reverse of the first half. By building a sorted list `half` containing `count[c] / 2` copies of each character and generating all unique permutations of `half` with a standard duplicate-skipping `used` array, we explore at most $\lfloor n / 2 \rfloor!$ permutations instead of $n!$.

### Algorithm

1. Count the frequency of each lowercase letter in `s`.
2. Scan the 26 counts:
    - If more than one character has an odd count, return an empty list.
    - Store the single odd-count character in `mid` (if one exists).
    - Append `counts[i] / 2` copies of character `'a' + i` to `half`. Because we iterate in alphabetical order, `half` is already sorted.
3. Backtrack to build all unique permutations of `half` using a boolean array `used`:
    - When `path` reaches length `len(half)`, mirror it to form `path + mid + reverse(path)` and append to `res`.
    - For each index `i` in `half`, skip if `used[i]` is true or if `i > 0 && half[i] == half[i - 1] && !used[i - 1]` (this prevents duplicate permutations).
    - Mark `used[i] = true`, append `half[i]` to `path`, recurse, then undo both changes.
4. Return `res`.

::tabs-start

```python
class Solution:
    def generatePalindromes(self, s: str) -> List[str]:
        counts = [0] * 26
        for c in s:
            counts[ord(c) - ord("a")] += 1

        mid = ""
        odd = 0
        half = []
        for i in range(26):
            if counts[i] % 2 == 1:
                odd += 1
                mid = chr(ord("a") + i)
            half.extend([chr(ord("a") + i)] * (counts[i] // 2))

        if odd > 1:
            return []

        res = []
        used = [False] * len(half)
        path = []

        def dfs() -> None:
            if len(path) == len(half):
                left = "".join(path)
                res.append(left + mid + left[::-1])
                return

            for i in range(len(half)):
                if used[i] or (i > 0 and half[i] == half[i - 1] and not used[i - 1]):
                    continue
                used[i] = True
                path.append(half[i])
                dfs()
                path.pop()
                used[i] = False

        dfs()
        return res
```

```java
public class Solution {
    public List<String> generatePalindromes(String s) {
        int[] counts = new int[26];
        for (int i = 0; i < s.length(); i++) {
            counts[s.charAt(i) - 'a']++;
        }

        int odd = 0;
        String mid = "";
        int halfLen = s.length() / 2;
        char[] half = new char[halfLen];
        int pos = 0;

        for (int i = 0; i < 26; i++) {
            if (counts[i] % 2 == 1) {
                odd++;
                mid = String.valueOf((char) ('a' + i));
            }
            for (int k = 0; k < counts[i] / 2; k++) {
                half[pos++] = (char) ('a' + i);
            }
        }
        if (odd > 1) {
            return new ArrayList<>();
        }

        List<String> res = new ArrayList<>();
        boolean[] used = new boolean[halfLen];
        StringBuilder path = new StringBuilder();
        dfs(half, used, path, mid, res);
        return res;
    }

    private void dfs(char[] half, boolean[] used, StringBuilder path, String mid, List<String> res) {
        if (path.length() == half.length) {
            String left = path.toString();
            String right = new StringBuilder(left).reverse().toString();
            res.add(left + mid + right);
            return;
        }

        for (int i = 0; i < half.length; i++) {
            if (used[i] || (i > 0 && half[i] == half[i - 1] && !used[i - 1])) {
                continue;
            }
            used[i] = true;
            path.append(half[i]);
            dfs(half, used, path, mid, res);
            path.deleteCharAt(path.length() - 1);
            used[i] = false;
        }
    }
}
```

```cpp
class Solution {
public:
    vector<string> generatePalindromes(string s) {
        int counts[26] = {0};
        for (char c : s) {
            counts[c - 'a']++;
        }

        int odd = 0;
        string mid;
        string half;
        for (int i = 0; i < 26; i++) {
            if (counts[i] % 2 == 1) {
                odd++;
                mid = string(1, 'a' + i);
            }
            half.append(counts[i] / 2, 'a' + i);
        }
        if (odd > 1) {
            return {};
        }

        vector<string> res;
        vector<bool> used(half.size(), false);
        string path;
        dfs(half, used, path, mid, res);
        return res;
    }

private:
    void dfs(const string& half, vector<bool>& used, string& path, const string& mid, vector<string>& res) {
        if (path.size() == half.size()) {
            string right = path;
            reverse(right.begin(), right.end());
            res.push_back(path + mid + right);
            return;
        }

        for (size_t i = 0; i < half.size(); i++) {
            if (used[i] || (i > 0 && half[i] == half[i - 1] && !used[i - 1])) {
                continue;
            }
            used[i] = true;
            path.push_back(half[i]);
            dfs(half, used, path, mid, res);
            path.pop_back();
            used[i] = false;
        }
    }
};
```

```javascript
class Solution {
    /**
     * @param {string} s
     * @return {string[]}
     */
    generatePalindromes(s) {
        const counts = new Array(26).fill(0);
        for (const c of s) {
            counts[c.charCodeAt(0) - 97]++;
        }

        let odd = 0;
        let mid = '';
        const half = [];
        for (let i = 0; i < 26; i++) {
            if (counts[i] % 2 === 1) {
                odd++;
                mid = String.fromCharCode(97 + i);
            }
            for (let k = 0; k < counts[i] >> 1; k++) {
                half.push(String.fromCharCode(97 + i));
            }
        }
        if (odd > 1) return [];

        const res = [];
        const used = new Array(half.length).fill(false);
        const path = [];

        const dfs = () => {
            if (path.length === half.length) {
                const left = path.join('');
                const right = [...path].reverse().join('');
                res.push(left + mid + right);
                return;
            }

            for (let i = 0; i < half.length; i++) {
                if (
                    used[i] ||
                    (i > 0 && half[i] === half[i - 1] && !used[i - 1])
                ) {
                    continue;
                }
                used[i] = true;
                path.push(half[i]);
                dfs();
                path.pop();
                used[i] = false;
            }
        };

        dfs();
        return res;
    }
}
```

```csharp
public class Solution {
    public IList<string> GeneratePalindromes(string s) {
        int[] counts = new int[26];
        foreach (char c in s) {
            counts[c - 'a']++;
        }

        int odd = 0;
        string mid = "";
        int halfLen = s.Length / 2;
        char[] half = new char[halfLen];
        int pos = 0;

        for (int i = 0; i < 26; i++) {
            if (counts[i] % 2 == 1) {
                odd++;
                mid = ((char)('a' + i)).ToString();
            }
            for (int k = 0; k < counts[i] / 2; k++) {
                half[pos++] = (char)('a' + i);
            }
        }
        if (odd > 1) {
            return new List<string>();
        }

        var res = new List<string>();
        bool[] used = new bool[halfLen];
        char[] path = new char[halfLen];
        Dfs(half, used, path, 0, mid, res);
        return res;
    }

    private void Dfs(char[] half, bool[] used, char[] path, int idx, string mid, IList<string> res) {
        if (idx == half.Length) {
            char[] rev = (char[])path.Clone();
            Array.Reverse(rev);
            res.Add(new string(path) + mid + new string(rev));
            return;
        }

        for (int i = 0; i < half.Length; i++) {
            if (used[i] || (i > 0 && half[i] == half[i - 1] && !used[i - 1])) {
                continue;
            }
            used[i] = true;
            path[idx] = half[i];
            Dfs(half, used, path, idx + 1, mid, res);
            used[i] = false;
        }
    }
}
```

```go
func generatePalindromes(s string) []string {
    var counts [26]int
    for i := 0; i < len(s); i++ {
        counts[s[i]-'a']++
    }

    odd := 0
    mid := ""
    half := make([]byte, 0, len(s)/2)
    for i := 0; i < 26; i++ {
        if counts[i]%2 == 1 {
            odd++
            mid = string(byte('a' + i))
        }
        for k := 0; k < counts[i]/2; k++ {
            half = append(half, byte('a'+i))
        }
    }
    if odd > 1 {
        return []string{}
    }

    res := []string{}
    used := make([]bool, len(half))
    path := make([]byte, 0, len(half))

    var dfs func()
    dfs = func() {
        if len(path) == len(half) {
            rev := make([]byte, len(path))
            for i := range path {
                rev[len(path)-1-i] = path[i]
            }
            res = append(res, string(path)+mid+string(rev))
            return
        }

        for i := 0; i < len(half); i++ {
            if used[i] || (i > 0 && half[i] == half[i-1] && !used[i-1]) {
                continue
            }
            used[i] = true
            path = append(path, half[i])
            dfs()
            path = path[:len(path)-1]
            used[i] = false
        }
    }

    dfs()
    return res
}
```

```kotlin
class Solution {
    fun generatePalindromes(s: String): List<String> {
        val counts = IntArray(26)
        for (c in s) {
            counts[c - 'a']++
        }

        var odd = 0
        var mid = ""
        val half = CharArray(s.length / 2)
        var pos = 0
        for (i in 0 until 26) {
            if (counts[i] % 2 == 1) {
                odd++
                mid = ('a' + i).toString()
            }
            repeat(counts[i] / 2) {
                half[pos++] = 'a' + i
            }
        }
        if (odd > 1) return emptyList()

        val res = mutableListOf<String>()
        val used = BooleanArray(half.size)
        val path = StringBuilder()

        fun dfs() {
            if (path.length == half.size) {
                val left = path.toString()
                res.add(left + mid + left.reversed())
                return
            }

            for (i in half.indices) {
                if (used[i] || (i > 0 && half[i] == half[i - 1] && !used[i - 1])) {
                    continue
                }
                used[i] = true
                path.append(half[i])
                dfs()
                path.deleteCharAt(path.length - 1)
                used[i] = false
            }
        }

        dfs()
        return res
    }
}
```

```swift
class Solution {
    func generatePalindromes(_ s: String) -> [String] {
        var counts = Array(repeating: 0, count: 26)
        for b in s.utf8 {
            counts[Int(b - 97)] += 1
        }

        var odd = 0
        var mid = ""
        var half: [UInt8] = []
        for i in 0..<26 {
            if counts[i] % 2 == 1 {
                odd += 1
                mid = String(UnicodeScalar(97 + i)!)
            }
            for _ in 0..<(counts[i] / 2) {
                half.append(UInt8(97 + i))
            }
        }
        if odd > 1 { return [] }

        var res: [String] = []
        var used = Array(repeating: false, count: half.count)
        var path: [UInt8] = []

        func dfs() {
            if path.count == half.count {
                let left = String(decoding: path, as: UTF8.self)
                let right = String(decoding: path.reversed(), as: UTF8.self)
                res.append(left + mid + right)
                return
            }

            for i in 0..<half.count {
                if used[i] || (i > 0 && half[i] == half[i - 1] && !used[i - 1]) {
                    continue
                }
                used[i] = true
                path.append(half[i])
                dfs()
                path.removeLast()
                used[i] = false
            }
        }

        dfs()
        return res
    }
}
```

```rust
impl Solution {
    pub fn generate_palindromes(s: String) -> Vec<String> {
        let mut counts = [0usize; 26];
        for b in s.bytes() {
            counts[(b - b'a') as usize] += 1;
        }

        let mut odd = 0;
        let mut mid = String::new();
        let mut half = Vec::with_capacity(s.len() / 2);
        for i in 0..26 {
            if counts[i] % 2 == 1 {
                odd += 1;
                mid = ((b'a' + i as u8) as char).to_string();
            }
            for _ in 0..(counts[i] / 2) {
                half.push(b'a' + i as u8);
            }
        }
        if odd > 1 {
            return Vec::new();
        }

        let mut res = Vec::new();
        let mut used = vec![false; half.len()];
        let mut path = Vec::with_capacity(half.len());

        fn dfs(
            half: &[u8],
            used: &mut [bool],
            path: &mut Vec<u8>,
            mid: &str,
            res: &mut Vec<String>,
        ) {
            if path.len() == half.len() {
                let left = String::from_utf8(path.clone()).unwrap();
                let right: String = path.iter().rev().map(|&b| b as char).collect();
                res.push(format!("{}{}{}", left, mid, right));
                return;
            }

            for i in 0..half.len() {
                if used[i] || (i > 0 && half[i] == half[i - 1] && !used[i - 1]) {
                    continue;
                }
                used[i] = true;
                path.push(half[i]);
                dfs(half, used, path, mid, res);
                path.pop();
                used[i] = false;
            }
        }

        dfs(&half, &mut used, &mut path, &mid, &mut res);
        res
    }
}
```

```typescript
class Solution {
    /**
     * @param {string} s
     * @return {string[]}
     */
    generatePalindromes(s: string): string[] {
        const counts: number[] = new Array(26).fill(0);
        for (const c of s) {
            counts[c.charCodeAt(0) - 97]++;
        }

        let odd = 0;
        let mid = '';
        const half: string[] = [];
        for (let i = 0; i < 26; i++) {
            if (counts[i] % 2 === 1) {
                odd++;
                mid = String.fromCharCode(97 + i);
            }
            for (let k = 0; k < counts[i] >> 1; k++) {
                half.push(String.fromCharCode(97 + i));
            }
        }
        if (odd > 1) return [];

        const res: string[] = [];
        const used: boolean[] = new Array(half.length).fill(false);
        const path: string[] = [];

        const dfs = (): void => {
            if (path.length === half.length) {
                const left = path.join('');
                const right = [...path].reverse().join('');
                res.push(left + mid + right);
                return;
            }

            for (let i = 0; i < half.length; i++) {
                if (
                    used[i] ||
                    (i > 0 && half[i] === half[i - 1] && !used[i - 1])
                ) {
                    continue;
                }
                used[i] = true;
                path.push(half[i]);
                dfs();
                path.pop();
                used[i] = false;
            }
        };

        dfs();
        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O\left(n \cdot \left(\frac{n}{2}\right)!\right)$
- Space complexity:
    - $O(n)$ auxiliary space for the recursion stack, `half`, `used`, and `path`.
    - $O\left(n \cdot \left(\frac{n}{2}\right)!\right)$ total space including the output list.

> Where $n$ is the length of `s`. In the worst case (all $\lfloor n / 2 \rfloor$ pairs distinct), there are $\lfloor n / 2 \rfloor!$ unique palindromes and each takes $O(n)$ time to construct.

---

## 2. Backtracking (Frequency Count)

### Intuition

Instead of materializing a `half` array and tracking a `used` array with duplicate-skipping checks, we can backtrack directly over the 26 character frequencies. At each recursion position `idx`, trying each distinct character `c` with `counts[c] > 0` at most once guarantees every generated palindrome is unique automatically.

We can also pre-allocate a character buffer `buf` of length $n$, place the optional odd character at `buf[n / 2]`, and fill both mirrored slots `buf[idx]` and `buf[n - 1 - idx]` simultaneously during recursion. When `idx == n / 2`, `buf` already holds the complete palindrome with no string reversal required.

### Algorithm

1. Count the frequency of each character in `s` in an array `counts[26]`.
2. Pre-allocate a character buffer `buf` of length `n = len(s)`.
3. For each letter `i` from `0` to `25`:
    - If `counts[i]` is odd, increment `odd` and set `buf[n / 2] = 'a' + i`.
    - Divide `counts[i]` by `2` so it stores how many pairs of that letter remain.
4. If `odd > 1`, return an empty list.
5. Define `dfs(idx)`:
    - If `idx == n / 2`, convert `buf` to a string, add it to `res`, and return.
    - For `i` from `0` to `25`: if `counts[i] > 0`, decrement `counts[i]`, set `buf[idx] = buf[n - 1 - idx] = 'a' + i`, call `dfs(idx + 1)`, and increment `counts[i]`.
6. Call `dfs(0)` and return `res`.

::tabs-start

```python
class Solution:
    def generatePalindromes(self, s: str) -> List[str]:
        n = len(s)
        counts = [0] * 26
        for c in s:
            counts[ord(c) - ord("a")] += 1

        buf = [""] * n
        odd = 0
        for i in range(26):
            if counts[i] % 2 == 1:
                odd += 1
                buf[n // 2] = chr(ord("a") + i)
            counts[i] //= 2

        if odd > 1:
            return []

        res = []
        half_len = n // 2

        def dfs(idx: int) -> None:
            if idx == half_len:
                res.append("".join(buf))
                return
            for i in range(26):
                if counts[i] > 0:
                    ch = chr(ord("a") + i)
                    counts[i] -= 1
                    buf[idx] = ch
                    buf[n - 1 - idx] = ch
                    dfs(idx + 1)
                    counts[i] += 1

        dfs(0)
        return res
```

```java
public class Solution {
    public List<String> generatePalindromes(String s) {
        int n = s.length();
        int[] counts = new int[26];
        for (int i = 0; i < n; i++) {
            counts[s.charAt(i) - 'a']++;
        }

        char[] buf = new char[n];
        int odd = 0;
        for (int i = 0; i < 26; i++) {
            if (counts[i] % 2 == 1) {
                odd++;
                buf[n / 2] = (char) ('a' + i);
            }
            counts[i] /= 2;
        }
        if (odd > 1) {
            return new ArrayList<>();
        }

        List<String> res = new ArrayList<>();
        dfs(0, n, counts, buf, res);
        return res;
    }

    private void dfs(int idx, int n, int[] counts, char[] buf, List<String> res) {
        if (idx == n / 2) {
            res.add(new String(buf));
            return;
        }
        for (int i = 0; i < 26; i++) {
            if (counts[i] > 0) {
                char ch = (char) ('a' + i);
                counts[i]--;
                buf[idx] = ch;
                buf[n - 1 - idx] = ch;
                dfs(idx + 1, n, counts, buf, res);
                counts[i]++;
            }
        }
    }
}
```

```cpp
class Solution {
public:
    vector<string> generatePalindromes(string s) {
        int n = s.size();
        int counts[26] = {0};
        for (char c : s) {
            counts[c - 'a']++;
        }

        string buf(n, ' ');
        int odd = 0;
        for (int i = 0; i < 26; i++) {
            if (counts[i] % 2 == 1) {
                odd++;
                buf[n / 2] = 'a' + i;
            }
            counts[i] /= 2;
        }
        if (odd > 1) {
            return {};
        }

        vector<string> res;
        dfs(0, n, counts, buf, res);
        return res;
    }

private:
    void dfs(int idx, int n, int counts[], string& buf, vector<string>& res) {
        if (idx == n / 2) {
            res.push_back(buf);
            return;
        }
        for (int i = 0; i < 26; i++) {
            if (counts[i] > 0) {
                char ch = 'a' + i;
                counts[i]--;
                buf[idx] = ch;
                buf[n - 1 - idx] = ch;
                dfs(idx + 1, n, counts, buf, res);
                counts[i]++;
            }
        }
    }
};
```

```javascript
class Solution {
    /**
     * @param {string} s
     * @return {string[]}
     */
    generatePalindromes(s) {
        const n = s.length;
        const counts = new Array(26).fill(0);
        for (const c of s) {
            counts[c.charCodeAt(0) - 97]++;
        }

        const buf = new Array(n);
        let odd = 0;
        for (let i = 0; i < 26; i++) {
            if (counts[i] % 2 === 1) {
                odd++;
                buf[n >> 1] = String.fromCharCode(97 + i);
            }
            counts[i] >>= 1;
        }
        if (odd > 1) return [];

        const res = [];
        const halfLen = n >> 1;

        const dfs = (idx) => {
            if (idx === halfLen) {
                res.push(buf.join(''));
                return;
            }
            for (let i = 0; i < 26; i++) {
                if (counts[i] > 0) {
                    const ch = String.fromCharCode(97 + i);
                    counts[i]--;
                    buf[idx] = ch;
                    buf[n - 1 - idx] = ch;
                    dfs(idx + 1);
                    counts[i]++;
                }
            }
        };

        dfs(0);
        return res;
    }
}
```

```csharp
public class Solution {
    public IList<string> GeneratePalindromes(string s) {
        int n = s.Length;
        int[] counts = new int[26];
        foreach (char c in s) {
            counts[c - 'a']++;
        }

        char[] buf = new char[n];
        int odd = 0;
        for (int i = 0; i < 26; i++) {
            if (counts[i] % 2 == 1) {
                odd++;
                buf[n / 2] = (char)('a' + i);
            }
            counts[i] /= 2;
        }
        if (odd > 1) {
            return new List<string>();
        }

        var res = new List<string>();
        Dfs(0, n, counts, buf, res);
        return res;
    }

    private void Dfs(int idx, int n, int[] counts, char[] buf, IList<string> res) {
        if (idx == n / 2) {
            res.Add(new string(buf));
            return;
        }
        for (int i = 0; i < 26; i++) {
            if (counts[i] > 0) {
                char ch = (char)('a' + i);
                counts[i]--;
                buf[idx] = ch;
                buf[n - 1 - idx] = ch;
                Dfs(idx + 1, n, counts, buf, res);
                counts[i]++;
            }
        }
    }
}
```

```go
func generatePalindromes(s string) []string {
    n := len(s)
    var counts [26]int
    for i := 0; i < n; i++ {
        counts[s[i]-'a']++
    }

    buf := make([]byte, n)
    odd := 0
    for i := 0; i < 26; i++ {
        if counts[i]%2 == 1 {
            odd++
            buf[n/2] = byte('a' + i)
        }
        counts[i] /= 2
    }
    if odd > 1 {
        return []string{}
    }

    res := []string{}
    halfLen := n / 2

    var dfs func(idx int)
    dfs = func(idx int) {
        if idx == halfLen {
            res = append(res, string(buf))
            return
        }
        for i := 0; i < 26; i++ {
            if counts[i] > 0 {
                ch := byte('a' + i)
                counts[i]--
                buf[idx] = ch
                buf[n-1-idx] = ch
                dfs(idx + 1)
                counts[i]++
            }
        }
    }

    dfs(0)
    return res
}
```

```kotlin
class Solution {
    fun generatePalindromes(s: String): List<String> {
        val n = s.length
        val counts = IntArray(26)
        for (c in s) {
            counts[c - 'a']++
        }

        val buf = CharArray(n)
        var odd = 0
        for (i in 0 until 26) {
            if (counts[i] % 2 == 1) {
                odd++
                buf[n / 2] = 'a' + i
            }
            counts[i] /= 2
        }
        if (odd > 1) return emptyList()

        val res = mutableListOf<String>()
        val halfLen = n / 2

        fun dfs(idx: Int) {
            if (idx == halfLen) {
                res.add(String(buf))
                return
            }
            for (i in 0 until 26) {
                if (counts[i] > 0) {
                    val ch = 'a' + i
                    counts[i]--
                    buf[idx] = ch
                    buf[n - 1 - idx] = ch
                    dfs(idx + 1)
                    counts[i]++
                }
            }
        }

        dfs(0)
        return res
    }
}
```

```swift
class Solution {
    func generatePalindromes(_ s: String) -> [String] {
        let n = s.count
        var counts = Array(repeating: 0, count: 26)
        for b in s.utf8 {
            counts[Int(b - 97)] += 1
        }

        var buf = [UInt8](repeating: 0, count: n)
        var odd = 0
        for i in 0..<26 {
            if counts[i] % 2 == 1 {
                odd += 1
                buf[n / 2] = UInt8(97 + i)
            }
            counts[i] /= 2
        }
        if odd > 1 { return [] }

        var res: [String] = []
        let halfLen = n / 2

        func dfs(_ idx: Int) {
            if idx == halfLen {
                res.append(String(decoding: buf, as: UTF8.self))
                return
            }
            for i in 0..<26 {
                if counts[i] > 0 {
                    let ch = UInt8(97 + i)
                    counts[i] -= 1
                    buf[idx] = ch
                    buf[n - 1 - idx] = ch
                    dfs(idx + 1)
                    counts[i] += 1
                }
            }
        }

        dfs(0)
        return res
    }
}
```

```rust
impl Solution {
    pub fn generate_palindromes(s: String) -> Vec<String> {
        let n = s.len();
        let mut counts = [0usize; 26];
        for b in s.bytes() {
            counts[(b - b'a') as usize] += 1;
        }

        let mut buf = vec![0u8; n];
        let mut odd = 0;
        for i in 0..26 {
            if counts[i] % 2 == 1 {
                odd += 1;
                buf[n / 2] = b'a' + i as u8;
            }
            counts[i] /= 2;
        }
        if odd > 1 {
            return Vec::new();
        }

        let mut res = Vec::new();

        fn dfs(
            idx: usize,
            n: usize,
            counts: &mut [usize; 26],
            buf: &mut [u8],
            res: &mut Vec<String>,
        ) {
            if idx == n / 2 {
                res.push(String::from_utf8(buf.to_vec()).unwrap());
                return;
            }
            for i in 0..26 {
                if counts[i] > 0 {
                    let ch = b'a' + i as u8;
                    counts[i] -= 1;
                    buf[idx] = ch;
                    buf[n - 1 - idx] = ch;
                    dfs(idx + 1, n, counts, buf, res);
                    counts[i] += 1;
                }
            }
        }

        dfs(0, n, &mut counts, &mut buf, &mut res);
        res
    }
}
```

```typescript
class Solution {
    /**
     * @param {string} s
     * @return {string[]}
     */
    generatePalindromes(s: string): string[] {
        const n = s.length;
        const counts: number[] = new Array(26).fill(0);
        for (const c of s) {
            counts[c.charCodeAt(0) - 97]++;
        }

        const buf: string[] = new Array(n);
        let odd = 0;
        for (let i = 0; i < 26; i++) {
            if (counts[i] % 2 === 1) {
                odd++;
                buf[n >> 1] = String.fromCharCode(97 + i);
            }
            counts[i] >>= 1;
        }
        if (odd > 1) return [];

        const res: string[] = [];
        const halfLen = n >> 1;

        const dfs = (idx: number): void => {
            if (idx === halfLen) {
                res.push(buf.join(''));
                return;
            }
            for (let i = 0; i < 26; i++) {
                if (counts[i] > 0) {
                    const ch = String.fromCharCode(97 + i);
                    counts[i]--;
                    buf[idx] = ch;
                    buf[n - 1 - idx] = ch;
                    dfs(idx + 1);
                    counts[i]++;
                }
            }
        };

        dfs(0);
        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O\left(n \cdot \left(\frac{n}{2}\right)!\right)$
- Space complexity:
    - $O(n)$ auxiliary space for the recursion stack, frequency table, and character buffer.
    - $O\left(n \cdot \left(\frac{n}{2}\right)!\right)$ total space including the output list.

> Where $n$ is the length of `s`.

---

## Common Pitfalls

### Permuting the Entire String Instead of Only the First Half

Generating all permutations of `s` and filtering for palindromes takes $O(n!)$ time, which times out immediately on inputs like `"aabbccddeeffgghh"` ($16! \approx 2 \times 10^{13}$). Always build only the first half of length $\lfloor n / 2 \rfloor$ and mirror it, reducing the search space to at most $8! = 40,320$.

### Emitting Duplicate Palindromes for Repeated Characters

When a character appears four or more times (e.g., `"aaaa"` or `"aaaabb"`), the half-string contains duplicate letters. Without skipping identical characters at the same recursion level (via a `used` check on a sorted half or iterating over character frequencies), the same palindrome will be added multiple times.

### Mishandling Single-Character Strings or Odd-Length Palindromes

When `s` has length `1` (e.g., `"a"`), the half-length is `0` and the single character must still be placed in the center so `[s]` is returned instead of `[]`. Conversely, if a character appears an odd number of times greater than `1` (e.g., `"aaa"`), one copy goes to the center and the remaining `(count - 1) / 2` pairs must still be placed in the half.
