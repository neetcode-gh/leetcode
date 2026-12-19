## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Recursion** - Defining a term in terms of the previous term and stopping at a base case
- **Strings** - Reading characters by index and building a new string piece by piece
- **Run-Length Encoding** - Describing a string as groups of equal consecutive characters

---

## 1. Recursion

### Intuition

The definition is already recursive: `countAndSay(1)` is `"1"`, and every later term is the run-length encoding of the term before it. So we ask for term `n - 1` and then encode it.

To encode a string, we scan it and, for each group of equal consecutive characters, write the group's length followed by the character. For `"111221"` the groups are `111`, `22` and `1`, giving `"31"`, `"22"` and `"11"`, which join into `"312211"`.

### Algorithm

1. If `n == 1`, return `"1"`.
2. Recursively compute `prev = countAndSay(n - 1)`.
3. Create an empty builder `res` and set `i = 0`.
4. While `i < len(prev)`:
    - Set `j = i` and advance `j` while `prev[j] == prev[i]`.
    - Append `j - i` followed by `prev[i]` to `res`.
    - Set `i = j`.
5. Return `res` as a string.

::tabs-start

```python
class Solution:
    def countAndSay(self, n: int) -> str:
        if n == 1:
            return "1"

        prev = self.countAndSay(n - 1)
        res = []
        i = 0

        while i < len(prev):
            j = i
            while j < len(prev) and prev[j] == prev[i]:
                j += 1
            res.append(str(j - i) + prev[i])
            i = j

        return "".join(res)
```

```java
public class Solution {
    public String countAndSay(int n) {
        if (n == 1) {
            return "1";
        }

        String prev = countAndSay(n - 1);
        StringBuilder res = new StringBuilder();
        int i = 0;

        while (i < prev.length()) {
            int j = i;
            while (j < prev.length() && prev.charAt(j) == prev.charAt(i)) {
                j++;
            }
            res.append(j - i).append(prev.charAt(i));
            i = j;
        }

        return res.toString();
    }
}
```

```cpp
class Solution {
public:
    string countAndSay(int n) {
        if (n == 1) {
            return "1";
        }

        string prev = countAndSay(n - 1);
        string res;
        int i = 0;

        while (i < (int)prev.size()) {
            int j = i;
            while (j < (int)prev.size() && prev[j] == prev[i]) {
                j++;
            }
            res += to_string(j - i);
            res += prev[i];
            i = j;
        }

        return res;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number} n
     * @return {string}
     */
    countAndSay(n) {
        if (n === 1) {
            return "1";
        }

        const prev = this.countAndSay(n - 1);
        const res = [];
        let i = 0;

        while (i < prev.length) {
            let j = i;
            while (j < prev.length && prev[j] === prev[i]) {
                j++;
            }
            res.push((j - i) + prev[i]);
            i = j;
        }

        return res.join('');
    }
}
```

```csharp
public class Solution {
    public string CountAndSay(int n) {
        if (n == 1) {
            return "1";
        }

        string prev = CountAndSay(n - 1);
        StringBuilder res = new StringBuilder();
        int i = 0;

        while (i < prev.Length) {
            int j = i;
            while (j < prev.Length && prev[j] == prev[i]) {
                j++;
            }
            res.Append(j - i).Append(prev[i]);
            i = j;
        }

        return res.ToString();
    }
}
```

```go
func countAndSay(n int) string {
    if n == 1 {
        return "1"
    }

    prev := countAndSay(n - 1)
    var res strings.Builder
    i := 0

    for i < len(prev) {
        j := i
        for j < len(prev) && prev[j] == prev[i] {
            j++
        }
        res.WriteString(strconv.Itoa(j - i))
        res.WriteByte(prev[i])
        i = j
    }

    return res.String()
}
```

```kotlin
class Solution {
    fun countAndSay(n: Int): String {
        if (n == 1) {
            return "1"
        }

        val prev = countAndSay(n - 1)
        val res = StringBuilder()
        var i = 0

        while (i < prev.length) {
            var j = i
            while (j < prev.length && prev[j] == prev[i]) {
                j++
            }
            res.append(j - i).append(prev[i])
            i = j
        }

        return res.toString()
    }
}
```

```swift
class Solution {
    func countAndSay(_ n: Int) -> String {
        if n == 1 {
            return "1"
        }

        let prev = Array(countAndSay(n - 1))
        var res = ""
        var i = 0

        while i < prev.count {
            var j = i
            while j < prev.count && prev[j] == prev[i] {
                j += 1
            }
            res += String(j - i)
            res.append(prev[i])
            i = j
        }

        return res
    }
}
```

```rust
impl Solution {
    pub fn count_and_say(n: i32) -> String {
        if n == 1 {
            return "1".to_string();
        }

        let prev = Self::count_and_say(n - 1);
        let chars = prev.as_bytes();
        let mut res = String::new();
        let mut i = 0;

        while i < chars.len() {
            let mut j = i;
            while j < chars.len() && chars[j] == chars[i] {
                j += 1;
            }
            res.push_str(&(j - i).to_string());
            res.push(chars[i] as char);
            i = j;
        }

        res
    }
}
```

```typescript
class Solution {
    /**
     * @param {number} n
     * @return {string}
     */
    countAndSay(n: number): string {
        if (n === 1) {
            return "1";
        }

        const prev = this.countAndSay(n - 1);
        const res: string[] = [];
        let i = 0;

        while (i < prev.length) {
            let j = i;
            while (j < prev.length && prev[j] === prev[i]) {
                j++;
            }
            res.push((j - i) + prev[i]);
            i = j;
        }

        return res.join('');
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(m)$
- Space complexity: $O(m)$

> Where $m$ is the total length of the terms produced, which is dominated by the length of the $n$-th term. The terms grow by a factor of roughly $1.3$ each step, so $m$ is exponential in $n$. The recursion depth is $n$, and the stored strings take $O(m)$ space.

---

## 2. Iteration

### Intuition

The recursion only ever uses the previous term, so we can build the sequence forward in a loop. Start with `res = "1"` and apply the encoding step `n - 1` times, replacing `res` with its encoding each time. This avoids the call stack and keeps only the current term in memory.

### Algorithm

1. Initialize `res = "1"`.
2. Repeat `n - 1` times:
    - Create an empty builder `next` and set `i = 0`.
    - While `i < len(res)`, find the end `j` of the group that starts at `i`, append `j - i` followed by `res[i]` to `next`, and set `i = j`.
    - Set `res = next`.
3. Return `res`.

::tabs-start

```python
class Solution:
    def countAndSay(self, n: int) -> str:
        res = "1"

        for _ in range(n - 1):
            parts = []
            i = 0

            while i < len(res):
                j = i
                while j < len(res) and res[j] == res[i]:
                    j += 1
                parts.append(str(j - i) + res[i])
                i = j

            res = "".join(parts)

        return res
```

```java
public class Solution {
    public String countAndSay(int n) {
        String res = "1";

        for (int k = 1; k < n; k++) {
            StringBuilder next = new StringBuilder();
            int i = 0;

            while (i < res.length()) {
                int j = i;
                while (j < res.length() && res.charAt(j) == res.charAt(i)) {
                    j++;
                }
                next.append(j - i).append(res.charAt(i));
                i = j;
            }

            res = next.toString();
        }

        return res;
    }
}
```

```cpp
class Solution {
public:
    string countAndSay(int n) {
        string res = "1";

        for (int k = 1; k < n; k++) {
            string next;
            int i = 0;

            while (i < (int)res.size()) {
                int j = i;
                while (j < (int)res.size() && res[j] == res[i]) {
                    j++;
                }
                next += to_string(j - i);
                next += res[i];
                i = j;
            }

            res = next;
        }

        return res;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number} n
     * @return {string}
     */
    countAndSay(n) {
        let res = "1";

        for (let k = 1; k < n; k++) {
            const parts = [];
            let i = 0;

            while (i < res.length) {
                let j = i;
                while (j < res.length && res[j] === res[i]) {
                    j++;
                }
                parts.push((j - i) + res[i]);
                i = j;
            }

            res = parts.join('');
        }

        return res;
    }
}
```

```csharp
public class Solution {
    public string CountAndSay(int n) {
        string res = "1";

        for (int k = 1; k < n; k++) {
            StringBuilder next = new StringBuilder();
            int i = 0;

            while (i < res.Length) {
                int j = i;
                while (j < res.Length && res[j] == res[i]) {
                    j++;
                }
                next.Append(j - i).Append(res[i]);
                i = j;
            }

            res = next.ToString();
        }

        return res;
    }
}
```

```go
func countAndSay(n int) string {
    res := "1"

    for k := 1; k < n; k++ {
        var next strings.Builder
        i := 0

        for i < len(res) {
            j := i
            for j < len(res) && res[j] == res[i] {
                j++
            }
            next.WriteString(strconv.Itoa(j - i))
            next.WriteByte(res[i])
            i = j
        }

        res = next.String()
    }

    return res
}
```

```kotlin
class Solution {
    fun countAndSay(n: Int): String {
        var res = "1"

        for (k in 1 until n) {
            val next = StringBuilder()
            var i = 0

            while (i < res.length) {
                var j = i
                while (j < res.length && res[j] == res[i]) {
                    j++
                }
                next.append(j - i).append(res[i])
                i = j
            }

            res = next.toString()
        }

        return res
    }
}
```

```swift
class Solution {
    func countAndSay(_ n: Int) -> String {
        var res = "1"

        for _ in 1..<max(n, 1) {
            let chars = Array(res)
            var next = ""
            var i = 0

            while i < chars.count {
                var j = i
                while j < chars.count && chars[j] == chars[i] {
                    j += 1
                }
                next += String(j - i)
                next.append(chars[i])
                i = j
            }

            res = next
        }

        return res
    }
}
```

```rust
impl Solution {
    pub fn count_and_say(n: i32) -> String {
        let mut res = String::from("1");

        for _ in 1..n {
            let chars = res.as_bytes();
            let mut next = String::new();
            let mut i = 0;

            while i < chars.len() {
                let mut j = i;
                while j < chars.len() && chars[j] == chars[i] {
                    j += 1;
                }
                next.push_str(&(j - i).to_string());
                next.push(chars[i] as char);
                i = j;
            }

            res = next;
        }

        res
    }
}
```

```typescript
class Solution {
    /**
     * @param {number} n
     * @return {string}
     */
    countAndSay(n: number): string {
        let res = "1";

        for (let k = 1; k < n; k++) {
            const parts: string[] = [];
            let i = 0;

            while (i < res.length) {
                let j = i;
                while (j < res.length && res[j] === res[i]) {
                    j++;
                }
                parts.push((j - i) + res[i]);
                i = j;
            }

            res = parts.join('');
        }

        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(m)$
- Space complexity: $O(m)$

> Where $m$ is the total length of the terms produced, which is dominated by the length of the $n$-th term and grows exponentially with $n$.

---

## Common Pitfalls

### Off-by-One in the Number of Rounds

Term `1` is `"1"` already, so term `n` needs only `n - 1` encoding rounds. Looping `n` times returns the term after the one requested.

### Missing the Last Group

When scanning for the end of a group, check `j < len` before reading `s[j]`. Otherwise the final group either reads past the end of the string or is never written.

### Describing the Whole String as One Group

Groups are runs of consecutive equal characters, not counts of each digit across the string. `"1211"` is read as `"1"`, `"2"`, `"11"` giving `"111221"`. Counting all the `1`s together would give `"3112"` instead.

### Concatenating Counts and Digits Wrongly

The count comes first and the digit second, and the count is written as a decimal number, not a character code. In languages where adding a number to a character performs arithmetic, convert the count to a string first.
