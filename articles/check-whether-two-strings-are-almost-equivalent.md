## Prerequisites

- **Frequency Counting** - Count how often each character occurs.
- **Absolute Value** - Compare the size of a difference regardless of its sign.

---

## 1. Track the Difference for Each Letter

### Intuition

For each letter, we only need the difference between its two counts. Give the letter one point for every occurrence in `word1` and subtract one point for every occurrence in `word2`. A positive value means the first word has extra copies, and a negative value means the second word does.

For `word1 = "aaabb"` and `word2 = "bbccc"`, the final differences for `a`, `b`, and `c` are `3`, `0`, and `-3`. The two copies of `b` in each word cancel. The other letters are exactly at the allowed limit, so the result is `true`.

This also explains why checking characters at matching positions would be misleading. In `"xyz"` and `"zyx"`, the positions differ but every letter has a final difference of zero.

### Algorithm

1. Create an array of 26 zeroes, one for each lowercase English letter.
2. Walk through the words. Increment the entry for the current character from `word1` and decrement the entry for the current character from `word2`.
3. Check the absolute values of all 26 entries. Return `false` if any exceeds `3` and `true` otherwise.

::tabs-start

```python
class Solution:
    def checkAlmostEquivalent(self, word1: str, word2: str) -> bool:
        diff = [0] * 26
        for a, b in zip(word1, word2):
            diff[ord(a) - ord('a')] += 1
            diff[ord(b) - ord('a')] -= 1
        return all(abs(x) <= 3 for x in diff)
```

```java
class Solution {
    public boolean checkAlmostEquivalent(String word1, String word2) {
        int[] diff = new int[26];
        for (int i = 0; i < word1.length(); i++) {
            diff[word1.charAt(i) - 'a']++;
            diff[word2.charAt(i) - 'a']--;
        }
        for (int x : diff) {
            if (Math.abs(x) > 3) return false;
        }
        return true;
    }
}
```

```cpp
class Solution {
public:
    bool checkAlmostEquivalent(string word1, string word2) {
        int diff[26] = {};
        for (int i = 0; i < word1.size(); ++i) {
            diff[word1[i] - 'a']++;
            diff[word2[i] - 'a']--;
        }
        for (int x : diff) {
            if (abs(x) > 3) return false;
        }
        return true;
    }
};
```

```javascript
class Solution {
    /**
     * @param {string} word1
     * @param {string} word2
     * @return {boolean}
     */
    checkAlmostEquivalent(word1, word2) {
        const diff = new Array(26).fill(0);
        for (let i = 0; i < word1.length; i++) {
            diff[word1.charCodeAt(i) - 97]++;
            diff[word2.charCodeAt(i) - 97]--;
        }
        return diff.every(x => Math.abs(x) <= 3);
    }
}
```

```csharp
public class Solution {
    public bool CheckAlmostEquivalent(string word1, string word2) {
        int[] diff = new int[26];
        for (int i = 0; i < word1.Length; i++) {
            diff[word1[i] - 'a']++;
            diff[word2[i] - 'a']--;
        }
        return diff.All(x => Math.Abs(x) <= 3);
    }
}
```

```go
func checkAlmostEquivalent(word1 string, word2 string) bool {
    var diff [26]int
    for i := range word1 {
        diff[word1[i]-'a']++
        diff[word2[i]-'a']--
    }
    for _, x := range diff {
        if x < -3 || x > 3 {
            return false
        }
    }
    return true
}
```

```kotlin
class Solution {
    fun checkAlmostEquivalent(word1: String, word2: String): Boolean {
        val diff = IntArray(26)
        for (i in word1.indices) {
            diff[word1[i] - 'a']++
            diff[word2[i] - 'a']--
        }
        return diff.all { abs(it) <= 3 }
    }
}
```

```swift
class Solution {
    func checkAlmostEquivalent(_ word1: String, _ word2: String) -> Bool {
        var diff = Array(repeating: 0, count: 26)
        for (a, b) in zip(word1.utf8, word2.utf8) {
            diff[Int(a) - 97] += 1
            diff[Int(b) - 97] -= 1
        }
        return diff.allSatisfy { abs($0) <= 3 }
    }
}
```

```rust
impl Solution {
    pub fn check_almost_equivalent(word1: String, word2: String) -> bool {
        let mut diff = [0i32; 26];
        for (a, b) in word1.bytes().zip(word2.bytes()) {
            diff[(a - b'a') as usize] += 1;
            diff[(b - b'a') as usize] -= 1;
        }
        diff.iter().all(|x| x.abs() <= 3)
    }
}
```

```typescript
class Solution {
    /**
     * @param {string} word1
     * @param {string} word2
     * @return {boolean}
     */
    checkAlmostEquivalent(word1: string, word2: string): boolean {
        const diff = new Array(26).fill(0);
        for (let i = 0; i < word1.length; i++) {
            diff[word1.charCodeAt(i) - 97]++;
            diff[word2.charCodeAt(i) - 97]--;
        }
        return diff.every(x => Math.abs(x) <= 3);
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity is $O(n)$ for one scan of both words followed by 26 comparisons.
- Space complexity is $O(1)$ because the count array always contains 26 entries.

> Here $n$ is the common length of the two words.

---

## Common Pitfalls

### Checking Only Positive Differences

A difference of `-4` also violates the rule. Use the absolute value so either word can be the one with too many occurrences.

### Rejecting a Temporary Imbalance

For `"aaaabbbb"` and `"bbbbaaaa"`, the difference for `a` reaches four halfway through the scan. It returns to zero by the end. Finish counting before applying the limit.
