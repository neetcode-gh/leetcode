## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Palindromes & Symmetry** - Determining a palindrome entirely from its first half (and optional center digit)
- **Lexicographical Order** - Understanding how finding the next smallest larger arrangement works from right to left
- **Next Permutation (Two Pointers)** - Finding the rightmost pivot, swapping with the next larger element, and reversing the suffix in-place

---

## 1. Greedy + Frequency Counting

### Intuition

Because `num` is a palindrome, every digit in its first half `num[0 .. n/2 - 1]` is mirrored in the second half. If `n` is odd, the middle digit `num[n/2]` is the only digit with an odd total frequency, so any palindromic rearrangement of the same digits must keep that exact digit in the center and use the exact same multiset of digits in the first half.

Two same-length palindromes compare in the same order as their first halves: if the first halves match, the entire palindromes match; otherwise, the first position where they differ lies in the first half. Therefore, the smallest palindrome strictly larger than `num` is formed by finding the **next lexicographically larger permutation** of the first half and mirroring it.

To build that next permutation greedily, we scan the first half from right to left while counting the frequency of digits (`0`–`9`) seen so far. At the first index `i` where a strictly larger digit `d > half[i]` has already appeared to its right, we place the smallest such `d` at `half[i]` and fill all positions to the right of `i` with the remaining counted digits in ascending order (`0` to `9`).

### Algorithm

1. Let `n = num.length` and `halfLen = n / 2`. If `halfLen < 2`, return `""` since a single-digit half has no next permutation.
2. Copy the first `halfLen` digits into a mutable buffer `half`, and initialize a frequency array `count` of size `10` with zeros.
3. Scan `i` from `halfLen - 1` down to `0`:
   - Let `cur = half[i] - '0'`.
   - Look for the smallest digit `d` in `[cur + 1, 9]` with `count[d] > 0`.
   - If found:
     - Decrement `count[d]`, increment `count[cur]`, and set `half[i] = '0' + d`.
     - Fill `half[i + 1 .. halfLen - 1]` with all digits remaining in `count` in ascending order `0..9`.
     - Return `half` + (middle character `num[halfLen]` if `n` is odd) + reversed `half`.
   - Otherwise, increment `count[cur]`.
4. If no pivot `i` is found, return `""`.

::tabs-start

```python
class Solution:
    def nextPalindrome(self, num: str) -> str:
        n = len(num)
        half_len = n // 2
        if half_len < 2:
            return ""

        half = list(num[:half_len])
        count = [0] * 10

        for i in range(half_len - 1, -1, -1):
            cur = ord(half[i]) - ord("0")
            for d in range(cur + 1, 10):
                if count[d] > 0:
                    count[d] -= 1
                    count[cur] += 1
                    half[i] = chr(ord("0") + d)

                    pos = i + 1
                    for digit in range(10):
                        while count[digit] > 0:
                            half[pos] = chr(ord("0") + digit)
                            pos += 1
                            count[digit] -= 1

                    left = "".join(half)
                    mid = num[half_len] if n % 2 == 1 else ""
                    return left + mid + left[::-1]
            count[cur] += 1

        return ""
```

```java
public class Solution {
    public String nextPalindrome(String num) {
        int n = num.length();
        int halfLen = n / 2;
        if (halfLen < 2) {
            return "";
        }

        char[] half = num.substring(0, halfLen).toCharArray();
        int[] count = new int[10];

        for (int i = halfLen - 1; i >= 0; i--) {
            int cur = half[i] - '0';
            for (int d = cur + 1; d < 10; d++) {
                if (count[d] > 0) {
                    count[d]--;
                    count[cur]++;
                    half[i] = (char) ('0' + d);

                    int pos = i + 1;
                    for (int digit = 0; digit < 10; digit++) {
                        while (count[digit] > 0) {
                            half[pos++] = (char) ('0' + digit);
                            count[digit]--;
                        }
                    }

                    String left = new String(half);
                    String mid = (n % 2 == 1) ? num.substring(halfLen, halfLen + 1) : "";
                    return left + mid + new StringBuilder(left).reverse().toString();
                }
            }
            count[cur]++;
        }

        return "";
    }
}
```

```cpp
class Solution {
public:
    string nextPalindrome(string num) {
        int n = num.size();
        int halfLen = n / 2;
        if (halfLen < 2) {
            return "";
        }

        string half = num.substr(0, halfLen);
        int count[10] = {0};

        for (int i = halfLen - 1; i >= 0; i--) {
            int cur = half[i] - '0';
            for (int d = cur + 1; d < 10; d++) {
                if (count[d] > 0) {
                    count[d]--;
                    count[cur]++;
                    half[i] = (char)('0' + d);

                    int pos = i + 1;
                    for (int digit = 0; digit < 10; digit++) {
                        while (count[digit] > 0) {
                            half[pos++] = (char)('0' + digit);
                            count[digit]--;
                        }
                    }

                    string right = half;
                    reverse(right.begin(), right.end());
                    return half + (n % 2 == 1 ? num.substr(halfLen, 1) : "") + right;
                }
            }
            count[cur]++;
        }

        return "";
    }
};
```

```javascript
class Solution {
    /**
     * @param {string} num
     * @return {string}
     */
    nextPalindrome(num) {
        const n = num.length;
        const halfLen = Math.floor(n / 2);
        if (halfLen < 2) {
            return '';
        }

        const half = num.slice(0, halfLen).split('');
        const count = new Array(10).fill(0);

        for (let i = halfLen - 1; i >= 0; i--) {
            const cur = half[i].charCodeAt(0) - 48;
            for (let d = cur + 1; d < 10; d++) {
                if (count[d] > 0) {
                    count[d]--;
                    count[cur]++;
                    half[i] = String.fromCharCode(48 + d);

                    let pos = i + 1;
                    for (let digit = 0; digit < 10; digit++) {
                        while (count[digit] > 0) {
                            half[pos++] = String.fromCharCode(48 + digit);
                            count[digit]--;
                        }
                    }

                    const left = half.join('');
                    const mid = n % 2 === 1 ? num[halfLen] : '';
                    return left + mid + half.reverse().join('');
                }
            }
            count[cur]++;
        }

        return '';
    }
}
```

```csharp
public class Solution {
    public string NextPalindrome(string num) {
        int n = num.Length;
        int halfLen = n / 2;
        if (halfLen < 2) {
            return "";
        }

        char[] half = num.Substring(0, halfLen).ToCharArray();
        int[] count = new int[10];

        for (int i = halfLen - 1; i >= 0; i--) {
            int cur = half[i] - '0';
            for (int d = cur + 1; d < 10; d++) {
                if (count[d] > 0) {
                    count[d]--;
                    count[cur]++;
                    half[i] = (char)('0' + d);

                    int pos = i + 1;
                    for (int digit = 0; digit < 10; digit++) {
                        while (count[digit] > 0) {
                            half[pos++] = (char)('0' + digit);
                            count[digit]--;
                        }
                    }

                    string left = new string(half);
                    Array.Reverse(half);
                    string mid = n % 2 == 1 ? num.Substring(halfLen, 1) : "";
                    return left + mid + new string(half);
                }
            }
            count[cur]++;
        }

        return "";
    }
}
```

```go
func nextPalindrome(num string) string {
    n := len(num)
    halfLen := n / 2
    if halfLen < 2 {
        return ""
    }

    half := []byte(num[:halfLen])
    var count [10]int

    for i := halfLen - 1; i >= 0; i-- {
        cur := int(half[i] - '0')
        for d := cur + 1; d < 10; d++ {
            if count[d] > 0 {
                count[d]--
                count[cur]++
                half[i] = byte('0' + d)

                pos := i + 1
                for digit := 0; digit < 10; digit++ {
                    for count[digit] > 0 {
                        half[pos] = byte('0' + digit)
                        pos++
                        count[digit]--
                    }
                }

                res := make([]byte, n)
                copy(res, half)
                if n%2 == 1 {
                    res[halfLen] = num[halfLen]
                }
                for k := 0; k < halfLen; k++ {
                    res[n-1-k] = half[k]
                }
                return string(res)
            }
        }
        count[cur]++
    }

    return ""
}
```

```kotlin
class Solution {
    fun nextPalindrome(num: String): String {
        val n = num.length
        val halfLen = n / 2
        if (halfLen < 2) {
            return ""
        }

        val half = num.substring(0, halfLen).toCharArray()
        val count = IntArray(10)

        for (i in halfLen - 1 downTo 0) {
            val cur = half[i] - '0'
            for (d in cur + 1 until 10) {
                if (count[d] > 0) {
                    count[d]--
                    count[cur]++
                    half[i] = '0' + d

                    var pos = i + 1
                    for (digit in 0 until 10) {
                        while (count[digit] > 0) {
                            half[pos++] = '0' + digit
                            count[digit]--
                        }
                    }

                    val left = String(half)
                    val mid = if (n % 2 == 1) num[halfLen].toString() else ""
                    return left + mid + left.reversed()
                }
            }
            count[cur]++
        }

        return ""
    }
}
```

```swift
class Solution {
    func nextPalindrome(_ num: String) -> String {
        let bytes = Array(num.utf8)
        let n = bytes.count
        let halfLen = n / 2
        if halfLen < 2 {
            return ""
        }

        var half = Array(bytes.prefix(halfLen))
        var count = [Int](repeating: 0, count: 10)

        for i in stride(from: halfLen - 1, through: 0, by: -1) {
            let cur = Int(half[i] - 48)
            if cur + 1 < 10 {
                for d in (cur + 1)..<10 {
                    if count[d] > 0 {
                        count[d] -= 1
                        count[cur] += 1
                        half[i] = UInt8(48 + d)

                        var pos = i + 1
                        for digit in 0..<10 {
                            while count[digit] > 0 {
                                half[pos] = UInt8(48 + digit)
                                pos += 1
                                count[digit] -= 1
                            }
                        }

                        var out = half
                        if n % 2 == 1 {
                            out.append(bytes[halfLen])
                        }
                        out.append(contentsOf: half.reversed())
                        return String(decoding: out, as: UTF8.self)
                    }
                }
            }
            count[cur] += 1
        }

        return ""
    }
}
```

```rust
impl Solution {
    pub fn next_palindrome(num: String) -> String {
        let bytes = num.as_bytes();
        let n = bytes.len();
        let half_len = n / 2;
        if half_len < 2 {
            return String::new();
        }

        let mut half = bytes[..half_len].to_vec();
        let mut count = [0usize; 10];

        for i in (0..half_len).rev() {
            let cur = (half[i] - b'0') as usize;
            for d in (cur + 1)..10 {
                if count[d] > 0 {
                    count[d] -= 1;
                    count[cur] += 1;
                    half[i] = b'0' + d as u8;

                    let mut pos = i + 1;
                    for digit in 0..10 {
                        while count[digit] > 0 {
                            half[pos] = b'0' + digit as u8;
                            pos += 1;
                            count[digit] -= 1;
                        }
                    }

                    let mut out = Vec::with_capacity(n);
                    out.extend_from_slice(&half);
                    if n % 2 == 1 {
                        out.push(bytes[half_len]);
                    }
                    out.extend(half.iter().rev());
                    return String::from_utf8(out).unwrap();
                }
            }
            count[cur] += 1;
        }

        String::new()
    }
}
```

```typescript
class Solution {
    /**
     * @param {string} num
     * @return {string}
     */
    nextPalindrome(num: string): string {
        const n = num.length;
        const halfLen = Math.floor(n / 2);
        if (halfLen < 2) {
            return '';
        }

        const half = num.slice(0, halfLen).split('');
        const count: number[] = new Array(10).fill(0);

        for (let i = halfLen - 1; i >= 0; i--) {
            const cur = half[i].charCodeAt(0) - 48;
            for (let d = cur + 1; d < 10; d++) {
                if (count[d] > 0) {
                    count[d]--;
                    count[cur]++;
                    half[i] = String.fromCharCode(48 + d);

                    let pos = i + 1;
                    for (let digit = 0; digit < 10; digit++) {
                        while (count[digit] > 0) {
                            half[pos++] = String.fromCharCode(48 + digit);
                            count[digit]--;
                        }
                    }

                    const left = half.join('');
                    const mid = n % 2 === 1 ? num[halfLen] : '';
                    return left + mid + half.reverse().join('');
                }
            }
            count[cur]++;
        }

        return '';
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n)$
- Space complexity: $O(n)$

> Where $n$ is the length of the string `num`. The digit-bucket scan checks at most $10$ buckets per position.

---

## 2. Two Pointers (Next Permutation)

### Intuition

We can compute the next permutation of the first half without maintaining a frequency array at all. Notice that scanning from the right until we find the first drop `half[i] < half[i + 1]` guarantees that the entire suffix `half[i + 1 .. halfLen - 1]` is sorted in **non-increasing** order.

Because the suffix is non-increasing, the rightmost index `j` satisfying `half[j] > half[i]` is automatically the smallest digit in the suffix strictly greater than `half[i]`. Swapping `half[i]` and `half[j]` preserves the non-increasing order of the suffix, so reversing `half[i + 1 .. halfLen - 1]` with two pointers turns it into the smallest (non-decreasing) suffix in a single linear pass. Mirroring the resulting first half gives the exact answer.

### Algorithm

1. Let `n = num.length` and `halfLen = n / 2`. Copy `num[0 .. halfLen - 1]` into a mutable buffer `half`.
2. Find the rightmost index `i` (`halfLen - 2` down to `0`) where `half[i] < half[i + 1]`. If `i < 0`, return `""`.
3. Find the rightmost index `j` (`halfLen - 1` down to `i + 1`) where `half[j] > half[i]`.
4. Swap `half[i]` and `half[j]`.
5. Reverse the suffix `half[i + 1 .. halfLen - 1]` in-place using two pointers `l = i + 1` and `r = halfLen - 1`.
6. Return `half` + (middle character `num[halfLen]` if `n` is odd) + reversed `half`.

::tabs-start

```python
class Solution:
    def nextPalindrome(self, num: str) -> str:
        n = len(num)
        half_len = n // 2
        half = list(num[:half_len])

        i = half_len - 2
        while i >= 0 and half[i] >= half[i + 1]:
            i -= 1
        if i < 0:
            return ""

        j = half_len - 1
        while half[j] <= half[i]:
            j -= 1

        half[i], half[j] = half[j], half[i]

        l, r = i + 1, half_len - 1
        while l < r:
            half[l], half[r] = half[r], half[l]
            l += 1
            r -= 1

        left = "".join(half)
        mid = num[half_len] if n % 2 == 1 else ""
        return left + mid + left[::-1]
```

```java
public class Solution {
    public String nextPalindrome(String num) {
        int n = num.length();
        int halfLen = n / 2;
        char[] half = num.substring(0, halfLen).toCharArray();

        int i = halfLen - 2;
        while (i >= 0 && half[i] >= half[i + 1]) {
            i--;
        }
        if (i < 0) {
            return "";
        }

        int j = halfLen - 1;
        while (half[j] <= half[i]) {
            j--;
        }

        char tmp = half[i];
        half[i] = half[j];
        half[j] = tmp;

        int l = i + 1, r = halfLen - 1;
        while (l < r) {
            tmp = half[l];
            half[l] = half[r];
            half[r] = tmp;
            l++;
            r--;
        }

        String left = new String(half);
        String mid = (n % 2 == 1) ? num.substring(halfLen, halfLen + 1) : "";
        return left + mid + new StringBuilder(left).reverse().toString();
    }
}
```

```cpp
class Solution {
public:
    string nextPalindrome(string num) {
        int n = num.size();
        int halfLen = n / 2;
        string half = num.substr(0, halfLen);

        int i = halfLen - 2;
        while (i >= 0 && half[i] >= half[i + 1]) {
            i--;
        }
        if (i < 0) {
            return "";
        }

        int j = halfLen - 1;
        while (half[j] <= half[i]) {
            j--;
        }

        swap(half[i], half[j]);
        reverse(half.begin() + i + 1, half.end());

        string right = half;
        reverse(right.begin(), right.end());
        return half + (n % 2 == 1 ? num.substr(halfLen, 1) : "") + right;
    }
};
```

```javascript
class Solution {
    /**
     * @param {string} num
     * @return {string}
     */
    nextPalindrome(num) {
        const n = num.length;
        const halfLen = Math.floor(n / 2);
        const half = num.slice(0, halfLen).split('');

        let i = halfLen - 2;
        while (i >= 0 && half[i] >= half[i + 1]) {
            i--;
        }
        if (i < 0) {
            return '';
        }

        let j = halfLen - 1;
        while (half[j] <= half[i]) {
            j--;
        }

        [half[i], half[j]] = [half[j], half[i]];

        let l = i + 1;
        let r = halfLen - 1;
        while (l < r) {
            [half[l], half[r]] = [half[r], half[l]];
            l++;
            r--;
        }

        const left = half.join('');
        const mid = n % 2 === 1 ? num[halfLen] : '';
        return left + mid + half.reverse().join('');
    }
}
```

```csharp
public class Solution {
    public string NextPalindrome(string num) {
        int n = num.Length;
        int halfLen = n / 2;
        char[] half = num.Substring(0, halfLen).ToCharArray();

        int i = halfLen - 2;
        while (i >= 0 && half[i] >= half[i + 1]) {
            i--;
        }
        if (i < 0) {
            return "";
        }

        int j = halfLen - 1;
        while (half[j] <= half[i]) {
            j--;
        }

        char tmp = half[i];
        half[i] = half[j];
        half[j] = tmp;

        Array.Reverse(half, i + 1, halfLen - i - 1);

        string left = new string(half);
        Array.Reverse(half);
        string mid = n % 2 == 1 ? num.Substring(halfLen, 1) : "";
        return left + mid + new string(half);
    }
}
```

```go
func nextPalindrome(num string) string {
    n := len(num)
    halfLen := n / 2
    half := []byte(num[:halfLen])

    i := halfLen - 2
    for i >= 0 && half[i] >= half[i+1] {
        i--
    }
    if i < 0 {
        return ""
    }

    j := halfLen - 1
    for half[j] <= half[i] {
        j--
    }

    half[i], half[j] = half[j], half[i]

    for l, r := i+1, halfLen-1; l < r; l, r = l+1, r-1 {
        half[l], half[r] = half[r], half[l]
    }

    res := make([]byte, n)
    copy(res, half)
    if n%2 == 1 {
        res[halfLen] = num[halfLen]
    }
    for k := 0; k < halfLen; k++ {
        res[n-1-k] = half[k]
    }
    return string(res)
}
```

```kotlin
class Solution {
    fun nextPalindrome(num: String): String {
        val n = num.length
        val halfLen = n / 2
        val half = num.substring(0, halfLen).toCharArray()

        var i = halfLen - 2
        while (i >= 0 && half[i] >= half[i + 1]) {
            i--
        }
        if (i < 0) {
            return ""
        }

        var j = halfLen - 1
        while (half[j] <= half[i]) {
            j--
        }

        var tmp = half[i]
        half[i] = half[j]
        half[j] = tmp

        var l = i + 1
        var r = halfLen - 1
        while (l < r) {
            tmp = half[l]
            half[l] = half[r]
            half[r] = tmp
            l++
            r--
        }

        val left = String(half)
        val mid = if (n % 2 == 1) num[halfLen].toString() else ""
        return left + mid + left.reversed()
    }
}
```

```swift
class Solution {
    func nextPalindrome(_ num: String) -> String {
        let bytes = Array(num.utf8)
        let n = bytes.count
        let halfLen = n / 2
        var half = Array(bytes.prefix(halfLen))

        var i = halfLen - 2
        while i >= 0 && half[i] >= half[i + 1] {
            i -= 1
        }
        if i < 0 {
            return ""
        }

        var j = halfLen - 1
        while half[j] <= half[i] {
            j -= 1
        }

        half.swapAt(i, j)

        var l = i + 1
        var r = halfLen - 1
        while l < r {
            half.swapAt(l, r)
            l += 1
            r -= 1
        }

        var out = half
        if n % 2 == 1 {
            out.append(bytes[halfLen])
        }
        out.append(contentsOf: half.reversed())
        return String(decoding: out, as: UTF8.self)
    }
}
```

```rust
impl Solution {
    pub fn next_palindrome(num: String) -> String {
        let bytes = num.as_bytes();
        let n = bytes.len();
        let half_len = n / 2;
        if half_len < 2 {
            return String::new();
        }

        let mut half = bytes[..half_len].to_vec();
        let mut k = half_len - 1;
        while k > 0 && half[k - 1] >= half[k] {
            k -= 1;
        }
        if k == 0 {
            return String::new();
        }

        let i = k - 1;
        let mut j = half_len - 1;
        while half[j] <= half[i] {
            j -= 1;
        }

        half.swap(i, j);
        half[k..].reverse();

        let mut out = Vec::with_capacity(n);
        out.extend_from_slice(&half);
        if n % 2 == 1 {
            out.push(bytes[half_len]);
        }
        out.extend(half.iter().rev());
        String::from_utf8(out).unwrap()
    }
}
```

```typescript
class Solution {
    /**
     * @param {string} num
     * @return {string}
     */
    nextPalindrome(num: string): string {
        const n = num.length;
        const halfLen = Math.floor(n / 2);
        const half = num.slice(0, halfLen).split('');

        let i = halfLen - 2;
        while (i >= 0 && half[i] >= half[i + 1]) {
            i--;
        }
        if (i < 0) {
            return '';
        }

        let j = halfLen - 1;
        while (half[j] <= half[i]) {
            j--;
        }

        [half[i], half[j]] = [half[j], half[i]];

        let l = i + 1;
        let r = halfLen - 1;
        while (l < r) {
            [half[l], half[r]] = [half[r], half[l]];
            l++;
            r--;
        }

        const left = half.join('');
        const mid = n % 2 === 1 ? num[halfLen] : '';
        return left + mid + half.reverse().join('');
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n)$
- Space complexity: $O(n)$

> Where $n$ is the length of the string `num`.

---

## Common Pitfalls

### Including the Middle Digit in the Permuted Half

When `num.length` is odd, the middle digit has an odd frequency and must stay fixed in the center of any valid palindrome. Taking `num[0 .. n/2]` (inclusive of the middle digit) instead of `num[0 .. n/2 - 1]` produces invalid rearrangements or misses the actual next palindrome.

### Using Strict `<` Instead of `<=` When Searching for the Pivot or Swap Partner

With repeated digits in the first half (such as `"1221"`), using `half[i] > half[i + 1]` instead of `half[i] >= half[i + 1]` or `half[j] < half[i]` instead of `half[j] <= half[i]` can swap two identical digits and fail to produce a strictly larger palindrome. Both loops must skip equal elements.

### Forgetting to Reverse the Suffix After Swapping

Swapping `half[i]` with `half[j]` makes the first half larger, but leaves `half[i + 1 .. halfLen - 1]` in descending order rather than ascending order. Without reversing that suffix, the result is larger than `num` but not the **smallest** possible larger palindrome.
