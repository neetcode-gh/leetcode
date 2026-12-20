## Prerequisites

- **Stacks** — Push and pop elements at one end of a sequence.

---

## 1. Stack

### Intuition

Keep the fully reduced prefix of the string in a stack. The next character can create a pair only with the current top because the rest of the prefix already has no matching neighbors. If they match, popping exposes an earlier reduced prefix. Otherwise, pushing extends the reduced prefix by one character.

### Walkthrough

Read `bccbbad`. After `bc`, the next `c` pops the previous one and leaves `b`. The next `b` now cancels that first `b`. The final `bad` has no matching neighbors.

### Algorithm

1. Start with an empty stack.
2. For each letter, pop the top when it matches the letter. Otherwise push the letter.
3. Read the stack from bottom to top to form the answer.

::tabs-start

```python
class Solution:
    def removeDuplicates(self, s: str) -> str:
        stack = []
        for c in s:
            if stack and stack[-1] == c:
                stack.pop()
            else:
                stack.append(c)
        return "".join(stack)
```

```java
class Solution {
    public String removeDuplicates(String s) {
        StringBuilder stack = new StringBuilder();
        for (char c : s.toCharArray()) {
            int last = stack.length() - 1;
            if (last >= 0 && stack.charAt(last) == c) stack.setLength(last);
            else stack.append(c);
        }
        return stack.toString();
    }
}
```

```cpp
class Solution {
public:
    string removeDuplicates(string s) {
        string stack;
        for (char c : s) {
            if (!stack.empty() && stack.back() == c) stack.pop_back();
            else stack.push_back(c);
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
    removeDuplicates(s) {
        const stack = [];
        for (const c of s) {
            if (stack[stack.length - 1] === c) stack.pop();
            else stack.push(c);
        }
        return stack.join('');
    }
}
```

```csharp
public class Solution {
    public string RemoveDuplicates(string s) {
        var stack = new StringBuilder();
        foreach (char c in s) {
            if (stack.Length > 0 && stack[stack.Length - 1] == c) stack.Length--;
            else stack.Append(c);
        }
        return stack.ToString();
    }
}
```

```go
func removeDuplicates(s string) string {
	stack := make([]byte, 0, len(s))
	for i := 0; i < len(s); i++ {
		if len(stack) > 0 && stack[len(stack)-1] == s[i] {
			stack = stack[:len(stack)-1]
		} else {
			stack = append(stack, s[i])
		}
	}
	return string(stack)
}
```

```kotlin
class Solution {
    fun removeDuplicates(s: String): String {
        val stack = StringBuilder()
        for (c in s) {
            if (stack.lastOrNull() == c) stack.deleteCharAt(stack.length - 1)
            else stack.append(c)
        }
        return stack.toString()
    }
}
```

```swift
class Solution {
    func removeDuplicates(_ s: String) -> String {
        var stack = [Character]()
        for c in s {
            if stack.last == c { stack.removeLast() }
            else { stack.append(c) }
        }
        return String(stack)
    }
}
```

```rust
impl Solution {
    pub fn remove_duplicates(s: String) -> String {
        let mut stack = Vec::new();
        for c in s.bytes() {
            if stack.last() == Some(&c) {
                stack.pop();
            } else {
                stack.push(c);
            }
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
    removeDuplicates(s: string): string {
        const stack: string[] = [];
        for (const c of s) {
            if (stack[stack.length - 1] === c) stack.pop();
            else stack.push(c);
        }
        return stack.join('');
    }
}
```

::tabs-end

### Time & Space Complexity

- **Time complexity:** $O(n)$ because each character can be pushed and popped at most once.
- **Space complexity:** $O(n)$ if no pair is ever removed.

---

## Common Pitfalls

A single scan that skips equal pairs can miss new neighbors. For `abba`, deleting `bb` makes the two `a` letters adjacent, so both must disappear.
