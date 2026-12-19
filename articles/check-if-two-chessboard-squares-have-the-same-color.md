## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Parity** - Whether a number is even or odd, and how parity changes when you add `1`
- **Character Arithmetic** - Converting a letter or digit character into a column or row number
- **Chessboard Coloring** - Colors alternate, so moving one square sideways or up and down flips the color

---

## 1. Compute Each Square's Color

### Intuition

Colors alternate between neighboring squares, and `"a1"` is black. So the color of a square depends only on whether the number of steps from `"a1"` is even or odd. A square in column `c` and row `r` (both counted from `0`, so `"a1"` is `(0, 0)`) is `c` steps right and `r` steps up from `"a1"`. Each step flips the color, so the square is black when `c + r` is even and white when it is odd.

We compute this black-or-white flag for both squares and compare them.

### Algorithm

1. For a square `s`, compute `col = s[0] - 'a'` and `row = s[1] - '1'`.
2. The square is black when `(col + row) % 2 == 0`.
3. Compute this flag for `coordinate1` and `coordinate2`.
4. Return `true` if the two flags are equal.

::tabs-start

```python
class Solution:
    def checkTwoChessboards(self, coordinate1: str, coordinate2: str) -> bool:
        def is_black(square):
            col = ord(square[0]) - ord('a')
            row = int(square[1]) - 1
            return (col + row) % 2 == 0

        return is_black(coordinate1) == is_black(coordinate2)
```

```java
public class Solution {
    public boolean checkTwoChessboards(String coordinate1, String coordinate2) {
        return isBlack(coordinate1) == isBlack(coordinate2);
    }

    private boolean isBlack(String square) {
        int col = square.charAt(0) - 'a';
        int row = square.charAt(1) - '1';
        return (col + row) % 2 == 0;
    }
}
```

```cpp
class Solution {
public:
    bool checkTwoChessboards(string coordinate1, string coordinate2) {
        return isBlack(coordinate1) == isBlack(coordinate2);
    }

private:
    bool isBlack(const string& square) {
        int col = square[0] - 'a';
        int row = square[1] - '1';
        return (col + row) % 2 == 0;
    }
};
```

```javascript
class Solution {
    /**
     * @param {string} coordinate1
     * @param {string} coordinate2
     * @return {boolean}
     */
    checkTwoChessboards(coordinate1, coordinate2) {
        const isBlack = (square) => {
            const col = square.charCodeAt(0) - 'a'.charCodeAt(0);
            const row = square.charCodeAt(1) - '1'.charCodeAt(0);
            return (col + row) % 2 === 0;
        };

        return isBlack(coordinate1) === isBlack(coordinate2);
    }
}
```

```csharp
public class Solution {
    public bool CheckTwoChessboards(string coordinate1, string coordinate2) {
        return IsBlack(coordinate1) == IsBlack(coordinate2);
    }

    private bool IsBlack(string square) {
        int col = square[0] - 'a';
        int row = square[1] - '1';
        return (col + row) % 2 == 0;
    }
}
```

```go
func checkTwoChessboards(coordinate1 string, coordinate2 string) bool {
    isBlack := func(square string) bool {
        col := int(square[0] - 'a')
        row := int(square[1] - '1')
        return (col+row)%2 == 0
    }

    return isBlack(coordinate1) == isBlack(coordinate2)
}
```

```kotlin
class Solution {
    fun checkTwoChessboards(coordinate1: String, coordinate2: String): Boolean {
        fun isBlack(square: String): Boolean {
            val col = square[0] - 'a'
            val row = square[1] - '1'
            return (col + row) % 2 == 0
        }

        return isBlack(coordinate1) == isBlack(coordinate2)
    }
}
```

```swift
class Solution {
    func checkTwoChessboards(_ coordinate1: String, _ coordinate2: String) -> Bool {
        func isBlack(_ square: String) -> Bool {
            let chars = Array(square.utf8)
            let col = Int(chars[0]) - Int(UInt8(ascii: "a"))
            let row = Int(chars[1]) - Int(UInt8(ascii: "1"))
            return (col + row) % 2 == 0
        }

        return isBlack(coordinate1) == isBlack(coordinate2)
    }
}
```

```rust
impl Solution {
    pub fn check_two_chessboards(coordinate1: String, coordinate2: String) -> bool {
        fn is_black(square: &str) -> bool {
            let bytes = square.as_bytes();
            let col = (bytes[0] - b'a') as i32;
            let row = (bytes[1] - b'1') as i32;
            (col + row) % 2 == 0
        }

        is_black(&coordinate1) == is_black(&coordinate2)
    }
}
```

```typescript
class Solution {
    /**
     * @param {string} coordinate1
     * @param {string} coordinate2
     * @return {boolean}
     */
    checkTwoChessboards(coordinate1: string, coordinate2: string): boolean {
        const isBlack = (square: string): boolean => {
            const col = square.charCodeAt(0) - 'a'.charCodeAt(0);
            const row = square.charCodeAt(1) - '1'.charCodeAt(0);
            return (col + row) % 2 === 0;
        };

        return isBlack(coordinate1) === isBlack(coordinate2);
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(1)$
- Space complexity: $O(1)$

---

## 2. Parity of the Distance Between Squares

### Intuition

We do not need to know which color each square is, only whether they match. Walk from one square to the other by moving sideways and up or down. Each single step to a neighbor flips the color, so the two squares have the same color exactly when the number of steps is even. The fewest steps is `|col1 - col2| + |row1 - row2|`, and every other path has the same parity.

For `"a1"` and `"h3"`, the columns differ by `7` and the rows differ by `2`, so `9` steps, which is odd. The colors differ and the answer is `false`.

### Algorithm

1. Compute `dCol = |coordinate1[0] - coordinate2[0]|` and `dRow = |coordinate1[1] - coordinate2[1]|` from the character values.
2. Return `true` if `(dCol + dRow)` is even.

::tabs-start

```python
class Solution:
    def checkTwoChessboards(self, coordinate1: str, coordinate2: str) -> bool:
        d_col = abs(ord(coordinate1[0]) - ord(coordinate2[0]))
        d_row = abs(int(coordinate1[1]) - int(coordinate2[1]))
        return (d_col + d_row) % 2 == 0
```

```java
public class Solution {
    public boolean checkTwoChessboards(String coordinate1, String coordinate2) {
        int dCol = Math.abs(coordinate1.charAt(0) - coordinate2.charAt(0));
        int dRow = Math.abs(coordinate1.charAt(1) - coordinate2.charAt(1));
        return (dCol + dRow) % 2 == 0;
    }
}
```

```cpp
class Solution {
public:
    bool checkTwoChessboards(string coordinate1, string coordinate2) {
        int dCol = abs(coordinate1[0] - coordinate2[0]);
        int dRow = abs(coordinate1[1] - coordinate2[1]);
        return (dCol + dRow) % 2 == 0;
    }
};
```

```javascript
class Solution {
    /**
     * @param {string} coordinate1
     * @param {string} coordinate2
     * @return {boolean}
     */
    checkTwoChessboards(coordinate1, coordinate2) {
        const dCol = Math.abs(coordinate1.charCodeAt(0) - coordinate2.charCodeAt(0));
        const dRow = Math.abs(coordinate1.charCodeAt(1) - coordinate2.charCodeAt(1));
        return (dCol + dRow) % 2 === 0;
    }
}
```

```csharp
public class Solution {
    public bool CheckTwoChessboards(string coordinate1, string coordinate2) {
        int dCol = Math.Abs(coordinate1[0] - coordinate2[0]);
        int dRow = Math.Abs(coordinate1[1] - coordinate2[1]);
        return (dCol + dRow) % 2 == 0;
    }
}
```

```go
func checkTwoChessboards(coordinate1 string, coordinate2 string) bool {
    dCol := int(coordinate1[0]) - int(coordinate2[0])
    dRow := int(coordinate1[1]) - int(coordinate2[1])
    if dCol < 0 {
        dCol = -dCol
    }
    if dRow < 0 {
        dRow = -dRow
    }
    return (dCol+dRow)%2 == 0
}
```

```kotlin
class Solution {
    fun checkTwoChessboards(coordinate1: String, coordinate2: String): Boolean {
        val dCol = Math.abs(coordinate1[0] - coordinate2[0])
        val dRow = Math.abs(coordinate1[1] - coordinate2[1])
        return (dCol + dRow) % 2 == 0
    }
}
```

```swift
class Solution {
    func checkTwoChessboards(_ coordinate1: String, _ coordinate2: String) -> Bool {
        let a = Array(coordinate1.utf8)
        let b = Array(coordinate2.utf8)
        let dCol = abs(Int(a[0]) - Int(b[0]))
        let dRow = abs(Int(a[1]) - Int(b[1]))
        return (dCol + dRow) % 2 == 0
    }
}
```

```rust
impl Solution {
    pub fn check_two_chessboards(coordinate1: String, coordinate2: String) -> bool {
        let a = coordinate1.as_bytes();
        let b = coordinate2.as_bytes();
        let d_col = (a[0] as i32 - b[0] as i32).abs();
        let d_row = (a[1] as i32 - b[1] as i32).abs();
        (d_col + d_row) % 2 == 0
    }
}
```

```typescript
class Solution {
    /**
     * @param {string} coordinate1
     * @param {string} coordinate2
     * @return {boolean}
     */
    checkTwoChessboards(coordinate1: string, coordinate2: string): boolean {
        const dCol = Math.abs(coordinate1.charCodeAt(0) - coordinate2.charCodeAt(0));
        const dRow = Math.abs(coordinate1.charCodeAt(1) - coordinate2.charCodeAt(1));
        return (dCol + dRow) % 2 === 0;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(1)$
- Space complexity: $O(1)$

---

## Common Pitfalls

### Mixing Up Which Color Is Which

The problem only asks whether the two squares match, so it does not matter whether `(col + row)` even means black or white, as long as both squares use the same rule. Flipping the rule for just one square gives the wrong answer for every input.

### Forgetting to Convert Characters to Numbers

`'a'` and `'1'` are characters, not the numbers `0` and `0`. Subtract `'a'` and `'1'` to get the column and row, or use the character codes directly, as in the second approach.

### Comparing Rows or Columns Instead of Parity

Two squares can be far apart in both column and row and still share a color. Checking only that the columns match, or that the rows match, misses cases like `"a1"` and `"c3"`. The color depends on the sum of the column and row, not on either one alone.
