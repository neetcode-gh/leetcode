## Prerequisites

- **String Traversal** — Reading a whole sequence of digits with a moving index
- **Frequency Arrays** — Using one counter for each letter of the alphabet

---

## 1. Parsing and Counting

### Intuition

The input already tells us how many copies of each letter a group represents. Expanding `z9999` into thousands of characters would only make us count those characters again. We can add `9999` directly to the counter for `z`.

The main detail is finding where each count ends. Every group begins with a letter, followed by all the digits up to the next letter or the end of the string. When we read another digit, the old digits shift one decimal place to the left. For example, reading `1` and then `2` gives `1 * 10 + 2 = 12`.

For `"c12a1c4"`, the first group adds twelve to the counter for `c`. The second adds one to `a`. The last group adds another four to `c`, bringing its total to sixteen. Reading the counters from `a` to `z` gives `"a1c16"` without a separate sorting step.

### Algorithm

1. Create 26 counters initialized to zero.
2. Read the next letter and advance to its first digit.
3. Start `count` at zero. For each consecutive digit, multiply `count` by ten and add the numeric value of the digit.
4. Add the completed count to that letter's counter. Continue at the next letter until the string ends.
5. Visit the counters in alphabetical order. For every positive count, append the letter followed by its total. Return the resulting string.

::tabs-start

```python
class Solution:
    def betterCompression(self, compressed: str) -> str:
        counts = [0] * 26
        i = 0
        while i < len(compressed):
            index = ord(compressed[i]) - ord('a')
            i += 1
            count = 0
            while i < len(compressed) and compressed[i].isdigit():
                count = count * 10 + int(compressed[i])
                i += 1
            counts[index] += count
        return ''.join(chr(97 + j) + str(n) for j, n in enumerate(counts) if n)
```

```java
class Solution {
    public String betterCompression(String compressed) {
        int[] counts = new int[26];
        int i = 0;
        while (i < compressed.length()) {
            int index = compressed.charAt(i++) - 'a';
            int count = 0;
            while (i < compressed.length() && Character.isDigit(compressed.charAt(i))) {
                count = count * 10 + compressed.charAt(i++) - '0';
            }
            counts[index] += count;
        }
        StringBuilder result = new StringBuilder();
        for (int j = 0; j < 26; j++) {
            if (counts[j] > 0) result.append((char)('a' + j)).append(counts[j]);
        }
        return result.toString();
    }
}
```

```cpp
class Solution {
public:
    string betterCompression(string compressed) {
        int counts[26] = {};
        int i = 0;
        while (i < compressed.size()) {
            int index = compressed[i++] - 'a';
            int count = 0;
            while (i < compressed.size() && isdigit(compressed[i])) {
                count = count * 10 + compressed[i++] - '0';
            }
            counts[index] += count;
        }
        string result;
        for (int j = 0; j < 26; ++j) {
            if (counts[j]) result += char('a' + j) + to_string(counts[j]);
        }
        return result;
    }
};
```

```javascript
class Solution {
    /**
     * @param {string} compressed
     * @return {string}
     */
    betterCompression(compressed) {
        const counts = Array(26).fill(0);
        let i = 0;
        while (i < compressed.length) {
            const index = compressed.charCodeAt(i++) - 97;
            let count = 0;
            while (i < compressed.length && compressed[i] <= '9') {
                count = count * 10 + Number(compressed[i++]);
            }
            counts[index] += count;
        }
        let result = '';
        for (let j = 0; j < 26; j++) {
            if (counts[j]) result += String.fromCharCode(97 + j) + counts[j];
        }
        return result;
    }
}
```

```csharp
public class Solution {
    public string BetterCompression(string compressed) {
        int[] counts = new int[26];
        int i = 0;
        while (i < compressed.Length) {
            int index = compressed[i++] - 'a';
            int count = 0;
            while (i < compressed.Length && char.IsDigit(compressed[i])) {
                count = count * 10 + compressed[i++] - '0';
            }
            counts[index] += count;
        }
        StringBuilder result = new StringBuilder();
        for (int j = 0; j < 26; j++) {
            if (counts[j] > 0) result.Append((char)('a' + j)).Append(counts[j]);
        }
        return result.ToString();
    }
}
```

```go
func betterCompression(compressed string) string {
    var counts [26]int
    for i := 0; i < len(compressed); {
        index := compressed[i] - 'a'
        i++
        count := 0
        for i < len(compressed) && compressed[i] <= '9' {
            count = count * 10 + int(compressed[i] - '0')
            i++
        }
        counts[index] += count
    }
    var result strings.Builder
    for j, count := range counts {
        if count > 0 {
            result.WriteByte(byte('a' + j))
            result.WriteString(strconv.Itoa(count))
        }
    }
    return result.String()
}
```

```kotlin
class Solution {
    fun betterCompression(compressed: String): String {
        val counts = IntArray(26)
        var i = 0
        while (i < compressed.length) {
            val index = compressed[i++] - 'a'
            var count = 0
            while (i < compressed.length && compressed[i].isDigit()) {
                count = count * 10 + (compressed[i++] - '0')
            }
            counts[index] += count
        }
        return buildString {
            for (j in counts.indices) {
                if (counts[j] > 0) append('a' + j).append(counts[j])
            }
        }
    }
}
```

```swift
class Solution {
    func betterCompression(_ compressed: String) -> String {
        var counts = Array(repeating: 0, count: 26)
        var index = 0, count = 0
        for ch in compressed.utf8 {
            if ch >= 97 {
                counts[index] += count
                index = Int(ch - 97)
                count = 0
            } else {
                count = count * 10 + Int(ch - 48)
            }
        }
        counts[index] += count
        var result = ""
        for j in 0..<26 where counts[j] > 0 {
            result += String(UnicodeScalar(97 + j)!) + String(counts[j])
        }
        return result
    }
}
```

```rust
impl Solution {
    pub fn better_compression(compressed: String) -> String {
        let mut counts = [0; 26];
        let bytes = compressed.as_bytes();
        let mut i = 0;
        while i < bytes.len() {
            let index = (bytes[i] - b'a') as usize;
            i += 1;
            let mut count = 0;
            while i < bytes.len() && bytes[i].is_ascii_digit() {
                count = count * 10 + (bytes[i] - b'0') as i32;
                i += 1;
            }
            counts[index] += count;
        }
        let mut result = String::new();
        for (j, &count) in counts.iter().enumerate() {
            if count > 0 {
                result.push((b'a' + j as u8) as char);
                result.push_str(&count.to_string());
            }
        }
        result
    }
}
```

```typescript
class Solution {
    /**
     * @param {string} compressed
     * @return {string}
     */
    betterCompression(compressed: string): string {
        const counts = Array(26).fill(0);
        let i = 0;
        while (i < compressed.length) {
            const index = compressed.charCodeAt(i++) - 97;
            let count = 0;
            while (i < compressed.length && compressed[i] <= '9') {
                count = count * 10 + Number(compressed[i++]);
            }
            counts[index] += count;
        }
        let result = '';
        for (let j = 0; j < 26; j++) {
            if (counts[j]) result += String.fromCharCode(97 + j) + counts[j];
        }
        return result;
    }
}
```

::tabs-end

### Time & Space Complexity

- Each input character is read once. For a compressed string of length $n$ the total time is $O(n)$.
- The 26 counters and parsing variables use $O(1)$ auxiliary space, excluding the output.

---

## Common Pitfalls

### Skipping the Next Letter

When the digit loop ends, the index is already at the next letter or the end of the string. Advancing it one more time skips a character.

### Overwriting a Previous Count

The same letter can occur in several groups. For `"z9999z1"` the combined result is `"z10000"`, even though the last group alone contributes just one.
