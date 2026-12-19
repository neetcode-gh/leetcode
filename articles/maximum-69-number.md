## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Place Value** - Reading a digit with division and modulo, and knowing that changing a digit at position $10^p$ changes the number by a multiple of $10^p$
- **Greedy Algorithms** - Seeing that the most significant digit that can improve decides the best result
- **String Manipulation** - Converting a number to its digits and back

---

## 1. Try Changing Every Digit

### Intuition

There are only a few choices: leave the number alone, or change exactly one digit. Since `num <= 10^4` and uses only the digits `6` and `9`, it has at most four digits, so we can simply try each change and keep the largest result.

We do not need to build strings to do this. A digit at place value `place` (`1`, `10`, `100`, ...) differs between `6` and `9` by `3 * place`. Turning a `6` into a `9` adds `3 * place` to the number, and turning a `9` into a `6` subtracts `3 * place`. We start with the original number as the best result, since changing nothing is allowed.

### Algorithm

1. Set `res = num` and `place = 1`.
2. While `place <= num`:
    - Read the digit `d = (num / place) % 10`.
    - If `d == 6`, the candidate is `num + 3 * place`. Otherwise it is `num - 3 * place`.
    - Update `res = max(res, candidate)`.
    - Multiply `place` by `10`.
3. Return `res`.

::tabs-start

```python
class Solution:
    def maximum69Number(self, num: int) -> int:
        res = num
        place = 1

        while place <= num:
            digit = (num // place) % 10
            if digit == 6:
                candidate = num + 3 * place
            else:
                candidate = num - 3 * place
            res = max(res, candidate)
            place *= 10

        return res
```

```java
public class Solution {
    public int maximum69Number(int num) {
        int res = num;
        int place = 1;

        while (place <= num) {
            int digit = (num / place) % 10;
            int candidate = digit == 6 ? num + 3 * place : num - 3 * place;
            res = Math.max(res, candidate);
            place *= 10;
        }

        return res;
    }
}
```

```cpp
class Solution {
public:
    int maximum69Number(int num) {
        int res = num;
        int place = 1;

        while (place <= num) {
            int digit = (num / place) % 10;
            int candidate = digit == 6 ? num + 3 * place : num - 3 * place;
            res = max(res, candidate);
            place *= 10;
        }

        return res;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number} num
     * @return {number}
     */
    maximum69Number(num) {
        let res = num;
        let place = 1;

        while (place <= num) {
            const digit = Math.floor(num / place) % 10;
            const candidate = digit === 6 ? num + 3 * place : num - 3 * place;
            res = Math.max(res, candidate);
            place *= 10;
        }

        return res;
    }
}
```

```csharp
public class Solution {
    public int Maximum69Number(int num) {
        int res = num;
        int place = 1;

        while (place <= num) {
            int digit = (num / place) % 10;
            int candidate = digit == 6 ? num + 3 * place : num - 3 * place;
            res = Math.Max(res, candidate);
            place *= 10;
        }

        return res;
    }
}
```

```go
func maximum69Number(num int) int {
    res := num
    place := 1

    for place <= num {
        digit := (num / place) % 10
        candidate := num - 3*place
        if digit == 6 {
            candidate = num + 3*place
        }
        if candidate > res {
            res = candidate
        }
        place *= 10
    }

    return res
}
```

```kotlin
class Solution {
    fun maximum69Number(num: Int): Int {
        var res = num
        var place = 1

        while (place <= num) {
            val digit = (num / place) % 10
            val candidate = if (digit == 6) num + 3 * place else num - 3 * place
            res = maxOf(res, candidate)
            place *= 10
        }

        return res
    }
}
```

```swift
class Solution {
    func maximum69Number(_ num: Int) -> Int {
        var res = num
        var place = 1

        while place <= num {
            let digit = (num / place) % 10
            let candidate = digit == 6 ? num + 3 * place : num - 3 * place
            res = max(res, candidate)
            place *= 10
        }

        return res
    }
}
```

```rust
impl Solution {
    pub fn maximum69_number(num: i32) -> i32 {
        let mut res = num;
        let mut place = 1;

        while place <= num {
            let digit = (num / place) % 10;
            let candidate = if digit == 6 {
                num + 3 * place
            } else {
                num - 3 * place
            };
            res = res.max(candidate);
            place *= 10;
        }

        res
    }
}
```

```typescript
class Solution {
    /**
     * @param {number} num
     * @return {number}
     */
    maximum69Number(num: number): number {
        let res = num;
        let place = 1;

        while (place <= num) {
            const digit = Math.floor(num / place) % 10;
            const candidate = digit === 6 ? num + 3 * place : num - 3 * place;
            res = Math.max(res, candidate);
            place *= 10;
        }

        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(d)$
- Space complexity: $O(1)$

> Where $d$ is the number of digits in `num`.

---

## 2. Greedy (Change the First 6)

### Intuition

Changing a `9` to a `6` can never help, so the only useful change is turning a `6` into a `9`. A `6` further left is worth more, because a higher place value moves the number up by a larger amount. For example, changing the leading `6` of `6996` adds `3000`, while changing a later one would add at most `300`.

So the best move is to change the leftmost `6`. If there is no `6`, the number is all `9`s and we leave it as is. Converting the number to its digits makes the leftmost `6` easy to find.

### Algorithm

1. Convert `num` to a list of digit characters.
2. Scan from the left and change the first `'6'` to `'9'`, then stop.
3. Join the digits and convert them back to an integer.

::tabs-start

```python
class Solution:
    def maximum69Number(self, num: int) -> int:
        digits = list(str(num))

        for i in range(len(digits)):
            if digits[i] == '6':
                digits[i] = '9'
                break

        return int(''.join(digits))
```

```java
public class Solution {
    public int maximum69Number(int num) {
        char[] digits = String.valueOf(num).toCharArray();

        for (int i = 0; i < digits.length; i++) {
            if (digits[i] == '6') {
                digits[i] = '9';
                break;
            }
        }

        return Integer.parseInt(new String(digits));
    }
}
```

```cpp
class Solution {
public:
    int maximum69Number(int num) {
        string digits = to_string(num);

        for (char& c : digits) {
            if (c == '6') {
                c = '9';
                break;
            }
        }

        return stoi(digits);
    }
};
```

```javascript
class Solution {
    /**
     * @param {number} num
     * @return {number}
     */
    maximum69Number(num) {
        const digits = String(num).split('');

        for (let i = 0; i < digits.length; i++) {
            if (digits[i] === '6') {
                digits[i] = '9';
                break;
            }
        }

        return Number(digits.join(''));
    }
}
```

```csharp
public class Solution {
    public int Maximum69Number(int num) {
        char[] digits = num.ToString().ToCharArray();

        for (int i = 0; i < digits.Length; i++) {
            if (digits[i] == '6') {
                digits[i] = '9';
                break;
            }
        }

        return int.Parse(new string(digits));
    }
}
```

```go
import "strconv"

func maximum69Number(num int) int {
    digits := []byte(strconv.Itoa(num))

    for i := 0; i < len(digits); i++ {
        if digits[i] == '6' {
            digits[i] = '9'
            break
        }
    }

    res, _ := strconv.Atoi(string(digits))
    return res
}
```

```kotlin
class Solution {
    fun maximum69Number(num: Int): Int {
        val digits = num.toString().toCharArray()

        for (i in digits.indices) {
            if (digits[i] == '6') {
                digits[i] = '9'
                break
            }
        }

        return String(digits).toInt()
    }
}
```

```swift
class Solution {
    func maximum69Number(_ num: Int) -> Int {
        var digits = Array(String(num))

        for i in 0..<digits.count {
            if digits[i] == "6" {
                digits[i] = "9"
                break
            }
        }

        return Int(String(digits))!
    }
}
```

```rust
impl Solution {
    pub fn maximum69_number(num: i32) -> i32 {
        let mut digits: Vec<char> = num.to_string().chars().collect();

        for i in 0..digits.len() {
            if digits[i] == '6' {
                digits[i] = '9';
                break;
            }
        }

        digits.iter().collect::<String>().parse().unwrap()
    }
}
```

```typescript
class Solution {
    /**
     * @param {number} num
     * @return {number}
     */
    maximum69Number(num: number): number {
        const digits = String(num).split('');

        for (let i = 0; i < digits.length; i++) {
            if (digits[i] === '6') {
                digits[i] = '9';
                break;
            }
        }

        return Number(digits.join(''));
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(d)$
- Space complexity: $O(d)$

> Where $d$ is the number of digits in `num`.

---

## Common Pitfalls

### Changing Every 6 Instead of One

You may change at most one digit. Replacing all `6`s with `9`s turns `6996` into `9999`, which is not allowed. Only the leftmost `6` should be changed.

### Changing the Last 6 Instead of the First

Each `6` becomes larger by `3` times its place value, so the leftmost `6` gives the biggest gain. Changing `6696` at the rightmost `6` gives `6699`, but changing the leftmost gives `9696`.

### Making the Number Smaller

When the number has no `6`, the best answer is the original number. Flipping a `9` to a `6` because "a change is required" lowers the value, but the problem allows zero changes.
