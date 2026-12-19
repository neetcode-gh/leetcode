## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Hash Sets** - Counting distinct values by inserting them into a set and reading its size
- **Strings** - Building a string by joining pieces and converting a letter to an index with `c - 'a'`
- **Arrays** - Using a fixed lookup table indexed by letter

---

## 1. Hash Set

### Intuition

Two words are the same for this problem exactly when their transformations are the same string. So we do not need to compare words with each other. We transform every word, put the result into a set, and the set keeps only one copy of each distinct transformation.

For a word, we look up the code of each letter in the table (letter `c` sits at index `c - 'a'`) and join the codes in order. In Example 1, `"a"` and `"et"` both give `".-"`, and `"n"` and `"te"` both give `"-."`, so the set ends with 2 entries.

### Algorithm

1. Store the 26 codes in an array `codes`, where `codes[0]` is the code of `'a'`.
2. Create an empty set `seen`.
3. For each word in `words`:
    - Build `code` by appending `codes[c - 'a']` for every letter `c` of the word.
    - Add `code` to `seen`.
4. Return the size of `seen`.

::tabs-start

```python
class Solution:
    def uniqueMorseRepresentations(self, words: List[str]) -> int:
        codes = [".-","-...","-.-.","-..",".","..-.","--.","....","..",".---","-.-",".-..","--","-.","---",".--.","--.-",".-.","...","-","..-","...-",".--","-..-","-.--","--.."]
        seen = set()

        for word in words:
            code = "".join(codes[ord(c) - ord('a')] for c in word)
            seen.add(code)

        return len(seen)
```

```java
public class Solution {
    public int uniqueMorseRepresentations(String[] words) {
        String[] codes = {".-","-...","-.-.","-..",".","..-.","--.","....","..",".---","-.-",".-..","--","-.","---",".--.","--.-",".-.","...","-","..-","...-",".--","-..-","-.--","--.."};
        Set<String> seen = new HashSet<>();

        for (String word : words) {
            StringBuilder code = new StringBuilder();
            for (char c : word.toCharArray()) {
                code.append(codes[c - 'a']);
            }
            seen.add(code.toString());
        }

        return seen.size();
    }
}
```

```cpp
class Solution {
public:
    int uniqueMorseRepresentations(vector<string>& words) {
        vector<string> codes = {".-","-...","-.-.","-..",".","..-.","--.","....","..",".---","-.-",".-..","--","-.","---",".--.","--.-",".-.","...","-","..-","...-",".--","-..-","-.--","--.."};
        unordered_set<string> seen;

        for (const string& word : words) {
            string code;
            for (char c : word) {
                code += codes[c - 'a'];
            }
            seen.insert(code);
        }

        return seen.size();
    }
};
```

```javascript
class Solution {
    /**
     * @param {string[]} words
     * @return {number}
     */
    uniqueMorseRepresentations(words) {
        const codes = [".-","-...","-.-.","-..",".","..-.","--.","....","..",".---","-.-",".-..","--","-.","---",".--.","--.-",".-.","...","-","..-","...-",".--","-..-","-.--","--.."];
        const seen = new Set();

        for (const word of words) {
            let code = "";
            for (const c of word) {
                code += codes[c.charCodeAt(0) - 97];
            }
            seen.add(code);
        }

        return seen.size;
    }
}
```

```csharp
public class Solution {
    public int UniqueMorseRepresentations(string[] words) {
        string[] codes = {".-","-...","-.-.","-..",".","..-.","--.","....","..",".---","-.-",".-..","--","-.","---",".--.","--.-",".-.","...","-","..-","...-",".--","-..-","-.--","--.."};
        HashSet<string> seen = new HashSet<string>();

        foreach (string word in words) {
            StringBuilder code = new StringBuilder();
            foreach (char c in word) {
                code.Append(codes[c - 'a']);
            }
            seen.Add(code.ToString());
        }

        return seen.Count;
    }
}
```

```go
func uniqueMorseRepresentations(words []string) int {
    codes := []string{".-", "-...", "-.-.", "-..", ".", "..-.", "--.", "....", "..", ".---", "-.-", ".-..", "--", "-.", "---", ".--.", "--.-", ".-.", "...", "-", "..-", "...-", ".--", "-..-", "-.--", "--.."}
    seen := make(map[string]bool)

    for _, word := range words {
        code := ""
        for _, c := range word {
            code += codes[c-'a']
        }
        seen[code] = true
    }

    return len(seen)
}
```

```kotlin
class Solution {
    fun uniqueMorseRepresentations(words: Array<String>): Int {
        val codes = arrayOf(".-","-...","-.-.","-..",".","..-.","--.","....","..",".---","-.-",".-..","--","-.","---",".--.","--.-",".-.","...","-","..-","...-",".--","-..-","-.--","--..")
        val seen = HashSet<String>()

        for (word in words) {
            val code = StringBuilder()
            for (c in word) {
                code.append(codes[c - 'a'])
            }
            seen.add(code.toString())
        }

        return seen.size
    }
}
```

```swift
class Solution {
    func uniqueMorseRepresentations(_ words: [String]) -> Int {
        let codes = [".-","-...","-.-.","-..",".","..-.","--.","....","..",".---","-.-",".-..","--","-.","---",".--.","--.-",".-.","...","-","..-","...-",".--","-..-","-.--","--.."]
        var seen = Set<String>()
        let a = Character("a").asciiValue!

        for word in words {
            var code = ""
            for c in word {
                code += codes[Int(c.asciiValue! - a)]
            }
            seen.insert(code)
        }

        return seen.count
    }
}
```

```rust
impl Solution {
    pub fn unique_morse_representations(words: Vec<String>) -> i32 {
        let codes = [".-","-...","-.-.","-..",".","..-.","--.","....","..",".---","-.-",".-..","--","-.","---",".--.","--.-",".-.","...","-","..-","...-",".--","-..-","-.--","--.."];
        let mut seen: HashSet<String> = HashSet::new();

        for word in &words {
            let mut code = String::new();
            for b in word.bytes() {
                code.push_str(codes[(b - b'a') as usize]);
            }
            seen.insert(code);
        }

        seen.len() as i32
    }
}
```

```typescript
class Solution {
    /**
     * @param {string[]} words
     * @return {number}
     */
    uniqueMorseRepresentations(words: string[]): number {
        const codes: string[] = [".-","-...","-.-.","-..",".","..-.","--.","....","..",".---","-.-",".-..","--","-.","---",".--.","--.-",".-.","...","-","..-","...-",".--","-..-","-.--","--.."];
        const seen = new Set<string>();

        for (const word of words) {
            let code = "";
            for (const c of word) {
                code += codes[c.charCodeAt(0) - 97];
            }
            seen.add(code);
        }

        return seen.size;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n \cdot m)$
- Space complexity: $O(n \cdot m)$

> Where $n$ is the number of words and $m$ is the maximum length of a word. A transformation is at most $4m$ characters long, which is $O(m)$.

---

## Common Pitfalls

### Counting Words Instead of Transformations

Different words can share one transformation, so the answer is the number of distinct transformations, not the number of distinct words. In Example 2, `"sos"` and `"eeeoeee"` are different words but both become `"...---..."`, so they count once.

### Joining Codes With a Separator

The codes are concatenated with nothing between them. Adding a separator would hide the very collisions the problem asks about, such as `"a"` and `"et"` both becoming `".-"`. Without separators the answer comes out the way the problem defines it.

### Indexing the Table With the Wrong Offset

The table starts at `'a'`, so the code of a letter `c` is at index `c - 'a'`. Using the raw character value, or `c - 'A'`, reads the wrong entry or goes out of bounds.
