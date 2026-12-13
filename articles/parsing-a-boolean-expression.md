## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Stack Data Structure** - Using LIFO push and pop operations to evaluate nested parenthesized expressions
- **Boolean Logic** - Evaluating NOT (`!`), AND (`&`), and OR (`|`) over one or more boolean operands
- **String Parsing** - Scanning character streams and handling delimiters such as parentheses and commas

---

## 1. Single Stack

### Intuition

Boolean expressions in this grammar are nested inside parentheses, and every closing parenthesis `)` finishes the innermost active sub-expression. A stack naturally tracks all pending operators and evaluated operands in order.

As we scan `expression` from left to right, we skip commas and push every character other than `)` onto the stack. Whenever we hit `)`, all boolean results belonging to that innermost group sit right on top of the stack up to the matching `(`. We pop those values while recording whether we saw at least one `'t'` (`hasTrue`) and at least one `'f'` (`hasFalse`), pop the `(` and the operator right before it, and push the evaluated result (`'t'` or `'f'`) back onto the stack.

### Algorithm

1. Initialize an empty character stack.
2. Iterate through each character `c` in `expression`:
   - If `c == ','`, skip it.
   - If `c != ')'`, push `c` onto the stack.
   - Otherwise (`c == ')'`):
     - Initialize `hasTrue = false` and `hasFalse = false`.
     - Pop from the stack until the top is `'('`, updating `hasTrue` if the popped value is `'t'` and `hasFalse` if it is `'f'`.
     - Pop `'('`, then pop the operator `op`.
     - Compute the group value: `!hasTrue` if `op == '!'`, `!hasFalse` if `op == '&'`, or `hasTrue` if `op == '|'`.
     - Push `'t'` if the value is true, otherwise `'f'`.
3. Return whether the single remaining character on the stack is `'t'`.

::tabs-start

```python
class Solution:
    def parseBoolExpr(self, expression: str) -> bool:
        stack = []

        for c in expression:
            if c == ",":
                continue
            if c != ")":
                stack.append(c)
                continue

            has_true = False
            has_false = False
            while stack[-1] != "(":
                val = stack.pop()
                if val == "t":
                    has_true = True
                else:
                    has_false = True

            stack.pop()  # remove '('
            op = stack.pop()

            if op == "!":
                res = not has_true
            elif op == "&":
                res = not has_false
            else:
                res = has_true

            stack.append("t" if res else "f")

        return stack[0] == "t"
```

```java
public class Solution {
    public boolean parseBoolExpr(String expression) {
        Deque<Character> stack = new ArrayDeque<>();

        for (char c : expression.toCharArray()) {
            if (c == ',') {
                continue;
            }
            if (c != ')') {
                stack.push(c);
                continue;
            }

            boolean hasTrue = false;
            boolean hasFalse = false;
            while (stack.peek() != '(') {
                char val = stack.pop();
                if (val == 't') {
                    hasTrue = true;
                } else {
                    hasFalse = true;
                }
            }

            stack.pop(); // remove '('
            char op = stack.pop();

            boolean res;
            if (op == '!') {
                res = !hasTrue;
            } else if (op == '&') {
                res = !hasFalse;
            } else {
                res = hasTrue;
            }

            stack.push(res ? 't' : 'f');
        }

        return stack.peek() == 't';
    }
}
```

```cpp
class Solution {
public:
    bool parseBoolExpr(string expression) {
        vector<char> stack;

        for (char c : expression) {
            if (c == ',') {
                continue;
            }
            if (c != ')') {
                stack.push_back(c);
                continue;
            }

            bool hasTrue = false;
            bool hasFalse = false;
            while (stack.back() != '(') {
                char val = stack.back();
                stack.pop_back();
                if (val == 't') {
                    hasTrue = true;
                } else {
                    hasFalse = true;
                }
            }

            stack.pop_back(); // remove '('
            char op = stack.back();
            stack.pop_back();

            bool res;
            if (op == '!') {
                res = !hasTrue;
            } else if (op == '&') {
                res = !hasFalse;
            } else {
                res = hasTrue;
            }

            stack.push_back(res ? 't' : 'f');
        }

        return stack[0] == 't';
    }
};
```

```javascript
class Solution {
    /**
     * @param {string} expression
     * @return {boolean}
     */
    parseBoolExpr(expression) {
        const stack = [];

        for (const c of expression) {
            if (c === ',') {
                continue;
            }
            if (c !== ')') {
                stack.push(c);
                continue;
            }

            let hasTrue = false;
            let hasFalse = false;
            while (stack[stack.length - 1] !== '(') {
                const val = stack.pop();
                if (val === 't') {
                    hasTrue = true;
                } else {
                    hasFalse = true;
                }
            }

            stack.pop(); // remove '('
            const op = stack.pop();

            let res;
            if (op === '!') {
                res = !hasTrue;
            } else if (op === '&') {
                res = !hasFalse;
            } else {
                res = hasTrue;
            }

            stack.push(res ? 't' : 'f');
        }

        return stack[0] === 't';
    }
}
```

```csharp
public class Solution {
    public bool ParseBoolExpr(string expression) {
        var stack = new Stack<char>();

        foreach (char c in expression) {
            if (c == ',') {
                continue;
            }
            if (c != ')') {
                stack.Push(c);
                continue;
            }

            bool hasTrue = false;
            bool hasFalse = false;
            while (stack.Peek() != '(') {
                char val = stack.Pop();
                if (val == 't') {
                    hasTrue = true;
                } else {
                    hasFalse = true;
                }
            }

            stack.Pop(); // remove '('
            char op = stack.Pop();

            bool res;
            if (op == '!') {
                res = !hasTrue;
            } else if (op == '&') {
                res = !hasFalse;
            } else {
                res = hasTrue;
            }

            stack.Push(res ? 't' : 'f');
        }

        return stack.Peek() == 't';
    }
}
```

```go
func parseBoolExpr(expression string) bool {
    stack := make([]byte, 0, len(expression))

    for i := 0; i < len(expression); i++ {
        c := expression[i]
        if c == ',' {
            continue
        }
        if c != ')' {
            stack = append(stack, c)
            continue
        }

        hasTrue, hasFalse := false, false
        for stack[len(stack)-1] != '(' {
            val := stack[len(stack)-1]
            stack = stack[:len(stack)-1]
            if val == 't' {
                hasTrue = true
            } else {
                hasFalse = true
            }
        }

        stack = stack[:len(stack)-1] // remove '('
        op := stack[len(stack)-1]
        stack = stack[:len(stack)-1]

        var res bool
        if op == '!' {
            res = !hasTrue
        } else if op == '&' {
            res = !hasFalse
        } else {
            res = hasTrue
        }

        if res {
            stack = append(stack, 't')
        } else {
            stack = append(stack, 'f')
        }
    }

    return stack[0] == 't'
}
```

```kotlin
class Solution {
    fun parseBoolExpr(expression: String): Boolean {
        val stack = ArrayList<Char>()

        for (c in expression) {
            if (c == ',') {
                continue
            }
            if (c != ')') {
                stack.add(c)
                continue
            }

            var hasTrue = false
            var hasFalse = false
            while (stack.last() != '(') {
                val value = stack.removeAt(stack.lastIndex)
                if (value == 't') {
                    hasTrue = true
                } else {
                    hasFalse = true
                }
            }

            stack.removeAt(stack.lastIndex) // remove '('
            val op = stack.removeAt(stack.lastIndex)

            val res = when (op) {
                '!' -> !hasTrue
                '&' -> !hasFalse
                else -> hasTrue
            }

            stack.add(if (res) 't' else 'f')
        }

        return stack[0] == 't'
    }
}
```

```swift
class Solution {
    func parseBoolExpr(_ expression: String) -> Bool {
        var stack = [Character]()

        for c in expression {
            if c == "," {
                continue
            }
            if c != ")" {
                stack.append(c)
                continue
            }

            var hasTrue = false
            var hasFalse = false
            while stack.last != "(" {
                let val = stack.removeLast()
                if val == "t" {
                    hasTrue = true
                } else {
                    hasFalse = true
                }
            }

            stack.removeLast() // remove '('
            let op = stack.removeLast()

            let res: Bool
            if op == "!" {
                res = !hasTrue
            } else if op == "&" {
                res = !hasFalse
            } else {
                res = hasTrue
            }

            stack.append(res ? "t" : "f")
        }

        return stack[0] == "t"
    }
}
```

```rust
impl Solution {
    pub fn parse_bool_expr(expression: String) -> bool {
        let mut stack: Vec<u8> = Vec::new();

        for c in expression.bytes() {
            if c == b',' {
                continue;
            }
            if c != b')' {
                stack.push(c);
                continue;
            }

            let mut has_true = false;
            let mut has_false = false;
            while *stack.last().unwrap() != b'(' {
                let val = stack.pop().unwrap();
                if val == b't' {
                    has_true = true;
                } else {
                    has_false = true;
                }
            }

            stack.pop(); // remove '('
            let op = stack.pop().unwrap();

            let res = match op {
                b'!' => !has_true,
                b'&' => !has_false,
                _ => has_true,
            };

            stack.push(if res { b't' } else { b'f' });
        }

        stack[0] == b't'
    }
}
```

```typescript
class Solution {
    /**
     * @param {string} expression
     * @return {boolean}
     */
    parseBoolExpr(expression: string): boolean {
        const stack: string[] = [];

        for (const c of expression) {
            if (c === ',') {
                continue;
            }
            if (c !== ')') {
                stack.push(c);
                continue;
            }

            let hasTrue = false;
            let hasFalse = false;
            while (stack[stack.length - 1] !== '(') {
                const val = stack.pop();
                if (val === 't') {
                    hasTrue = true;
                } else {
                    hasFalse = true;
                }
            }

            stack.pop(); // remove '('
            const op = stack.pop();

            let res: boolean;
            if (op === '!') {
                res = !hasTrue;
            } else if (op === '&') {
                res = !hasFalse;
            } else {
                res = hasTrue;
            }

            stack.push(res ? 't' : 'f');
        }

        return stack[0] === 't';
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n)$
- Space complexity: $O(n)$

> Where $n$ is the length of `expression`. Each character is pushed onto and popped from the stack at most once.

---

## 2. Iterative State Stack (Incremental Evaluation)

### Intuition

In the single-stack approach, a flat expression like `&(t,t,...,t)` pushes every literal onto the stack even though we only need a single running boolean per active operator. Instead, we can maintain two parallel stacks (one for operators and one for their accumulated boolean results) with just one entry per open nesting level.

When we see `&`, we initialize its accumulator to `true` (the identity for AND). When we see `|`, we initialize its accumulator to `false` (the identity for OR). When we see `!`, its single argument will overwrite the accumulator with its negation. Each time a boolean value is produced — either from a literal (`t`/`f`) or by closing a group `)` — we immediately fold it into the enclosing operator's accumulator. This reduces auxiliary memory to the maximum nesting depth $d$ instead of the total expression length $n$.

### Algorithm

1. Initialize two empty stacks `ops` (operators) and `vals` (accumulated boolean results), and `res = false`.
2. Iterate through each character `c` in `expression`:
   - If `c` is `'!'`, `'&'`, or `'|'`: push `c` onto `ops`, and push `c != '|'` onto `vals` (`true` for `'&'` and `'!'`, `false` for `'|'`).
   - If `c` is `'('` or `','`: skip it.
   - Otherwise (`c` is `'t'`, `'f'`, or `')'`):
     - Determine `val`: `true` for `'t'`, `false` for `'f'`, or pop from `ops` and `vals` (using the popped boolean) for `')'`.
     - If `ops` is empty, set `res = val`.
     - Otherwise, fold `val` into `vals.back()` according to `ops.back()`:
       - `'!'`: set `vals.back() = !val`.
       - `'&'`: set `vals.back() = vals.back() && val`.
       - `'|'`: set `vals.back() = vals.back() || val`.
3. Return `res`.

::tabs-start

```python
class Solution:
    def parseBoolExpr(self, expression: str) -> bool:
        ops = []
        vals = []
        res = False

        for c in expression:
            if c in "!&|":
                ops.append(c)
                vals.append(c != "|")
            elif c in "(,":
                continue
            else:
                if c == ")":
                    ops.pop()
                    val = vals.pop()
                else:
                    val = c == "t"

                if not ops:
                    res = val
                elif ops[-1] == "!":
                    vals[-1] = not val
                elif ops[-1] == "&":
                    vals[-1] = vals[-1] and val
                else:
                    vals[-1] = vals[-1] or val

        return res
```

```java
public class Solution {
    public boolean parseBoolExpr(String expression) {
        List<Character> ops = new ArrayList<>();
        List<Boolean> vals = new ArrayList<>();
        boolean res = false;

        for (int i = 0; i < expression.length(); i++) {
            char c = expression.charAt(i);
            if (c == '!' || c == '&' || c == '|') {
                ops.add(c);
                vals.add(c != '|');
            } else if (c == '(' || c == ',') {
                continue;
            } else {
                boolean val;
                if (c == ')') {
                    int lastIdx = ops.size() - 1;
                    ops.remove(lastIdx);
                    val = vals.remove(lastIdx);
                } else {
                    val = (c == 't');
                }

                int last = ops.size() - 1;
                if (last < 0) {
                    res = val;
                } else if (ops.get(last) == '!') {
                    vals.set(last, !val);
                } else if (ops.get(last) == '&') {
                    vals.set(last, vals.get(last) && val);
                } else {
                    vals.set(last, vals.get(last) || val);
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
    bool parseBoolExpr(string expression) {
        vector<char> ops;
        vector<bool> vals;
        bool res = false;

        for (char c : expression) {
            if (c == '!' || c == '&' || c == '|') {
                ops.push_back(c);
                vals.push_back(c != '|');
            } else if (c == '(' || c == ',') {
                continue;
            } else {
                bool val;
                if (c == ')') {
                    ops.pop_back();
                    val = vals.back();
                    vals.pop_back();
                } else {
                    val = (c == 't');
                }

                if (ops.empty()) {
                    res = val;
                } else if (ops.back() == '!') {
                    vals.back() = !val;
                } else if (ops.back() == '&') {
                    vals.back() = vals.back() && val;
                } else {
                    vals.back() = vals.back() || val;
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
     * @param {string} expression
     * @return {boolean}
     */
    parseBoolExpr(expression) {
        const ops = [];
        const vals = [];
        let res = false;

        for (const c of expression) {
            if (c === '!' || c === '&' || c === '|') {
                ops.push(c);
                vals.push(c !== '|');
            } else if (c === '(' || c === ',') {
                continue;
            } else {
                let val;
                if (c === ')') {
                    ops.pop();
                    val = vals.pop();
                } else {
                    val = c === 't';
                }

                const last = ops.length - 1;
                if (last < 0) {
                    res = val;
                } else if (ops[last] === '!') {
                    vals[last] = !val;
                } else if (ops[last] === '&') {
                    vals[last] = vals[last] && val;
                } else {
                    vals[last] = vals[last] || val;
                }
            }
        }

        return res;
    }
}
```

```csharp
public class Solution {
    public bool ParseBoolExpr(string expression) {
        var ops = new List<char>();
        var vals = new List<bool>();
        bool res = false;

        foreach (char c in expression) {
            if (c == '!' || c == '&' || c == '|') {
                ops.Add(c);
                vals.Add(c != '|');
            } else if (c == '(' || c == ',') {
                continue;
            } else {
                bool val;
                if (c == ')') {
                    int lastIdx = ops.Count - 1;
                    ops.RemoveAt(lastIdx);
                    val = vals[lastIdx];
                    vals.RemoveAt(lastIdx);
                } else {
                    val = (c == 't');
                }

                int last = ops.Count - 1;
                if (last < 0) {
                    res = val;
                } else if (ops[last] == '!') {
                    vals[last] = !val;
                } else if (ops[last] == '&') {
                    vals[last] = vals[last] && val;
                } else {
                    vals[last] = vals[last] || val;
                }
            }
        }

        return res;
    }
}
```

```go
func parseBoolExpr(expression string) bool {
    ops := []byte{}
    vals := []bool{}
    res := false

    for i := 0; i < len(expression); i++ {
        c := expression[i]
        if c == '!' || c == '&' || c == '|' {
            ops = append(ops, c)
            vals = append(vals, c != '|')
        } else if c == '(' || c == ',' {
            continue
        } else {
            var val bool
            if c == ')' {
                ops = ops[:len(ops)-1]
                val = vals[len(vals)-1]
                vals = vals[:len(vals)-1]
            } else {
                val = c == 't'
            }

            last := len(ops) - 1
            if last < 0 {
                res = val
            } else if ops[last] == '!' {
                vals[last] = !val
            } else if ops[last] == '&' {
                vals[last] = vals[last] && val
            } else {
                vals[last] = vals[last] || val
            }
        }
    }

    return res
}
```

```kotlin
class Solution {
    fun parseBoolExpr(expression: String): Boolean {
        val ops = ArrayList<Char>()
        val vals = ArrayList<Boolean>()
        var res = false

        for (c in expression) {
            if (c == '!' || c == '&' || c == '|') {
                ops.add(c)
                vals.add(c != '|')
            } else if (c == '(' || c == ',') {
                continue
            } else {
                val value = if (c == ')') {
                    ops.removeAt(ops.lastIndex)
                    vals.removeAt(vals.lastIndex)
                } else {
                    c == 't'
                }

                val last = ops.lastIndex
                if (last < 0) {
                    res = value
                } else if (ops[last] == '!') {
                    vals[last] = !value
                } else if (ops[last] == '&') {
                    vals[last] = vals[last] && value
                } else {
                    vals[last] = vals[last] || value
                }
            }
        }

        return res
    }
}
```

```swift
class Solution {
    func parseBoolExpr(_ expression: String) -> Bool {
        var ops = [UInt8]()
        var vals = [Bool]()
        var res = false

        for c in expression.utf8 {
            if c == 33 || c == 38 || c == 124 { // '!', '&', '|'
                ops.append(c)
                vals.append(c != 124)
            } else if c == 40 || c == 44 { // '(', ','
                continue
            } else {
                let val: Bool
                if c == 41 { // ')'
                    ops.removeLast()
                    val = vals.removeLast()
                } else {
                    val = (c == 116) // 't'
                }

                let last = ops.count - 1
                if last < 0 {
                    res = val
                } else if ops[last] == 33 {
                    vals[last] = !val
                } else if ops[last] == 38 {
                    vals[last] = vals[last] && val
                } else {
                    vals[last] = vals[last] || val
                }
            }
        }

        return res
    }
}
```

```rust
impl Solution {
    pub fn parse_bool_expr(expression: String) -> bool {
        let mut ops: Vec<u8> = Vec::new();
        let mut vals: Vec<bool> = Vec::new();
        let mut res = false;

        for c in expression.bytes() {
            if c == b'!' || c == b'&' || c == b'|' {
                ops.push(c);
                vals.push(c != b'|');
            } else if c == b'(' || c == b',' {
                continue;
            } else {
                let val = if c == b')' {
                    ops.pop();
                    vals.pop().unwrap()
                } else {
                    c == b't'
                };

                if let Some(&op) = ops.last() {
                    let top = vals.last_mut().unwrap();
                    match op {
                        b'!' => *top = !val,
                        b'&' => *top = *top && val,
                        _ => *top = *top || val,
                    }
                } else {
                    res = val;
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
     * @param {string} expression
     * @return {boolean}
     */
    parseBoolExpr(expression: string): boolean {
        const ops: string[] = [];
        const vals: boolean[] = [];
        let res = false;

        for (const c of expression) {
            if (c === '!' || c === '&' || c === '|') {
                ops.push(c);
                vals.push(c !== '|');
            } else if (c === '(' || c === ',') {
                continue;
            } else {
                let val: boolean;
                if (c === ')') {
                    ops.pop();
                    val = vals.pop()!;
                } else {
                    val = c === 't';
                }

                const last = ops.length - 1;
                if (last < 0) {
                    res = val;
                } else if (ops[last] === '!') {
                    vals[last] = !val;
                } else if (ops[last] === '&') {
                    vals[last] = vals[last] && val;
                } else {
                    vals[last] = vals[last] || val;
                }
            }
        }

        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n)$
- Space complexity: $O(d)$

> Where $n$ is the length of `expression` and $d$ is the maximum nesting depth of parentheses ($d \le n / 3$).

---

## Common Pitfalls

### Recursion Depth Overflow on Deeply Nested Expressions

With `expression.length <= 20000`, an expression like `!(!(...!(t)...))` can nest over 6,600 levels deep. A recursive-descent parser exceeds Python's default recursion limit (1,000) and can trigger stack overflows in other runtimes, so an explicit iterative stack is much safer.

### Forgetting Single-Literal Expressions

The entire expression can be just `"t"` or `"f"` with no operators or parentheses at all. Make sure your parser handles the case where the operator stack is empty when encountering a literal.

### Short-Circuiting Without Consuming Remaining Arguments

In a recursive or streaming parser, returning early upon seeing the first `f` inside `&(...)` or the first `t` inside `|(...)` without advancing past the rest of the parenthesized group leaves unconsumed characters that corrupt the outer expression. Always finish scanning through the matching `)`.
