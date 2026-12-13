## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Backtracking** - Exploring digit permutations left to right and pruning branches that violate `'I'`/`'D'` constraints
- **Stacks (LIFO)** - Reversing decreasing segments of consecutive digits as soon as an increase occurs
- **Greedy Algorithms** - Assigning the smallest available digits as early as possible to minimize the lexicographical result

---

## 1. Backtracking

### Intuition

To produce the lexicographically smallest string of `n + 1` distinct digits, we only ever need the smallest `n + 1` digits (`1` through `n + 1`). If we fill positions from left to right and try unused digits in ascending order (`1` to `n + 1`), the very first complete string that satisfies every `'I'` (increasing) and `'D'` (decreasing) constraint is guaranteed to be the lexicographically smallest valid answer.

Whenever we place a digit at index `i > 0`, we immediately check it against `pattern[i - 1]` and the previous digit, pruning invalid branches early.

### Algorithm

1. Let `n = len(pattern)`. Create a boolean array `used` of size `n + 2` and a buffer `cur` to store chosen digits.
2. Define a recursive function `backtrack(i)` returning a boolean indicating whether a valid answer was found:
   - If `i == n + 1`, return `true`.
   - For each digit `d` from `1` to `n + 1`:
     - If `used[d]` is `true`, continue.
     - If `i > 0`:
       - If `pattern[i - 1] == 'I'` and `cur[i - 1] >= d`, continue.
       - If `pattern[i - 1] == 'D'` and `cur[i - 1] <= d`, continue.
     - Mark `used[d] = true`, append `d` to `cur`, and recurse with `backtrack(i + 1)`.
     - If the recursive call returns `true`, immediately return `true`.
     - Otherwise, pop `d` from `cur` and set `used[d] = false`.
   - Return `false`.
3. Call `backtrack(0)` and convert `cur` into a string.

::tabs-start

```python
class Solution:
    def smallestNumber(self, pattern: str) -> str:
        n = len(pattern)
        used = [False] * (n + 2)
        cur = []

        def backtrack(i):
            if i == n + 1:
                return True
            for d in range(1, n + 2):
                if used[d]:
                    continue
                if i > 0:
                    if pattern[i - 1] == "I" and cur[-1] >= d:
                        continue
                    if pattern[i - 1] == "D" and cur[-1] <= d:
                        continue
                used[d] = True
                cur.append(d)
                if backtrack(i + 1):
                    return True
                cur.pop()
                used[d] = False
            return False

        backtrack(0)
        return "".join(str(d) for d in cur)
```

```java
public class Solution {
    public String smallestNumber(String pattern) {
        int n = pattern.length();
        boolean[] used = new boolean[n + 2];
        StringBuilder cur = new StringBuilder();
        backtrack(pattern, 0, used, cur);
        return cur.toString();
    }

    private boolean backtrack(String pattern, int i, boolean[] used, StringBuilder cur) {
        int n = pattern.length();
        if (i == n + 1) {
            return true;
        }
        for (int d = 1; d <= n + 1; d++) {
            if (used[d]) {
                continue;
            }
            if (i > 0) {
                int prev = cur.charAt(i - 1) - '0';
                if (pattern.charAt(i - 1) == 'I' && prev >= d) {
                    continue;
                }
                if (pattern.charAt(i - 1) == 'D' && prev <= d) {
                    continue;
                }
            }
            used[d] = true;
            cur.append((char) ('0' + d));
            if (backtrack(pattern, i + 1, used, cur)) {
                return true;
            }
            cur.deleteCharAt(cur.length() - 1);
            used[d] = false;
        }
        return false;
    }
}
```

```cpp
class Solution {
public:
    string smallestNumber(string pattern) {
        int n = pattern.size();
        vector<bool> used(n + 2, false);
        string cur;
        backtrack(pattern, 0, used, cur);
        return cur;
    }

private:
    bool backtrack(const string& pattern, int i, vector<bool>& used, string& cur) {
        int n = pattern.size();
        if (i == n + 1) {
            return true;
        }
        for (int d = 1; d <= n + 1; d++) {
            if (used[d]) {
                continue;
            }
            if (i > 0) {
                int prev = cur[i - 1] - '0';
                if (pattern[i - 1] == 'I' && prev >= d) {
                    continue;
                }
                if (pattern[i - 1] == 'D' && prev <= d) {
                    continue;
                }
            }
            used[d] = true;
            cur.push_back(char('0' + d));
            if (backtrack(pattern, i + 1, used, cur)) {
                return true;
            }
            cur.pop_back();
            used[d] = false;
        }
        return false;
    }
};
```

```javascript
class Solution {
    /**
     * @param {string} pattern
     * @return {string}
     */
    smallestNumber(pattern) {
        const n = pattern.length;
        const used = new Array(n + 2).fill(false);
        const cur = [];

        const backtrack = (i) => {
            if (i === n + 1) {
                return true;
            }
            for (let d = 1; d <= n + 1; d++) {
                if (used[d]) {
                    continue;
                }
                if (i > 0) {
                    const prev = cur[i - 1];
                    if (pattern[i - 1] === 'I' && prev >= d) {
                        continue;
                    }
                    if (pattern[i - 1] === 'D' && prev <= d) {
                        continue;
                    }
                }
                used[d] = true;
                cur.push(d);
                if (backtrack(i + 1)) {
                    return true;
                }
                cur.pop();
                used[d] = false;
            }
            return false;
        };

        backtrack(0);
        return cur.join('');
    }
}
```

```csharp
public class Solution {
    public string SmallestNumber(string pattern) {
        int n = pattern.Length;
        bool[] used = new bool[n + 2];
        var cur = new StringBuilder();

        bool Backtrack(int i) {
            if (i == n + 1) {
                return true;
            }
            for (int d = 1; d <= n + 1; d++) {
                if (used[d]) {
                    continue;
                }
                if (i > 0) {
                    int prev = cur[i - 1] - '0';
                    if (pattern[i - 1] == 'I' && prev >= d) {
                        continue;
                    }
                    if (pattern[i - 1] == 'D' && prev <= d) {
                        continue;
                    }
                }
                used[d] = true;
                cur.Append((char)('0' + d));
                if (Backtrack(i + 1)) {
                    return true;
                }
                cur.Length--;
                used[d] = false;
            }
            return false;
        }

        Backtrack(0);
        return cur.ToString();
    }
}
```

```go
func smallestNumber(pattern string) string {
    n := len(pattern)
    used := make([]bool, n+2)
    cur := make([]byte, 0, n+1)

    var backtrack func(i int) bool
    backtrack = func(i int) bool {
        if i == n+1 {
            return true
        }
        for d := 1; d <= n+1; d++ {
            if used[d] {
                continue
            }
            if i > 0 {
                prev := int(cur[i-1] - '0')
                if pattern[i-1] == 'I' && prev >= d {
                    continue
                }
                if pattern[i-1] == 'D' && prev <= d {
                    continue
                }
            }
            used[d] = true
            cur = append(cur, byte('0'+d))
            if backtrack(i + 1) {
                return true
            }
            cur = cur[:len(cur)-1]
            used[d] = false
        }
        return false
    }

    backtrack(0)
    return string(cur)
}
```

```kotlin
class Solution {
    fun smallestNumber(pattern: String): String {
        val n = pattern.length
        val used = BooleanArray(n + 2)
        val cur = StringBuilder()

        fun backtrack(i: Int): Boolean {
            if (i == n + 1) {
                return true
            }
            for (d in 1..n + 1) {
                if (used[d]) {
                    continue
                }
                if (i > 0) {
                    val prev = cur[i - 1] - '0'
                    if (pattern[i - 1] == 'I' && prev >= d) {
                        continue
                    }
                    if (pattern[i - 1] == 'D' && prev <= d) {
                        continue
                    }
                }
                used[d] = true
                cur.append('0' + d)
                if (backtrack(i + 1)) {
                    return true
                }
                cur.setLength(cur.length - 1)
                used[d] = false
            }
            return false
        }

        backtrack(0)
        return cur.toString()
    }
}
```

```swift
class Solution {
    func smallestNumber(_ pattern: String) -> String {
        let chars = Array(pattern)
        let n = chars.count
        var used = [Bool](repeating: false, count: n + 2)
        var cur = [Int]()

        func backtrack(_ i: Int) -> Bool {
            if i == n + 1 {
                return true
            }
            for d in 1...(n + 1) {
                if used[d] {
                    continue
                }
                if i > 0 {
                    let prev = cur[i - 1]
                    if chars[i - 1] == "I" && prev >= d {
                        continue
                    }
                    if chars[i - 1] == "D" && prev <= d {
                        continue
                    }
                }
                used[d] = true
                cur.append(d)
                if backtrack(i + 1) {
                    return true
                }
                cur.removeLast()
                used[d] = false
            }
            return false
        }

        backtrack(0)
        return cur.map { String($0) }.joined()
    }
}
```

```rust
impl Solution {
    pub fn smallest_number(pattern: String) -> String {
        let bytes = pattern.as_bytes();
        let n = bytes.len();
        let mut used = vec![false; n + 2];
        let mut cur = Vec::with_capacity(n + 1);

        fn backtrack(
            bytes: &[u8],
            i: usize,
            used: &mut Vec<bool>,
            cur: &mut Vec<u8>,
        ) -> bool {
            let n = bytes.len();
            if i == n + 1 {
                return true;
            }
            for d in 1..=(n + 1) {
                if used[d] {
                    continue;
                }
                if i > 0 {
                    let prev = (cur[i - 1] - b'0') as usize;
                    if bytes[i - 1] == b'I' && prev >= d {
                        continue;
                    }
                    if bytes[i - 1] == b'D' && prev <= d {
                        continue;
                    }
                }
                used[d] = true;
                cur.push(b'0' + d as u8);
                if backtrack(bytes, i + 1, used, cur) {
                    return true;
                }
                cur.pop();
                used[d] = false;
            }
            false
        }

        backtrack(bytes, 0, &mut used, &mut cur);
        String::from_utf8(cur).unwrap()
    }
}
```

```typescript
class Solution {
    /**
     * @param {string} pattern
     * @return {string}
     */
    smallestNumber(pattern: string): string {
        const n = pattern.length;
        const used: boolean[] = new Array(n + 2).fill(false);
        const cur: number[] = [];

        const backtrack = (i: number): boolean => {
            if (i === n + 1) {
                return true;
            }
            for (let d = 1; d <= n + 1; d++) {
                if (used[d]) {
                    continue;
                }
                if (i > 0) {
                    const prev = cur[i - 1];
                    if (pattern[i - 1] === 'I' && prev >= d) {
                        continue;
                    }
                    if (pattern[i - 1] === 'D' && prev <= d) {
                        continue;
                    }
                }
                used[d] = true;
                cur.push(d);
                if (backtrack(i + 1)) {
                    return true;
                }
                cur.pop();
                used[d] = false;
            }
            return false;
        };

        backtrack(0);
        return cur.join('');
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O((n + 1)!)$
- Space complexity: $O(n)$

> Where $n$ is the length of `pattern`. Although the worst-case permutation search space is $(n + 1)!$, constraint pruning and early termination make it very fast for $n \le 8$.

---

## 2. Greedy with Stack

### Intuition

To minimize the number lexicographically, we always want to use the smallest available digits (`1, 2, 3, ...`) as early as possible. If the pattern were all `'I'`s, the answer would simply be `"123...n+1"`.

When we encounter a consecutive run of `'D'`s, the digits across that run must strictly decrease. Using the smallest available block of digits in decreasing order gives both the smallest possible prefix and leaves strictly larger digits for the next `'I'`. A stack naturally buffers digits during `'D'` runs and pops them in reverse order as soon as an `'I'` (or the end of the pattern) is reached.

### Algorithm

1. Initialize an empty `stack` and an empty output buffer `res`.
2. Iterate `i` from `0` to `len(pattern)` inclusive:
   - Push `i + 1` onto `stack`.
   - If `i == len(pattern)` or `pattern[i] == 'I'`:
     - While `stack` is not empty, pop the top digit and append it to `res`.
3. Return `res` as a string.

::tabs-start

```python
class Solution:
    def smallestNumber(self, pattern: str) -> str:
        stack = []
        res = []
        for i in range(len(pattern) + 1):
            stack.append(str(i + 1))
            if i == len(pattern) or pattern[i] == "I":
                while stack:
                    res.append(stack.pop())
        return "".join(res)
```

```java
public class Solution {
    public String smallestNumber(String pattern) {
        StringBuilder res = new StringBuilder();
        Deque<Integer> stack = new ArrayDeque<>();
        for (int i = 0; i <= pattern.length(); i++) {
            stack.push(i + 1);
            if (i == pattern.length() || pattern.charAt(i) == 'I') {
                while (!stack.isEmpty()) {
                    res.append(stack.pop());
                }
            }
        }
        return res.toString();
    }
}
```

```cpp
class Solution {
public:
    string smallestNumber(string pattern) {
        string res;
        vector<int> stack;
        for (int i = 0; i <= (int)pattern.size(); i++) {
            stack.push_back(i + 1);
            if (i == (int)pattern.size() || pattern[i] == 'I') {
                while (!stack.empty()) {
                    res.push_back(char('0' + stack.back()));
                    stack.pop_back();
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
     * @param {string} pattern
     * @return {string}
     */
    smallestNumber(pattern) {
        const stack = [];
        const res = [];
        for (let i = 0; i <= pattern.length; i++) {
            stack.push(i + 1);
            if (i === pattern.length || pattern[i] === 'I') {
                while (stack.length > 0) {
                    res.push(stack.pop());
                }
            }
        }
        return res.join('');
    }
}
```

```csharp
public class Solution {
    public string SmallestNumber(string pattern) {
        var res = new StringBuilder();
        var stack = new Stack<int>();
        for (int i = 0; i <= pattern.Length; i++) {
            stack.Push(i + 1);
            if (i == pattern.Length || pattern[i] == 'I') {
                while (stack.Count > 0) {
                    res.Append(stack.Pop());
                }
            }
        }
        return res.ToString();
    }
}
```

```go
func smallestNumber(pattern string) string {
    stack := make([]byte, 0, len(pattern)+1)
    res := make([]byte, 0, len(pattern)+1)
    for i := 0; i <= len(pattern); i++ {
        stack = append(stack, byte('1'+i))
        if i == len(pattern) || pattern[i] == 'I' {
            for len(stack) > 0 {
                res = append(res, stack[len(stack)-1])
                stack = stack[:len(stack)-1]
            }
        }
    }
    return string(res)
}
```

```kotlin
class Solution {
    fun smallestNumber(pattern: String): String {
        val res = StringBuilder()
        val stack = ArrayList<Int>()
        for (i in 0..pattern.length) {
            stack.add(i + 1)
            if (i == pattern.length || pattern[i] == 'I') {
                while (stack.isNotEmpty()) {
                    res.append(stack.removeAt(stack.size - 1))
                }
            }
        }
        return res.toString()
    }
}
```

```swift
class Solution {
    func smallestNumber(_ pattern: String) -> String {
        let chars = Array(pattern)
        var stack = [Int]()
        var res = ""
        for i in 0...chars.count {
            stack.append(i + 1)
            if i == chars.count || chars[i] == "I" {
                while let val = stack.popLast() {
                    res.append(String(val))
                }
            }
        }
        return res
    }
}
```

```rust
impl Solution {
    pub fn smallest_number(pattern: String) -> String {
        let bytes = pattern.as_bytes();
        let mut stack = Vec::with_capacity(bytes.len() + 1);
        let mut res = Vec::with_capacity(bytes.len() + 1);
        for i in 0..=bytes.len() {
            stack.push(b'1' + i as u8);
            if i == bytes.len() || bytes[i] == b'I' {
                while let Some(c) = stack.pop() {
                    res.push(c);
                }
            }
        }
        String::from_utf8(res).unwrap()
    }
}
```

```typescript
class Solution {
    /**
     * @param {string} pattern
     * @return {string}
     */
    smallestNumber(pattern: string): string {
        const stack: number[] = [];
        const res: number[] = [];
        for (let i = 0; i <= pattern.length; i++) {
            stack.push(i + 1);
            if (i === pattern.length || pattern[i] === 'I') {
                while (stack.length > 0) {
                    res.push(stack.pop()!);
                }
            }
        }
        return res.join('');
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n)$
- Space complexity: $O(n)$

> Where $n$ is the length of `pattern`. Each digit from `1` to `n + 1` is pushed onto and popped from the stack exactly once.

---

## 3. Greedy (Two Pointers)

### Intuition

Notice that the stack in the previous approach only ever holds a contiguous range of integers from `start + 1` up to `i + 1`, where `start` is the index immediately after the previous `'I'` (or `0` initially).

Instead of allocating a stack, we can just remember `start`. Whenever we reach an `'I'` or the end of `pattern`, we append the digits from `i + 1` down to `start + 1` directly into the output and advance `start = i + 1`.

### Algorithm

1. Initialize an output buffer `res` and `start = 0`.
2. Iterate `i` from `0` to `len(pattern)` inclusive:
   - If `i == len(pattern)` or `pattern[i] == 'I'`:
     - Loop `d` from `i + 1` down to `start + 1` and append digit `d` to `res`.
     - Update `start = i + 1`.
3. Return `res` as a string.

::tabs-start

```python
class Solution:
    def smallestNumber(self, pattern: str) -> str:
        res = []
        start = 0
        for i in range(len(pattern) + 1):
            if i == len(pattern) or pattern[i] == "I":
                for d in range(i + 1, start, -1):
                    res.append(str(d))
                start = i + 1
        return "".join(res)
```

```java
public class Solution {
    public String smallestNumber(String pattern) {
        StringBuilder res = new StringBuilder();
        int start = 0;
        for (int i = 0; i <= pattern.length(); i++) {
            if (i == pattern.length() || pattern.charAt(i) == 'I') {
                for (int d = i + 1; d > start; d--) {
                    res.append(d);
                }
                start = i + 1;
            }
        }
        return res.toString();
    }
}
```

```cpp
class Solution {
public:
    string smallestNumber(string pattern) {
        string res;
        int start = 0;
        for (int i = 0; i <= (int)pattern.size(); i++) {
            if (i == (int)pattern.size() || pattern[i] == 'I') {
                for (int d = i + 1; d > start; d--) {
                    res.push_back(char('0' + d));
                }
                start = i + 1;
            }
        }
        return res;
    }
};
```

```javascript
class Solution {
    /**
     * @param {string} pattern
     * @return {string}
     */
    smallestNumber(pattern) {
        const res = [];
        let start = 0;
        for (let i = 0; i <= pattern.length; i++) {
            if (i === pattern.length || pattern[i] === 'I') {
                for (let d = i + 1; d > start; d--) {
                    res.push(d);
                }
                start = i + 1;
            }
        }
        return res.join('');
    }
}
```

```csharp
public class Solution {
    public string SmallestNumber(string pattern) {
        var res = new StringBuilder();
        int start = 0;
        for (int i = 0; i <= pattern.Length; i++) {
            if (i == pattern.Length || pattern[i] == 'I') {
                for (int d = i + 1; d > start; d--) {
                    res.Append(d);
                }
                start = i + 1;
            }
        }
        return res.ToString();
    }
}
```

```go
func smallestNumber(pattern string) string {
    res := make([]byte, 0, len(pattern)+1)
    start := 0
    for i := 0; i <= len(pattern); i++ {
        if i == len(pattern) || pattern[i] == 'I' {
            for d := i + 1; d > start; d-- {
                res = append(res, byte('0'+d))
            }
            start = i + 1
        }
    }
    return string(res)
}
```

```kotlin
class Solution {
    fun smallestNumber(pattern: String): String {
        val res = StringBuilder()
        var start = 0
        for (i in 0..pattern.length) {
            if (i == pattern.length || pattern[i] == 'I') {
                for (d in i + 1 downTo start + 1) {
                    res.append(d)
                }
                start = i + 1
            }
        }
        return res.toString()
    }
}
```

```swift
class Solution {
    func smallestNumber(_ pattern: String) -> String {
        let chars = Array(pattern)
        var res = ""
        var start = 0
        for i in 0...chars.count {
            if i == chars.count || chars[i] == "I" {
                for d in stride(from: i + 1, through: start + 1, by: -1) {
                    res.append(String(d))
                }
                start = i + 1
            }
        }
        return res
    }
}
```

```rust
impl Solution {
    pub fn smallest_number(pattern: String) -> String {
        let bytes = pattern.as_bytes();
        let mut res = Vec::with_capacity(bytes.len() + 1);
        let mut start = 0;
        for i in 0..=bytes.len() {
            if i == bytes.len() || bytes[i] == b'I' {
                for d in (start + 1..=i + 1).rev() {
                    res.push(b'0' + d as u8);
                }
                start = i + 1;
            }
        }
        String::from_utf8(res).unwrap()
    }
}
```

```typescript
class Solution {
    /**
     * @param {string} pattern
     * @return {string}
     */
    smallestNumber(pattern: string): string {
        const res: number[] = [];
        let start = 0;
        for (let i = 0; i <= pattern.length; i++) {
            if (i === pattern.length || pattern[i] === 'I') {
                for (let d = i + 1; d > start; d--) {
                    res.push(d);
                }
                start = i + 1;
            }
        }
        return res.join('');
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n)$
- Space complexity: $O(1)$ extra space, $O(n)$ for the output string

> Where $n$ is the length of `pattern`. Each digit from `1` to `n + 1` is written to the output string exactly once.

---

## Common Pitfalls

### Forgetting the Final Flush at `i == len(pattern)`

The output has `len(pattern) + 1` digits, one more than the number of characters in `pattern`. Looping only up to `len(pattern) - 1` or forgetting to flush remaining buffered digits at `i == len(pattern)` will drop the trailing decreasing segment (or the final digit).

### Stopping Too Late or Indexing `pattern` Off by One in Backtracking

When placing the digit at position `i` (`i > 0`), the comparison against the previous digit is governed by `pattern[i - 1]`, not `pattern[i]`. In addition, once the first valid sequence of length `n + 1` is found while trying digits in ascending order, you should stop immediately rather than continuing to explore larger sequences.
