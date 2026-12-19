## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Greedy Algorithms** - Building a lexicographically smallest answer by choosing the best letter available at each position
- **Hash Maps / Frequency Arrays** - Counting letters and recording the last index of each one
- **Monotonic Stack** - Popping a larger letter off the stack when a smaller one arrives, as long as the larger one appears again later

---

## 1. Greedy (Pick the Smallest Safe Letter)

### Intuition

The answer contains every distinct letter once, and we want it to be lexicographically smallest, so we choose the answer one letter at a time, always trying to place the smallest letter possible first.

A letter at index `i` is a **safe** first choice only if the suffix starting at `i` still contains every distinct letter that remains. Scanning from the left while counting down how many copies of each letter are left, the scan has to stop at the first letter whose count drops to `0`: skipping past it would lose that letter forever. Among the letters scanned up to and including that point, all are safe, so we take the smallest one (the leftmost if it repeats).

After choosing the letter at index `pos`, everything before it is discarded, and every other copy of that letter is removed from the rest. We then repeat on what is left. Each round fixes one distinct letter, so there are at most $26$ rounds.

### Algorithm

1. Set `res` to an empty string.
2. While `s` is non-empty:
    - Count the occurrences of each letter in `s`.
    - Set `pos = 0`. For each index `i` from left to right:
        - If `s[i] < s[pos]`, set `pos = i`.
        - Decrease the count of `s[i]`. If it reaches `0`, stop scanning.
    - Append `s[pos]` to `res`.
    - Replace `s` with the part after `pos`, with every copy of `s[pos]` removed.
3. Return `res`.

::tabs-start

```python
class Solution:
    def removeDuplicateLetters(self, s: str) -> str:
        res = []

        while s:
            cnt = {}
            for c in s:
                cnt[c] = cnt.get(c, 0) + 1

            pos = 0
            for i, c in enumerate(s):
                if c < s[pos]:
                    pos = i
                cnt[c] -= 1
                if cnt[c] == 0:
                    break

            res.append(s[pos])
            s = s[pos + 1:].replace(s[pos], "")

        return "".join(res)
```

```java
public class Solution {
    public String removeDuplicateLetters(String s) {
        StringBuilder res = new StringBuilder();

        while (s.length() > 0) {
            int[] cnt = new int[26];
            for (int i = 0; i < s.length(); i++) {
                cnt[s.charAt(i) - 'a']++;
            }

            int pos = 0;
            for (int i = 0; i < s.length(); i++) {
                if (s.charAt(i) < s.charAt(pos)) {
                    pos = i;
                }
                if (--cnt[s.charAt(i) - 'a'] == 0) {
                    break;
                }
            }

            char ch = s.charAt(pos);
            res.append(ch);
            s = s.substring(pos + 1).replace(String.valueOf(ch), "");
        }

        return res.toString();
    }
}
```

```cpp
class Solution {
public:
    string removeDuplicateLetters(string s) {
        string res;

        while (!s.empty()) {
            vector<int> cnt(26, 0);
            for (char c : s) {
                cnt[c - 'a']++;
            }

            int pos = 0;
            for (int i = 0; i < s.size(); i++) {
                if (s[i] < s[pos]) {
                    pos = i;
                }
                if (--cnt[s[i] - 'a'] == 0) {
                    break;
                }
            }

            char ch = s[pos];
            res += ch;
            string next;
            for (int i = pos + 1; i < s.size(); i++) {
                if (s[i] != ch) {
                    next += s[i];
                }
            }
            s = next;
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
    removeDuplicateLetters(s) {
        let res = '';

        while (s.length > 0) {
            const cnt = new Array(26).fill(0);
            for (const c of s) {
                cnt[c.charCodeAt(0) - 97]++;
            }

            let pos = 0;
            for (let i = 0; i < s.length; i++) {
                if (s[i] < s[pos]) {
                    pos = i;
                }
                if (--cnt[s.charCodeAt(i) - 97] === 0) {
                    break;
                }
            }

            const ch = s[pos];
            res += ch;
            s = s.slice(pos + 1).split(ch).join('');
        }

        return res;
    }
}
```

```csharp
public class Solution {
    public string RemoveDuplicateLetters(string s) {
        StringBuilder res = new StringBuilder();

        while (s.Length > 0) {
            int[] cnt = new int[26];
            foreach (char c in s) {
                cnt[c - 'a']++;
            }

            int pos = 0;
            for (int i = 0; i < s.Length; i++) {
                if (s[i] < s[pos]) {
                    pos = i;
                }
                if (--cnt[s[i] - 'a'] == 0) {
                    break;
                }
            }

            char ch = s[pos];
            res.Append(ch);
            s = s.Substring(pos + 1).Replace(ch.ToString(), "");
        }

        return res.ToString();
    }
}
```

```go
func removeDuplicateLetters(s string) string {
    res := []byte{}

    for len(s) > 0 {
        cnt := make([]int, 26)
        for i := 0; i < len(s); i++ {
            cnt[s[i]-'a']++
        }

        pos := 0
        for i := 0; i < len(s); i++ {
            if s[i] < s[pos] {
                pos = i
            }
            cnt[s[i]-'a']--
            if cnt[s[i]-'a'] == 0 {
                break
            }
        }

        ch := s[pos]
        res = append(res, ch)
        next := []byte{}
        for i := pos + 1; i < len(s); i++ {
            if s[i] != ch {
                next = append(next, s[i])
            }
        }
        s = string(next)
    }

    return string(res)
}
```

```kotlin
class Solution {
    fun removeDuplicateLetters(s: String): String {
        var str = s
        val res = StringBuilder()

        while (str.isNotEmpty()) {
            val cnt = IntArray(26)
            for (c in str) {
                cnt[c - 'a']++
            }

            var pos = 0
            for (i in str.indices) {
                if (str[i] < str[pos]) {
                    pos = i
                }
                cnt[str[i] - 'a']--
                if (cnt[str[i] - 'a'] == 0) {
                    break
                }
            }

            val ch = str[pos]
            res.append(ch)
            str = str.substring(pos + 1).replace(ch.toString(), "")
        }

        return res.toString()
    }
}
```

```swift
class Solution {
    func removeDuplicateLetters(_ s: String) -> String {
        var cur = Array(s.utf8)
        var res = [UInt8]()

        while !cur.isEmpty {
            var cnt = [Int](repeating: 0, count: 26)
            for c in cur {
                cnt[Int(c - 97)] += 1
            }

            var pos = 0
            for i in 0..<cur.count {
                if cur[i] < cur[pos] {
                    pos = i
                }
                cnt[Int(cur[i] - 97)] -= 1
                if cnt[Int(cur[i] - 97)] == 0 {
                    break
                }
            }

            let ch = cur[pos]
            res.append(ch)
            cur = cur[(pos + 1)...].filter { $0 != ch }
        }

        return String(decoding: res, as: UTF8.self)
    }
}
```

```rust
impl Solution {
    pub fn remove_duplicate_letters(s: String) -> String {
        let mut cur: Vec<u8> = s.into_bytes();
        let mut res: Vec<u8> = Vec::new();

        while !cur.is_empty() {
            let mut cnt = [0i32; 26];
            for &c in &cur {
                cnt[(c - b'a') as usize] += 1;
            }

            let mut pos = 0;
            for i in 0..cur.len() {
                if cur[i] < cur[pos] {
                    pos = i;
                }
                cnt[(cur[i] - b'a') as usize] -= 1;
                if cnt[(cur[i] - b'a') as usize] == 0 {
                    break;
                }
            }

            let ch = cur[pos];
            res.push(ch);
            cur = cur[pos + 1..].iter().cloned().filter(|&b| b != ch).collect();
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
    removeDuplicateLetters(s: string): string {
        let res = '';

        while (s.length > 0) {
            const cnt: number[] = new Array(26).fill(0);
            for (const c of s) {
                cnt[c.charCodeAt(0) - 97]++;
            }

            let pos = 0;
            for (let i = 0; i < s.length; i++) {
                if (s[i] < s[pos]) {
                    pos = i;
                }
                if (--cnt[s.charCodeAt(i) - 97] === 0) {
                    break;
                }
            }

            const ch = s[pos];
            res += ch;
            s = s.slice(pos + 1).split(ch).join('');
        }

        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(26 \cdot n)$
- Space complexity: $O(n)$

> Where $n$ is the length of the string `s`.

---

## 2. Monotonic Stack

### Intuition

The greedy choice from the first approach can be done in a single pass. Keep the answer built so far on a stack, and process the letters from left to right.

If a letter is already on the stack, skip it. Otherwise, before pushing it, look at the top of the stack: if the top is larger than the current letter **and** that same letter appears again later in the string, then removing it from the stack now is free, since we can place it again later, and doing so makes the answer smaller. We keep popping while this holds, then push the current letter.

To check "appears again later" we precompute the last index of every letter, and to check "already on the stack" we keep a `seen` marker per letter.

### Algorithm

1. Record `last[c]`, the last index of each letter `c` in `s`.
2. Create an empty `stack` and a `seen` marker for each letter.
3. For each index `i` with letter `c`:
    - If `c` is already in the stack, continue.
    - While the stack is non-empty, its top is greater than `c`, and `last[top] > i`:
        - Pop the top and unmark it in `seen`.
    - Push `c` and mark it in `seen`.
4. Join the stack into a string and return it.

::tabs-start

```python
class Solution:
    def removeDuplicateLetters(self, s: str) -> str:
        last = {c: i for i, c in enumerate(s)}
        stack = []
        seen = set()

        for i, c in enumerate(s):
            if c in seen:
                continue
            while stack and stack[-1] > c and last[stack[-1]] > i:
                seen.remove(stack.pop())
            stack.append(c)
            seen.add(c)

        return "".join(stack)
```

```java
public class Solution {
    public String removeDuplicateLetters(String s) {
        int[] last = new int[26];
        for (int i = 0; i < s.length(); i++) {
            last[s.charAt(i) - 'a'] = i;
        }

        StringBuilder stack = new StringBuilder();
        boolean[] seen = new boolean[26];

        for (int i = 0; i < s.length(); i++) {
            char c = s.charAt(i);
            if (seen[c - 'a']) {
                continue;
            }
            while (stack.length() > 0) {
                char top = stack.charAt(stack.length() - 1);
                if (top > c && last[top - 'a'] > i) {
                    seen[top - 'a'] = false;
                    stack.deleteCharAt(stack.length() - 1);
                } else {
                    break;
                }
            }
            stack.append(c);
            seen[c - 'a'] = true;
        }

        return stack.toString();
    }
}
```

```cpp
class Solution {
public:
    string removeDuplicateLetters(string s) {
        vector<int> last(26, 0);
        for (int i = 0; i < s.size(); i++) {
            last[s[i] - 'a'] = i;
        }

        string stack;
        vector<bool> seen(26, false);

        for (int i = 0; i < s.size(); i++) {
            char c = s[i];
            if (seen[c - 'a']) {
                continue;
            }
            while (!stack.empty() && stack.back() > c && last[stack.back() - 'a'] > i) {
                seen[stack.back() - 'a'] = false;
                stack.pop_back();
            }
            stack.push_back(c);
            seen[c - 'a'] = true;
        }

        return stack;
    }
};
```

```javascript
class Solution {
    /**
     * @param {string} s
     * @return {string}
     */
    removeDuplicateLetters(s) {
        const last = new Array(26).fill(0);
        for (let i = 0; i < s.length; i++) {
            last[s.charCodeAt(i) - 97] = i;
        }

        const stack = [];
        const seen = new Array(26).fill(false);

        for (let i = 0; i < s.length; i++) {
            const c = s[i];
            const idx = s.charCodeAt(i) - 97;
            if (seen[idx]) {
                continue;
            }
            while (
                stack.length > 0 &&
                stack[stack.length - 1] > c &&
                last[stack[stack.length - 1].charCodeAt(0) - 97] > i
            ) {
                seen[stack.pop().charCodeAt(0) - 97] = false;
            }
            stack.push(c);
            seen[idx] = true;
        }

        return stack.join('');
    }
}
```

```csharp
public class Solution {
    public string RemoveDuplicateLetters(string s) {
        int[] last = new int[26];
        for (int i = 0; i < s.Length; i++) {
            last[s[i] - 'a'] = i;
        }

        StringBuilder stack = new StringBuilder();
        bool[] seen = new bool[26];

        for (int i = 0; i < s.Length; i++) {
            char c = s[i];
            if (seen[c - 'a']) {
                continue;
            }
            while (stack.Length > 0) {
                char top = stack[stack.Length - 1];
                if (top > c && last[top - 'a'] > i) {
                    seen[top - 'a'] = false;
                    stack.Length--;
                } else {
                    break;
                }
            }
            stack.Append(c);
            seen[c - 'a'] = true;
        }

        return stack.ToString();
    }
}
```

```go
func removeDuplicateLetters(s string) string {
    last := make([]int, 26)
    for i := 0; i < len(s); i++ {
        last[s[i]-'a'] = i
    }

    stack := []byte{}
    seen := make([]bool, 26)

    for i := 0; i < len(s); i++ {
        c := s[i]
        if seen[c-'a'] {
            continue
        }
        for len(stack) > 0 {
            top := stack[len(stack)-1]
            if top > c && last[top-'a'] > i {
                seen[top-'a'] = false
                stack = stack[:len(stack)-1]
            } else {
                break
            }
        }
        stack = append(stack, c)
        seen[c-'a'] = true
    }

    return string(stack)
}
```

```kotlin
class Solution {
    fun removeDuplicateLetters(s: String): String {
        val last = IntArray(26)
        for (i in s.indices) {
            last[s[i] - 'a'] = i
        }

        val stack = StringBuilder()
        val seen = BooleanArray(26)

        for (i in s.indices) {
            val c = s[i]
            if (seen[c - 'a']) {
                continue
            }
            while (stack.isNotEmpty()) {
                val top = stack[stack.length - 1]
                if (top > c && last[top - 'a'] > i) {
                    seen[top - 'a'] = false
                    stack.deleteCharAt(stack.length - 1)
                } else {
                    break
                }
            }
            stack.append(c)
            seen[c - 'a'] = true
        }

        return stack.toString()
    }
}
```

```swift
class Solution {
    func removeDuplicateLetters(_ s: String) -> String {
        let chars = Array(s.utf8)
        var last = [Int](repeating: 0, count: 26)
        for i in 0..<chars.count {
            last[Int(chars[i] - 97)] = i
        }

        var stack = [UInt8]()
        var seen = [Bool](repeating: false, count: 26)

        for i in 0..<chars.count {
            let c = chars[i]
            if seen[Int(c - 97)] {
                continue
            }
            while let top = stack.last, top > c, last[Int(top - 97)] > i {
                seen[Int(top - 97)] = false
                stack.removeLast()
            }
            stack.append(c)
            seen[Int(c - 97)] = true
        }

        return String(decoding: stack, as: UTF8.self)
    }
}
```

```rust
impl Solution {
    pub fn remove_duplicate_letters(s: String) -> String {
        let chars = s.as_bytes();
        let mut last = [0usize; 26];
        for (i, &c) in chars.iter().enumerate() {
            last[(c - b'a') as usize] = i;
        }

        let mut stack: Vec<u8> = Vec::new();
        let mut seen = [false; 26];

        for (i, &c) in chars.iter().enumerate() {
            if seen[(c - b'a') as usize] {
                continue;
            }
            while let Some(&top) = stack.last() {
                if top > c && last[(top - b'a') as usize] > i {
                    seen[(top - b'a') as usize] = false;
                    stack.pop();
                } else {
                    break;
                }
            }
            stack.push(c);
            seen[(c - b'a') as usize] = true;
        }

        String::from_utf8(stack).unwrap()
    }
}
```

```typescript
class Solution {
    /**
     * @param {string} s
     * @return {string}
     */
    removeDuplicateLetters(s: string): string {
        const last: number[] = new Array(26).fill(0);
        for (let i = 0; i < s.length; i++) {
            last[s.charCodeAt(i) - 97] = i;
        }

        const stack: string[] = [];
        const seen: boolean[] = new Array(26).fill(false);

        for (let i = 0; i < s.length; i++) {
            const c = s[i];
            const idx = s.charCodeAt(i) - 97;
            if (seen[idx]) {
                continue;
            }
            while (
                stack.length > 0 &&
                stack[stack.length - 1] > c &&
                last[stack[stack.length - 1].charCodeAt(0) - 97] > i
            ) {
                seen[stack.pop()!.charCodeAt(0) - 97] = false;
            }
            stack.push(c);
            seen[idx] = true;
        }

        return stack.join('');
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n)$
- Space complexity: $O(1)$ extra space, since the stack never holds more than $26$ letters (plus the output).

> Where $n$ is the length of the string `s`.

---

## Common Pitfalls

### Popping a Letter That Never Appears Again

A larger letter on top of the stack may only be removed if the same letter shows up later in the string. If you pop it without that check, the letter is lost for good and the result is missing a letter. This is why the `last` index of each letter is needed.

### Pushing a Letter That Is Already in the Stack

When a letter is already in the result, the earlier copy is already in the best possible position, so the new copy must be skipped. Without the `seen` check you would create duplicates, and the stack would also pop the wrong things.

### Forgetting to Unmark Popped Letters

When a letter is popped from the stack it has to be marked as not seen, because it will be pushed again at a later copy. If `seen` keeps the old mark, that later copy gets skipped and the letter vanishes from the answer.

### Ignoring the Original Order of the Letters

Simply sorting the distinct letters ignores the original order, and picking the smallest letter anywhere in the string can strand letters that only appear before it. The first letter you pick must have every remaining distinct letter at or after it.
