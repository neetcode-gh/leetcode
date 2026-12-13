## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Binary Number System** - Converting non-negative integers to fixed-width binary strings and understanding powers of two
- **Bit Manipulation** - Testing individual bits with shifts and masks (`>>`, `&`) and recognizing how adding `1` aligns power-of-two boundaries
- **Recursion** - Relating each integer to its parent index in a 0-indexed complete binary tree

---

## 1. Group Counting (Length and Offset)

### Intuition

Grouping the encodings by their output length reveals a power-of-two pattern: there is $1$ encoding of length `0` (`num = 0`), $2$ of length `1` (`1..2`), $4$ of length `2` (`3..6`), $8$ of length `3` (`7..14`), and in general $2^L$ encodings of length $L$.

By repeatedly subtracting each group size `1, 2, 4, ...` from `num` while `num >= groupSize`, we find both the exact string length `length` and the zero-based `offset` within that group. The answer is then the `length`-bit binary representation of `offset`, including any leading zeros.

### Algorithm

1. Initialize `length = 0` and `groupSize = 1`.
2. While `num >= groupSize`:
   - Subtract `groupSize` from `num`.
   - Double `groupSize` (`groupSize <<= 1`) and increment `length`.
3. Build a string of `length` bits by reading bit `i` of `num` (now the offset) from `length - 1` down to `0`, appending `'1'` if `(num >> i) & 1` is `1` and `'0'` otherwise.
4. Return the resulting string.

::tabs-start

```python
class Solution:
    def encode(self, num: int) -> str:
        length = 0
        group_size = 1

        while num >= group_size:
            num -= group_size
            group_size <<= 1
            length += 1

        res = []
        for bit in range(length - 1, -1, -1):
            res.append("1" if (num >> bit) & 1 else "0")

        return "".join(res)
```

```java
public class Solution {
    public String encode(int num) {
        int length = 0;
        int groupSize = 1;

        while (num >= groupSize) {
            num -= groupSize;
            groupSize <<= 1;
            length++;
        }

        StringBuilder sb = new StringBuilder(length);
        for (int bit = length - 1; bit >= 0; bit--) {
            sb.append(((num >> bit) & 1) == 1 ? '1' : '0');
        }

        return sb.toString();
    }
}
```

```cpp
class Solution {
public:
    string encode(int num) {
        int length = 0;
        int groupSize = 1;

        while (num >= groupSize) {
            num -= groupSize;
            groupSize <<= 1;
            length++;
        }

        string res;
        res.reserve(length);
        for (int bit = length - 1; bit >= 0; bit--) {
            res.push_back(((num >> bit) & 1) ? '1' : '0');
        }

        return res;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number} num
     * @return {string}
     */
    encode(num) {
        let length = 0;
        let groupSize = 1;

        while (num >= groupSize) {
            num -= groupSize;
            groupSize <<= 1;
            length++;
        }

        const res = [];
        for (let bit = length - 1; bit >= 0; bit--) {
            res.push(((num >> bit) & 1) === 1 ? '1' : '0');
        }

        return res.join('');
    }
}
```

```csharp
public class Solution {
    public string Encode(int num) {
        int length = 0;
        int groupSize = 1;

        while (num >= groupSize) {
            num -= groupSize;
            groupSize <<= 1;
            length++;
        }

        var sb = new StringBuilder(length);
        for (int bit = length - 1; bit >= 0; bit--) {
            sb.Append(((num >> bit) & 1) == 1 ? '1' : '0');
        }

        return sb.ToString();
    }
}
```

```go
func encode(num int) string {
    length := 0
    groupSize := 1

    for num >= groupSize {
        num -= groupSize
        groupSize <<= 1
        length++
    }

    var sb strings.Builder
    sb.Grow(length)
    for bit := length - 1; bit >= 0; bit-- {
        if ((num >> bit) & 1) == 1 {
            sb.WriteByte('1')
        } else {
            sb.WriteByte('0')
        }
    }

    return sb.String()
}
```

```kotlin
class Solution {
    fun encode(num: Int): String {
        var remaining = num
        var length = 0
        var groupSize = 1

        while (remaining >= groupSize) {
            remaining -= groupSize
            groupSize = groupSize shl 1
            length++
        }

        val sb = StringBuilder(length)
        for (bit in length - 1 downTo 0) {
            sb.append(if (((remaining shr bit) and 1) == 1) '1' else '0')
        }

        return sb.toString()
    }
}
```

```swift
class Solution {
    func encode(_ num: Int) -> String {
        var remaining = num
        var length = 0
        var groupSize = 1

        while remaining >= groupSize {
            remaining -= groupSize
            groupSize <<= 1
            length += 1
        }

        var res = ""
        res.reserveCapacity(length)
        for bit in stride(from: length - 1, through: 0, by: -1) {
            res.append(((remaining >> bit) & 1) == 1 ? "1" : "0")
        }

        return res
    }
}
```

```rust
impl Solution {
    pub fn encode(mut num: i32) -> String {
        let mut length = 0;
        let mut group_size = 1;

        while num >= group_size {
            num -= group_size;
            group_size <<= 1;
            length += 1;
        }

        let mut res = String::with_capacity(length as usize);
        for bit in (0..length).rev() {
            res.push(if ((num >> bit) & 1) == 1 { '1' } else { '0' });
        }

        res
    }
}
```

```typescript
class Solution {
    /**
     * @param {number} num
     * @return {string}
     */
    encode(num: number): string {
        let length = 0;
        let groupSize = 1;

        while (num >= groupSize) {
            num -= groupSize;
            groupSize <<= 1;
            length++;
        }

        const res: string[] = [];
        for (let bit = length - 1; bit >= 0; bit--) {
            res.push(((num >> bit) & 1) === 1 ? '1' : '0');
        }

        return res.join('');
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(\log(\text{num} + 1))$
- Space complexity: $O(\log(\text{num} + 1))$

> The output string has length $\lfloor \log_2(\text{num} + 1) \rfloor$. Auxiliary space beyond the output string is $O(1)$.

---

## 2. Recursion

### Intuition

The encoding table forms a 0-indexed complete binary tree (just like a binary heap): `0` is the root with encoding `""`, every odd index `2k + 1` is a left child that appends `'0'` to `encode(k)`, and every even index `2k + 2` is a right child that appends `'1'` to `encode(k)`.

For any positive `num`, its parent index is `(num - 1) // 2`, and its last character is `'0'` if `num` is odd or `'1'` if `num` is even. Recursively encoding the parent and appending this character produces the exact result.

### Algorithm

1. Base case: if `num == 0`, return `""`.
2. Recursively compute `prefix = encode((num - 1) / 2)`.
3. Return `prefix + ("0" if num % 2 == 1 else "1")`.

::tabs-start

```python
class Solution:
    def encode(self, num: int) -> str:
        if num == 0:
            return ""
        return self.encode((num - 1) // 2) + ("0" if num % 2 == 1 else "1")
```

```java
public class Solution {
    public String encode(int num) {
        if (num == 0) {
            return "";
        }
        return encode((num - 1) / 2) + (num % 2 == 1 ? "0" : "1");
    }
}
```

```cpp
class Solution {
public:
    string encode(int num) {
        if (num == 0) {
            return "";
        }
        return encode((num - 1) / 2) + (num % 2 == 1 ? "0" : "1");
    }
};
```

```javascript
class Solution {
    /**
     * @param {number} num
     * @return {string}
     */
    encode(num) {
        if (num === 0) {
            return '';
        }
        return this.encode((num - 1) >> 1) + (num % 2 === 1 ? '0' : '1');
    }
}
```

```csharp
public class Solution {
    public string Encode(int num) {
        if (num == 0) {
            return "";
        }
        return Encode((num - 1) / 2) + (num % 2 == 1 ? "0" : "1");
    }
}
```

```go
func encode(num int) string {
    if num == 0 {
        return ""
    }
    if num%2 == 1 {
        return encode((num-1)/2) + "0"
    }
    return encode((num-1)/2) + "1"
}
```

```kotlin
class Solution {
    fun encode(num: Int): String {
        if (num == 0) {
            return ""
        }
        return encode((num - 1) / 2) + if (num % 2 == 1) "0" else "1"
    }
}
```

```swift
class Solution {
    func encode(_ num: Int) -> String {
        if num == 0 {
            return ""
        }
        return encode((num - 1) / 2) + (num % 2 == 1 ? "0" : "1")
    }
}
```

```rust
impl Solution {
    pub fn encode(num: i32) -> String {
        if num == 0 {
            return String::new();
        }
        let mut res = Self::encode((num - 1) / 2);
        res.push(if num % 2 == 1 { '0' } else { '1' });
        res
    }
}
```

```typescript
class Solution {
    /**
     * @param {number} num
     * @return {string}
     */
    encode(num: number): string {
        if (num === 0) {
            return '';
        }
        return this.encode((num - 1) >> 1) + (num % 2 === 1 ? '0' : '1');
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(\log^2(\text{num} + 1))$
- Space complexity: $O(\log(\text{num} + 1))$

> The recursion depth is $L = \lfloor \log_2(\text{num} + 1) \rfloor \le 30$. Concatenating immutable strings at each frame costs $O(L^2)$ total time (or $O(L)$ in languages that mutate the buffer in place).

---

## 3. Bit Manipulation (`num + 1` Binary Representation)

### Intuition

Adding `1` to `num` aligns every length-$L$ group $[2^L - 1, 2^{L+1} - 2]$ directly onto the power-of-two range $[2^L, 2^{L+1} - 1]$. For example:
- `0 + 1 = 1` (`"1"`) -> drop leading `'1'` -> `""`
- `7 + 1 = 8` (`"1000"`) -> drop leading `'1'` -> `"000"`
- `8 + 1 = 9` (`"1001"`) -> drop leading `'1'` -> `"001"`
- `14 + 1 = 15` (`"1111"`) -> drop leading `'1'` -> `"111"`

Every integer in $[2^L, 2^{L+1} - 1]$ starts with a single leading `'1'` followed by the exact $L$ bits of `encode(num)`. Therefore, we only need to convert `num + 1` to binary and strip its first character.

### Algorithm

1. Compute `val = num + 1`.
2. Convert `val` to its binary string representation.
3. Return the substring starting at index `1` (removing the leading `'1'`).

::tabs-start

```python
class Solution:
    def encode(self, num: int) -> str:
        return bin(num + 1)[3:]
```

```java
public class Solution {
    public String encode(int num) {
        return Integer.toBinaryString(num + 1).substring(1);
    }
}
```

```cpp
class Solution {
public:
    string encode(int num) {
        string res;
        for (int val = num + 1; val > 1; val >>= 1) {
            res.push_back((val & 1) ? '1' : '0');
        }
        reverse(res.begin(), res.end());
        return res;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number} num
     * @return {string}
     */
    encode(num) {
        return (num + 1).toString(2).slice(1);
    }
}
```

```csharp
public class Solution {
    public string Encode(int num) {
        return Convert.ToString(num + 1, 2).Substring(1);
    }
}
```

```go
func encode(num int) string {
    return strconv.FormatInt(int64(num+1), 2)[1:]
}
```

```kotlin
class Solution {
    fun encode(num: Int): String {
        return Integer.toBinaryString(num + 1).substring(1)
    }
}
```

```swift
class Solution {
    func encode(_ num: Int) -> String {
        return String(String(num + 1, radix: 2).dropFirst())
    }
}
```

```rust
impl Solution {
    pub fn encode(num: i32) -> String {
        format!("{:b}", num + 1)[1..].to_string()
    }
}
```

```typescript
class Solution {
    /**
     * @param {number} num
     * @return {string}
     */
    encode(num: number): string {
        return (num + 1).toString(2).slice(1);
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(\log(\text{num} + 1))$
- Space complexity: $O(\log(\text{num} + 1))$

> Converting `num + 1` to binary processes $\lfloor \log_2(\text{num} + 1) \rfloor + 1$ bits, and the returned string takes $O(\log(\text{num} + 1))$ space.

---

## Common Pitfalls

### Dropping Leading Zeros

Converting the within-group offset directly to a binary string omits leading zeros, producing `"1"` instead of `"001"` for `num = 8`. Either pad the offset to the full group width `length` or use the `num + 1` binary trick, where the leading `'1'` naturally preserves all zeros that follow it.

### Mishandling `num = 0`

For `num = 0`, the required encoding is the empty string `""`, not `"0"`. Slicing off the first character of `bin(0 + 1)` (`"1"`) produces `""` automatically, while custom bit-extraction loops should stop when `val == 1` (or `length == 0`) rather than emitting `'0'`.

### Off-by-One Slice Index in Python's `bin()`

Python's `bin(x)` prefixes the binary string with `"0b"`, so `bin(9)` is `"0b1001"`. Slicing `[2:]` removes only `"0b"` and keeps the leading `'1'`; you must slice `[3:]` to drop both `"0b"` and the leading `'1'`.
