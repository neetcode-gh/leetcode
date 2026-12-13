## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Stack Data Structure** - Managing nested parenthesized scopes using push and pop operations
- **Hash Maps / Balanced Trees** - Counting element frequencies and iterating keys in lexicographic order
- **String Parsing** - Tokenizing multi-character identifiers (uppercase followed by lowercase letters) and multi-digit integers

---

## 1. Stack of Hash Maps

### Intuition

Parentheses in a chemical formula create nested scopes, where every count inside a group gets multiplied by the number immediately following the closing parenthesis. A stack of frequency maps models this directly: each open parenthesis `(` starts a fresh map on top of the stack.

When we reach `)`, we read the optional multiplier after it, pop the innermost map, scale all of its counts by that multiplier, and merge them into the map now on top of the stack. Once the entire formula has been scanned, the single map remaining on the stack holds the total count of every element, which we format in lexicographic order.

### Algorithm

1. Initialize a stack containing one empty frequency map for the top-level scope, and set index `i = 0`.
2. While `i < n`:
   - If `formula[i] == '('`: push a new empty map onto the stack and increment `i`.
   - Else if `formula[i] == ')'`:
     - Increment `i` and parse any consecutive digits into `mult` (default `1` if no digits follow).
     - Pop the top map `inner` from the stack and for each `(atom, count)` in `inner`, add `count * mult` to `stack.top()[atom]`.
   - Else (uppercase letter):
     - Read the uppercase letter followed by all consecutive lowercase letters to form `atom`.
     - Parse any consecutive digits into `count` (default `1`).
     - Add `count` to `stack.top()[atom]`.
3. Sort the keys of the remaining map lexicographically and build the output string, appending the count only when it is greater than `1`.

::tabs-start

```python
class Solution:
    def countOfAtoms(self, formula: str) -> str:
        n = len(formula)
        stack = [defaultdict(int)]
        i = 0

        while i < n:
            if formula[i] == "(":
                stack.append(defaultdict(int))
                i += 1
            elif formula[i] == ")":
                i += 1
                start = i
                while i < n and formula[i].isdigit():
                    i += 1
                mult = int(formula[start:i]) if i > start else 1

                inner = stack.pop()
                for atom, count in inner.items():
                    stack[-1][atom] += count * mult
            else:
                start = i
                i += 1
                while i < n and formula[i].islower():
                    i += 1
                atom = formula[start:i]

                num_start = i
                while i < n and formula[i].isdigit():
                    i += 1
                count = int(formula[num_start:i]) if i > num_start else 1
                stack[-1][atom] += count

        res = []
        for atom in sorted(stack[0]):
            res.append(atom)
            if stack[0][atom] > 1:
                res.append(str(stack[0][atom]))
        return "".join(res)
```

```java
public class Solution {
    public String countOfAtoms(String formula) {
        int n = formula.length();
        Deque<Map<String, Long>> stack = new ArrayDeque<>();
        stack.push(new HashMap<>());
        int i = 0;

        while (i < n) {
            char c = formula.charAt(i);
            if (c == '(') {
                stack.push(new HashMap<>());
                i++;
            } else if (c == ')') {
                i++;
                int start = i;
                while (i < n && Character.isDigit(formula.charAt(i))) {
                    i++;
                }
                long mult = i > start ? Long.parseLong(formula.substring(start, i)) : 1L;

                Map<String, Long> inner = stack.pop();
                Map<String, Long> parent = stack.peek();
                for (Map.Entry<String, Long> entry : inner.entrySet()) {
                    parent.put(
                        entry.getKey(),
                        parent.getOrDefault(entry.getKey(), 0L) + entry.getValue() * mult
                    );
                }
            } else {
                int start = i;
                i++;
                while (i < n && Character.isLowerCase(formula.charAt(i))) {
                    i++;
                }
                String atom = formula.substring(start, i);

                int numStart = i;
                while (i < n && Character.isDigit(formula.charAt(i))) {
                    i++;
                }
                long count = i > numStart ? Long.parseLong(formula.substring(numStart, i)) : 1L;

                Map<String, Long> cur = stack.peek();
                cur.put(atom, cur.getOrDefault(atom, 0L) + count);
            }
        }

        TreeMap<String, Long> sorted = new TreeMap<>(stack.pop());
        StringBuilder res = new StringBuilder();
        for (Map.Entry<String, Long> entry : sorted.entrySet()) {
            res.append(entry.getKey());
            if (entry.getValue() > 1) {
                res.append(entry.getValue());
            }
        }
        return res.toString();
    }
}
```

```cpp
class Solution {
public:
    string countOfAtoms(string formula) {
        int n = formula.size();
        vector<unordered_map<string, long long>> stack(1);
        int i = 0;

        while (i < n) {
            if (formula[i] == '(') {
                stack.emplace_back();
                i++;
            } else if (formula[i] == ')') {
                i++;
                int start = i;
                while (i < n && isdigit(formula[i])) {
                    i++;
                }
                long long mult = i > start ? stoll(formula.substr(start, i - start)) : 1;

                auto inner = move(stack.back());
                stack.pop_back();
                for (auto& [atom, count] : inner) {
                    stack.back()[atom] += count * mult;
                }
            } else {
                int start = i;
                i++;
                while (i < n && islower(formula[i])) {
                    i++;
                }
                string atom = formula.substr(start, i - start);

                int numStart = i;
                while (i < n && isdigit(formula[i])) {
                    i++;
                }
                long long count = i > numStart ? stoll(formula.substr(numStart, i - numStart)) : 1;
                stack.back()[atom] += count;
            }
        }

        map<string, long long> sorted(stack[0].begin(), stack[0].end());
        string res;
        for (auto& [atom, count] : sorted) {
            res += atom;
            if (count > 1) {
                res += to_string(count);
            }
        }
        return res;
    }
};
```

```javascript
class Solution {
    /**
     * @param {string} formula
     * @return {string}
     */
    countOfAtoms(formula) {
        const n = formula.length;
        const stack = [new Map()];
        let i = 0;

        while (i < n) {
            const c = formula[i];
            if (c === '(') {
                stack.push(new Map());
                i++;
            } else if (c === ')') {
                i++;
                const start = i;
                while (i < n && formula[i] >= '0' && formula[i] <= '9') {
                    i++;
                }
                const mult = i > start ? Number(formula.slice(start, i)) : 1;

                const inner = stack.pop();
                const parent = stack[stack.length - 1];
                for (const [atom, count] of inner) {
                    parent.set(atom, (parent.get(atom) || 0) + count * mult);
                }
            } else {
                const start = i;
                i++;
                while (i < n && formula[i] >= 'a' && formula[i] <= 'z') {
                    i++;
                }
                const atom = formula.slice(start, i);

                const numStart = i;
                while (i < n && formula[i] >= '0' && formula[i] <= '9') {
                    i++;
                }
                const count =
                    i > numStart ? Number(formula.slice(numStart, i)) : 1;

                const cur = stack[stack.length - 1];
                cur.set(atom, (cur.get(atom) || 0) + count);
            }
        }

        const counts = stack[0];
        return [...counts.keys()]
            .sort()
            .map((atom) => atom + (counts.get(atom) > 1 ? counts.get(atom) : ''))
            .join('');
    }
}
```

```csharp
public class Solution {
    public string CountOfAtoms(string formula) {
        int n = formula.Length;
        var stack = new Stack<Dictionary<string, long>>();
        stack.Push(new Dictionary<string, long>());
        int i = 0;

        while (i < n) {
            char c = formula[i];
            if (c == '(') {
                stack.Push(new Dictionary<string, long>());
                i++;
            } else if (c == ')') {
                i++;
                int start = i;
                while (i < n && char.IsDigit(formula[i])) {
                    i++;
                }
                long mult = i > start ? long.Parse(formula.Substring(start, i - start)) : 1L;

                var inner = stack.Pop();
                var parent = stack.Peek();
                foreach (var kv in inner) {
                    parent.TryGetValue(kv.Key, out long cur);
                    parent[kv.Key] = cur + kv.Value * mult;
                }
            } else {
                int start = i;
                i++;
                while (i < n && char.IsLower(formula[i])) {
                    i++;
                }
                string atom = formula.Substring(start, i - start);

                int numStart = i;
                while (i < n && char.IsDigit(formula[i])) {
                    i++;
                }
                long count = i > numStart ? long.Parse(formula.Substring(numStart, i - numStart)) : 1L;

                var top = stack.Peek();
                top.TryGetValue(atom, out long existing);
                top[atom] = existing + count;
            }
        }

        var sorted = new SortedDictionary<string, long>(stack.Pop(), StringComparer.Ordinal);
        var res = new StringBuilder();
        foreach (var kv in sorted) {
            res.Append(kv.Key);
            if (kv.Value > 1) {
                res.Append(kv.Value);
            }
        }
        return res.ToString();
    }
}
```

```go
func countOfAtoms(formula string) string {
    n := len(formula)
    stack := []map[string]int64{{}}
    i := 0

    for i < n {
        if formula[i] == '(' {
            stack = append(stack, map[string]int64{})
            i++
        } else if formula[i] == ')' {
            i++
            start := i
            for i < n && formula[i] >= '0' && formula[i] <= '9' {
                i++
            }
            mult := int64(1)
            if i > start {
                mult, _ = strconv.ParseInt(formula[start:i], 10, 64)
            }

            inner := stack[len(stack)-1]
            stack = stack[:len(stack)-1]
            parent := stack[len(stack)-1]
            for atom, count := range inner {
                parent[atom] += count * mult
            }
        } else {
            start := i
            i++
            for i < n && formula[i] >= 'a' && formula[i] <= 'z' {
                i++
            }
            atom := formula[start:i]

            numStart := i
            for i < n && formula[i] >= '0' && formula[i] <= '9' {
                i++
            }
            count := int64(1)
            if i > numStart {
                count, _ = strconv.ParseInt(formula[numStart:i], 10, 64)
            }

            stack[len(stack)-1][atom] += count
        }
    }

    counts := stack[0]
    names := make([]string, 0, len(counts))
    for atom := range counts {
        names = append(names, atom)
    }
    sort.Strings(names)

    var res strings.Builder
    for _, atom := range names {
        res.WriteString(atom)
        if counts[atom] > 1 {
            res.WriteString(strconv.FormatInt(counts[atom], 10))
        }
    }
    return res.String()
}
```

```kotlin
class Solution {
    fun countOfAtoms(formula: String): String {
        val n = formula.length
        val stack = ArrayList<HashMap<String, Long>>()
        stack.add(HashMap())
        var i = 0

        while (i < n) {
            val c = formula[i]
            if (c == '(') {
                stack.add(HashMap())
                i++
            } else if (c == ')') {
                i++
                val start = i
                while (i < n && formula[i] in '0'..'9') {
                    i++
                }
                val mult = if (i > start) formula.substring(start, i).toLong() else 1L

                val inner = stack.removeAt(stack.lastIndex)
                val parent = stack.last()
                for ((atom, count) in inner) {
                    parent[atom] = (parent[atom] ?: 0L) + count * mult
                }
            } else {
                val start = i
                i++
                while (i < n && formula[i] in 'a'..'z') {
                    i++
                }
                val atom = formula.substring(start, i)

                val numStart = i
                while (i < n && formula[i] in '0'..'9') {
                    i++
                }
                val count = if (i > numStart) formula.substring(numStart, i).toLong() else 1L

                val top = stack.last()
                top[atom] = (top[atom] ?: 0L) + count
            }
        }

        val sorted = TreeMap(stack[0])
        val res = StringBuilder()
        for ((atom, count) in sorted) {
            res.append(atom)
            if (count > 1) {
                res.append(count)
            }
        }
        return res.toString()
    }
}
```

```swift
class Solution {
    func countOfAtoms(_ formula: String) -> String {
        let chars = Array(formula.utf8)
        let n = chars.count
        var stack: [[String: Int]] = [[:]]
        var i = 0

        while i < n {
            let c = chars[i]
            if c == 40 { // '('
                stack.append([:])
                i += 1
            } else if c == 41 { // ')'
                i += 1
                let start = i
                while i < n && chars[i] >= 48 && chars[i] <= 57 {
                    i += 1
                }
                let mult = i > start
                    ? Int(String(decoding: chars[start..<i], as: UTF8.self))!
                    : 1

                let inner = stack.removeLast()
                let parentIdx = stack.count - 1
                for (atom, count) in inner {
                    stack[parentIdx][atom, default: 0] += count * mult
                }
            } else {
                let start = i
                i += 1
                while i < n && chars[i] >= 97 && chars[i] <= 122 {
                    i += 1
                }
                let atom = String(decoding: chars[start..<i], as: UTF8.self)

                let numStart = i
                while i < n && chars[i] >= 48 && chars[i] <= 57 {
                    i += 1
                }
                let count = i > numStart
                    ? Int(String(decoding: chars[numStart..<i], as: UTF8.self))!
                    : 1

                stack[stack.count - 1][atom, default: 0] += count
            }
        }

        let counts = stack[0]
        return counts.keys.sorted().map { atom in
            atom + (counts[atom]! > 1 ? String(counts[atom]!) : "")
        }.joined()
    }
}
```

```rust
impl Solution {
    pub fn count_of_atoms(formula: String) -> String {
        let bytes = formula.as_bytes();
        let n = bytes.len();
        let mut stack: Vec<HashMap<String, i64>> = vec![HashMap::new()];
        let mut i = 0;

        while i < n {
            if bytes[i] == b'(' {
                stack.push(HashMap::new());
                i += 1;
            } else if bytes[i] == b')' {
                i += 1;
                let start = i;
                while i < n && bytes[i].is_ascii_digit() {
                    i += 1;
                }
                let mult: i64 = if i > start {
                    formula[start..i].parse().unwrap()
                } else {
                    1
                };

                let inner = stack.pop().unwrap();
                let parent = stack.last_mut().unwrap();
                for (atom, count) in inner {
                    *parent.entry(atom).or_insert(0) += count * mult;
                }
            } else {
                let start = i;
                i += 1;
                while i < n && bytes[i].is_ascii_lowercase() {
                    i += 1;
                }
                let atom = formula[start..i].to_string();

                let num_start = i;
                while i < n && bytes[i].is_ascii_digit() {
                    i += 1;
                }
                let count: i64 = if i > num_start {
                    formula[num_start..i].parse().unwrap()
                } else {
                    1
                };

                let top = stack.last_mut().unwrap();
                *top.entry(atom).or_insert(0) += count;
            }
        }

        let sorted: BTreeMap<String, i64> = stack.pop().unwrap().into_iter().collect();
        let mut res = String::new();
        for (atom, count) in sorted {
            res.push_str(&atom);
            if count > 1 {
                res.push_str(&count.to_string());
            }
        }
        res
    }
}
```

```typescript
class Solution {
    /**
     * @param {string} formula
     * @return {string}
     */
    countOfAtoms(formula: string): string {
        const n = formula.length;
        const stack: Map<string, number>[] = [new Map()];
        let i = 0;

        while (i < n) {
            const c = formula[i];
            if (c === '(') {
                stack.push(new Map());
                i++;
            } else if (c === ')') {
                i++;
                const start = i;
                while (i < n && formula[i] >= '0' && formula[i] <= '9') {
                    i++;
                }
                const mult = i > start ? Number(formula.slice(start, i)) : 1;

                const inner = stack.pop()!;
                const parent = stack[stack.length - 1];
                for (const [atom, count] of inner) {
                    parent.set(atom, (parent.get(atom) || 0) + count * mult);
                }
            } else {
                const start = i;
                i++;
                while (i < n && formula[i] >= 'a' && formula[i] <= 'z') {
                    i++;
                }
                const atom = formula.slice(start, i);

                const numStart = i;
                while (i < n && formula[i] >= '0' && formula[i] <= '9') {
                    i++;
                }
                const count =
                    i > numStart ? Number(formula.slice(numStart, i)) : 1;

                const cur = stack[stack.length - 1];
                cur.set(atom, (cur.get(atom) || 0) + count);
            }
        }

        const counts = stack[0];
        return [...counts.keys()]
            .sort()
            .map(
                (atom) =>
                    atom + (counts.get(atom)! > 1 ? counts.get(atom)! : ''),
            )
            .join('');
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n^2)$
- Space complexity: $O(n)$

> Where $n$ is the length of `formula`. Merging nested hash maps on deeply nested formulas can visit each atom up to $O(n)$ times.

---

## 2. Reverse Traversal with Multiplier Stack

### Intuition

The reason the left-to-right stack takes $O(n^2)$ time is that we only discover a group's multiplier *after* processing all atoms inside it, forcing us to re-iterate and scale the group's map. If we scan `formula` from **right to left** instead, we always see every multiplier *before* the group or atom it applies to!

We maintain a single running product `factor` of all currently enclosing group multipliers, along with a stack `factors` storing each individual group's multiplier. When we hit `)`, we push its multiplier onto `factors` and multiply `factor` by it; when we hit `(`, we pop from `factors` and divide `factor` by it. Every element is added directly to one global frequency map in $O(1)$ time with its exact final contribution `factor * atomCount`, avoiding all map merging.

### Algorithm

1. Initialize a frequency map `counts`, a stack `factors`, `factor = 1`, `num = 0`, and index `i = n - 1`.
2. While `i >= 0`:
   - If `formula[i]` is a digit: scan left over all consecutive digits and parse them into `num`.
   - Else if `formula[i] == ')'`:
     - Let `mult = num > 0 ? num : 1`.
     - Push `mult` onto `factors`, set `factor *= mult`, reset `num = 0`, and decrement `i`.
   - Else if `formula[i] == '('`:
     - Pop `mult` from `factors`, set `factor /= mult`, and decrement `i`.
   - Else (letter):
     - Scan left while `formula[i]` is lowercase to reach the uppercase starting letter, and extract `atom`.
     - Add `factor * (num > 0 ? num : 1)` to `counts[atom]`, reset `num = 0`, and decrement `i`.
3. Format the entries of `counts` in lexicographic order of element names, omitting counts equal to `1`.

::tabs-start

```python
class Solution:
    def countOfAtoms(self, formula: str) -> str:
        counts = defaultdict(int)
        factors = []
        factor = 1
        num = 0
        i = len(formula) - 1

        while i >= 0:
            c = formula[i]
            if c.isdigit():
                end = i + 1
                while i >= 0 and formula[i].isdigit():
                    i -= 1
                num = int(formula[i + 1 : end])
            elif c == ")":
                mult = num or 1
                factors.append(mult)
                factor *= mult
                num = 0
                i -= 1
            elif c == "(":
                factor //= factors.pop()
                i -= 1
            else:
                end = i + 1
                while formula[i].islower():
                    i -= 1
                atom = formula[i:end]
                counts[atom] += factor * (num or 1)
                num = 0
                i -= 1

        return "".join(
            atom + (str(counts[atom]) if counts[atom] > 1 else "")
            for atom in sorted(counts)
        )
```

```java
public class Solution {
    public String countOfAtoms(String formula) {
        TreeMap<String, Long> counts = new TreeMap<>();
        Deque<Long> factors = new ArrayDeque<>();
        long factor = 1L;
        long num = 0L;
        int i = formula.length() - 1;

        while (i >= 0) {
            char c = formula.charAt(i);
            if (Character.isDigit(c)) {
                int end = i + 1;
                while (i >= 0 && Character.isDigit(formula.charAt(i))) {
                    i--;
                }
                num = Long.parseLong(formula.substring(i + 1, end));
            } else if (c == ')') {
                long mult = num == 0 ? 1L : num;
                factors.push(mult);
                factor *= mult;
                num = 0L;
                i--;
            } else if (c == '(') {
                factor /= factors.pop();
                i--;
            } else {
                int end = i + 1;
                while (Character.isLowerCase(formula.charAt(i))) {
                    i--;
                }
                String atom = formula.substring(i, end);
                long mult = num == 0 ? 1L : num;
                counts.put(atom, counts.getOrDefault(atom, 0L) + factor * mult);
                num = 0L;
                i--;
            }
        }

        StringBuilder res = new StringBuilder();
        for (Map.Entry<String, Long> entry : counts.entrySet()) {
            res.append(entry.getKey());
            if (entry.getValue() > 1) {
                res.append(entry.getValue());
            }
        }
        return res.toString();
    }
}
```

```cpp
class Solution {
public:
    string countOfAtoms(string formula) {
        map<string, long long> counts;
        vector<long long> factors;
        long long factor = 1;
        long long num = 0;
        int i = (int)formula.size() - 1;

        while (i >= 0) {
            char c = formula[i];
            if (isdigit(c)) {
                int end = i + 1;
                while (i >= 0 && isdigit(formula[i])) {
                    i--;
                }
                num = stoll(formula.substr(i + 1, end - i - 1));
            } else if (c == ')') {
                long long mult = num == 0 ? 1 : num;
                factors.push_back(mult);
                factor *= mult;
                num = 0;
                i--;
            } else if (c == '(') {
                factor /= factors.back();
                factors.pop_back();
                i--;
            } else {
                int end = i + 1;
                while (islower(formula[i])) {
                    i--;
                }
                string atom = formula.substr(i, end - i);
                long long mult = num == 0 ? 1 : num;
                counts[atom] += factor * mult;
                num = 0;
                i--;
            }
        }

        string res;
        for (auto& [atom, count] : counts) {
            res += atom;
            if (count > 1) {
                res += to_string(count);
            }
        }
        return res;
    }
};
```

```javascript
class Solution {
    /**
     * @param {string} formula
     * @return {string}
     */
    countOfAtoms(formula) {
        const counts = new Map();
        const factors = [];
        let factor = 1;
        let num = 0;
        let i = formula.length - 1;

        while (i >= 0) {
            const c = formula[i];
            if (c >= '0' && c <= '9') {
                const end = i + 1;
                while (i >= 0 && formula[i] >= '0' && formula[i] <= '9') {
                    i--;
                }
                num = Number(formula.slice(i + 1, end));
            } else if (c === ')') {
                const mult = num || 1;
                factors.push(mult);
                factor *= mult;
                num = 0;
                i--;
            } else if (c === '(') {
                factor /= factors.pop();
                i--;
            } else {
                const end = i + 1;
                while (formula[i] >= 'a' && formula[i] <= 'z') {
                    i--;
                }
                const atom = formula.slice(i, end);
                counts.set(atom, (counts.get(atom) || 0) + factor * (num || 1));
                num = 0;
                i--;
            }
        }

        return [...counts.keys()]
            .sort()
            .map((atom) => atom + (counts.get(atom) > 1 ? counts.get(atom) : ''))
            .join('');
    }
}
```

```csharp
public class Solution {
    public string CountOfAtoms(string formula) {
        var counts = new SortedDictionary<string, long>(StringComparer.Ordinal);
        var factors = new Stack<long>();
        long factor = 1L;
        long num = 0L;
        int i = formula.Length - 1;

        while (i >= 0) {
            char c = formula[i];
            if (char.IsDigit(c)) {
                int end = i + 1;
                while (i >= 0 && char.IsDigit(formula[i])) {
                    i--;
                }
                num = long.Parse(formula.Substring(i + 1, end - i - 1));
            } else if (c == ')') {
                long mult = num == 0 ? 1L : num;
                factors.Push(mult);
                factor *= mult;
                num = 0L;
                i--;
            } else if (c == '(') {
                factor /= factors.Pop();
                i--;
            } else {
                int end = i + 1;
                while (char.IsLower(formula[i])) {
                    i--;
                }
                string atom = formula.Substring(i, end - i);
                long mult = num == 0 ? 1L : num;
                counts.TryGetValue(atom, out long cur);
                counts[atom] = cur + factor * mult;
                num = 0L;
                i--;
            }
        }

        var res = new StringBuilder();
        foreach (var kv in counts) {
            res.Append(kv.Key);
            if (kv.Value > 1) {
                res.Append(kv.Value);
            }
        }
        return res.ToString();
    }
}
```

```go
func countOfAtoms(formula string) string {
    counts := map[string]int64{}
    factors := []int64{}
    var factor int64 = 1
    var num int64 = 0
    i := len(formula) - 1

    for i >= 0 {
        c := formula[i]
        if c >= '0' && c <= '9' {
            end := i + 1
            for i >= 0 && formula[i] >= '0' && formula[i] <= '9' {
                i--
            }
            num, _ = strconv.ParseInt(formula[i+1:end], 10, 64)
        } else if c == ')' {
            mult := num
            if mult == 0 {
                mult = 1
            }
            factors = append(factors, mult)
            factor *= mult
            num = 0
            i--
        } else if c == '(' {
            factor /= factors[len(factors)-1]
            factors = factors[:len(factors)-1]
            i--
        } else {
            end := i + 1
            for formula[i] >= 'a' && formula[i] <= 'z' {
                i--
            }
            atom := formula[i:end]
            mult := num
            if mult == 0 {
                mult = 1
            }
            counts[atom] += factor * mult
            num = 0
            i--
        }
    }

    names := make([]string, 0, len(counts))
    for atom := range counts {
        names = append(names, atom)
    }
    sort.Strings(names)

    var res strings.Builder
    for _, atom := range names {
        res.WriteString(atom)
        if counts[atom] > 1 {
            res.WriteString(strconv.FormatInt(counts[atom], 10))
        }
    }
    return res.String()
}
```

```kotlin
class Solution {
    fun countOfAtoms(formula: String): String {
        val counts = TreeMap<String, Long>()
        val factors = ArrayList<Long>()
        var factor = 1L
        var num = 0L
        var i = formula.lastIndex

        while (i >= 0) {
            val c = formula[i]
            if (c in '0'..'9') {
                val end = i + 1
                while (i >= 0 && formula[i] in '0'..'9') {
                    i--
                }
                num = formula.substring(i + 1, end).toLong()
            } else if (c == ')') {
                val mult = if (num == 0L) 1L else num
                factors.add(mult)
                factor *= mult
                num = 0L
                i--
            } else if (c == '(') {
                factor /= factors.removeAt(factors.lastIndex)
                i--
            } else {
                val end = i + 1
                while (formula[i] in 'a'..'z') {
                    i--
                }
                val atom = formula.substring(i, end)
                val mult = if (num == 0L) 1L else num
                counts[atom] = (counts[atom] ?: 0L) + factor * mult
                num = 0L
                i--
            }
        }

        val res = StringBuilder()
        for ((atom, count) in counts) {
            res.append(atom)
            if (count > 1) {
                res.append(count)
            }
        }
        return res.toString()
    }
}
```

```swift
class Solution {
    func countOfAtoms(_ formula: String) -> String {
        let chars = Array(formula.utf8)
        var counts = [String: Int]()
        var factors = [Int]()
        var factor = 1
        var num = 0
        var i = chars.count - 1

        while i >= 0 {
            let c = chars[i]
            if c >= 48 && c <= 57 { // '0'..'9'
                let end = i + 1
                while i >= 0 && chars[i] >= 48 && chars[i] <= 57 {
                    i -= 1
                }
                num = Int(String(decoding: chars[(i + 1)..<end], as: UTF8.self))!
            } else if c == 41 { // ')'
                let mult = num == 0 ? 1 : num
                factors.append(mult)
                factor *= mult
                num = 0
                i -= 1
            } else if c == 40 { // '('
                factor /= factors.removeLast()
                i -= 1
            } else {
                let end = i + 1
                while chars[i] >= 97 && chars[i] <= 122 { // 'a'..'z'
                    i -= 1
                }
                let atom = String(decoding: chars[i..<end], as: UTF8.self)
                let mult = num == 0 ? 1 : num
                counts[atom, default: 0] += factor * mult
                num = 0
                i -= 1
            }
        }

        return counts.keys.sorted().map { atom in
            atom + (counts[atom]! > 1 ? String(counts[atom]!) : "")
        }.joined()
    }
}
```

```rust
impl Solution {
    pub fn count_of_atoms(formula: String) -> String {
        let bytes = formula.as_bytes();
        let mut counts: BTreeMap<String, i64> = BTreeMap::new();
        let mut factors: Vec<i64> = Vec::new();
        let mut factor = 1i64;
        let mut num = 0i64;
        let mut i = bytes.len() as i32 - 1;

        while i >= 0 {
            let c = bytes[i as usize];
            if c.is_ascii_digit() {
                let end = (i + 1) as usize;
                while i >= 0 && bytes[i as usize].is_ascii_digit() {
                    i -= 1;
                }
                num = formula[(i + 1) as usize..end].parse().unwrap();
            } else if c == b')' {
                let mult = if num == 0 { 1 } else { num };
                factors.push(mult);
                factor *= mult;
                num = 0;
                i -= 1;
            } else if c == b'(' {
                factor /= factors.pop().unwrap();
                i -= 1;
            } else {
                let end = (i + 1) as usize;
                while bytes[i as usize].is_ascii_lowercase() {
                    i -= 1;
                }
                let atom = formula[i as usize..end].to_string();
                let mult = if num == 0 { 1 } else { num };
                *counts.entry(atom).or_insert(0) += factor * mult;
                num = 0;
                i -= 1;
            }
        }

        let mut res = String::new();
        for (atom, count) in counts {
            res.push_str(&atom);
            if count > 1 {
                res.push_str(&count.to_string());
            }
        }
        res
    }
}
```

```typescript
class Solution {
    /**
     * @param {string} formula
     * @return {string}
     */
    countOfAtoms(formula: string): string {
        const counts = new Map<string, number>();
        const factors: number[] = [];
        let factor = 1;
        let num = 0;
        let i = formula.length - 1;

        while (i >= 0) {
            const c = formula[i];
            if (c >= '0' && c <= '9') {
                const end = i + 1;
                while (i >= 0 && formula[i] >= '0' && formula[i] <= '9') {
                    i--;
                }
                num = Number(formula.slice(i + 1, end));
            } else if (c === ')') {
                const mult = num || 1;
                factors.push(mult);
                factor *= mult;
                num = 0;
                i--;
            } else if (c === '(') {
                factor /= factors.pop()!;
                i--;
            } else {
                const end = i + 1;
                while (formula[i] >= 'a' && formula[i] <= 'z') {
                    i--;
                }
                const atom = formula.slice(i, end);
                counts.set(atom, (counts.get(atom) || 0) + factor * (num || 1));
                num = 0;
                i--;
            }
        }

        return [...counts.keys()]
            .sort()
            .map(
                (atom) =>
                    atom + (counts.get(atom)! > 1 ? counts.get(atom)! : ''),
            )
            .join('');
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n + k \log k)$
- Space complexity: $O(n)$

> Where $n$ is the length of `formula` and $k$ is the number of distinct elements ($k \le n$). Each character is visited once, and sorting the distinct elements takes $O(k \log k)$ time.

---

## Common Pitfalls

### Culture-Sensitive String Sorting in C#

In C#, `new SortedDictionary<string, long>()` without a comparer uses the current culture's collation rules rather than ASCII/ordinal order, which can misorder names like `"C"` and `"Ca"` or mixed-case strings. Always pass `StringComparer.Ordinal` to ensure standard lexicographic ordering.

### Appending Counts of 1

The problem specifies that elements with a total count of `1` must appear without a trailing digit (for example, `"H2O"`, not `"H2O1"`). Always check `count > 1` before appending the numeric count to the output string.

### Missing Multipliers and 32-Bit Overflow

A group or element may omit its count (implying `1`), so a `')'` not followed by digits must still push `1` onto the multiplier stack in the reverse-traversal approach to stay balanced with its matching `'('`. Additionally, counts can reach $2^{31} - 1$ (`2147483647`), so use 64-bit integers during parsing and accumulation to avoid signed 32-bit overflow.
