## Prerequisites

Before attempting this problem, you should be comfortable with:

- **String Manipulation** - Reversing strings, slicing prefixes and suffixes, and concatenating substrings to form circular rotations
- **Lexicographical Comparison** - Comparing strings character by character to determine which candidate is largest
- **Backtracking** - Exploring binary keep-or-reverse choices across an array of strings in the brute force approach
- **Greedy Algorithms** - Optimizing each uncut string independently to avoid exponential search

---

## 1. Brute Force (Backtracking)

### Intuition

Every string in `strs` can either stay as-is or be reversed before we concatenate all of them into a loop. Once a full concatenated string `cur` is formed, cutting the loop at index `j` produces the rotation `cur[j:] + cur[:j]`. By recursively trying both orientations for every string and checking every possible cut point on each resulting concatenation, we are guaranteed to find the lexicographically largest string.

### Algorithm

1. Initialize an empty string `res` to track the best answer found so far.
2. Define a recursive function `backtrack(i, cur)` that builds the concatenated string from index `i`:
   - Base case: when `i == n`, iterate through every cut index `j` from `0` to `len(cur) - 1`, form `cur[j:] + cur[:j]`, and update `res` with the lexicographically larger string.
   - Recursive step: call `backtrack(i + 1, cur + strs[i])` and `backtrack(i + 1, cur + reverse(strs[i]))`.
3. Start the search with `backtrack(0, "")` and return `res`.

::tabs-start

```python
class Solution:
    def splitLoopedString(self, strs: List[str]) -> str:
        n = len(strs)
        res = ""

        def backtrack(i, cur):
            nonlocal res
            if i == n:
                for j in range(len(cur)):
                    res = max(res, cur[j:] + cur[:j])
                return
            backtrack(i + 1, cur + strs[i])
            backtrack(i + 1, cur + strs[i][::-1])

        backtrack(0, "")
        return res
```

```java
public class Solution {
    private String res = "";

    public String splitLoopedString(String[] strs) {
        res = "";
        backtrack(strs, 0, "");
        return res;
    }

    private void backtrack(String[] strs, int i, String cur) {
        if (i == strs.length) {
            for (int j = 0; j < cur.length(); j++) {
                String cand = cur.substring(j) + cur.substring(0, j);
                if (cand.compareTo(res) > 0) {
                    res = cand;
                }
            }
            return;
        }
        backtrack(strs, i + 1, cur + strs[i]);
        backtrack(strs, i + 1, cur + new StringBuilder(strs[i]).reverse().toString());
    }
}
```

```cpp
class Solution {
    string res;

    void backtrack(vector<string>& strs, int i, string cur) {
        if (i == strs.size()) {
            for (int j = 0; j < cur.size(); j++) {
                res = max(res, cur.substr(j) + cur.substr(0, j));
            }
            return;
        }
        backtrack(strs, i + 1, cur + strs[i]);
        backtrack(strs, i + 1, cur + string(strs[i].rbegin(), strs[i].rend()));
    }

public:
    string splitLoopedString(vector<string>& strs) {
        res = "";
        backtrack(strs, 0, "");
        return res;
    }
};
```

```javascript
class Solution {
    /**
     * @param {string[]} strs
     * @return {string}
     */
    splitLoopedString(strs) {
        const n = strs.length;
        let res = '';

        const backtrack = (i, cur) => {
            if (i === n) {
                for (let j = 0; j < cur.length; j++) {
                    const cand = cur.slice(j) + cur.slice(0, j);
                    if (cand > res) {
                        res = cand;
                    }
                }
                return;
            }
            backtrack(i + 1, cur + strs[i]);
            backtrack(i + 1, cur + strs[i].split('').reverse().join(''));
        };

        backtrack(0, '');
        return res;
    }
}
```

```csharp
public class Solution {
    private string res = "";

    public string SplitLoopedString(string[] strs) {
        res = "";
        Backtrack(strs, 0, "");
        return res;
    }

    private void Backtrack(string[] strs, int i, string cur) {
        if (i == strs.Length) {
            for (int j = 0; j < cur.Length; j++) {
                string cand = cur.Substring(j) + cur.Substring(0, j);
                if (string.CompareOrdinal(cand, res) > 0) {
                    res = cand;
                }
            }
            return;
        }
        Backtrack(strs, i + 1, cur + strs[i]);
        Backtrack(strs, i + 1, cur + Reverse(strs[i]));
    }

    private string Reverse(string s) {
        char[] arr = s.ToCharArray();
        Array.Reverse(arr);
        return new string(arr);
    }
}
```

```go
func splitLoopedString(strs []string) string {
    n := len(strs)
    res := ""

    var backtrack func(i int, cur string)
    backtrack = func(i int, cur string) {
        if i == n {
            for j := 0; j < len(cur); j++ {
                cand := cur[j:] + cur[:j]
                if cand > res {
                    res = cand
                }
            }
            return
        }
        backtrack(i+1, cur+strs[i])
        backtrack(i+1, cur+reverse(strs[i]))
    }

    backtrack(0, "")
    return res
}

func reverse(s string) string {
    b := []byte(s)
    for l, r := 0, len(b)-1; l < r; l, r = l+1, r-1 {
        b[l], b[r] = b[r], b[l]
    }
    return string(b)
}
```

```kotlin
class Solution {
    private var res = ""

    fun splitLoopedString(strs: Array<String>): String {
        res = ""
        backtrack(strs, 0, "")
        return res
    }

    private fun backtrack(strs: Array<String>, i: Int, cur: String) {
        if (i == strs.size) {
            for (j in cur.indices) {
                val cand = cur.substring(j) + cur.substring(0, j)
                if (cand > res) {
                    res = cand
                }
            }
            return
        }
        backtrack(strs, i + 1, cur + strs[i])
        backtrack(strs, i + 1, cur + strs[i].reversed())
    }
}
```

```swift
class Solution {
    private var res = ""

    func splitLoopedString(_ strs: [String]) -> String {
        res = ""
        backtrack(strs.map { Array($0) }, 0, [])
        return res
    }

    private func backtrack(_ strs: [[Character]], _ i: Int, _ cur: [Character]) {
        if i == strs.count {
            for j in 0..<cur.count {
                let cand = String(cur[j...] + cur[..<j])
                if cand > res {
                    res = cand
                }
            }
            return
        }
        backtrack(strs, i + 1, cur + strs[i])
        backtrack(strs, i + 1, cur + strs[i].reversed())
    }
}
```

```rust
impl Solution {
    pub fn split_looped_string(strs: Vec<String>) -> String {
        let mut res = String::new();
        Self::backtrack(&strs, 0, String::new(), &mut res);
        res
    }

    fn backtrack(strs: &Vec<String>, i: usize, cur: String, res: &mut String) {
        if i == strs.len() {
            for j in 0..cur.len() {
                let cand = format!("{}{}", &cur[j..], &cur[..j]);
                if cand > *res {
                    *res = cand;
                }
            }
            return;
        }
        let rev: String = strs[i].chars().rev().collect();
        Self::backtrack(strs, i + 1, cur.clone() + &strs[i], res);
        Self::backtrack(strs, i + 1, cur + &rev, res);
    }
}
```

```typescript
class Solution {
    /**
     * @param {string[]} strs
     * @return {string}
     */
    splitLoopedString(strs: string[]): string {
        const n = strs.length;
        let res = '';

        const backtrack = (i: number, cur: string): void => {
            if (i === n) {
                for (let j = 0; j < cur.length; j++) {
                    const cand = cur.slice(j) + cur.slice(0, j);
                    if (cand > res) {
                        res = cand;
                    }
                }
                return;
            }
            backtrack(i + 1, cur + strs[i]);
            backtrack(i + 1, cur + strs[i].split('').reverse().join(''));
        };

        backtrack(0, '');
        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(2 ^ n * L ^ 2)$
- Space complexity: $O(n * L)$

> Where $n$ is the number of strings and $L$ is the total length of all the strings.

---

## 2. Greedy

### Intuition

Suppose the final cut occurs inside string `strs[i]`. Every other string `strs[k]` ($k \neq i$) remains completely intact in the resulting string, so choosing the lexicographically larger orientation between `strs[k]` and its reverse can only improve or preserve the result. Therefore, we can greedily replace every string with `max(s, reverse(s))` upfront. Only the single string being split might produce a larger prefix when reversed, so for each candidate split string `strs[i]`, we test both its maximized form and its reverse across all cut positions.

### Algorithm

1. For each string `s` in `strs`, replace it with the lexicographically larger of `s` and `reverse(s)`.
2. Initialize an empty string `res`.
3. Iterate through each index `i` from `0` to `n - 1`, treating `strs[i]` as the string containing the cut:
   - Build `rest` by concatenating `strs[i + 1:]` followed by `strs[:i]` to preserve the loop order.
   - For each orientation `s` in `[strs[i], reverse(strs[i])]`:
     - For each cut position `j` from `0` to `len(s) - 1`, form `s[j:] + rest + s[:j]` and update `res` if the candidate is lexicographically larger.
4. Return `res`.

::tabs-start

```python
class Solution:
    def splitLoopedString(self, strs: List[str]) -> str:
        strs = [max(s, s[::-1]) for s in strs]
        n = len(strs)
        res = ""

        for i in range(n):
            rest = "".join(strs[i + 1:]) + "".join(strs[:i])
            for s in (strs[i], strs[i][::-1]):
                for j in range(len(s)):
                    res = max(res, s[j:] + rest + s[:j])

        return res
```

```java
public class Solution {
    public String splitLoopedString(String[] strs) {
        int n = strs.length;
        for (int i = 0; i < n; i++) {
            String rev = new StringBuilder(strs[i]).reverse().toString();
            if (rev.compareTo(strs[i]) > 0) {
                strs[i] = rev;
            }
        }

        String res = "";
        for (int i = 0; i < n; i++) {
            StringBuilder sb = new StringBuilder();
            for (int k = i + 1; k < n; k++) {
                sb.append(strs[k]);
            }
            for (int k = 0; k < i; k++) {
                sb.append(strs[k]);
            }
            String rest = sb.toString();

            String rev = new StringBuilder(strs[i]).reverse().toString();
            for (String s : new String[] { strs[i], rev }) {
                for (int j = 0; j < s.length(); j++) {
                    String cand = s.substring(j) + rest + s.substring(0, j);
                    if (cand.compareTo(res) > 0) {
                        res = cand;
                    }
                }
            }
        }
        return res;
    }
}
```

```cpp
class Solution {
public:
    string splitLoopedString(vector<string>& strs) {
        int n = strs.size();
        for (auto& s : strs) {
            string rev(s.rbegin(), s.rend());
            s = max(s, rev);
        }

        string res;
        for (int i = 0; i < n; i++) {
            string rest;
            for (int k = i + 1; k < n; k++) {
                rest += strs[k];
            }
            for (int k = 0; k < i; k++) {
                rest += strs[k];
            }

            string rev(strs[i].rbegin(), strs[i].rend());
            for (const string& s : {strs[i], rev}) {
                for (int j = 0; j < s.size(); j++) {
                    res = max(res, s.substr(j) + rest + s.substr(0, j));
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
     * @param {string[]} strs
     * @return {string}
     */
    splitLoopedString(strs) {
        const reverse = (s) => s.split('').reverse().join('');
        strs = strs.map((s) => {
            const rev = reverse(s);
            return rev > s ? rev : s;
        });
        const n = strs.length;
        let res = '';

        for (let i = 0; i < n; i++) {
            const rest = strs.slice(i + 1).join('') + strs.slice(0, i).join('');
            for (const s of [strs[i], reverse(strs[i])]) {
                for (let j = 0; j < s.length; j++) {
                    const cand = s.slice(j) + rest + s.slice(0, j);
                    if (cand > res) {
                        res = cand;
                    }
                }
            }
        }
        return res;
    }
}
```

```csharp
public class Solution {
    public string SplitLoopedString(string[] strs) {
        int n = strs.Length;
        for (int i = 0; i < n; i++) {
            string rev = Reverse(strs[i]);
            if (string.CompareOrdinal(rev, strs[i]) > 0) {
                strs[i] = rev;
            }
        }

        string res = "";
        for (int i = 0; i < n; i++) {
            var sb = new StringBuilder();
            for (int k = i + 1; k < n; k++) {
                sb.Append(strs[k]);
            }
            for (int k = 0; k < i; k++) {
                sb.Append(strs[k]);
            }
            string rest = sb.ToString();

            foreach (string s in new string[] { strs[i], Reverse(strs[i]) }) {
                for (int j = 0; j < s.Length; j++) {
                    string cand = s.Substring(j) + rest + s.Substring(0, j);
                    if (string.CompareOrdinal(cand, res) > 0) {
                        res = cand;
                    }
                }
            }
        }
        return res;
    }

    private string Reverse(string s) {
        char[] arr = s.ToCharArray();
        Array.Reverse(arr);
        return new string(arr);
    }
}
```

```go
func splitLoopedString(strs []string) string {
    n := len(strs)
    for i, s := range strs {
        if rev := reverse(s); rev > s {
            strs[i] = rev
        }
    }

    res := ""
    for i := 0; i < n; i++ {
        rest := strings.Join(strs[i+1:], "") + strings.Join(strs[:i], "")
        for _, s := range []string{strs[i], reverse(strs[i])} {
            for j := 0; j < len(s); j++ {
                cand := s[j:] + rest + s[:j]
                if cand > res {
                    res = cand
                }
            }
        }
    }
    return res
}

func reverse(s string) string {
    b := []byte(s)
    for l, r := 0, len(b)-1; l < r; l, r = l+1, r-1 {
        b[l], b[r] = b[r], b[l]
    }
    return string(b)
}
```

```kotlin
class Solution {
    fun splitLoopedString(strs: Array<String>): String {
        val n = strs.size
        for (i in 0 until n) {
            val rev = strs[i].reversed()
            if (rev > strs[i]) {
                strs[i] = rev
            }
        }

        var res = ""
        for (i in 0 until n) {
            val sb = StringBuilder()
            for (k in i + 1 until n) {
                sb.append(strs[k])
            }
            for (k in 0 until i) {
                sb.append(strs[k])
            }
            val rest = sb.toString()

            for (s in listOf(strs[i], strs[i].reversed())) {
                for (j in s.indices) {
                    val cand = s.substring(j) + rest + s.substring(0, j)
                    if (cand > res) {
                        res = cand
                    }
                }
            }
        }
        return res
    }
}
```

```swift
class Solution {
    func splitLoopedString(_ strs: [String]) -> String {
        let strs = strs.map { s -> [UInt8] in
            let arr = Array(s.utf8)
            let rev = Array(arr.reversed())
            return arr.lexicographicallyPrecedes(rev) ? rev : arr
        }
        let n = strs.count

        var res = [UInt8]()
        for i in 0..<n {
            var rest = [UInt8]()
            for k in (i + 1)..<n {
                rest += strs[k]
            }
            for k in 0..<i {
                rest += strs[k]
            }

            for s in [strs[i], Array(strs[i].reversed())] {
                for j in 0..<s.count {
                    let cand = Array(s[j...]) + rest + Array(s[..<j])
                    if res.lexicographicallyPrecedes(cand) {
                        res = cand
                    }
                }
            }
        }
        return String(decoding: res, as: UTF8.self)
    }
}
```

```rust
impl Solution {
    pub fn split_looped_string(strs: Vec<String>) -> String {
        let strs: Vec<String> = strs
            .into_iter()
            .map(|s| {
                let rev: String = s.chars().rev().collect();
                if rev > s { rev } else { s }
            })
            .collect();
        let n = strs.len();

        let mut res = String::new();
        for i in 0..n {
            let rest = strs[i + 1..].concat() + &strs[..i].concat();
            let rev: String = strs[i].chars().rev().collect();
            for s in [&strs[i], &rev] {
                for j in 0..s.len() {
                    let cand = format!("{}{}{}", &s[j..], rest, &s[..j]);
                    if cand > res {
                        res = cand;
                    }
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
     * @param {string[]} strs
     * @return {string}
     */
    splitLoopedString(strs: string[]): string {
        const reverse = (s: string): string => s.split('').reverse().join('');
        strs = strs.map((s) => {
            const rev = reverse(s);
            return rev > s ? rev : s;
        });
        const n = strs.length;
        let res = '';

        for (let i = 0; i < n; i++) {
            const rest = strs.slice(i + 1).join('') + strs.slice(0, i).join('');
            for (const s of [strs[i], reverse(strs[i])]) {
                for (let j = 0; j < s.length; j++) {
                    const cand = s.slice(j) + rest + s.slice(0, j);
                    if (cand > res) {
                        res = cand;
                    }
                }
            }
        }
        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(L ^ 2)$
- Space complexity: $O(L)$

> Where $L$ is the total length of all the strings.

---

## Common Pitfalls

### Skipping the Reversed Orientation of the Cut String

After greedily replacing every string with `max(s, reverse(s))`, it is easy to forget to also try reversing the string where the cut is made. Because the cut moves a suffix to the front and a prefix to the back, the lexicographically smaller orientation of `strs[i]` can still produce a larger overall string (for example, `"azb"` vs. `"bza"` when cutting at `'z'`). Always evaluate both orientations for the cut string.

### Concatenating the Remaining Strings Out of Order

The strings must stay in their original cyclic order around the loop, so after `s[j:]` comes `strs[i + 1]` through `strs[n - 1]`, followed by `strs[0]` through `strs[i - 1]`, and finally `s[:j]`. Placing `strs[:i]` before `strs[i + 1:]` violates the loop order and produces invalid strings.

### Assuming Only One Cut Position Can Win

Jumping straight to the first occurrence of the maximum character in the loop can miss the optimal answer when that character appears multiple times or in both orientations of a string. Tie-breaking depends on the characters that follow the cut, so all cut positions in both orientations of each string should be considered.
