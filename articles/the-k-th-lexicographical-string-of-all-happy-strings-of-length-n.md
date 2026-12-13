## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Backtracking** - Building strings character by character and undoing choices upon returning from recursive calls
- **Lexicographical Ordering** - Generating candidates in alphabetical order (`'a'`, `'b'`, `'c'`) so results naturally appear sorted
- **Combinatorics & Powers of Two** - Counting valid strings with fixed prefixes to skip entire blocks directly

---

## 1. Backtracking

### Intuition

A happy string only uses `'a'`, `'b'`, and `'c'`, with no two adjacent characters equal. Because `n` is at most `10`, there are at most $3 \cdot 2^{9} = 1536$ happy strings in total.

If we build strings from left to right and always try `'a'`, `'b'`, and `'c'` in alphabetical order (skipping whichever letter matches the previous character), a standard backtracking search visits every happy string in exact lexicographical order. We can collect all of them and return the `k`-th one (1-indexed), or `""` if fewer than `k` strings exist.

### Algorithm

1. Initialize an empty list `res` to store all happy strings and a buffer `cur` for the string currently being built.
2. Define a recursive function `backtrack()`:
   - If `cur` has length `n`, append it to `res` and return.
   - Loop through `'a'`, `'b'`, `'c'`:
     - If `cur` is non-empty and its last character equals `c`, skip `c`.
     - Append `c` to `cur`, recurse, then remove the last character from `cur`.
3. Call `backtrack()`.
4. If `k <= len(res)`, return `res[k - 1]`; otherwise return `""`.

::tabs-start

```python
class Solution:
    def getHappyString(self, n: int, k: int) -> str:
        res = []
        cur = []

        def backtrack():
            if len(cur) == n:
                res.append("".join(cur))
                return
            for c in "abc":
                if cur and cur[-1] == c:
                    continue
                cur.append(c)
                backtrack()
                cur.pop()

        backtrack()
        return res[k - 1] if k <= len(res) else ""
```

```java
public class Solution {
    public String getHappyString(int n, int k) {
        List<String> res = new ArrayList<>();
        StringBuilder cur = new StringBuilder();
        backtrack(n, cur, res);
        return k <= res.size() ? res.get(k - 1) : "";
    }

    private void backtrack(int n, StringBuilder cur, List<String> res) {
        if (cur.length() == n) {
            res.add(cur.toString());
            return;
        }
        for (char c = 'a'; c <= 'c'; c++) {
            if (cur.length() > 0 && cur.charAt(cur.length() - 1) == c) {
                continue;
            }
            cur.append(c);
            backtrack(n, cur, res);
            cur.deleteCharAt(cur.length() - 1);
        }
    }
}
```

```cpp
class Solution {
public:
    string getHappyString(int n, int k) {
        vector<string> res;
        string cur;
        backtrack(n, cur, res);
        return k <= (int)res.size() ? res[k - 1] : "";
    }

private:
    void backtrack(int n, string& cur, vector<string>& res) {
        if ((int)cur.size() == n) {
            res.push_back(cur);
            return;
        }
        for (char c = 'a'; c <= 'c'; c++) {
            if (!cur.empty() && cur.back() == c) {
                continue;
            }
            cur.push_back(c);
            backtrack(n, cur, res);
            cur.pop_back();
        }
    }
};
```

```javascript
class Solution {
    /**
     * @param {number} n
     * @param {number} k
     * @return {string}
     */
    getHappyString(n, k) {
        const res = [];
        const cur = [];

        const backtrack = () => {
            if (cur.length === n) {
                res.push(cur.join(''));
                return;
            }
            for (const c of 'abc') {
                if (cur.length > 0 && cur[cur.length - 1] === c) {
                    continue;
                }
                cur.push(c);
                backtrack();
                cur.pop();
            }
        };

        backtrack();
        return k <= res.length ? res[k - 1] : '';
    }
}
```

```csharp
public class Solution {
    public string GetHappyString(int n, int k) {
        var res = new List<string>();
        var cur = new StringBuilder();

        void Backtrack() {
            if (cur.Length == n) {
                res.Add(cur.ToString());
                return;
            }
            foreach (char c in "abc") {
                if (cur.Length > 0 && cur[cur.Length - 1] == c) {
                    continue;
                }
                cur.Append(c);
                Backtrack();
                cur.Length--;
            }
        }

        Backtrack();
        return k <= res.Count ? res[k - 1] : "";
    }
}
```

```go
func getHappyString(n int, k int) string {
    var res []string
    cur := make([]byte, 0, n)

    var backtrack func()
    backtrack = func() {
        if len(cur) == n {
            res = append(res, string(cur))
            return
        }
        for _, c := range []byte("abc") {
            if len(cur) > 0 && cur[len(cur)-1] == c {
                continue
            }
            cur = append(cur, c)
            backtrack()
            cur = cur[:len(cur)-1]
        }
    }

    backtrack()
    if k <= len(res) {
        return res[k-1]
    }
    return ""
}
```

```kotlin
class Solution {
    fun getHappyString(n: Int, k: Int): String {
        val res = mutableListOf<String>()
        val cur = StringBuilder()

        fun backtrack() {
            if (cur.length == n) {
                res.add(cur.toString())
                return
            }
            for (c in 'a'..'c') {
                if (cur.isNotEmpty() && cur[cur.length - 1] == c) {
                    continue
                }
                cur.append(c)
                backtrack()
                cur.setLength(cur.length - 1)
            }
        }

        backtrack()
        return if (k <= res.size) res[k - 1] else ""
    }
}
```

```swift
class Solution {
    func getHappyString(_ n: Int, _ k: Int) -> String {
        var res = [String]()
        var cur = [Character]()

        func backtrack() {
            if cur.count == n {
                res.append(String(cur))
                return
            }
            for c in "abc" {
                if let last = cur.last, last == c {
                    continue
                }
                cur.append(c)
                backtrack()
                cur.removeLast()
            }
        }

        backtrack()
        return k <= res.count ? res[k - 1] : ""
    }
}
```

```rust
impl Solution {
    pub fn get_happy_string(n: i32, k: i32) -> String {
        let n = n as usize;
        let k = k as usize;
        let mut res = Vec::new();
        let mut cur = Vec::with_capacity(n);

        fn backtrack(n: usize, cur: &mut Vec<u8>, res: &mut Vec<String>) {
            if cur.len() == n {
                res.push(String::from_utf8(cur.clone()).unwrap());
                return;
            }
            for &c in b"abc" {
                if cur.last() == Some(&c) {
                    continue;
                }
                cur.push(c);
                backtrack(n, cur, res);
                cur.pop();
            }
        }

        backtrack(n, &mut cur, &mut res);
        if k <= res.len() {
            res[k - 1].clone()
        } else {
            String::new()
        }
    }
}
```

```typescript
class Solution {
    /**
     * @param {number} n
     * @param {number} k
     * @return {string}
     */
    getHappyString(n: number, k: number): string {
        const res: string[] = [];
        const cur: string[] = [];

        const backtrack = (): void => {
            if (cur.length === n) {
                res.push(cur.join(''));
                return;
            }
            for (const c of 'abc') {
                if (cur.length > 0 && cur[cur.length - 1] === c) {
                    continue;
                }
                cur.push(c);
                backtrack();
                cur.pop();
            }
        };

        backtrack();
        return k <= res.length ? res[k - 1] : '';
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n \cdot 2^n)$
- Space complexity: $O(n \cdot 2^n)$

> Where $n$ is the length of each happy string. There are $3 \cdot 2^{n - 1}$ happy strings, and constructing and storing each takes $O(n)$ time and space.

---

## 2. Backtracking with Early Stopping

### Intuition

We do not need to store every happy string or keep exploring once the `k`-th string is found. First, we can immediately check whether `k` exceeds the total number of happy strings, $3 \cdot 2^{n - 1}$, and return `""` if so.

Otherwise, during lexicographical backtracking, we only increment a counter each time a complete string of length `n` is reached. The moment the counter equals `k`, we record the answer and terminate all remaining recursive calls.

### Algorithm

1. If $k > 3 \cdot 2^{n - 1}$, return `""` immediately.
2. Maintain a counter `count = 0`, an empty string `ans = ""`, and a character buffer `cur`.
3. Define `backtrack()`:
   - If `ans` is already found, return immediately.
   - If `cur` has length `n`:
     - Increment `count`.
     - If `count == k`, store `cur` as `ans`.
     - Return.
   - Loop through `'a'`, `'b'`, `'c'`:
     - Skip `c` if it equals the last character in `cur`.
     - Append `c`, recurse, and pop `c`.
4. Return `ans`.

::tabs-start

```python
class Solution:
    def getHappyString(self, n: int, k: int) -> str:
        if k > 3 * (1 << (n - 1)):
            return ""

        count = 0
        ans = ""
        cur = []

        def backtrack():
            nonlocal count, ans
            if ans:
                return
            if len(cur) == n:
                count += 1
                if count == k:
                    ans = "".join(cur)
                return
            for c in "abc":
                if cur and cur[-1] == c:
                    continue
                cur.append(c)
                backtrack()
                cur.pop()

        backtrack()
        return ans
```

```java
public class Solution {
    public String getHappyString(int n, int k) {
        if (k > 3 * (1 << (n - 1))) {
            return "";
        }
        int[] count = new int[1];
        String[] ans = new String[]{""};
        StringBuilder cur = new StringBuilder();
        backtrack(n, k, cur, count, ans);
        return ans[0];
    }

    private void backtrack(int n, int k, StringBuilder cur, int[] count, String[] ans) {
        if (!ans[0].isEmpty()) {
            return;
        }
        if (cur.length() == n) {
            count[0]++;
            if (count[0] == k) {
                ans[0] = cur.toString();
            }
            return;
        }
        for (char c = 'a'; c <= 'c'; c++) {
            if (cur.length() > 0 && cur.charAt(cur.length() - 1) == c) {
                continue;
            }
            cur.append(c);
            backtrack(n, k, cur, count, ans);
            cur.deleteCharAt(cur.length() - 1);
        }
    }
}
```

```cpp
class Solution {
public:
    string getHappyString(int n, int k) {
        if (k > 3 * (1 << (n - 1))) {
            return "";
        }
        int count = 0;
        string ans;
        string cur;
        backtrack(n, k, cur, count, ans);
        return ans;
    }

private:
    void backtrack(int n, int k, string& cur, int& count, string& ans) {
        if (!ans.empty()) {
            return;
        }
        if ((int)cur.size() == n) {
            if (++count == k) {
                ans = cur;
            }
            return;
        }
        for (char c = 'a'; c <= 'c'; c++) {
            if (!cur.empty() && cur.back() == c) {
                continue;
            }
            cur.push_back(c);
            backtrack(n, k, cur, count, ans);
            cur.pop_back();
        }
    }
};
```

```javascript
class Solution {
    /**
     * @param {number} n
     * @param {number} k
     * @return {string}
     */
    getHappyString(n, k) {
        if (k > 3 * (1 << (n - 1))) {
            return '';
        }

        let count = 0;
        let ans = '';
        const cur = [];

        const backtrack = () => {
            if (ans) return;
            if (cur.length === n) {
                count++;
                if (count === k) {
                    ans = cur.join('');
                }
                return;
            }
            for (const c of 'abc') {
                if (cur.length > 0 && cur[cur.length - 1] === c) {
                    continue;
                }
                cur.push(c);
                backtrack();
                cur.pop();
            }
        };

        backtrack();
        return ans;
    }
}
```

```csharp
public class Solution {
    public string GetHappyString(int n, int k) {
        if (k > 3 * (1 << (n - 1))) {
            return "";
        }

        int count = 0;
        string ans = "";
        var cur = new StringBuilder();

        void Backtrack() {
            if (ans.Length > 0) return;
            if (cur.Length == n) {
                count++;
                if (count == k) {
                    ans = cur.ToString();
                }
                return;
            }
            foreach (char c in "abc") {
                if (cur.Length > 0 && cur[cur.Length - 1] == c) {
                    continue;
                }
                cur.Append(c);
                Backtrack();
                cur.Length--;
            }
        }

        Backtrack();
        return ans;
    }
}
```

```go
func getHappyString(n int, k int) string {
    if k > 3*(1<<(n-1)) {
        return ""
    }

    count := 0
    ans := ""
    cur := make([]byte, 0, n)

    var backtrack func()
    backtrack = func() {
        if ans != "" {
            return
        }
        if len(cur) == n {
            count++
            if count == k {
                ans = string(cur)
            }
            return
        }
        for _, c := range []byte("abc") {
            if len(cur) > 0 && cur[len(cur)-1] == c {
                continue
            }
            cur = append(cur, c)
            backtrack()
            cur = cur[:len(cur)-1]
        }
    }

    backtrack()
    return ans
}
```

```kotlin
class Solution {
    fun getHappyString(n: Int, k: Int): String {
        if (k > 3 * (1 shl (n - 1))) {
            return ""
        }

        var count = 0
        var ans = ""
        val cur = StringBuilder()

        fun backtrack() {
            if (ans.isNotEmpty()) return
            if (cur.length == n) {
                count++
                if (count == k) {
                    ans = cur.toString()
                }
                return
            }
            for (c in 'a'..'c') {
                if (cur.isNotEmpty() && cur[cur.length - 1] == c) {
                    continue
                }
                cur.append(c)
                backtrack()
                cur.setLength(cur.length - 1)
            }
        }

        backtrack()
        return ans
    }
}
```

```swift
class Solution {
    func getHappyString(_ n: Int, _ k: Int) -> String {
        if k > 3 * (1 << (n - 1)) {
            return ""
        }

        var count = 0
        var ans = ""
        var cur = [Character]()

        func backtrack() {
            if !ans.isEmpty { return }
            if cur.count == n {
                count += 1
                if count == k {
                    ans = String(cur)
                }
                return
            }
            for c in "abc" {
                if let last = cur.last, last == c {
                    continue
                }
                cur.append(c)
                backtrack()
                cur.removeLast()
            }
        }

        backtrack()
        return ans
    }
}
```

```rust
impl Solution {
    pub fn get_happy_string(n: i32, k: i32) -> String {
        if k > 3 * (1 << (n - 1)) {
            return String::new();
        }
        let n = n as usize;
        let mut count = 0;
        let mut ans = String::new();
        let mut cur = Vec::with_capacity(n);

        fn backtrack(n: usize, k: i32, cur: &mut Vec<u8>, count: &mut i32, ans: &mut String) {
            if !ans.is_empty() {
                return;
            }
            if cur.len() == n {
                *count += 1;
                if *count == k {
                    *ans = String::from_utf8(cur.clone()).unwrap();
                }
                return;
            }
            for &c in b"abc" {
                if cur.last() == Some(&c) {
                    continue;
                }
                cur.push(c);
                backtrack(n, k, cur, count, ans);
                cur.pop();
            }
        }

        backtrack(n, k, &mut cur, &mut count, &mut ans);
        ans
    }
}
```

```typescript
class Solution {
    /**
     * @param {number} n
     * @param {number} k
     * @return {string}
     */
    getHappyString(n: number, k: number): string {
        if (k > 3 * (1 << (n - 1))) {
            return '';
        }

        let count = 0;
        let ans = '';
        const cur: string[] = [];

        const backtrack = (): void => {
            if (ans) return;
            if (cur.length === n) {
                count++;
                if (count === k) {
                    ans = cur.join('');
                }
                return;
            }
            for (const c of 'abc') {
                if (cur.length > 0 && cur[cur.length - 1] === c) {
                    continue;
                }
                cur.push(c);
                backtrack();
                cur.pop();
            }
        };

        backtrack();
        return ans;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n + k)$
- Space complexity: $O(n)$

> Where $n$ is the target string length and $k$ is the 1-based index. After checking that $k \le 3 \cdot 2^{n - 1}$, the DFS visits at most $O(n + k)$ tree nodes before reaching the $k$-th leaf and copies the result once in $O(n)$ time.

---

## 3. Combinatorics (Direct Construction)

### Intuition

The decision tree of happy strings is completely symmetric. For the first position, we have `3` choices (`'a'`, `'b'`, `'c'`), and for every subsequent position, we have exactly `2` choices (the two characters different from the previous one).

Therefore, at position `i` (`0 <= i < n`), each valid choice of character forms a contiguous lexicographical block of $2^{n - i - 1}$ happy strings. Instead of exploring branches one by one, we can compare `k` against this block size: if `k` is larger than the block, subtract the block size from `k` and try the next valid letter; otherwise, lock in the current letter and move to position `i + 1`.

### Algorithm

1. Compute the total number of happy strings: `total = 3 * (1 << (n - 1))`. If `k > total`, return `""`.
2. Initialize an empty string builder `ans`.
3. For each position `i` from `0` to `n - 1`:
   - Compute `block = 1 << (n - i - 1)`.
   - Iterate `c` through `'a'`, `'b'`, `'c'`:
     - If `i > 0` and `c` equals the previous character in `ans`, continue.
     - If `k > block`, subtract `block` from `k`.
     - Otherwise, append `c` to `ans` and break out of the inner loop.
4. Return `ans`.

::tabs-start

```python
class Solution:
    def getHappyString(self, n: int, k: int) -> str:
        if k > 3 * (1 << (n - 1)):
            return ""

        ans = []
        for i in range(n):
            block = 1 << (n - i - 1)
            for c in "abc":
                if ans and c == ans[-1]:
                    continue
                if k > block:
                    k -= block
                else:
                    ans.append(c)
                    break

        return "".join(ans)
```

```java
public class Solution {
    public String getHappyString(int n, int k) {
        if (k > 3 * (1 << (n - 1))) {
            return "";
        }

        StringBuilder ans = new StringBuilder();
        for (int i = 0; i < n; i++) {
            int block = 1 << (n - i - 1);
            for (char c = 'a'; c <= 'c'; c++) {
                if (i > 0 && c == ans.charAt(i - 1)) {
                    continue;
                }
                if (k > block) {
                    k -= block;
                } else {
                    ans.append(c);
                    break;
                }
            }
        }

        return ans.toString();
    }
}
```

```cpp
class Solution {
public:
    string getHappyString(int n, int k) {
        if (k > 3 * (1 << (n - 1))) {
            return "";
        }

        string ans;
        for (int i = 0; i < n; i++) {
            int block = 1 << (n - i - 1);
            for (char c = 'a'; c <= 'c'; c++) {
                if (i > 0 && c == ans.back()) {
                    continue;
                }
                if (k > block) {
                    k -= block;
                } else {
                    ans.push_back(c);
                    break;
                }
            }
        }

        return ans;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number} n
     * @param {number} k
     * @return {string}
     */
    getHappyString(n, k) {
        if (k > 3 * (1 << (n - 1))) {
            return '';
        }

        let ans = '';
        for (let i = 0; i < n; i++) {
            const block = 1 << (n - i - 1);
            for (const c of 'abc') {
                if (i > 0 && c === ans[i - 1]) {
                    continue;
                }
                if (k > block) {
                    k -= block;
                } else {
                    ans += c;
                    break;
                }
            }
        }

        return ans;
    }
}
```

```csharp
public class Solution {
    public string GetHappyString(int n, int k) {
        if (k > 3 * (1 << (n - 1))) {
            return "";
        }

        var ans = new StringBuilder();
        for (int i = 0; i < n; i++) {
            int block = 1 << (n - i - 1);
            foreach (char c in "abc") {
                if (i > 0 && c == ans[i - 1]) {
                    continue;
                }
                if (k > block) {
                    k -= block;
                } else {
                    ans.Append(c);
                    break;
                }
            }
        }

        return ans.ToString();
    }
}
```

```go
func getHappyString(n int, k int) string {
    if k > 3*(1<<(n-1)) {
        return ""
    }

    ans := make([]byte, 0, n)
    for i := 0; i < n; i++ {
        block := 1 << (n - i - 1)
        for _, c := range []byte("abc") {
            if i > 0 && c == ans[i-1] {
                continue
            }
            if k > block {
                k -= block
            } else {
                ans = append(ans, c)
                break
            }
        }
    }

    return string(ans)
}
```

```kotlin
class Solution {
    fun getHappyString(n: Int, k: Int): String {
        if (k > 3 * (1 shl (n - 1))) {
            return ""
        }

        var rank = k
        val ans = StringBuilder()
        for (i in 0 until n) {
            val block = 1 shl (n - i - 1)
            for (c in 'a'..'c') {
                if (i > 0 && c == ans[i - 1]) {
                    continue
                }
                if (rank > block) {
                    rank -= block
                } else {
                    ans.append(c)
                    break
                }
            }
        }

        return ans.toString()
    }
}
```

```swift
class Solution {
    func getHappyString(_ n: Int, _ k: Int) -> String {
        if k > 3 * (1 << (n - 1)) {
            return ""
        }

        var rank = k
        var ans = [Character]()
        for i in 0..<n {
            let block = 1 << (n - i - 1)
            for c in "abc" {
                if i > 0 && c == ans[i - 1] {
                    continue
                }
                if rank > block {
                    rank -= block
                } else {
                    ans.append(c)
                    break
                }
            }
        }

        return String(ans)
    }
}
```

```rust
impl Solution {
    pub fn get_happy_string(n: i32, k: i32) -> String {
        if k > 3 * (1 << (n - 1)) {
            return String::new();
        }

        let mut rank = k;
        let n = n as usize;
        let mut ans = Vec::with_capacity(n);
        for i in 0..n {
            let block = 1 << (n - i - 1);
            for &c in b"abc" {
                if i > 0 && c == ans[i - 1] {
                    continue;
                }
                if rank > block {
                    rank -= block;
                } else {
                    ans.push(c);
                    break;
                }
            }
        }

        String::from_utf8(ans).unwrap()
    }
}
```

```typescript
class Solution {
    /**
     * @param {number} n
     * @param {number} k
     * @return {string}
     */
    getHappyString(n: number, k: number): string {
        if (k > 3 * (1 << (n - 1))) {
            return '';
        }

        let ans = '';
        for (let i = 0; i < n; i++) {
            const block = 1 << (n - i - 1);
            for (const c of 'abc') {
                if (i > 0 && c === ans[i - 1]) {
                    continue;
                }
                if (k > block) {
                    k -= block;
                } else {
                    ans += c;
                    break;
                }
            }
        }

        return ans;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n)$
- Space complexity: $O(1)$ extra space, $O(n)$ for the output string

> Where $n$ is the length of the happy string. Each position checks at most 3 characters in constant time.

---

## Common Pitfalls

### Off-by-One Errors with 1-Indexed `k`

The position `k` is 1-indexed, not 0-indexed. When indexing into a collected list, remember to access `res[k - 1]`; in the combinatorics approach, compare strictly with `k > block` (not `k >= block`) so that the last element of a block (`k == block`) selects the current character rather than skipping to the next one.

### Miscounting the Total Number of Happy Strings

Only the first position has 3 choices; every subsequent position has 2 choices because it cannot match the previous character. The total count is $3 \cdot 2^{n - 1}$, not $3^n$ or $2^n$, and checking `k > 3 * (1 << (n - 1))` ensures out-of-range queries return `""` instead of producing a malformed string.
