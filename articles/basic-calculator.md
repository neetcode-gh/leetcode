## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Stack Data Structure** - Saving the state outside a parenthesis and restoring it when the parenthesis closes
- **String Parsing** - Building multi-digit numbers one character at a time
- **Sign Handling** - Treating subtraction as adding a negative, and a minus in front of a group as a multiplier of `-1`

---

## 1. Stack (Save Result and Sign)

### Intuition

Without parentheses the expression is just a running sum. Each number is added to the result after being multiplied by the sign of the operator in front of it, so `12 - 5 + 3` is `12 + (-5) + 3`.

Parentheses start a fresh sub-expression whose value is then added to or subtracted from what came before. When we see `'('`, we save the current `res` and the `sign` that sits in front of the group on a stack, then restart with `res = 0` and `sign = 1` for the inside. When we see `')'`, we finish the inner sum, multiply it by the saved sign, and add it to the saved result.

Nothing is evaluated recursively, which matters here because an expression of `3 * 10^5` characters can be nested tens of thousands of levels deep. An explicit stack has no call-depth limit.

### Algorithm

1. Initialize `res = 0`, `sign = 1`, `num = 0` and an empty stack.
2. For each character `c` in `s`:
    - If `c` is a digit, set `num = num * 10 + digit`.
    - If `c` is `'+'` or `'-'`, add `sign * num` to `res`, reset `num = 0`, and set `sign` to `1` or `-1`.
    - If `c` is `'('`, push `res`, then push `sign`. Reset `res = 0` and `sign = 1`.
    - If `c` is `')'`, add `sign * num` to `res` and reset `num = 0`. Then pop the saved sign and multiply `res` by it, pop the saved result and add it to `res`.
    - Spaces are ignored.
3. Return `res + sign * num` to include the last number.

::tabs-start

```python
class Solution:
    def calculate(self, s: str) -> int:
        res = 0
        sign = 1
        num = 0
        stack = []

        for c in s:
            if c.isdigit():
                num = num * 10 + int(c)
            elif c == '+' or c == '-':
                res += sign * num
                num = 0
                sign = 1 if c == '+' else -1
            elif c == '(':
                stack.append(res)
                stack.append(sign)
                res = 0
                sign = 1
            elif c == ')':
                res += sign * num
                num = 0
                res *= stack.pop()
                res += stack.pop()

        return res + sign * num
```

```java
public class Solution {
    public int calculate(String s) {
        int res = 0;
        int sign = 1;
        int num = 0;
        Deque<Integer> stack = new ArrayDeque<>();

        for (char c : s.toCharArray()) {
            if (Character.isDigit(c)) {
                num = num * 10 + (c - '0');
            } else if (c == '+' || c == '-') {
                res += sign * num;
                num = 0;
                sign = c == '+' ? 1 : -1;
            } else if (c == '(') {
                stack.push(res);
                stack.push(sign);
                res = 0;
                sign = 1;
            } else if (c == ')') {
                res += sign * num;
                num = 0;
                res *= stack.pop();
                res += stack.pop();
            }
        }

        return res + sign * num;
    }
}
```

```cpp
class Solution {
public:
    int calculate(string s) {
        int res = 0;
        int sign = 1;
        int num = 0;
        stack<int> st;

        for (char c : s) {
            if (isdigit(c)) {
                num = num * 10 + (c - '0');
            } else if (c == '+' || c == '-') {
                res += sign * num;
                num = 0;
                sign = c == '+' ? 1 : -1;
            } else if (c == '(') {
                st.push(res);
                st.push(sign);
                res = 0;
                sign = 1;
            } else if (c == ')') {
                res += sign * num;
                num = 0;
                res *= st.top();
                st.pop();
                res += st.top();
                st.pop();
            }
        }

        return res + sign * num;
    }
};
```

```javascript
class Solution {
    /**
     * @param {string} s
     * @return {number}
     */
    calculate(s) {
        let res = 0;
        let sign = 1;
        let num = 0;
        const stack = [];

        for (const c of s) {
            if (c >= '0' && c <= '9') {
                num = num * 10 + (c.charCodeAt(0) - 48);
            } else if (c === '+' || c === '-') {
                res += sign * num;
                num = 0;
                sign = c === '+' ? 1 : -1;
            } else if (c === '(') {
                stack.push(res);
                stack.push(sign);
                res = 0;
                sign = 1;
            } else if (c === ')') {
                res += sign * num;
                num = 0;
                res *= stack.pop();
                res += stack.pop();
            }
        }

        return res + sign * num;
    }
}
```

```csharp
public class Solution {
    public int Calculate(string s) {
        int res = 0;
        int sign = 1;
        int num = 0;
        Stack<int> stack = new Stack<int>();

        foreach (char c in s) {
            if (char.IsDigit(c)) {
                num = num * 10 + (c - '0');
            } else if (c == '+' || c == '-') {
                res += sign * num;
                num = 0;
                sign = c == '+' ? 1 : -1;
            } else if (c == '(') {
                stack.Push(res);
                stack.Push(sign);
                res = 0;
                sign = 1;
            } else if (c == ')') {
                res += sign * num;
                num = 0;
                res *= stack.Pop();
                res += stack.Pop();
            }
        }

        return res + sign * num;
    }
}
```

```go
func calculate(s string) int {
    res, sign, num := 0, 1, 0
    stack := []int{}

    for i := 0; i < len(s); i++ {
        c := s[i]
        switch {
        case c >= '0' && c <= '9':
            num = num*10 + int(c-'0')
        case c == '+' || c == '-':
            res += sign * num
            num = 0
            if c == '+' {
                sign = 1
            } else {
                sign = -1
            }
        case c == '(':
            stack = append(stack, res, sign)
            res, sign = 0, 1
        case c == ')':
            res += sign * num
            num = 0
            res = stack[len(stack)-2] + stack[len(stack)-1]*res
            stack = stack[:len(stack)-2]
        }
    }

    return res + sign*num
}
```

```kotlin
class Solution {
    fun calculate(s: String): Int {
        var res = 0
        var sign = 1
        var num = 0
        val stack = IntArray(s.length + 2)
        var top = 0

        for (c in s) {
            if (c in '0'..'9') {
                num = num * 10 + (c - '0')
            } else if (c == '+' || c == '-') {
                res += sign * num
                num = 0
                sign = if (c == '+') 1 else -1
            } else if (c == '(') {
                stack[top++] = res
                stack[top++] = sign
                res = 0
                sign = 1
            } else if (c == ')') {
                res += sign * num
                num = 0
                res *= stack[--top]
                res += stack[--top]
            }
        }

        return res + sign * num
    }
}
```

```swift
class Solution {
    func calculate(_ s: String) -> Int {
        var res = 0
        var sign = 1
        var num = 0
        var stack = [Int]()

        for c in s.utf8 {
            if c >= 48 && c <= 57 {
                num = num * 10 + Int(c - 48)
            } else if c == 43 || c == 45 {
                res += sign * num
                num = 0
                sign = c == 43 ? 1 : -1
            } else if c == 40 {
                stack.append(res)
                stack.append(sign)
                res = 0
                sign = 1
            } else if c == 41 {
                res += sign * num
                num = 0
                res *= stack.removeLast()
                res += stack.removeLast()
            }
        }

        return res + sign * num
    }
}
```

```rust
impl Solution {
    pub fn calculate(s: String) -> i32 {
        let mut res = 0;
        let mut sign = 1;
        let mut num = 0;
        let mut stack: Vec<i32> = Vec::new();

        for c in s.bytes() {
            match c {
                b'0'..=b'9' => num = num * 10 + (c - b'0') as i32,
                b'+' | b'-' => {
                    res += sign * num;
                    num = 0;
                    sign = if c == b'+' { 1 } else { -1 };
                }
                b'(' => {
                    stack.push(res);
                    stack.push(sign);
                    res = 0;
                    sign = 1;
                }
                b')' => {
                    res += sign * num;
                    num = 0;
                    res *= stack.pop().unwrap();
                    res += stack.pop().unwrap();
                }
                _ => {}
            }
        }

        res + sign * num
    }
}
```

```typescript
class Solution {
    /**
     * @param {string} s
     * @return {number}
     */
    calculate(s: string): number {
        let res = 0;
        let sign = 1;
        let num = 0;
        const stack: number[] = [];

        for (const c of s) {
            if (c >= '0' && c <= '9') {
                num = num * 10 + (c.charCodeAt(0) - 48);
            } else if (c === '+' || c === '-') {
                res += sign * num;
                num = 0;
                sign = c === '+' ? 1 : -1;
            } else if (c === '(') {
                stack.push(res);
                stack.push(sign);
                res = 0;
                sign = 1;
            } else if (c === ')') {
                res += sign * num;
                num = 0;
                res *= stack.pop()!;
                res += stack.pop()!;
            }
        }

        return res + sign * num;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n)$
- Space complexity: $O(n)$

> Where $n$ is the length of the string `s`.

---

## 2. Stack of Effective Signs

### Intuition

Parentheses only matter because a minus in front of a group flips the sign of everything inside it. We can account for that without saving partial results. Keep one running total `res` for the whole expression, and a stack whose top is the sign that applies to the group we are currently inside (`1` at the top level).

Each number is added with `sign = (sign of its own operator) * (sign of the enclosing groups)`. When `'('` appears, the sign that was in front of it is the new enclosing sign, so we push it. When `')'` appears, we pop it and go back to the outer sign. This flattens the whole expression into a single sum.

For example, in `-(4 - (6 + 1)) + 2`, the stack holds `-1` inside the outer group, so `4` is added as `-4`. The `-` before the inner group turns into `-1 * -1 = 1`, which is pushed for the inner group, so `6` and `1` are added as `+6` and `+1`. The total is `-4 + 6 + 1 + 2 = 5`.

### Algorithm

1. Initialize `res = 0`, `num = 0`, `sign = 1`, and a stack containing `1`.
2. For each character `c` in `s`:
    - If `c` is a digit, set `num = num * 10 + digit`.
    - If `c` is `'+'` or `'-'`, add `sign * num` to `res`, reset `num = 0`, and set `sign = (c == '+' ? 1 : -1) * stack.top`.
    - If `c` is `'('`, push `sign`.
    - If `c` is `')'`, add `sign * num` to `res`, reset `num = 0`, and pop the stack.
    - Spaces are ignored.
3. Return `res + sign * num`.

::tabs-start

```python
class Solution:
    def calculate(self, s: str) -> int:
        res = 0
        num = 0
        sign = 1
        stack = [1]

        for c in s:
            if c.isdigit():
                num = num * 10 + int(c)
            elif c == '+' or c == '-':
                res += sign * num
                num = 0
                sign = stack[-1] if c == '+' else -stack[-1]
            elif c == '(':
                stack.append(sign)
            elif c == ')':
                res += sign * num
                num = 0
                stack.pop()

        return res + sign * num
```

```java
public class Solution {
    public int calculate(String s) {
        long res = 0;
        int num = 0;
        int sign = 1;
        Deque<Integer> stack = new ArrayDeque<>();
        stack.push(1);

        for (char c : s.toCharArray()) {
            if (Character.isDigit(c)) {
                num = num * 10 + (c - '0');
            } else if (c == '+' || c == '-') {
                res += sign * num;
                num = 0;
                sign = c == '+' ? stack.peek() : -stack.peek();
            } else if (c == '(') {
                stack.push(sign);
            } else if (c == ')') {
                res += sign * num;
                num = 0;
                stack.pop();
            }
        }

        return (int) (res + sign * num);
    }
}
```

```cpp
class Solution {
public:
    int calculate(string s) {
        long long res = 0;
        int num = 0;
        int sign = 1;
        stack<int> st;
        st.push(1);

        for (char c : s) {
            if (isdigit(c)) {
                num = num * 10 + (c - '0');
            } else if (c == '+' || c == '-') {
                res += sign * num;
                num = 0;
                sign = c == '+' ? st.top() : -st.top();
            } else if (c == '(') {
                st.push(sign);
            } else if (c == ')') {
                res += sign * num;
                num = 0;
                st.pop();
            }
        }

        return (int) (res + sign * num);
    }
};
```

```javascript
class Solution {
    /**
     * @param {string} s
     * @return {number}
     */
    calculate(s) {
        let res = 0;
        let num = 0;
        let sign = 1;
        const stack = [1];

        for (const c of s) {
            if (c >= '0' && c <= '9') {
                num = num * 10 + (c.charCodeAt(0) - 48);
            } else if (c === '+' || c === '-') {
                res += sign * num;
                num = 0;
                const outer = stack[stack.length - 1];
                sign = c === '+' ? outer : -outer;
            } else if (c === '(') {
                stack.push(sign);
            } else if (c === ')') {
                res += sign * num;
                num = 0;
                stack.pop();
            }
        }

        return res + sign * num;
    }
}
```

```csharp
public class Solution {
    public int Calculate(string s) {
        long res = 0;
        int num = 0;
        int sign = 1;
        Stack<int> stack = new Stack<int>();
        stack.Push(1);

        foreach (char c in s) {
            if (char.IsDigit(c)) {
                num = num * 10 + (c - '0');
            } else if (c == '+' || c == '-') {
                res += sign * num;
                num = 0;
                sign = c == '+' ? stack.Peek() : -stack.Peek();
            } else if (c == '(') {
                stack.Push(sign);
            } else if (c == ')') {
                res += sign * num;
                num = 0;
                stack.Pop();
            }
        }

        return (int) (res + sign * num);
    }
}
```

```go
func calculate(s string) int {
    res, num, sign := 0, 0, 1
    stack := []int{1}

    for i := 0; i < len(s); i++ {
        c := s[i]
        switch {
        case c >= '0' && c <= '9':
            num = num*10 + int(c-'0')
        case c == '+' || c == '-':
            res += sign * num
            num = 0
            outer := stack[len(stack)-1]
            if c == '+' {
                sign = outer
            } else {
                sign = -outer
            }
        case c == '(':
            stack = append(stack, sign)
        case c == ')':
            res += sign * num
            num = 0
            stack = stack[:len(stack)-1]
        }
    }

    return res + sign*num
}
```

```kotlin
class Solution {
    fun calculate(s: String): Int {
        var res = 0L
        var num = 0
        var sign = 1
        val stack = IntArray(s.length + 2)
        var top = 0
        stack[top++] = 1

        for (c in s) {
            if (c in '0'..'9') {
                num = num * 10 + (c - '0')
            } else if (c == '+' || c == '-') {
                res += sign * num
                num = 0
                sign = if (c == '+') stack[top - 1] else -stack[top - 1]
            } else if (c == '(') {
                stack[top++] = sign
            } else if (c == ')') {
                res += sign * num
                num = 0
                top--
            }
        }

        return (res + sign * num).toInt()
    }
}
```

```swift
class Solution {
    func calculate(_ s: String) -> Int {
        var res = 0
        var num = 0
        var sign = 1
        var stack = [1]

        for c in s.utf8 {
            if c >= 48 && c <= 57 {
                num = num * 10 + Int(c - 48)
            } else if c == 43 || c == 45 {
                res += sign * num
                num = 0
                let outer = stack[stack.count - 1]
                sign = c == 43 ? outer : -outer
            } else if c == 40 {
                stack.append(sign)
            } else if c == 41 {
                res += sign * num
                num = 0
                stack.removeLast()
            }
        }

        return res + sign * num
    }
}
```

```rust
impl Solution {
    pub fn calculate(s: String) -> i32 {
        let mut res: i64 = 0;
        let mut num = 0;
        let mut sign = 1;
        let mut stack: Vec<i32> = vec![1];

        for c in s.bytes() {
            match c {
                b'0'..=b'9' => num = num * 10 + (c - b'0') as i32,
                b'+' | b'-' => {
                    res += (sign * num) as i64;
                    num = 0;
                    let outer = *stack.last().unwrap();
                    sign = if c == b'+' { outer } else { -outer };
                }
                b'(' => stack.push(sign),
                b')' => {
                    res += (sign * num) as i64;
                    num = 0;
                    stack.pop();
                }
                _ => {}
            }
        }

        (res + (sign * num) as i64) as i32
    }
}
```

```typescript
class Solution {
    /**
     * @param {string} s
     * @return {number}
     */
    calculate(s: string): number {
        let res = 0;
        let num = 0;
        let sign = 1;
        const stack: number[] = [1];

        for (const c of s) {
            if (c >= '0' && c <= '9') {
                num = num * 10 + (c.charCodeAt(0) - 48);
            } else if (c === '+' || c === '-') {
                res += sign * num;
                num = 0;
                const outer = stack[stack.length - 1];
                sign = c === '+' ? outer : -outer;
            } else if (c === '(') {
                stack.push(sign);
            } else if (c === ')') {
                res += sign * num;
                num = 0;
                stack.pop();
            }
        }

        return res + sign * num;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n)$
- Space complexity: $O(n)$

> Where $n$ is the length of the string `s`.

---

## Common Pitfalls

### Forgetting the Last Number

A number is only added to the result when the next operator or parenthesis shows up. If the expression ends with a digit, that final number is still sitting in `num`. Return `res + sign * num`, not just `res`.

### Mishandling Unary Minus

A `'-'` at the start of the expression or right after `'('` has no left operand. Because `num` is `0` at that point, adding `sign * num` before updating the sign is harmless, so the same operator branch handles `"-(2 + 3)"` and `"(-5) + 3"` without special cases.

### Using Recursion on Deeply Nested Input

A recursive descent parser calls itself once per open parenthesis. The input can nest tens of thousands of groups, which overflows the call stack in most languages. Keep the nesting state in an explicit stack instead.

### Not Applying the Sign to the Whole Group

In `1 - (2 + 3)`, the minus applies to both `2` and `3`, not just the first term. Either multiply the finished group by the saved sign when `')'` closes, or carry the enclosing sign into every operator inside the group.
