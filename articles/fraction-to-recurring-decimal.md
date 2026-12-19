## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Long Division** - Producing decimal digits one at a time by multiplying the remainder by 10 and dividing again
- **Hash Maps** - Remembering the position where each remainder first appeared
- **String Building** - Inserting characters into a result string at a recorded index

---

## 1. Long Division with a Hash Map

### Intuition

Writing a fraction as a decimal is just long division. The integer part is `numerator / denominator`. After that, each decimal digit comes from taking the remainder, multiplying it by `10`, and dividing by `denominator` again; the new remainder carries into the next digit.

The remainder is always smaller than `denominator`, so there are only finitely many possible values. Either the remainder becomes `0` and the digits end, or a remainder repeats. Once a remainder repeats, every digit after it repeats too, because the next digit depends only on the current remainder. So we store the position in the output where each remainder first appeared. When we see one again, the block that starts at that stored position is the repeating part, and we wrap it in parentheses. This also gives the shortest block that starts as early as possible.

Handle the sign first, then work with absolute values in a 64-bit type so that `-2^31` does not overflow.

### Algorithm

1. If `numerator` is `0`, return `"0"`.
2. Start the result with `-` if exactly one of `numerator` and `denominator` is negative.
3. Take absolute values as 64-bit integers, append `num / den` to the result, and set `rem = num % den`.
4. If `rem` is `0`, return the result. Otherwise append `.`.
5. While `rem` is not `0`:
    - If `rem` is already in the map, insert `(` at the stored index, append `)`, and stop.
    - Otherwise store `rem` with the current length of the result.
    - Multiply `rem` by `10`, append `rem / den`, and set `rem = rem % den`.
6. Return the result.

::tabs-start

```python
class Solution:
    def fractionToDecimal(self, numerator: int, denominator: int) -> str:
        if numerator == 0:
            return "0"

        res = []
        if (numerator < 0) != (denominator < 0):
            res.append("-")

        num, den = abs(numerator), abs(denominator)
        res.append(str(num // den))
        rem = num % den
        if rem == 0:
            return "".join(res)

        res.append(".")
        seen = {}
        while rem:
            if rem in seen:
                res.insert(seen[rem], "(")
                res.append(")")
                break
            seen[rem] = len(res)
            rem *= 10
            res.append(str(rem // den))
            rem %= den

        return "".join(res)
```

```java
public class Solution {
    public String fractionToDecimal(int numerator, int denominator) {
        if (numerator == 0) {
            return "0";
        }

        StringBuilder res = new StringBuilder();
        if ((numerator < 0) != (denominator < 0)) {
            res.append('-');
        }

        long num = Math.abs((long) numerator);
        long den = Math.abs((long) denominator);
        res.append(num / den);
        long rem = num % den;
        if (rem == 0) {
            return res.toString();
        }

        res.append('.');
        Map<Long, Integer> seen = new HashMap<>();
        while (rem != 0) {
            if (seen.containsKey(rem)) {
                int idx = seen.get(rem);
                res.insert(idx, '(');
                res.append(')');
                break;
            }
            seen.put(rem, res.length());
            rem *= 10;
            res.append(rem / den);
            rem %= den;
        }

        return res.toString();
    }
}
```

```cpp
class Solution {
public:
    string fractionToDecimal(int numerator, int denominator) {
        if (numerator == 0) {
            return "0";
        }

        string res;
        if ((numerator < 0) != (denominator < 0)) {
            res += '-';
        }

        long long num = llabs((long long)numerator);
        long long den = llabs((long long)denominator);
        res += to_string(num / den);
        long long rem = num % den;
        if (rem == 0) {
            return res;
        }

        res += '.';
        unordered_map<long long, int> seen;
        while (rem != 0) {
            if (seen.count(rem)) {
                res.insert(seen[rem], "(");
                res += ')';
                break;
            }
            seen[rem] = res.size();
            rem *= 10;
            res += to_string(rem / den);
            rem %= den;
        }

        return res;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number} numerator
     * @param {number} denominator
     * @return {string}
     */
    fractionToDecimal(numerator, denominator) {
        if (numerator === 0) {
            return "0";
        }

        const res = [];
        if ((numerator < 0) !== (denominator < 0)) {
            res.push("-");
        }

        const num = Math.abs(numerator);
        const den = Math.abs(denominator);
        res.push(String(Math.floor(num / den)));
        let rem = num % den;
        if (rem === 0) {
            return res.join("");
        }

        res.push(".");
        const seen = new Map();
        while (rem !== 0) {
            if (seen.has(rem)) {
                res.splice(seen.get(rem), 0, "(");
                res.push(")");
                break;
            }
            seen.set(rem, res.length);
            rem *= 10;
            res.push(String(Math.floor(rem / den)));
            rem %= den;
        }

        return res.join("");
    }
}
```

```csharp
public class Solution {
    public string FractionToDecimal(int numerator, int denominator) {
        if (numerator == 0) {
            return "0";
        }

        var res = new StringBuilder();
        if ((numerator < 0) != (denominator < 0)) {
            res.Append('-');
        }

        long num = Math.Abs((long)numerator);
        long den = Math.Abs((long)denominator);
        res.Append(num / den);
        long rem = num % den;
        if (rem == 0) {
            return res.ToString();
        }

        res.Append('.');
        var seen = new Dictionary<long, int>();
        while (rem != 0) {
            if (seen.ContainsKey(rem)) {
                res.Insert(seen[rem], '(');
                res.Append(')');
                break;
            }
            seen[rem] = res.Length;
            rem *= 10;
            res.Append(rem / den);
            rem %= den;
        }

        return res.ToString();
    }
}
```

```go
func fractionToDecimal(numerator int, denominator int) string {
    if numerator == 0 {
        return "0"
    }

    res := []string{}
    if (numerator < 0) != (denominator < 0) {
        res = append(res, "-")
    }

    num, den := numerator, denominator
    if num < 0 {
        num = -num
    }
    if den < 0 {
        den = -den
    }
    res = append(res, strconv.Itoa(num/den))
    rem := num % den
    if rem == 0 {
        return strings.Join(res, "")
    }

    res = append(res, ".")
    seen := map[int]int{}
    for rem != 0 {
        if idx, ok := seen[rem]; ok {
            res = append(res[:idx], append([]string{"("}, res[idx:]...)...)
            res = append(res, ")")
            break
        }
        seen[rem] = len(res)
        rem *= 10
        res = append(res, strconv.Itoa(rem/den))
        rem %= den
    }

    return strings.Join(res, "")
}
```

```kotlin
class Solution {
    fun fractionToDecimal(numerator: Int, denominator: Int): String {
        if (numerator == 0) {
            return "0"
        }

        val res = StringBuilder()
        if ((numerator < 0) != (denominator < 0)) {
            res.append('-')
        }

        val num = Math.abs(numerator.toLong())
        val den = Math.abs(denominator.toLong())
        res.append(num / den)
        var rem = num % den
        if (rem == 0L) {
            return res.toString()
        }

        res.append('.')
        val seen = HashMap<Long, Int>()
        while (rem != 0L) {
            if (seen.containsKey(rem)) {
                res.insert(seen[rem]!!, '(')
                res.append(')')
                break
            }
            seen[rem] = res.length
            rem *= 10
            res.append(rem / den)
            rem %= den
        }

        return res.toString()
    }
}
```

```swift
class Solution {
    func fractionToDecimal(_ numerator: Int, _ denominator: Int) -> String {
        if numerator == 0 {
            return "0"
        }

        var res = [String]()
        if (numerator < 0) != (denominator < 0) {
            res.append("-")
        }

        let num = abs(numerator)
        let den = abs(denominator)
        res.append(String(num / den))
        var rem = num % den
        if rem == 0 {
            return res.joined()
        }

        res.append(".")
        var seen = [Int: Int]()
        while rem != 0 {
            if let idx = seen[rem] {
                res.insert("(", at: idx)
                res.append(")")
                break
            }
            seen[rem] = res.count
            rem *= 10
            res.append(String(rem / den))
            rem %= den
        }

        return res.joined()
    }
}
```

```rust
impl Solution {
    pub fn fraction_to_decimal(numerator: i32, denominator: i32) -> String {
        if numerator == 0 {
            return "0".to_string();
        }

        let mut res = String::new();
        if (numerator < 0) != (denominator < 0) {
            res.push('-');
        }

        let num = (numerator as i64).abs();
        let den = (denominator as i64).abs();
        res.push_str(&(num / den).to_string());
        let mut rem = num % den;
        if rem == 0 {
            return res;
        }

        res.push('.');
        let mut seen: std::collections::HashMap<i64, usize> = std::collections::HashMap::new();
        while rem != 0 {
            if let Some(&idx) = seen.get(&rem) {
                res.insert(idx, '(');
                res.push(')');
                break;
            }
            seen.insert(rem, res.len());
            rem *= 10;
            res.push_str(&(rem / den).to_string());
            rem %= den;
        }

        res
    }
}
```

```typescript
class Solution {
    /**
     * @param {number} numerator
     * @param {number} denominator
     * @return {string}
     */
    fractionToDecimal(numerator: number, denominator: number): string {
        if (numerator === 0) {
            return "0";
        }

        const res: string[] = [];
        if ((numerator < 0) !== (denominator < 0)) {
            res.push("-");
        }

        const num = Math.abs(numerator);
        const den = Math.abs(denominator);
        res.push(String(Math.floor(num / den)));
        let rem = num % den;
        if (rem === 0) {
            return res.join("");
        }

        res.push(".");
        const seen = new Map<number, number>();
        while (rem !== 0) {
            if (seen.has(rem)) {
                res.splice(seen.get(rem)!, 0, "(");
                res.push(")");
                break;
            }
            seen.set(rem, res.length);
            rem *= 10;
            res.push(String(Math.floor(rem / den)));
            rem %= den;
        }

        return res.join("");
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(d)$
- Space complexity: $O(d)$

> Where $d$ is the `denominator`. The remainder is always less than $d$, so the loop runs at most $d$ times and the map holds at most $d$ remainders.

---

## Common Pitfalls

### Overflowing on the Smallest Integer

`-2^31` has no positive counterpart in a 32-bit integer, so taking `abs` of it overflows. Convert both numbers to a 64-bit type before taking absolute values, and keep the remainder in 64 bits too, since multiplying it by `10` can exceed the 32-bit range.

### Getting the Sign Wrong

The result is negative only when exactly one input is negative. Check this before taking absolute values, and return `"0"` when the numerator is `0`, so you never produce `"-0"` for a zero numerator with a negative denominator.

### Detecting Repeats by Digit Instead of Remainder

Repeated digits do not mean the decimal is repeating: in `1 / 44 = 0.022727...` the digit `2` appears twice in a row, but the repeating block is `27`, giving `"0.02(27)"`. The next digit depends on the remainder, so the map must be keyed by remainder, and the stored value is the index where the parenthesis opens.
