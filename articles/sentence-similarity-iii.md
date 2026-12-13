## Prerequisites

Before attempting this problem, you should be comfortable with:

- **String Splitting** - Converting space-separated sentences into arrays of whole words so comparisons operate on words rather than individual characters
- **Prefix and Suffix Matching** - Recognizing that a single contiguous insertion leaves the shorter sentence split into a matching prefix and a matching suffix of the longer sentence
- **Double-Ended Queues (Deques)** - Removing matching elements from both the front and back of a sequence in $O(1)$ time
- **Two Pointers** - Tracking matching prefix and suffix lengths with index pointers instead of extra queue operations

---

## 1. Brute Force

### Intuition

Inserting one contiguous sequence of words into the shorter sentence `s1` to form the longer sentence `s2` is equivalent to splitting `s1` at some index $i$ ($0 \le i \le m$) such that the first $i$ words of `s1` match the prefix of `s2` and the remaining $m - i$ words of `s1` match the suffix of `s2`. Since there are only $m + 1$ possible split points (including inserting at the very beginning or very end), we can test every split point directly.

### Algorithm

1. Split both `sentence1` and `sentence2` on single spaces into word arrays `s1` and `s2`, and swap them if needed so `s1` is the shorter array of length $m \le n$.
2. For each split index $i$ from $0$ to $m$:
    - Verify that the prefix `s1[0..i-1]` matches `s2[0..i-1]`.
    - Verify that the suffix `s1[i..m-1]` matches `s2[n - m + i..n-1]`.
    - If both match, return `true`.
3. If no split point succeeds, return `false`.

::tabs-start

```python
class Solution:
    def areSentencesSimilar(self, sentence1: str, sentence2: str) -> bool:
        s1, s2 = sentence1.split(" "), sentence2.split(" ")
        if len(s1) > len(s2):
            s1, s2 = s2, s1
        m, n = len(s1), len(s2)

        for i in range(m + 1):
            if s1[:i] == s2[:i] and s1[i:] == s2[n - m + i:]:
                return True
        return False
```

```java
public class Solution {
    public boolean areSentencesSimilar(String sentence1, String sentence2) {
        String[] s1 = sentence1.split(" ");
        String[] s2 = sentence2.split(" ");
        if (s1.length > s2.length) {
            String[] tmp = s1;
            s1 = s2;
            s2 = tmp;
        }
        int m = s1.length, n = s2.length;

        for (int i = 0; i <= m; i++) {
            boolean match = true;
            for (int j = 0; j < i && match; j++) {
                if (!s1[j].equals(s2[j])) {
                    match = false;
                }
            }
            for (int j = i; j < m && match; j++) {
                if (!s1[j].equals(s2[n - m + j])) {
                    match = false;
                }
            }
            if (match) {
                return true;
            }
        }
        return false;
    }
}
```

```cpp
class Solution {
public:
    bool areSentencesSimilar(string sentence1, string sentence2) {
        vector<string> s1 = split(sentence1), s2 = split(sentence2);
        if (s1.size() > s2.size()) {
            swap(s1, s2);
        }
        int m = s1.size(), n = s2.size();

        for (int i = 0; i <= m; i++) {
            bool match = true;
            for (int j = 0; j < i && match; j++) {
                if (s1[j] != s2[j]) {
                    match = false;
                }
            }
            for (int j = i; j < m && match; j++) {
                if (s1[j] != s2[n - m + j]) {
                    match = false;
                }
            }
            if (match) {
                return true;
            }
        }
        return false;
    }

private:
    vector<string> split(const string& s) {
        vector<string> words;
        stringstream ss(s);
        string word;
        while (ss >> word) {
            words.push_back(word);
        }
        return words;
    }
};
```

```javascript
class Solution {
    /**
     * @param {string} sentence1
     * @param {string} sentence2
     * @return {boolean}
     */
    areSentencesSimilar(sentence1, sentence2) {
        let s1 = sentence1.split(' ');
        let s2 = sentence2.split(' ');
        if (s1.length > s2.length) {
            [s1, s2] = [s2, s1];
        }
        const m = s1.length, n = s2.length;

        for (let i = 0; i <= m; i++) {
            let match = true;
            for (let j = 0; j < i && match; j++) {
                if (s1[j] !== s2[j]) {
                    match = false;
                }
            }
            for (let j = i; j < m && match; j++) {
                if (s1[j] !== s2[n - m + j]) {
                    match = false;
                }
            }
            if (match) {
                return true;
            }
        }
        return false;
    }
}
```

```csharp
public class Solution {
    public bool AreSentencesSimilar(string sentence1, string sentence2) {
        string[] s1 = sentence1.Split(' ');
        string[] s2 = sentence2.Split(' ');
        if (s1.Length > s2.Length) {
            (s1, s2) = (s2, s1);
        }
        int m = s1.Length, n = s2.Length;

        for (int i = 0; i <= m; i++) {
            bool match = true;
            for (int j = 0; j < i && match; j++) {
                if (s1[j] != s2[j]) {
                    match = false;
                }
            }
            for (int j = i; j < m && match; j++) {
                if (s1[j] != s2[n - m + j]) {
                    match = false;
                }
            }
            if (match) {
                return true;
            }
        }
        return false;
    }
}
```

```go
func areSentencesSimilar(sentence1 string, sentence2 string) bool {
    s1, s2 := strings.Split(sentence1, " "), strings.Split(sentence2, " ")
    if len(s1) > len(s2) {
        s1, s2 = s2, s1
    }
    m, n := len(s1), len(s2)

    for i := 0; i <= m; i++ {
        match := true
        for j := 0; j < i && match; j++ {
            if s1[j] != s2[j] {
                match = false
            }
        }
        for j := i; j < m && match; j++ {
            if s1[j] != s2[n-m+j] {
                match = false
            }
        }
        if match {
            return true
        }
    }
    return false
}
```

```kotlin
class Solution {
    fun areSentencesSimilar(sentence1: String, sentence2: String): Boolean {
        var s1 = sentence1.split(" ")
        var s2 = sentence2.split(" ")
        if (s1.size > s2.size) {
            val tmp = s1
            s1 = s2
            s2 = tmp
        }
        val m = s1.size
        val n = s2.size

        for (i in 0..m) {
            var match = true
            var j = 0
            while (j < i && match) {
                if (s1[j] != s2[j]) {
                    match = false
                }
                j++
            }
            j = i
            while (j < m && match) {
                if (s1[j] != s2[n - m + j]) {
                    match = false
                }
                j++
            }
            if (match) {
                return true
            }
        }
        return false
    }
}
```

```swift
class Solution {
    func areSentencesSimilar(_ sentence1: String, _ sentence2: String) -> Bool {
        var s1 = sentence1.split(separator: " ").map(String.init)
        var s2 = sentence2.split(separator: " ").map(String.init)
        if s1.count > s2.count {
            swap(&s1, &s2)
        }
        let m = s1.count, n = s2.count

        for i in 0...m {
            var match = true
            var j = 0
            while j < i && match {
                if s1[j] != s2[j] {
                    match = false
                }
                j += 1
            }
            j = i
            while j < m && match {
                if s1[j] != s2[n - m + j] {
                    match = false
                }
                j += 1
            }
            if match {
                return true
            }
        }
        return false
    }
}
```

```rust
impl Solution {
    pub fn are_sentences_similar(sentence1: String, sentence2: String) -> bool {
        let mut s1: Vec<&str> = sentence1.split(' ').collect();
        let mut s2: Vec<&str> = sentence2.split(' ').collect();
        if s1.len() > s2.len() {
            std::mem::swap(&mut s1, &mut s2);
        }
        let (m, n) = (s1.len(), s2.len());

        for i in 0..=m {
            if s1[..i] == s2[..i] && s1[i..] == s2[n - m + i..] {
                return true;
            }
        }
        false
    }
}
```

```typescript
class Solution {
    /**
     * @param {string} sentence1
     * @param {string} sentence2
     * @return {boolean}
     */
    areSentencesSimilar(sentence1: string, sentence2: string): boolean {
        let s1 = sentence1.split(' ');
        let s2 = sentence2.split(' ');
        if (s1.length > s2.length) {
            [s1, s2] = [s2, s1];
        }
        const m = s1.length, n = s2.length;

        for (let i = 0; i <= m; i++) {
            let match = true;
            for (let j = 0; j < i && match; j++) {
                if (s1[j] !== s2[j]) {
                    match = false;
                }
            }
            for (let j = i; j < m && match; j++) {
                if (s1[j] !== s2[n - m + j]) {
                    match = false;
                }
            }
            if (match) {
                return true;
            }
        }
        return false;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n ^ 2)$
- Space complexity: $O(n)$

> Where $n$ is the total length of $sentence1$ and $sentence2$.

---

## 2. Deque

### Intuition

Any matching words at the start of both sentences can be greedily stripped off as part of the shared prefix, and any matching words at the end can be stripped off as part of the shared suffix. Because only one contiguous insertion is allowed, the two sentences are similar if and only if stripping matching prefixes from the front and matching suffixes from the back completely empties at least one of the sentences.

### Algorithm

1. Split `sentence1` and `sentence2` by spaces and load their words into two deques, `dq1` and `dq2`.
2. While both deques are non-empty and their front words are equal, remove the front word from both deques.
3. While both deques are non-empty and their back words are equal, remove the back word from both deques.
4. Return `true` if either `dq1` or `dq2` is empty; otherwise, return `false`.

::tabs-start

```python
class Solution:
    def areSentencesSimilar(self, sentence1: str, sentence2: str) -> bool:
        dq1 = deque(sentence1.split(" "))
        dq2 = deque(sentence2.split(" "))

        while dq1 and dq2 and dq1[0] == dq2[0]:
            dq1.popleft()
            dq2.popleft()
        while dq1 and dq2 and dq1[-1] == dq2[-1]:
            dq1.pop()
            dq2.pop()
        return not dq1 or not dq2
```

```java
public class Solution {
    public boolean areSentencesSimilar(String sentence1, String sentence2) {
        Deque<String> dq1 = new ArrayDeque<>(Arrays.asList(sentence1.split(" ")));
        Deque<String> dq2 = new ArrayDeque<>(Arrays.asList(sentence2.split(" ")));

        while (!dq1.isEmpty() && !dq2.isEmpty() && dq1.peekFirst().equals(dq2.peekFirst())) {
            dq1.pollFirst();
            dq2.pollFirst();
        }
        while (!dq1.isEmpty() && !dq2.isEmpty() && dq1.peekLast().equals(dq2.peekLast())) {
            dq1.pollLast();
            dq2.pollLast();
        }
        return dq1.isEmpty() || dq2.isEmpty();
    }
}
```

```cpp
class Solution {
public:
    bool areSentencesSimilar(string sentence1, string sentence2) {
        deque<string> dq1 = split(sentence1), dq2 = split(sentence2);

        while (!dq1.empty() && !dq2.empty() && dq1.front() == dq2.front()) {
            dq1.pop_front();
            dq2.pop_front();
        }
        while (!dq1.empty() && !dq2.empty() && dq1.back() == dq2.back()) {
            dq1.pop_back();
            dq2.pop_back();
        }
        return dq1.empty() || dq2.empty();
    }

private:
    deque<string> split(const string& s) {
        deque<string> words;
        stringstream ss(s);
        string word;
        while (ss >> word) {
            words.push_back(word);
        }
        return words;
    }
};
```

```javascript
class Solution {
    /**
     * @param {string} sentence1
     * @param {string} sentence2
     * @return {boolean}
     */
    areSentencesSimilar(sentence1, sentence2) {
        const dq1 = new Deque(sentence1.split(' '));
        const dq2 = new Deque(sentence2.split(' '));

        while (!dq1.isEmpty() && !dq2.isEmpty() && dq1.front() === dq2.front()) {
            dq1.popFront();
            dq2.popFront();
        }
        while (!dq1.isEmpty() && !dq2.isEmpty() && dq1.back() === dq2.back()) {
            dq1.popBack();
            dq2.popBack();
        }
        return dq1.isEmpty() || dq2.isEmpty();
    }
}
```

```csharp
public class Solution {
    public bool AreSentencesSimilar(string sentence1, string sentence2) {
        var dq1 = new LinkedList<string>(sentence1.Split(' '));
        var dq2 = new LinkedList<string>(sentence2.Split(' '));

        while (dq1.Count > 0 && dq2.Count > 0 && dq1.First.Value == dq2.First.Value) {
            dq1.RemoveFirst();
            dq2.RemoveFirst();
        }
        while (dq1.Count > 0 && dq2.Count > 0 && dq1.Last.Value == dq2.Last.Value) {
            dq1.RemoveLast();
            dq2.RemoveLast();
        }
        return dq1.Count == 0 || dq2.Count == 0;
    }
}
```

```go
func areSentencesSimilar(sentence1 string, sentence2 string) bool {
    dq1, dq2 := strings.Split(sentence1, " "), strings.Split(sentence2, " ")

    for len(dq1) > 0 && len(dq2) > 0 && dq1[0] == dq2[0] {
        dq1 = dq1[1:]
        dq2 = dq2[1:]
    }
    for len(dq1) > 0 && len(dq2) > 0 && dq1[len(dq1)-1] == dq2[len(dq2)-1] {
        dq1 = dq1[:len(dq1)-1]
        dq2 = dq2[:len(dq2)-1]
    }
    return len(dq1) == 0 || len(dq2) == 0
}
```

```kotlin
class Solution {
    fun areSentencesSimilar(sentence1: String, sentence2: String): Boolean {
        val dq1 = java.util.ArrayDeque(sentence1.split(" "))
        val dq2 = java.util.ArrayDeque(sentence2.split(" "))

        while (dq1.isNotEmpty() && dq2.isNotEmpty() && dq1.peekFirst() == dq2.peekFirst()) {
            dq1.pollFirst()
            dq2.pollFirst()
        }
        while (dq1.isNotEmpty() && dq2.isNotEmpty() && dq1.peekLast() == dq2.peekLast()) {
            dq1.pollLast()
            dq2.pollLast()
        }
        return dq1.isEmpty() || dq2.isEmpty()
    }
}
```

```swift
class Solution {
    func areSentencesSimilar(_ sentence1: String, _ sentence2: String) -> Bool {
        var dq1 = ArraySlice(sentence1.split(separator: " ").map(String.init))
        var dq2 = ArraySlice(sentence2.split(separator: " ").map(String.init))

        while !dq1.isEmpty && !dq2.isEmpty && dq1.first! == dq2.first! {
            dq1.removeFirst()
            dq2.removeFirst()
        }
        while !dq1.isEmpty && !dq2.isEmpty && dq1.last! == dq2.last! {
            dq1.removeLast()
            dq2.removeLast()
        }
        return dq1.isEmpty || dq2.isEmpty
    }
}
```

```rust
use std::collections::VecDeque;

impl Solution {
    pub fn are_sentences_similar(sentence1: String, sentence2: String) -> bool {
        let mut dq1: VecDeque<&str> = sentence1.split(' ').collect();
        let mut dq2: VecDeque<&str> = sentence2.split(' ').collect();

        while !dq1.is_empty() && !dq2.is_empty() && dq1.front() == dq2.front() {
            dq1.pop_front();
            dq2.pop_front();
        }
        while !dq1.is_empty() && !dq2.is_empty() && dq1.back() == dq2.back() {
            dq1.pop_back();
            dq2.pop_back();
        }
        dq1.is_empty() || dq2.is_empty()
    }
}
```

```typescript
class Solution {
    /**
     * @param {string} sentence1
     * @param {string} sentence2
     * @return {boolean}
     */
    areSentencesSimilar(sentence1: string, sentence2: string): boolean {
        const dq1 = new Deque(sentence1.split(' '));
        const dq2 = new Deque(sentence2.split(' '));

        while (!dq1.isEmpty() && !dq2.isEmpty() && dq1.front() === dq2.front()) {
            dq1.popFront();
            dq2.popFront();
        }
        while (!dq1.isEmpty() && !dq2.isEmpty() && dq1.back() === dq2.back()) {
            dq1.popBack();
            dq2.popBack();
        }
        return dq1.isEmpty() || dq2.isEmpty();
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n)$
- Space complexity: $O(n)$

> Where $n$ is the total length of $sentence1$ and $sentence2$.

---

## 3. Two Pointers

### Intuition

We can achieve the same prefix-and-suffix stripping as the deque approach using just two integer counters on the split word arrays. After ensuring `s1` is the shorter sentence of length $m$, we greedily count how many words match from the left (`l`) and how many remaining words match from the right (`r`). If the matched prefix and suffix together account for all $m$ words of `s1`, then the unmatched middle portion of `s2` represents the single valid insertion.

### Algorithm

1. Split both sentences on spaces into word arrays `s1` and `s2`, swapping them if necessary so that $m = \text{len}(s1) \le n = \text{len}(s2)$.
2. Initialize `l = 0` and increment `l` while `l < m` and `s1[l] == s2[l]`.
3. Initialize `r = 0` and increment `r` while `r < m - l` and `s1[m - 1 - r] == s2[n - 1 - r]`.
4. Return `l + r == m`.

::tabs-start

```python
class Solution:
    def areSentencesSimilar(self, sentence1: str, sentence2: str) -> bool:
        s1, s2 = sentence1.split(" "), sentence2.split(" ")
        if len(s1) > len(s2):
            s1, s2 = s2, s1
        m, n = len(s1), len(s2)

        l = 0
        while l < m and s1[l] == s2[l]:
            l += 1
        r = 0
        while r < m - l and s1[m - 1 - r] == s2[n - 1 - r]:
            r += 1
        return l + r == m
```

```java
public class Solution {
    public boolean areSentencesSimilar(String sentence1, String sentence2) {
        String[] s1 = sentence1.split(" ");
        String[] s2 = sentence2.split(" ");
        if (s1.length > s2.length) {
            String[] tmp = s1;
            s1 = s2;
            s2 = tmp;
        }
        int m = s1.length, n = s2.length;

        int l = 0;
        while (l < m && s1[l].equals(s2[l])) {
            l++;
        }
        int r = 0;
        while (r < m - l && s1[m - 1 - r].equals(s2[n - 1 - r])) {
            r++;
        }
        return l + r == m;
    }
}
```

```cpp
class Solution {
public:
    bool areSentencesSimilar(string sentence1, string sentence2) {
        vector<string> s1 = split(sentence1), s2 = split(sentence2);
        if (s1.size() > s2.size()) {
            swap(s1, s2);
        }
        int m = s1.size(), n = s2.size();

        int l = 0;
        while (l < m && s1[l] == s2[l]) {
            l++;
        }
        int r = 0;
        while (r < m - l && s1[m - 1 - r] == s2[n - 1 - r]) {
            r++;
        }
        return l + r == m;
    }

private:
    vector<string> split(const string& s) {
        vector<string> words;
        stringstream ss(s);
        string word;
        while (ss >> word) {
            words.push_back(word);
        }
        return words;
    }
};
```

```javascript
class Solution {
    /**
     * @param {string} sentence1
     * @param {string} sentence2
     * @return {boolean}
     */
    areSentencesSimilar(sentence1, sentence2) {
        let s1 = sentence1.split(' ');
        let s2 = sentence2.split(' ');
        if (s1.length > s2.length) {
            [s1, s2] = [s2, s1];
        }
        const m = s1.length, n = s2.length;

        let l = 0;
        while (l < m && s1[l] === s2[l]) {
            l++;
        }
        let r = 0;
        while (r < m - l && s1[m - 1 - r] === s2[n - 1 - r]) {
            r++;
        }
        return l + r === m;
    }
}
```

```csharp
public class Solution {
    public bool AreSentencesSimilar(string sentence1, string sentence2) {
        string[] s1 = sentence1.Split(' ');
        string[] s2 = sentence2.Split(' ');
        if (s1.Length > s2.Length) {
            (s1, s2) = (s2, s1);
        }
        int m = s1.Length, n = s2.Length;

        int l = 0;
        while (l < m && s1[l] == s2[l]) {
            l++;
        }
        int r = 0;
        while (r < m - l && s1[m - 1 - r] == s2[n - 1 - r]) {
            r++;
        }
        return l + r == m;
    }
}
```

```go
func areSentencesSimilar(sentence1 string, sentence2 string) bool {
    s1, s2 := strings.Split(sentence1, " "), strings.Split(sentence2, " ")
    if len(s1) > len(s2) {
        s1, s2 = s2, s1
    }
    m, n := len(s1), len(s2)

    l := 0
    for l < m && s1[l] == s2[l] {
        l++
    }
    r := 0
    for r < m-l && s1[m-1-r] == s2[n-1-r] {
        r++
    }
    return l+r == m
}
```

```kotlin
class Solution {
    fun areSentencesSimilar(sentence1: String, sentence2: String): Boolean {
        var s1 = sentence1.split(" ")
        var s2 = sentence2.split(" ")
        if (s1.size > s2.size) {
            val tmp = s1
            s1 = s2
            s2 = tmp
        }
        val m = s1.size
        val n = s2.size

        var l = 0
        while (l < m && s1[l] == s2[l]) {
            l++
        }
        var r = 0
        while (r < m - l && s1[m - 1 - r] == s2[n - 1 - r]) {
            r++
        }
        return l + r == m
    }
}
```

```swift
class Solution {
    func areSentencesSimilar(_ sentence1: String, _ sentence2: String) -> Bool {
        var s1 = sentence1.split(separator: " ").map(String.init)
        var s2 = sentence2.split(separator: " ").map(String.init)
        if s1.count > s2.count {
            swap(&s1, &s2)
        }
        let m = s1.count, n = s2.count

        var l = 0
        while l < m && s1[l] == s2[l] {
            l += 1
        }
        var r = 0
        while r < m - l && s1[m - 1 - r] == s2[n - 1 - r] {
            r += 1
        }
        return l + r == m
    }
}
```

```rust
impl Solution {
    pub fn are_sentences_similar(sentence1: String, sentence2: String) -> bool {
        let mut s1: Vec<&str> = sentence1.split(' ').collect();
        let mut s2: Vec<&str> = sentence2.split(' ').collect();
        if s1.len() > s2.len() {
            std::mem::swap(&mut s1, &mut s2);
        }
        let (m, n) = (s1.len(), s2.len());

        let mut l = 0;
        while l < m && s1[l] == s2[l] {
            l += 1;
        }
        let mut r = 0;
        while r < m - l && s1[m - 1 - r] == s2[n - 1 - r] {
            r += 1;
        }
        l + r == m
    }
}
```

```typescript
class Solution {
    /**
     * @param {string} sentence1
     * @param {string} sentence2
     * @return {boolean}
     */
    areSentencesSimilar(sentence1: string, sentence2: string): boolean {
        let s1 = sentence1.split(' ');
        let s2 = sentence2.split(' ');
        if (s1.length > s2.length) {
            [s1, s2] = [s2, s1];
        }
        const m = s1.length, n = s2.length;

        let l = 0;
        while (l < m && s1[l] === s2[l]) {
            l++;
        }
        let r = 0;
        while (r < m - l && s1[m - 1 - r] === s2[n - 1 - r]) {
            r++;
        }
        return l + r === m;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n)$
- Space complexity: $O(n)$

> Where $n$ is the total length of $sentence1$ and $sentence2$.

---

## Common Pitfalls

### Comparing Characters Instead of Whole Words

Insertions must happen at whole-word boundaries, not inside a word. For example, `"cat"` and `"cats"` share a character prefix, yet they are not similar because `"s"` cannot be inserted inside a word. Always split the sentences on spaces and compare complete word tokens.

### Allowing Prefix and Suffix Matches to Overlap

When the shorter sentence contains repeated words (such as `s1 = "A"` and `s2 = "A A"`), matching from both ends without bounding the suffix scan can count the same word twice and make `l + r > m`. Bound the suffix loop with `r < m - l` (or remove matched words from deques) so each word in the shorter sentence is matched at most once.

### Forgetting to Normalize Which Sentence Is Shorter

Indexing into `s1` up to length $m$ without first ensuring `len(s1) <= len(s2)` can cause out-of-bounds accesses or miss valid insertions when `sentence1` is longer than `sentence2`. Swap the word arrays upfront so the shorter sentence is always `s1`.
