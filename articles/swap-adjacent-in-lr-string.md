## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Strings** - Reading characters by index and comparing two strings position by position
- **Two Pointers** - Walking through two strings at the same time and skipping characters you do not care about
- **Invariants** - Finding what a move can never change, so you can rule out impossible targets

---

## 1. Compare Letters and Positions

### Intuition

Look at what each move does. `"XL"` becomes `"LX"`, so an `L` slides one step to the left past an `X`. `"RX"` becomes `"XR"`, so an `R` slides one step to the right past an `X`. Two things follow:

- An `L` and an `R` can never swap with each other, and nothing ever moves past another letter. So the order of the `L` and `R` characters, ignoring the `X`s, never changes.
- An `L` can only move left and an `R` can only move right.

So `start` can become `result` exactly when the two strings have the same sequence of `L` and `R` letters, and each letter ends up on the correct side of where it started. The `k`-th letter in `start` and the `k`-th letter in `result` must match, and if it is an `L` its index in `result` must be at most its index in `start`, while if it is an `R` its index in `result` must be at least its index in `start`.

For `start = "X"` and `result = "L"` the letter sequences are empty and `"L"`, which differ, so the answer is `false`.

### Algorithm

1. Walk through `start` and `result` and collect, for each, the string of its non-`X` letters and the list of their indices.
2. If the two letter strings differ, return `false`.
3. For each `k`, let `i` be the index of the `k`-th letter in `start` and `j` its index in `result`:
    - If the letter is `L` and `i < j`, return `false`.
    - If the letter is `R` and `i > j`, return `false`.
4. Return `true`.

::tabs-start

```python
class Solution:
    def canTransform(self, start: str, result: str) -> bool:
        a = [(c, i) for i, c in enumerate(start) if c != 'X']
        b = [(c, i) for i, c in enumerate(result) if c != 'X']

        if len(a) != len(b):
            return False

        for (c1, i), (c2, j) in zip(a, b):
            if c1 != c2:
                return False
            if c1 == 'L' and i < j:
                return False
            if c1 == 'R' and i > j:
                return False

        return True
```

```java
public class Solution {
    public boolean canTransform(String start, String result) {
        StringBuilder startLetters = new StringBuilder();
        StringBuilder resultLetters = new StringBuilder();
        List<Integer> startPos = new ArrayList<>();
        List<Integer> resultPos = new ArrayList<>();

        for (int i = 0; i < start.length(); i++) {
            if (start.charAt(i) != 'X') {
                startLetters.append(start.charAt(i));
                startPos.add(i);
            }
            if (result.charAt(i) != 'X') {
                resultLetters.append(result.charAt(i));
                resultPos.add(i);
            }
        }

        if (!startLetters.toString().equals(resultLetters.toString())) {
            return false;
        }

        for (int k = 0; k < startPos.size(); k++) {
            int i = startPos.get(k);
            int j = resultPos.get(k);
            if (startLetters.charAt(k) == 'L' && i < j) {
                return false;
            }
            if (startLetters.charAt(k) == 'R' && i > j) {
                return false;
            }
        }

        return true;
    }
}
```

```cpp
class Solution {
public:
    bool canTransform(string start, string result) {
        string startLetters, resultLetters;
        vector<int> startPos, resultPos;

        for (int i = 0; i < (int)start.size(); i++) {
            if (start[i] != 'X') {
                startLetters += start[i];
                startPos.push_back(i);
            }
            if (result[i] != 'X') {
                resultLetters += result[i];
                resultPos.push_back(i);
            }
        }

        if (startLetters != resultLetters) {
            return false;
        }

        for (int k = 0; k < (int)startPos.size(); k++) {
            int i = startPos[k];
            int j = resultPos[k];
            if (startLetters[k] == 'L' && i < j) {
                return false;
            }
            if (startLetters[k] == 'R' && i > j) {
                return false;
            }
        }

        return true;
    }
};
```

```javascript
class Solution {
    /**
     * @param {string} start
     * @param {string} result
     * @return {boolean}
     */
    canTransform(start, result) {
        let startLetters = '';
        let resultLetters = '';
        const startPos = [];
        const resultPos = [];

        for (let i = 0; i < start.length; i++) {
            if (start[i] !== 'X') {
                startLetters += start[i];
                startPos.push(i);
            }
            if (result[i] !== 'X') {
                resultLetters += result[i];
                resultPos.push(i);
            }
        }

        if (startLetters !== resultLetters) {
            return false;
        }

        for (let k = 0; k < startPos.length; k++) {
            const i = startPos[k];
            const j = resultPos[k];
            if (startLetters[k] === 'L' && i < j) {
                return false;
            }
            if (startLetters[k] === 'R' && i > j) {
                return false;
            }
        }

        return true;
    }
}
```

```csharp
public class Solution {
    public bool CanTransform(string start, string result) {
        var startLetters = new System.Text.StringBuilder();
        var resultLetters = new System.Text.StringBuilder();
        var startPos = new List<int>();
        var resultPos = new List<int>();

        for (int i = 0; i < start.Length; i++) {
            if (start[i] != 'X') {
                startLetters.Append(start[i]);
                startPos.Add(i);
            }
            if (result[i] != 'X') {
                resultLetters.Append(result[i]);
                resultPos.Add(i);
            }
        }

        if (startLetters.ToString() != resultLetters.ToString()) {
            return false;
        }

        for (int k = 0; k < startPos.Count; k++) {
            int i = startPos[k];
            int j = resultPos[k];
            if (startLetters[k] == 'L' && i < j) {
                return false;
            }
            if (startLetters[k] == 'R' && i > j) {
                return false;
            }
        }

        return true;
    }
}
```

```go
func canTransform(start string, result string) bool {
    startLetters := []byte{}
    resultLetters := []byte{}
    startPos := []int{}
    resultPos := []int{}

    for i := 0; i < len(start); i++ {
        if start[i] != 'X' {
            startLetters = append(startLetters, start[i])
            startPos = append(startPos, i)
        }
        if result[i] != 'X' {
            resultLetters = append(resultLetters, result[i])
            resultPos = append(resultPos, i)
        }
    }

    if string(startLetters) != string(resultLetters) {
        return false
    }

    for k := 0; k < len(startPos); k++ {
        i, j := startPos[k], resultPos[k]
        if startLetters[k] == 'L' && i < j {
            return false
        }
        if startLetters[k] == 'R' && i > j {
            return false
        }
    }

    return true
}
```

```kotlin
class Solution {
    fun canTransform(start: String, result: String): Boolean {
        val startLetters = StringBuilder()
        val resultLetters = StringBuilder()
        val startPos = mutableListOf<Int>()
        val resultPos = mutableListOf<Int>()

        for (i in start.indices) {
            if (start[i] != 'X') {
                startLetters.append(start[i])
                startPos.add(i)
            }
            if (result[i] != 'X') {
                resultLetters.append(result[i])
                resultPos.add(i)
            }
        }

        if (startLetters.toString() != resultLetters.toString()) {
            return false
        }

        for (k in startPos.indices) {
            val i = startPos[k]
            val j = resultPos[k]
            if (startLetters[k] == 'L' && i < j) {
                return false
            }
            if (startLetters[k] == 'R' && i > j) {
                return false
            }
        }

        return true
    }
}
```

```swift
class Solution {
    func canTransform(_ start: String, _ result: String) -> Bool {
        let s = Array(start)
        let r = Array(result)
        var startLetters = [Character]()
        var resultLetters = [Character]()
        var startPos = [Int]()
        var resultPos = [Int]()

        for i in 0..<s.count {
            if s[i] != "X" {
                startLetters.append(s[i])
                startPos.append(i)
            }
            if r[i] != "X" {
                resultLetters.append(r[i])
                resultPos.append(i)
            }
        }

        if startLetters != resultLetters {
            return false
        }

        for k in 0..<startPos.count {
            let i = startPos[k]
            let j = resultPos[k]
            if startLetters[k] == "L" && i < j {
                return false
            }
            if startLetters[k] == "R" && i > j {
                return false
            }
        }

        return true
    }
}
```

```rust
impl Solution {
    pub fn can_transform(start: String, result: String) -> bool {
        let s = start.as_bytes();
        let r = result.as_bytes();
        let mut start_letters: Vec<u8> = Vec::new();
        let mut result_letters: Vec<u8> = Vec::new();
        let mut start_pos: Vec<usize> = Vec::new();
        let mut result_pos: Vec<usize> = Vec::new();

        for i in 0..s.len() {
            if s[i] != b'X' {
                start_letters.push(s[i]);
                start_pos.push(i);
            }
            if r[i] != b'X' {
                result_letters.push(r[i]);
                result_pos.push(i);
            }
        }

        if start_letters != result_letters {
            return false;
        }

        for k in 0..start_pos.len() {
            let i = start_pos[k];
            let j = result_pos[k];
            if start_letters[k] == b'L' && i < j {
                return false;
            }
            if start_letters[k] == b'R' && i > j {
                return false;
            }
        }

        true
    }
}
```

```typescript
class Solution {
    /**
     * @param {string} start
     * @param {string} result
     * @return {boolean}
     */
    canTransform(start: string, result: string): boolean {
        let startLetters = '';
        let resultLetters = '';
        const startPos: number[] = [];
        const resultPos: number[] = [];

        for (let i = 0; i < start.length; i++) {
            if (start[i] !== 'X') {
                startLetters += start[i];
                startPos.push(i);
            }
            if (result[i] !== 'X') {
                resultLetters += result[i];
                resultPos.push(i);
            }
        }

        if (startLetters !== resultLetters) {
            return false;
        }

        for (let k = 0; k < startPos.length; k++) {
            const i = startPos[k];
            const j = resultPos[k];
            if (startLetters[k] === 'L' && i < j) {
                return false;
            }
            if (startLetters[k] === 'R' && i > j) {
                return false;
            }
        }

        return true;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n)$
- Space complexity: $O(n)$

> Where $n$ is the length of the strings `start` and `result`.

---

## 2. Two Pointers

### Intuition

The previous approach stores every letter and index just to compare them in order. We can do the same check on the fly. Keep one pointer `i` in `start` and one pointer `j` in `result`, and move each past any `X`s. After that, both pointers rest on the next real letter of their string, and those two letters must be the same. Then the position rules apply: an `L` may not be further left in `start` than in `result` (`i < j` is impossible), and an `R` may not be further right (`i > j` is impossible).

If one pointer runs off the end while the other still sees a letter, the strings have a different number of letters, so the answer is `false`.

### Algorithm

1. Set `i = 0` and `j = 0`.
2. While `i < n` or `j < n`:
    - Move `i` forward while `start[i]` is `X`, and move `j` forward while `result[j]` is `X`.
    - If either pointer reached `n`, return `true` only if both did.
    - If `start[i] != result[j]`, return `false`.
    - If the letter is `L` and `i < j`, return `false`. If it is `R` and `i > j`, return `false`.
    - Move both pointers forward by one.
3. Return `true`.

::tabs-start

```python
class Solution:
    def canTransform(self, start: str, result: str) -> bool:
        n = len(start)
        i = j = 0

        while i < n or j < n:
            while i < n and start[i] == 'X':
                i += 1
            while j < n and result[j] == 'X':
                j += 1

            if i == n or j == n:
                return i == n and j == n

            if start[i] != result[j]:
                return False
            if start[i] == 'L' and i < j:
                return False
            if start[i] == 'R' and i > j:
                return False

            i += 1
            j += 1

        return True
```

```java
public class Solution {
    public boolean canTransform(String start, String result) {
        int n = start.length();
        int i = 0, j = 0;

        while (i < n || j < n) {
            while (i < n && start.charAt(i) == 'X') {
                i++;
            }
            while (j < n && result.charAt(j) == 'X') {
                j++;
            }

            if (i == n || j == n) {
                return i == n && j == n;
            }

            if (start.charAt(i) != result.charAt(j)) {
                return false;
            }
            if (start.charAt(i) == 'L' && i < j) {
                return false;
            }
            if (start.charAt(i) == 'R' && i > j) {
                return false;
            }

            i++;
            j++;
        }

        return true;
    }
}
```

```cpp
class Solution {
public:
    bool canTransform(string start, string result) {
        int n = start.size();
        int i = 0, j = 0;

        while (i < n || j < n) {
            while (i < n && start[i] == 'X') {
                i++;
            }
            while (j < n && result[j] == 'X') {
                j++;
            }

            if (i == n || j == n) {
                return i == n && j == n;
            }

            if (start[i] != result[j]) {
                return false;
            }
            if (start[i] == 'L' && i < j) {
                return false;
            }
            if (start[i] == 'R' && i > j) {
                return false;
            }

            i++;
            j++;
        }

        return true;
    }
};
```

```javascript
class Solution {
    /**
     * @param {string} start
     * @param {string} result
     * @return {boolean}
     */
    canTransform(start, result) {
        const n = start.length;
        let i = 0,
            j = 0;

        while (i < n || j < n) {
            while (i < n && start[i] === 'X') {
                i++;
            }
            while (j < n && result[j] === 'X') {
                j++;
            }

            if (i === n || j === n) {
                return i === n && j === n;
            }

            if (start[i] !== result[j]) {
                return false;
            }
            if (start[i] === 'L' && i < j) {
                return false;
            }
            if (start[i] === 'R' && i > j) {
                return false;
            }

            i++;
            j++;
        }

        return true;
    }
}
```

```csharp
public class Solution {
    public bool CanTransform(string start, string result) {
        int n = start.Length;
        int i = 0, j = 0;

        while (i < n || j < n) {
            while (i < n && start[i] == 'X') {
                i++;
            }
            while (j < n && result[j] == 'X') {
                j++;
            }

            if (i == n || j == n) {
                return i == n && j == n;
            }

            if (start[i] != result[j]) {
                return false;
            }
            if (start[i] == 'L' && i < j) {
                return false;
            }
            if (start[i] == 'R' && i > j) {
                return false;
            }

            i++;
            j++;
        }

        return true;
    }
}
```

```go
func canTransform(start string, result string) bool {
    n := len(start)
    i, j := 0, 0

    for i < n || j < n {
        for i < n && start[i] == 'X' {
            i++
        }
        for j < n && result[j] == 'X' {
            j++
        }

        if i == n || j == n {
            return i == n && j == n
        }

        if start[i] != result[j] {
            return false
        }
        if start[i] == 'L' && i < j {
            return false
        }
        if start[i] == 'R' && i > j {
            return false
        }

        i++
        j++
    }

    return true
}
```

```kotlin
class Solution {
    fun canTransform(start: String, result: String): Boolean {
        val n = start.length
        var i = 0
        var j = 0

        while (i < n || j < n) {
            while (i < n && start[i] == 'X') {
                i++
            }
            while (j < n && result[j] == 'X') {
                j++
            }

            if (i == n || j == n) {
                return i == n && j == n
            }

            if (start[i] != result[j]) {
                return false
            }
            if (start[i] == 'L' && i < j) {
                return false
            }
            if (start[i] == 'R' && i > j) {
                return false
            }

            i++
            j++
        }

        return true
    }
}
```

```swift
class Solution {
    func canTransform(_ start: String, _ result: String) -> Bool {
        let s = Array(start)
        let r = Array(result)
        let n = s.count
        var i = 0
        var j = 0

        while i < n || j < n {
            while i < n && s[i] == "X" {
                i += 1
            }
            while j < n && r[j] == "X" {
                j += 1
            }

            if i == n || j == n {
                return i == n && j == n
            }

            if s[i] != r[j] {
                return false
            }
            if s[i] == "L" && i < j {
                return false
            }
            if s[i] == "R" && i > j {
                return false
            }

            i += 1
            j += 1
        }

        return true
    }
}
```

```rust
impl Solution {
    pub fn can_transform(start: String, result: String) -> bool {
        let s = start.as_bytes();
        let r = result.as_bytes();
        let n = s.len();
        let (mut i, mut j) = (0, 0);

        while i < n || j < n {
            while i < n && s[i] == b'X' {
                i += 1;
            }
            while j < n && r[j] == b'X' {
                j += 1;
            }

            if i == n || j == n {
                return i == n && j == n;
            }

            if s[i] != r[j] {
                return false;
            }
            if s[i] == b'L' && i < j {
                return false;
            }
            if s[i] == b'R' && i > j {
                return false;
            }

            i += 1;
            j += 1;
        }

        true
    }
}
```

```typescript
class Solution {
    /**
     * @param {string} start
     * @param {string} result
     * @return {boolean}
     */
    canTransform(start: string, result: string): boolean {
        const n = start.length;
        let i = 0,
            j = 0;

        while (i < n || j < n) {
            while (i < n && start[i] === 'X') {
                i++;
            }
            while (j < n && result[j] === 'X') {
                j++;
            }

            if (i === n || j === n) {
                return i === n && j === n;
            }

            if (start[i] !== result[j]) {
                return false;
            }
            if (start[i] === 'L' && i < j) {
                return false;
            }
            if (start[i] === 'R' && i > j) {
                return false;
            }

            i++;
            j++;
        }

        return true;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n)$
- Space complexity: $O(1)$

> Where $n$ is the length of the strings `start` and `result`.

---

## Common Pitfalls

### Comparing Only Letter Counts

Having the same number of `L`s, `R`s and `X`s in both strings is not enough. Letters can never pass each other, so `"RL"` can never become `"LR"` even though the counts match. The sequence of non-`X` letters must be identical, in order.

### Mixing Up the Directions

`"XL"` becomes `"LX"`, so an `L` only ever moves toward the front of the string. `"RX"` becomes `"XR"`, so an `R` only moves toward the back. Checking the inequalities the wrong way around accepts targets that need an `L` to move right, or an `R` to move left.

### Forgetting Leftover Letters

After the pointers skip `X`s, one string can run out of letters while the other still has some. Treat that as `false`. Indexing past the end is an error, and ignoring the leftover letters would accept strings with different letter counts.
