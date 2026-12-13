## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Stacks** - Tracking nested opening parentheses so inner pairs are matched and processed before outer pairs
- **Two-Pointer Reversal** - Reversing a contiguous subarray or substring in place in linear time
- **Index Mapping** - Precomputing matching bracket positions to jump between paired indices in constant time

---

## 1. Stack

### Intuition

Because parentheses are balanced and inner pairs must be reversed before outer pairs, a stack naturally models the nesting structure. As we scan `s` from left to right, we append every letter directly to a result buffer. Whenever we see `(`, we push the current length of the result buffer onto the stack to mark where this parenthesized group starts. When we encounter `)`, we pop the most recent start index and reverse the slice of the result buffer from that index to the end, effectively reversing the innermost group in place.

### Algorithm

1. Initialize an empty result buffer `res` and an empty stack `openIndices`.
2. Iterate through each character `c` in `s`:
   - If `c == '('`, push the current length of `res` onto `openIndices`.
   - Else if `c == ')'`, pop `start` from `openIndices` and reverse `res` from index `start` to the end.
   - Otherwise, append `c` to `res`.
3. Join and return the characters in `res`.

::tabs-start

```python
class Solution:
    def reverseParentheses(self, s: str) -> str:
        res = []
        open_indices = []

        for c in s:
            if c == "(":
                open_indices.append(len(res))
            elif c == ")":
                start = open_indices.pop()
                res[start:] = reversed(res[start:])
            else:
                res.append(c)

        return "".join(res)
```

```java
public class Solution {
    public String reverseParentheses(String s) {
        StringBuilder res = new StringBuilder();
        Deque<Integer> openIndices = new ArrayDeque<>();

        for (int i = 0; i < s.length(); i++) {
            char c = s.charAt(i);
            if (c == '(') {
                openIndices.push(res.length());
            } else if (c == ')') {
                int l = openIndices.pop();
                int r = res.length() - 1;
                while (l < r) {
                    char tmp = res.charAt(l);
                    res.setCharAt(l, res.charAt(r));
                    res.setCharAt(r, tmp);
                    l++;
                    r--;
                }
            } else {
                res.append(c);
            }
        }

        return res.toString();
    }
}
```

```cpp
class Solution {
public:
    string reverseParentheses(string s) {
        string res;
        vector<int> openIndices;

        for (char c : s) {
            if (c == '(') {
                openIndices.push_back(res.size());
            } else if (c == ')') {
                int start = openIndices.back();
                openIndices.pop_back();
                reverse(res.begin() + start, res.end());
            } else {
                res.push_back(c);
            }
        }

        return res;
    }
};
```

```javascript
class Solution {
    /**
     * @param {string} s
     * @return {string}
     */
    reverseParentheses(s) {
        const res = [];
        const openIndices = [];

        for (const c of s) {
            if (c === '(') {
                openIndices.push(res.length);
            } else if (c === ')') {
                let l = openIndices.pop();
                let r = res.length - 1;
                while (l < r) {
                    [res[l], res[r]] = [res[r], res[l]];
                    l++;
                    r--;
                }
            } else {
                res.push(c);
            }
        }

        return res.join('');
    }
}
```

```csharp
public class Solution {
    public string ReverseParentheses(string s) {
        var res = new StringBuilder();
        var openIndices = new Stack<int>();

        foreach (char c in s) {
            if (c == '(') {
                openIndices.Push(res.Length);
            } else if (c == ')') {
                int l = openIndices.Pop();
                int r = res.Length - 1;
                while (l < r) {
                    char tmp = res[l];
                    res[l] = res[r];
                    res[r] = tmp;
                    l++;
                    r--;
                }
            } else {
                res.Append(c);
            }
        }

        return res.ToString();
    }
}
```

```go
func reverseParentheses(s string) string {
    res := []byte{}
    openIndices := []int{}

    for i := 0; i < len(s); i++ {
        c := s[i]
        if c == '(' {
            openIndices = append(openIndices, len(res))
        } else if c == ')' {
            l := openIndices[len(openIndices)-1]
            openIndices = openIndices[:len(openIndices)-1]
            for r := len(res) - 1; l < r; l, r = l+1, r-1 {
                res[l], res[r] = res[r], res[l]
            }
        } else {
            res = append(res, c)
        }
    }

    return string(res)
}
```

```kotlin
class Solution {
    fun reverseParentheses(s: String): String {
        val res = StringBuilder()
        val openIndices = mutableListOf<Int>()

        for (c in s) {
            if (c == '(') {
                openIndices.add(res.length)
            } else if (c == ')') {
                var l = openIndices.removeAt(openIndices.lastIndex)
                var r = res.length - 1
                while (l < r) {
                    val tmp = res[l]
                    res.setCharAt(l, res[r])
                    res.setCharAt(r, tmp)
                    l++
                    r--
                }
            } else {
                res.append(c)
            }
        }

        return res.toString()
    }
}
```

```swift
class Solution {
    func reverseParentheses(_ s: String) -> String {
        var res = [Character]()
        var openIndices = [Int]()

        for c in s {
            if c == "(" {
                openIndices.append(res.count)
            } else if c == ")" {
                var l = openIndices.removeLast()
                var r = res.count - 1
                while l < r {
                    res.swapAt(l, r)
                    l += 1
                    r -= 1
                }
            } else {
                res.append(c)
            }
        }

        return String(res)
    }
}
```

```rust
impl Solution {
    pub fn reverse_parentheses(s: String) -> String {
        let mut res: Vec<u8> = Vec::new();
        let mut open_indices: Vec<usize> = Vec::new();

        for b in s.bytes() {
            if b == b'(' {
                open_indices.push(res.len());
            } else if b == b')' {
                let start = open_indices.pop().unwrap();
                res[start..].reverse();
            } else {
                res.push(b);
            }
        }

        String::from_utf8(res).unwrap()
    }
}
```

```typescript
class Solution {
    /**
     * @param {string} s
     * @return {string}
     */
    reverseParentheses(s: string): string {
        const res: string[] = [];
        const openIndices: number[] = [];

        for (const c of s) {
            if (c === '(') {
                openIndices.push(res.length);
            } else if (c === ')') {
                let l = openIndices.pop()!;
                let r = res.length - 1;
                while (l < r) {
                    [res[l], res[r]] = [res[r], res[l]];
                    l++;
                    r--;
                }
            } else {
                res.push(c);
            }
        }

        return res.join('');
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n^2)$
- Space complexity: $O(n)$

> Where $n$ is the length of the string `s`. In the worst case of deeply nested parentheses around a long substring, each closing parenthesis reverses up to $O(n)$ characters.

---

## 2. Wormhole Teleportation (Two-Pass Pairing)

### Intuition

Repeatedly reversing the same characters for nested parentheses causes quadratic work. Instead of moving characters around, we can determine the exact order in which characters appear in the final output by changing our traversal direction whenever we hit a parenthesis.

First, we match every `(` with its corresponding `)` and store their indices in a `pair` array so each parenthesis points to its partner. Then we walk through `s` starting at index `0` moving right (`direction = 1`). Whenever we hit either `(` or `)`, we teleport to its matching parenthesis via `pair[i]`, flip `direction`, and take one step in the new direction. Every character is visited at most once, producing the final string in linear time.

### Algorithm

1. Create an integer array `pair` of size `n` and an empty stack.
2. Scan `s` from left to right to link matching parentheses:
   - On `(`, push its index `i` onto the stack.
   - On `)`, pop the matching index `j` and set `pair[i] = j` and `pair[j] = i`.
3. Initialize an empty result buffer `res`, pointer `i = 0`, and `direction = 1`.
4. While `i < n`:
   - If `s[i]` is `(` or `)`, jump `i = pair[i]` and flip `direction = -direction`.
   - Otherwise, append `s[i]` to `res`.
   - Advance `i += direction`.
5. Return the constructed string.

::tabs-start

```python
class Solution:
    def reverseParentheses(self, s: str) -> str:
        n = len(s)
        pair = [0] * n
        stack = []

        for i, c in enumerate(s):
            if c == "(":
                stack.append(i)
            elif c == ")":
                j = stack.pop()
                pair[i] = j
                pair[j] = i

        res = []
        i, direction = 0, 1
        while i < n:
            if s[i] == "(" or s[i] == ")":
                i = pair[i]
                direction = -direction
            else:
                res.append(s[i])
            i += direction

        return "".join(res)
```

```java
public class Solution {
    public String reverseParentheses(String s) {
        int n = s.length();
        int[] pair = new int[n];
        Deque<Integer> stack = new ArrayDeque<>();

        for (int i = 0; i < n; i++) {
            if (s.charAt(i) == '(') {
                stack.push(i);
            } else if (s.charAt(i) == ')') {
                int j = stack.pop();
                pair[i] = j;
                pair[j] = i;
            }
        }

        StringBuilder res = new StringBuilder();
        int i = 0, direction = 1;
        while (i < n) {
            char c = s.charAt(i);
            if (c == '(' || c == ')') {
                i = pair[i];
                direction = -direction;
            } else {
                res.append(c);
            }
            i += direction;
        }

        return res.toString();
    }
}
```

```cpp
class Solution {
public:
    string reverseParentheses(string s) {
        int n = s.size();
        vector<int> pair(n), stack;

        for (int i = 0; i < n; i++) {
            if (s[i] == '(') {
                stack.push_back(i);
            } else if (s[i] == ')') {
                int j = stack.back();
                stack.pop_back();
                pair[i] = j;
                pair[j] = i;
            }
        }

        string res;
        int i = 0, direction = 1;
        while (i < n) {
            if (s[i] == '(' || s[i] == ')') {
                i = pair[i];
                direction = -direction;
            } else {
                res.push_back(s[i]);
            }
            i += direction;
        }

        return res;
    }
};
```

```javascript
class Solution {
    /**
     * @param {string} s
     * @return {string}
     */
    reverseParentheses(s) {
        const n = s.length;
        const pair = new Array(n).fill(0);
        const stack = [];

        for (let i = 0; i < n; i++) {
            if (s[i] === '(') {
                stack.push(i);
            } else if (s[i] === ')') {
                const j = stack.pop();
                pair[i] = j;
                pair[j] = i;
            }
        }

        const res = [];
        let i = 0;
        let direction = 1;
        while (i < n) {
            if (s[i] === '(' || s[i] === ')') {
                i = pair[i];
                direction = -direction;
            } else {
                res.push(s[i]);
            }
            i += direction;
        }

        return res.join('');
    }
}
```

```csharp
public class Solution {
    public string ReverseParentheses(string s) {
        int n = s.Length;
        int[] pair = new int[n];
        var stack = new Stack<int>();

        for (int i = 0; i < n; i++) {
            if (s[i] == '(') {
                stack.Push(i);
            } else if (s[i] == ')') {
                int j = stack.Pop();
                pair[i] = j;
                pair[j] = i;
            }
        }

        var res = new StringBuilder();
        int idx = 0, direction = 1;
        while (idx < n) {
            char c = s[idx];
            if (c == '(' || c == ')') {
                idx = pair[idx];
                direction = -direction;
            } else {
                res.Append(c);
            }
            idx += direction;
        }

        return res.ToString();
    }
}
```

```go
func reverseParentheses(s string) string {
    n := len(s)
    pair := make([]int, n)
    stack := []int{}

    for i := 0; i < n; i++ {
        if s[i] == '(' {
            stack = append(stack, i)
        } else if s[i] == ')' {
            j := stack[len(stack)-1]
            stack = stack[:len(stack)-1]
            pair[i] = j
            pair[j] = i
        }
    }

    res := []byte{}
    i, direction := 0, 1
    for i < n {
        if s[i] == '(' || s[i] == ')' {
            i = pair[i]
            direction = -direction
        } else {
            res = append(res, s[i])
        }
        i += direction
    }

    return string(res)
}
```

```kotlin
class Solution {
    fun reverseParentheses(s: String): String {
        val n = s.length
        val pair = IntArray(n)
        val stack = mutableListOf<Int>()

        for (i in 0 until n) {
            if (s[i] == '(') {
                stack.add(i)
            } else if (s[i] == ')') {
                val j = stack.removeAt(stack.lastIndex)
                pair[i] = j
                pair[j] = i
            }
        }

        val res = StringBuilder()
        var i = 0
        var direction = 1
        while (i < n) {
            val c = s[i]
            if (c == '(' || c == ')') {
                i = pair[i]
                direction = -direction
            } else {
                res.append(c)
            }
            i += direction
        }

        return res.toString()
    }
}
```

```swift
class Solution {
    func reverseParentheses(_ s: String) -> String {
        let chars = Array(s)
        let n = chars.count
        var pair = [Int](repeating: 0, count: n)
        var stack = [Int]()

        for i in 0..<n {
            if chars[i] == "(" {
                stack.append(i)
            } else if chars[i] == ")" {
                let j = stack.removeLast()
                pair[i] = j
                pair[j] = i
            }
        }

        var res = [Character]()
        var i = 0
        var direction = 1
        while i < n {
            if chars[i] == "(" || chars[i] == ")" {
                i = pair[i]
                direction = -direction
            } else {
                res.append(chars[i])
            }
            i += direction
        }

        return String(res)
    }
}
```

```rust
impl Solution {
    pub fn reverse_parentheses(s: String) -> String {
        let chars = s.as_bytes();
        let n = chars.len();
        let mut pair = vec![0usize; n];
        let mut stack: Vec<usize> = Vec::new();

        for i in 0..n {
            if chars[i] == b'(' {
                stack.push(i);
            } else if chars[i] == b')' {
                let j = stack.pop().unwrap();
                pair[i] = j;
                pair[j] = i;
            }
        }

        let mut res: Vec<u8> = Vec::new();
        let mut i: isize = 0;
        let mut direction: isize = 1;
        while i < n as isize {
            let c = chars[i as usize];
            if c == b'(' || c == b')' {
                i = pair[i as usize] as isize;
                direction = -direction;
            } else {
                res.push(c);
            }
            i += direction;
        }

        String::from_utf8(res).unwrap()
    }
}
```

```typescript
class Solution {
    /**
     * @param {string} s
     * @return {string}
     */
    reverseParentheses(s: string): string {
        const n = s.length;
        const pair: number[] = new Array(n).fill(0);
        const stack: number[] = [];

        for (let i = 0; i < n; i++) {
            if (s[i] === '(') {
                stack.push(i);
            } else if (s[i] === ')') {
                const j = stack.pop()!;
                pair[i] = j;
                pair[j] = i;
            }
        }

        const res: string[] = [];
        let i = 0;
        let direction = 1;
        while (i < n) {
            if (s[i] === '(' || s[i] === ')') {
                i = pair[i];
                direction = -direction;
            } else {
                res.push(s[i]);
            }
            i += direction;
        }

        return res.join('');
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

### Forgetting Bidirectional Pairing in Wormhole Teleportation

In the two-pass approach, both `pair[i] = j` and `pair[j] = i` must be recorded. When moving backward inside an odd-depth group, you will encounter the opening `(` from the right and need to jump back out to its matching `)`.

### Reversing Using Input Indices Instead of Output Indices

In the stack reversal approach, the indices pushed onto the stack must correspond to the current length of the output buffer `res`, not the index in the input string `s`. Parentheses are excluded from `res`, so input indices drift ahead of buffer positions.

### Leaving Parentheses in the Final Output

Empty pairs like `"()"` or adjacent pairs like `"a()b"` must remove all parentheses cleanly without causing out-of-bounds slices when reversing an empty range. Guarding the reversal loop with `l < r` handles empty groups automatically.
