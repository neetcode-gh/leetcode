## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Backtracking** - Building an expression one choice at a time and undoing the choice after exploring it
- **Operator Precedence** - Knowing that `*` binds tighter than `+` and `-`, so an expression is a sum of products
- **Strings and Number Parsing** - Splitting digits into operands and rejecting operands with leading zeros

---

## 1. Backtracking and Evaluate Each Expression

### Intuition

Between every two neighboring digits we have four choices: join them, or place `+`, `-` or `*`. With at most `10` digits there are at most $4^9$ ways to fill the gaps, so we can simply build every candidate expression and check each one.

We build the expression operand by operand. At position `i` we pick the end `j` of the next operand `num[i:j]`. If that operand starts with `0` and has more than one digit, it has a leading zero, so we stop extending it. For the first operand there is no operator before it. For every later operand we try `+`, `-` and `*` in front of it.

Once all digits are used, we evaluate the finished string from scratch: `*` binds tighter, so we keep the current product `term`, and add it to `total` (with its sign) whenever a `+` or `-` starts a new term. If the result equals `target`, we keep the expression.

### Algorithm

1. Define `evaluate(expr)`:
    - Keep `total`, the current `term`, its `sign`, and the last operator `op`, starting with `op = '+'`.
    - Read each number in `expr`. If `op` is `*`, multiply `term` by it. Otherwise add `sign * term` to `total`, set `term` to the number and set `sign` from `op`.
    - Return `total + sign * term`.
2. Define `backtrack(i, path)` where `path` is the expression built so far from `num[0:i]`.
3. If `i == n`, evaluate `path` and add it to the result when it equals `target`.
4. Otherwise, for each end `j` from `i + 1` to `n`:
    - If `j > i + 1` and `num[i] == '0'`, stop, since the operand would have a leading zero.
    - Let `text = num[i:j]`.
    - If `i == 0`, recurse with `path = text`.
    - Otherwise recurse three times, with `path + '+' + text`, `path + '-' + text` and `path + '*' + text`.
5. Call `backtrack(0, '')` and return the result.

::tabs-start

```python
class Solution:
    def addOperators(self, num: str, target: int) -> List[str]:
        res = []
        n = len(num)

        def evaluate(expr):
            total, term, sign, op = 0, 0, 1, '+'
            i = 0
            while i < len(expr):
                j = i
                while j < len(expr) and expr[j].isdigit():
                    j += 1
                val = int(expr[i:j])
                if op == '*':
                    term *= val
                else:
                    total += sign * term
                    term = val
                    sign = 1 if op == '+' else -1
                if j < len(expr):
                    op = expr[j]
                i = j + 1
            return total + sign * term

        def backtrack(i, path):
            if i == n:
                if evaluate(path) == target:
                    res.append(path)
                return
            for j in range(i + 1, n + 1):
                if j > i + 1 and num[i] == '0':
                    break
                text = num[i:j]
                if i == 0:
                    backtrack(j, text)
                else:
                    backtrack(j, path + '+' + text)
                    backtrack(j, path + '-' + text)
                    backtrack(j, path + '*' + text)

        backtrack(0, '')
        return res
```

```java
public class Solution {
    public List<String> addOperators(String num, int target) {
        List<String> res = new ArrayList<>();
        backtrack(num, target, 0, "", res);
        return res;
    }

    private void backtrack(String num, long target, int i, String path, List<String> res) {
        if (i == num.length()) {
            if (evaluate(path) == target) {
                res.add(path);
            }
            return;
        }
        for (int j = i + 1; j <= num.length(); j++) {
            if (j > i + 1 && num.charAt(i) == '0') {
                break;
            }
            String text = num.substring(i, j);
            if (i == 0) {
                backtrack(num, target, j, text, res);
            } else {
                backtrack(num, target, j, path + "+" + text, res);
                backtrack(num, target, j, path + "-" + text, res);
                backtrack(num, target, j, path + "*" + text, res);
            }
        }
    }

    private long evaluate(String expr) {
        long total = 0, term = 0, sign = 1;
        char op = '+';
        int i = 0;
        while (i < expr.length()) {
            int j = i;
            while (j < expr.length() && Character.isDigit(expr.charAt(j))) {
                j++;
            }
            long val = Long.parseLong(expr.substring(i, j));
            if (op == '*') {
                term *= val;
            } else {
                total += sign * term;
                term = val;
                sign = op == '+' ? 1 : -1;
            }
            if (j < expr.length()) {
                op = expr.charAt(j);
            }
            i = j + 1;
        }
        return total + sign * term;
    }
}
```

```cpp
class Solution {
public:
    vector<string> addOperators(string num, int target) {
        vector<string> res;
        backtrack(num, target, 0, "", res);
        return res;
    }

private:
    void backtrack(const string& num, long long target, int i, const string& path, vector<string>& res) {
        int n = num.size();
        if (i == n) {
            if (evaluate(path) == target) {
                res.push_back(path);
            }
            return;
        }
        for (int j = i + 1; j <= n; j++) {
            if (j > i + 1 && num[i] == '0') {
                break;
            }
            string text = num.substr(i, j - i);
            if (i == 0) {
                backtrack(num, target, j, text, res);
            } else {
                backtrack(num, target, j, path + "+" + text, res);
                backtrack(num, target, j, path + "-" + text, res);
                backtrack(num, target, j, path + "*" + text, res);
            }
        }
    }

    long long evaluate(const string& expr) {
        long long total = 0, term = 0, sign = 1;
        char op = '+';
        int i = 0, m = expr.size();
        while (i < m) {
            int j = i;
            long long val = 0;
            while (j < m && isdigit(expr[j])) {
                val = val * 10 + (expr[j] - '0');
                j++;
            }
            if (op == '*') {
                term *= val;
            } else {
                total += sign * term;
                term = val;
                sign = op == '+' ? 1 : -1;
            }
            if (j < m) {
                op = expr[j];
            }
            i = j + 1;
        }
        return total + sign * term;
    }
};
```

```javascript
class Solution {
    /**
     * @param {string} num
     * @param {number} target
     * @return {string[]}
     */
    addOperators(num, target) {
        const res = [];
        const n = num.length;

        const evaluate = (expr) => {
            let total = 0;
            let term = 0;
            let sign = 1;
            let op = '+';
            let i = 0;
            while (i < expr.length) {
                let j = i;
                while (j < expr.length && expr[j] >= '0' && expr[j] <= '9') {
                    j++;
                }
                const val = Number(expr.slice(i, j));
                if (op === '*') {
                    term *= val;
                } else {
                    total += sign * term;
                    term = val;
                    sign = op === '+' ? 1 : -1;
                }
                if (j < expr.length) {
                    op = expr[j];
                }
                i = j + 1;
            }
            return total + sign * term;
        };

        const backtrack = (i, path) => {
            if (i === n) {
                if (evaluate(path) === target) {
                    res.push(path);
                }
                return;
            }
            for (let j = i + 1; j <= n; j++) {
                if (j > i + 1 && num[i] === '0') {
                    break;
                }
                const text = num.slice(i, j);
                if (i === 0) {
                    backtrack(j, text);
                } else {
                    backtrack(j, path + '+' + text);
                    backtrack(j, path + '-' + text);
                    backtrack(j, path + '*' + text);
                }
            }
        };

        backtrack(0, '');
        return res;
    }
}
```

```csharp
public class Solution {
    public IList<string> AddOperators(string num, int target) {
        List<string> res = new List<string>();
        Backtrack(num, target, 0, "", res);
        return res;
    }

    private void Backtrack(string num, long target, int i, string path, List<string> res) {
        if (i == num.Length) {
            if (Evaluate(path) == target) {
                res.Add(path);
            }
            return;
        }
        for (int j = i + 1; j <= num.Length; j++) {
            if (j > i + 1 && num[i] == '0') {
                break;
            }
            string text = num.Substring(i, j - i);
            if (i == 0) {
                Backtrack(num, target, j, text, res);
            } else {
                Backtrack(num, target, j, path + "+" + text, res);
                Backtrack(num, target, j, path + "-" + text, res);
                Backtrack(num, target, j, path + "*" + text, res);
            }
        }
    }

    private long Evaluate(string expr) {
        long total = 0, term = 0, sign = 1;
        char op = '+';
        int i = 0;
        while (i < expr.Length) {
            int j = i;
            long val = 0;
            while (j < expr.Length && char.IsDigit(expr[j])) {
                val = val * 10 + (expr[j] - '0');
                j++;
            }
            if (op == '*') {
                term *= val;
            } else {
                total += sign * term;
                term = val;
                sign = op == '+' ? 1 : -1;
            }
            if (j < expr.Length) {
                op = expr[j];
            }
            i = j + 1;
        }
        return total + sign * term;
    }
}
```

```go
func addOperators(num string, target int) []string {
    res := []string{}
    n := len(num)

    evaluate := func(expr string) int {
        total, term, sign := 0, 0, 1
        op := byte('+')
        i := 0
        for i < len(expr) {
            j := i
            val := 0
            for j < len(expr) && expr[j] >= '0' && expr[j] <= '9' {
                val = val*10 + int(expr[j]-'0')
                j++
            }
            if op == '*' {
                term *= val
            } else {
                total += sign * term
                term = val
                if op == '+' {
                    sign = 1
                } else {
                    sign = -1
                }
            }
            if j < len(expr) {
                op = expr[j]
            }
            i = j + 1
        }
        return total + sign*term
    }

    var backtrack func(i int, path string)
    backtrack = func(i int, path string) {
        if i == n {
            if evaluate(path) == target {
                res = append(res, path)
            }
            return
        }
        for j := i + 1; j <= n; j++ {
            if j > i+1 && num[i] == '0' {
                break
            }
            text := num[i:j]
            if i == 0 {
                backtrack(j, text)
            } else {
                backtrack(j, path+"+"+text)
                backtrack(j, path+"-"+text)
                backtrack(j, path+"*"+text)
            }
        }
    }

    backtrack(0, "")
    return res
}
```

```kotlin
class Solution {
    fun addOperators(num: String, target: Int): List<String> {
        val res = mutableListOf<String>()
        val n = num.length

        fun evaluate(expr: String): Long {
            var total = 0L
            var term = 0L
            var sign = 1L
            var op = '+'
            var i = 0
            while (i < expr.length) {
                var j = i
                var value = 0L
                while (j < expr.length && expr[j].isDigit()) {
                    value = value * 10 + (expr[j] - '0')
                    j++
                }
                if (op == '*') {
                    term *= value
                } else {
                    total += sign * term
                    term = value
                    sign = if (op == '+') 1L else -1L
                }
                if (j < expr.length) {
                    op = expr[j]
                }
                i = j + 1
            }
            return total + sign * term
        }

        fun backtrack(i: Int, path: String) {
            if (i == n) {
                if (evaluate(path) == target.toLong()) {
                    res.add(path)
                }
                return
            }
            for (j in i + 1..n) {
                if (j > i + 1 && num[i] == '0') {
                    break
                }
                val text = num.substring(i, j)
                if (i == 0) {
                    backtrack(j, text)
                } else {
                    backtrack(j, path + "+" + text)
                    backtrack(j, path + "-" + text)
                    backtrack(j, path + "*" + text)
                }
            }
        }

        backtrack(0, "")
        return res
    }
}
```

```swift
class Solution {
    func addOperators(_ num: String, _ target: Int) -> [String] {
        let digits = Array(num)
        var res: [String] = []

        func evaluate(_ expr: String) -> Int {
            let chars = Array(expr.utf8)
            var total = 0
            var term = 0
            var sign = 1
            var op = UInt8(ascii: "+")
            var i = 0
            while i < chars.count {
                var j = i
                var value = 0
                while j < chars.count && chars[j] >= 48 && chars[j] <= 57 {
                    value = value * 10 + Int(chars[j] - 48)
                    j += 1
                }
                if op == UInt8(ascii: "*") {
                    term *= value
                } else {
                    total += sign * term
                    term = value
                    sign = op == UInt8(ascii: "+") ? 1 : -1
                }
                if j < chars.count {
                    op = chars[j]
                }
                i = j + 1
            }
            return total + sign * term
        }

        func backtrack(_ i: Int, _ path: String) {
            if i == digits.count {
                if evaluate(path) == target {
                    res.append(path)
                }
                return
            }
            for j in (i + 1)...digits.count {
                if j > i + 1 && digits[i] == "0" {
                    break
                }
                let text = String(digits[i..<j])
                if i == 0 {
                    backtrack(j, text)
                } else {
                    backtrack(j, path + "+" + text)
                    backtrack(j, path + "-" + text)
                    backtrack(j, path + "*" + text)
                }
            }
        }

        backtrack(0, "")
        return res
    }
}
```

```rust
impl Solution {
    pub fn add_operators(num: String, target: i32) -> Vec<String> {
        fn evaluate(expr: &[u8]) -> i64 {
            let (mut total, mut term, mut sign) = (0i64, 0i64, 1i64);
            let mut op = b'+';
            let mut i = 0;
            while i < expr.len() {
                let mut j = i;
                let mut value = 0i64;
                while j < expr.len() && expr[j].is_ascii_digit() {
                    value = value * 10 + (expr[j] - b'0') as i64;
                    j += 1;
                }
                if op == b'*' {
                    term *= value;
                } else {
                    total += sign * term;
                    term = value;
                    sign = if op == b'+' { 1 } else { -1 };
                }
                if j < expr.len() {
                    op = expr[j];
                }
                i = j + 1;
            }
            total + sign * term
        }

        fn backtrack(num: &[u8], target: i64, i: usize, path: &str, res: &mut Vec<String>) {
            if i == num.len() {
                if evaluate(path.as_bytes()) == target {
                    res.push(path.to_string());
                }
                return;
            }
            for j in i + 1..=num.len() {
                if j > i + 1 && num[i] == b'0' {
                    break;
                }
                let text = std::str::from_utf8(&num[i..j]).unwrap();
                if i == 0 {
                    backtrack(num, target, j, text, res);
                } else {
                    for op in ['+', '-', '*'] {
                        backtrack(num, target, j, &format!("{}{}{}", path, op, text), res);
                    }
                }
            }
        }

        let mut res = Vec::new();
        backtrack(num.as_bytes(), target as i64, 0, "", &mut res);
        res
    }
}
```

```typescript
class Solution {
    /**
     * @param {string} num
     * @param {number} target
     * @return {string[]}
     */
    addOperators(num: string, target: number): string[] {
        const res: string[] = [];
        const n = num.length;

        const evaluate = (expr: string): number => {
            let total = 0;
            let term = 0;
            let sign = 1;
            let op = '+';
            let i = 0;
            while (i < expr.length) {
                let j = i;
                while (j < expr.length && expr[j] >= '0' && expr[j] <= '9') {
                    j++;
                }
                const val = Number(expr.slice(i, j));
                if (op === '*') {
                    term *= val;
                } else {
                    total += sign * term;
                    term = val;
                    sign = op === '+' ? 1 : -1;
                }
                if (j < expr.length) {
                    op = expr[j];
                }
                i = j + 1;
            }
            return total + sign * term;
        };

        const backtrack = (i: number, path: string): void => {
            if (i === n) {
                if (evaluate(path) === target) {
                    res.push(path);
                }
                return;
            }
            for (let j = i + 1; j <= n; j++) {
                if (j > i + 1 && num[i] === '0') {
                    break;
                }
                const text = num.slice(i, j);
                if (i === 0) {
                    backtrack(j, text);
                } else {
                    backtrack(j, path + '+' + text);
                    backtrack(j, path + '-' + text);
                    backtrack(j, path + '*' + text);
                }
            }
        };

        backtrack(0, '');
        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n \cdot 4^n)$
- Space complexity: $O(n^2)$ extra space, not counting the output

> Where $n$ is the length of `num`. The recursion is at most $n$ frames deep, and each frame holds its own partial expression of length $O(n)$. Versions that reuse one shared buffer, like the Java, C# and Rust code, need only $O(n)$.

---

## 2. Backtracking with a Running Value

### Intuition

Re-evaluating every finished expression repeats work. We can carry the value of the expression built so far while we build it.

The only trouble is `*`, because it must apply to the operand just before it, not to the whole running value. So alongside `value` we remember `last`, the signed term that the previous operand contributed. Choosing the next operand `cur`:

- `+` gives `value + cur`, and the new `last` is `cur`.
- `-` gives `value - cur`, and the new `last` is `-cur`.
- `*` first undoes `last`, then adds the enlarged term: `value - last + last * cur`, and the new `last` is `last * cur`.

For example, in `2+3*2`, after `2+3` the value is `5` and `last` is `3`. Multiplying by `2` gives `5 - 3 + 3 * 2 = 8`, which is the correct value. The final check at the end is just `value == target`, so each expression costs only the work of building its string.

Values can exceed 32 bits (ten nines multiplied together do), so the running numbers are 64-bit.

### Algorithm

1. Define `backtrack(i, path, value, last)` where `path` is the expression for `num[0:i]`.
2. If `i == n`, add `path` to the result when `value == target`, then return.
3. For each end `j` from `i + 1` to `n`:
    - If `j > i + 1` and `num[i] == '0'`, stop, since the operand would have a leading zero.
    - Let `text = num[i:j]` and `cur` be its numeric value.
    - If `i == 0`, recurse with `(j, text, cur, cur)`.
    - Otherwise recurse with:
        - `+`: `(j, path + '+' + text, value + cur, cur)`
        - `-`: `(j, path + '-' + text, value - cur, -cur)`
        - `*`: `(j, path + '*' + text, value - last + last * cur, last * cur)`
4. Call `backtrack(0, '', 0, 0)` and return the result.

::tabs-start

```python
class Solution:
    def addOperators(self, num: str, target: int) -> List[str]:
        res = []
        n = len(num)

        def backtrack(i, path, value, last):
            if i == n:
                if value == target:
                    res.append(path)
                return
            for j in range(i + 1, n + 1):
                if j > i + 1 and num[i] == '0':
                    break
                text = num[i:j]
                cur = int(text)
                if i == 0:
                    backtrack(j, text, cur, cur)
                else:
                    backtrack(j, path + '+' + text, value + cur, cur)
                    backtrack(j, path + '-' + text, value - cur, -cur)
                    backtrack(j, path + '*' + text, value - last + last * cur, last * cur)

        backtrack(0, '', 0, 0)
        return res
```

```java
class Solution {
    public List<String> addOperators(String num, int target) {
        List<String> res = new ArrayList<>();
        backtrack(num, target, 0, new StringBuilder(), 0, 0, res);
        return res;
    }

    private void backtrack(String num, long target, int i, StringBuilder path, long value, long last, List<String> res) {
        if (i == num.length()) {
            if (value == target) {
                res.add(path.toString());
            }
            return;
        }
        int len = path.length();
        long cur = 0;
        for (int j = i; j < num.length(); j++) {
            if (j > i && num.charAt(i) == '0') {
                break;
            }
            cur = cur * 10 + (num.charAt(j) - '0');
            String text = num.substring(i, j + 1);
            if (i == 0) {
                path.append(text);
                backtrack(num, target, j + 1, path, cur, cur, res);
                path.setLength(len);
            } else {
                path.append('+').append(text);
                backtrack(num, target, j + 1, path, value + cur, cur, res);
                path.setLength(len);
                path.append('-').append(text);
                backtrack(num, target, j + 1, path, value - cur, -cur, res);
                path.setLength(len);
                path.append('*').append(text);
                backtrack(num, target, j + 1, path, value - last + last * cur, last * cur, res);
                path.setLength(len);
            }
        }
    }
}
```

```cpp
class Solution {
public:
    vector<string> addOperators(string num, int target) {
        vector<string> res;
        string path;
        backtrack(num, target, 0, path, 0, 0, res);
        return res;
    }

private:
    void backtrack(const string& num, long long target, int i, string& path, long long value, long long last, vector<string>& res) {
        if (i == (int) num.size()) {
            if (value == target) {
                res.push_back(path);
            }
            return;
        }
        size_t len = path.size();
        long long cur = 0;
        for (int j = i; j < (int) num.size(); j++) {
            if (j > i && num[i] == '0') {
                break;
            }
            cur = cur * 10 + (num[j] - '0');
            string text = num.substr(i, j - i + 1);
            if (i == 0) {
                path += text;
                backtrack(num, target, j + 1, path, cur, cur, res);
                path.resize(len);
            } else {
                path += '+' + text;
                backtrack(num, target, j + 1, path, value + cur, cur, res);
                path.resize(len);
                path += '-' + text;
                backtrack(num, target, j + 1, path, value - cur, -cur, res);
                path.resize(len);
                path += '*' + text;
                backtrack(num, target, j + 1, path, value - last + last * cur, last * cur, res);
                path.resize(len);
            }
        }
    }
};
```

```javascript
class Solution {
    /**
     * @param {string} num
     * @param {number} target
     * @return {string[]}
     */
    addOperators(num, target) {
        const res = [];
        const n = num.length;
        const backtrack = (i, path, value, last) => {
            if (i === n) {
                if (value === target) {
                    res.push(path);
                }
                return;
            }
            for (let j = i + 1; j <= n; j++) {
                if (j > i + 1 && num[i] === '0') {
                    break;
                }
                const text = num.slice(i, j);
                const cur = Number(text);
                if (i === 0) {
                    backtrack(j, text, cur, cur);
                } else {
                    backtrack(j, path + '+' + text, value + cur, cur);
                    backtrack(j, path + '-' + text, value - cur, -cur);
                    backtrack(
                        j,
                        path + '*' + text,
                        value - last + last * cur,
                        last * cur,
                    );
                }
            }
        };
        backtrack(0, '', 0, 0);
        return res;
    }
}
```

```csharp
public class Solution {
    public IList<string> AddOperators(string num, int target) {
        List<string> res = new List<string>();
        Backtrack(num, target, 0, new StringBuilder(), 0, 0, res);
        return res;
    }

    private void Backtrack(string num, long target, int i, StringBuilder path, long value, long last, List<string> res) {
        if (i == num.Length) {
            if (value == target) {
                res.Add(path.ToString());
            }
            return;
        }
        int len = path.Length;
        long cur = 0;
        for (int j = i; j < num.Length; j++) {
            if (j > i && num[i] == '0') {
                break;
            }
            cur = cur * 10 + (num[j] - '0');
            string text = num.Substring(i, j - i + 1);
            if (i == 0) {
                path.Append(text);
                Backtrack(num, target, j + 1, path, cur, cur, res);
                path.Length = len;
            } else {
                path.Append('+').Append(text);
                Backtrack(num, target, j + 1, path, value + cur, cur, res);
                path.Length = len;
                path.Append('-').Append(text);
                Backtrack(num, target, j + 1, path, value - cur, -cur, res);
                path.Length = len;
                path.Append('*').Append(text);
                Backtrack(num, target, j + 1, path, value - last + last * cur, last * cur, res);
                path.Length = len;
            }
        }
    }
}
```

```go
func addOperators(num string, target int) []string {
    res := []string{}
    n := len(num)
    var backtrack func(i int, path string, value, last int)
    backtrack = func(i int, path string, value, last int) {
        if i == n {
            if value == target {
                res = append(res, path)
            }
            return
        }
        cur := 0
        for j := i; j < n; j++ {
            if j > i && num[i] == '0' {
                break
            }
            cur = cur*10 + int(num[j]-'0')
            text := num[i : j+1]
            if i == 0 {
                backtrack(j+1, text, cur, cur)
            } else {
                backtrack(j+1, path+"+"+text, value+cur, cur)
                backtrack(j+1, path+"-"+text, value-cur, -cur)
                backtrack(j+1, path+"*"+text, value-last+last*cur, last*cur)
            }
        }
    }
    backtrack(0, "", 0, 0)
    return res
}
```

```kotlin
class Solution {
    fun addOperators(num: String, target: Int): List<String> {
        val res = mutableListOf<String>()
        val path = StringBuilder()

        fun backtrack(i: Int, value: Long, last: Long) {
            if (i == num.length) {
                if (value == target.toLong()) {
                    res.add(path.toString())
                }
                return
            }
            val len = path.length
            var cur = 0L
            for (j in i until num.length) {
                if (j > i && num[i] == '0') {
                    break
                }
                cur = cur * 10 + (num[j] - '0')
                val text = num.substring(i, j + 1)
                if (i == 0) {
                    path.append(text)
                    backtrack(j + 1, cur, cur)
                    path.setLength(len)
                } else {
                    path.append('+').append(text)
                    backtrack(j + 1, value + cur, cur)
                    path.setLength(len)
                    path.append('-').append(text)
                    backtrack(j + 1, value - cur, -cur)
                    path.setLength(len)
                    path.append('*').append(text)
                    backtrack(j + 1, value - last + last * cur, last * cur)
                    path.setLength(len)
                }
            }
        }

        backtrack(0, 0L, 0L)
        return res
    }
}
```

```swift
class Solution {
    func addOperators(_ num: String, _ target: Int) -> [String] {
        let digits = Array(num.utf8).map { Int($0) - 48 }
        let chars = Array(num)
        var res: [String] = []
        var path = ""

        func backtrack(_ i: Int, _ value: Int, _ last: Int) {
            if i == digits.count {
                if value == target {
                    res.append(path)
                }
                return
            }
            let saved = path
            var cur = 0
            for j in i..<digits.count {
                if j > i && digits[i] == 0 {
                    break
                }
                cur = cur * 10 + digits[j]
                let text = String(chars[i...j])
                if i == 0 {
                    path = text
                    backtrack(j + 1, cur, cur)
                } else {
                    path = saved + "+" + text
                    backtrack(j + 1, value + cur, cur)
                    path = saved + "-" + text
                    backtrack(j + 1, value - cur, -cur)
                    path = saved + "*" + text
                    backtrack(j + 1, value - last + last * cur, last * cur)
                }
            }
            path = saved
        }

        backtrack(0, 0, 0)
        return res
    }
}
```

```rust
impl Solution {
    pub fn add_operators(num: String, target: i32) -> Vec<String> {
        fn backtrack(num: &[u8], target: i64, i: usize, path: &mut String, value: i64, last: i64, res: &mut Vec<String>) {
            if i == num.len() {
                if value == target {
                    res.push(path.clone());
                }
                return;
            }
            let len = path.len();
            let mut cur: i64 = 0;
            for j in i..num.len() {
                if j > i && num[i] == b'0' {
                    break;
                }
                cur = cur * 10 + (num[j] - b'0') as i64;
                let text = std::str::from_utf8(&num[i..=j]).unwrap();
                if i == 0 {
                    path.push_str(text);
                    backtrack(num, target, j + 1, path, cur, cur, res);
                    path.truncate(len);
                } else {
                    for (op, next_value, next_last) in [
                        ('+', value + cur, cur),
                        ('-', value - cur, -cur),
                        ('*', value - last + last * cur, last * cur),
                    ] {
                        path.push(op);
                        path.push_str(text);
                        backtrack(num, target, j + 1, path, next_value, next_last, res);
                        path.truncate(len);
                    }
                }
            }
        }

        let mut res = Vec::new();
        let mut path = String::new();
        backtrack(num.as_bytes(), target as i64, 0, &mut path, 0, 0, &mut res);
        res
    }
}
```

```typescript
class Solution {
    /**
     * @param {string} num
     * @param {number} target
     * @return {string[]}
     */
    addOperators(num: string, target: number): string[] {
        const res: string[] = [];
        const n = num.length;
        const backtrack = (
            i: number,
            path: string,
            value: number,
            last: number,
        ): void => {
            if (i === n) {
                if (value === target) {
                    res.push(path);
                }
                return;
            }
            for (let j = i + 1; j <= n; j++) {
                if (j > i + 1 && num[i] === '0') {
                    break;
                }
                const text = num.slice(i, j);
                const cur = Number(text);
                if (i === 0) {
                    backtrack(j, text, cur, cur);
                } else {
                    backtrack(j, path + '+' + text, value + cur, cur);
                    backtrack(j, path + '-' + text, value - cur, -cur);
                    backtrack(
                        j,
                        path + '*' + text,
                        value - last + last * cur,
                        last * cur,
                    );
                }
            }
        };
        backtrack(0, '', 0, 0);
        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n \cdot 4^n)$
- Space complexity: $O(n^2)$ extra space, not counting the output

> Where $n$ is the length of `num`. The $4^n$ factor bounds the number of expressions, and building each string costs $O(n)$. Each of the at most $n$ recursive frames holds a partial expression of length $O(n)$; versions that reuse one shared buffer, like the Java, C# and Rust code, need only $O(n)$ extra space.

---

## Common Pitfalls

### Allowing Operands With Leading Zeros

`0` is a valid operand, but `05` is not. When the operand starts at a `0`, the only valid choice is that single digit. In the loop, stop extending the operand once `j > i + 1` and `num[i] == '0'`. Forgetting this adds invalid expressions such as `1*05`.

### Applying `*` to the Whole Running Value

Computing `value * cur` for a `*` gives the wrong answer, because multiplication only applies to the previous operand. In `1+2*3` the answer is `7`, not `9`. Subtract `last` from `value` and add `last * cur` instead, and remember to pass `last * cur` forward so a following `*` keeps multiplying the same term.

### Passing the Wrong `last` After Subtraction

After `-`, the term that a later `*` multiplies is the negative operand, so `last` must be `-cur`, not `cur`. Otherwise `5-2*3` would compute `3 - 2 + 2 * 3 = 7` from the running value `3`, instead of `3 + 2 - 6 = -1`.

### Overflowing 32-Bit Integers

An expression like `9*9*9*9*9*9*9*9*9*9` (about $3.5 \cdot 10^9$) is larger than $2^{31} - 1$, and a single operand such as `9999999999` is close to $10^{10}$. In Java, C++, C#, Kotlin and Rust, keep `value`, `last` and `target` in 64-bit integers, or valid and invalid expressions can be confused after the numbers wrap around.
