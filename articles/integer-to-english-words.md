## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Recursion / Divide and Conquer** - Breaking a number into smaller place-value parts and combining their word representations
- **Modular Arithmetic** - Using integer division and modulo to extract digits and 3-digit thousand-groups
- **String Manipulation** - Joining words cleanly with single spaces and no leading or trailing whitespace

---

## 1. Recursion (Divide and Conquer)

### Intuition

English number names follow a recursive structure based on place-value scales (`Billion`, `Million`, `Thousand`, `Hundred`) and fixed lookup tables for numbers below `20` and multiples of `10` (`20` through `90`). After handling the special case `num == 0`, any positive integer can be split at its largest applicable threshold into a quotient and remainder. Converting both halves recursively and placing the scale word between them naturally produces the exact English phrasing without extra spaces.

### Algorithm

1. If `num == 0`, return `"Zero"`.
2. Define lookup arrays for numbers `1` through `19` (`belowTwenty`) and multiples of ten `20` through `90` (`tens`).
3. Define a recursive helper `convert(n)` for positive `n`:
   - If `n < 20`, return `belowTwenty[n]`.
   - If `n < 100`, return `tens[n / 10]`, appending `" " + belowTwenty[n % 10]` if `n % 10 != 0`.
   - If `n < 1000`, return `belowTwenty[n / 100] + " Hundred"`, appending `" " + convert(n % 100)` if `n % 100 != 0`.
   - Otherwise, pick the largest scale (`10^9`, `10^6`, or `10^3`) not exceeding `n`, and return `convert(n / scale) + " " + scaleWord`, appending `" " + convert(n % scale)` if `n % scale != 0`.
4. Return `convert(num)`.

::tabs-start

```python
class Solution:
    def numberToWords(self, num: int) -> str:
        if num == 0:
            return "Zero"

        below_twenty = [
            "", "One", "Two", "Three", "Four", "Five", "Six", "Seven",
            "Eight", "Nine", "Ten", "Eleven", "Twelve", "Thirteen",
            "Fourteen", "Fifteen", "Sixteen", "Seventeen", "Eighteen", "Nineteen",
        ]
        tens = [
            "", "", "Twenty", "Thirty", "Forty",
            "Fifty", "Sixty", "Seventy", "Eighty", "Ninety",
        ]

        def convert(n: int) -> str:
            if n < 20:
                return below_twenty[n]
            if n < 100:
                rem = n % 10
                return tens[n // 10] + (" " + below_twenty[rem] if rem else "")
            if n < 1000:
                rem = n % 100
                return below_twenty[n // 100] + " Hundred" + (" " + convert(rem) if rem else "")
            if n < 1_000_000:
                rem = n % 1000
                return convert(n // 1000) + " Thousand" + (" " + convert(rem) if rem else "")
            if n < 1_000_000_000:
                rem = n % 1_000_000
                return convert(n // 1_000_000) + " Million" + (" " + convert(rem) if rem else "")
            rem = n % 1_000_000_000
            return convert(n // 1_000_000_000) + " Billion" + (" " + convert(rem) if rem else "")

        return convert(num)
```

```java
public class Solution {
    private final String[] belowTwenty = {
        "", "One", "Two", "Three", "Four", "Five", "Six", "Seven",
        "Eight", "Nine", "Ten", "Eleven", "Twelve", "Thirteen",
        "Fourteen", "Fifteen", "Sixteen", "Seventeen", "Eighteen", "Nineteen"
    };
    private final String[] tens = {
        "", "", "Twenty", "Thirty", "Forty",
        "Fifty", "Sixty", "Seventy", "Eighty", "Ninety"
    };

    public String numberToWords(int num) {
        if (num == 0) {
            return "Zero";
        }
        return convert(num);
    }

    private String convert(int n) {
        if (n < 20) {
            return belowTwenty[n];
        }
        if (n < 100) {
            int rem = n % 10;
            return tens[n / 10] + (rem != 0 ? " " + belowTwenty[rem] : "");
        }
        if (n < 1000) {
            int rem = n % 100;
            return belowTwenty[n / 100] + " Hundred" + (rem != 0 ? " " + convert(rem) : "");
        }
        if (n < 1_000_000) {
            int rem = n % 1000;
            return convert(n / 1000) + " Thousand" + (rem != 0 ? " " + convert(rem) : "");
        }
        if (n < 1_000_000_000) {
            int rem = n % 1_000_000;
            return convert(n / 1_000_000) + " Million" + (rem != 0 ? " " + convert(rem) : "");
        }
        int rem = n % 1_000_000_000;
        return convert(n / 1_000_000_000) + " Billion" + (rem != 0 ? " " + convert(rem) : "");
    }
}
```

```cpp
class Solution {
    const vector<string> belowTwenty = {
        "", "One", "Two", "Three", "Four", "Five", "Six", "Seven",
        "Eight", "Nine", "Ten", "Eleven", "Twelve", "Thirteen",
        "Fourteen", "Fifteen", "Sixteen", "Seventeen", "Eighteen", "Nineteen"
    };
    const vector<string> tens = {
        "", "", "Twenty", "Thirty", "Forty",
        "Fifty", "Sixty", "Seventy", "Eighty", "Ninety"
    };

    string convert(int n) {
        if (n < 20) {
            return belowTwenty[n];
        }
        if (n < 100) {
            int rem = n % 10;
            return tens[n / 10] + (rem ? " " + belowTwenty[rem] : "");
        }
        if (n < 1000) {
            int rem = n % 100;
            return belowTwenty[n / 100] + " Hundred" + (rem ? " " + convert(rem) : "");
        }
        if (n < 1000000) {
            int rem = n % 1000;
            return convert(n / 1000) + " Thousand" + (rem ? " " + convert(rem) : "");
        }
        if (n < 1000000000) {
            int rem = n % 1000000;
            return convert(n / 1000000) + " Million" + (rem ? " " + convert(rem) : "");
        }
        int rem = n % 1000000000;
        return convert(n / 1000000000) + " Billion" + (rem ? " " + convert(rem) : "");
    }

public:
    string numberToWords(int num) {
        if (num == 0) {
            return "Zero";
        }
        return convert(num);
    }
};
```

```javascript
class Solution {
    /**
     * @param {number} num
     * @return {string}
     */
    numberToWords(num) {
        if (num === 0) {
            return 'Zero';
        }

        const belowTwenty = [
            '', 'One', 'Two', 'Three', 'Four', 'Five', 'Six', 'Seven',
            'Eight', 'Nine', 'Ten', 'Eleven', 'Twelve', 'Thirteen',
            'Fourteen', 'Fifteen', 'Sixteen', 'Seventeen', 'Eighteen', 'Nineteen',
        ];
        const tens = [
            '', '', 'Twenty', 'Thirty', 'Forty',
            'Fifty', 'Sixty', 'Seventy', 'Eighty', 'Ninety',
        ];

        const convert = (n) => {
            if (n < 20) {
                return belowTwenty[n];
            }
            if (n < 100) {
                const rem = n % 10;
                return tens[Math.floor(n / 10)] + (rem ? ' ' + belowTwenty[rem] : '');
            }
            if (n < 1000) {
                const rem = n % 100;
                return (
                    belowTwenty[Math.floor(n / 100)] +
                    ' Hundred' +
                    (rem ? ' ' + convert(rem) : '')
                );
            }
            if (n < 1000000) {
                const rem = n % 1000;
                return (
                    convert(Math.floor(n / 1000)) +
                    ' Thousand' +
                    (rem ? ' ' + convert(rem) : '')
                );
            }
            if (n < 1000000000) {
                const rem = n % 1000000;
                return (
                    convert(Math.floor(n / 1000000)) +
                    ' Million' +
                    (rem ? ' ' + convert(rem) : '')
                );
            }
            const rem = n % 1000000000;
            return (
                convert(Math.floor(n / 1000000000)) +
                ' Billion' +
                (rem ? ' ' + convert(rem) : '')
            );
        };

        return convert(num);
    }
}
```

```csharp
public class Solution {
    private readonly string[] belowTwenty = {
        "", "One", "Two", "Three", "Four", "Five", "Six", "Seven",
        "Eight", "Nine", "Ten", "Eleven", "Twelve", "Thirteen",
        "Fourteen", "Fifteen", "Sixteen", "Seventeen", "Eighteen", "Nineteen"
    };
    private readonly string[] tens = {
        "", "", "Twenty", "Thirty", "Forty",
        "Fifty", "Sixty", "Seventy", "Eighty", "Ninety"
    };

    public string NumberToWords(int num) {
        if (num == 0) {
            return "Zero";
        }
        return Convert(num);
    }

    private string Convert(int n) {
        if (n < 20) {
            return belowTwenty[n];
        }
        int rem;
        if (n < 100) {
            rem = n % 10;
            return tens[n / 10] + (rem != 0 ? " " + belowTwenty[rem] : "");
        }
        if (n < 1000) {
            rem = n % 100;
            return belowTwenty[n / 100] + " Hundred" + (rem != 0 ? " " + Convert(rem) : "");
        }
        if (n < 1000000) {
            rem = n % 1000;
            return Convert(n / 1000) + " Thousand" + (rem != 0 ? " " + Convert(rem) : "");
        }
        if (n < 1000000000) {
            rem = n % 1000000;
            return Convert(n / 1000000) + " Million" + (rem != 0 ? " " + Convert(rem) : "");
        }
        rem = n % 1000000000;
        return Convert(n / 1000000000) + " Billion" + (rem != 0 ? " " + Convert(rem) : "");
    }
}
```

```go
func numberToWords(num int) string {
    if num == 0 {
        return "Zero"
    }

    belowTwenty := []string{
        "", "One", "Two", "Three", "Four", "Five", "Six", "Seven",
        "Eight", "Nine", "Ten", "Eleven", "Twelve", "Thirteen",
        "Fourteen", "Fifteen", "Sixteen", "Seventeen", "Eighteen", "Nineteen",
    }
    tens := []string{
        "", "", "Twenty", "Thirty", "Forty",
        "Fifty", "Sixty", "Seventy", "Eighty", "Ninety",
    }

    var convert func(int) string
    convert = func(n int) string {
        if n < 20 {
            return belowTwenty[n]
        }
        if n < 100 {
            rem := n % 10
            if rem == 0 {
                return tens[n/10]
            }
            return tens[n/10] + " " + belowTwenty[rem]
        }
        if n < 1000 {
            rem := n % 100
            if rem == 0 {
                return belowTwenty[n/100] + " Hundred"
            }
            return belowTwenty[n/100] + " Hundred " + convert(rem)
        }
        if n < 1000000 {
            rem := n % 1000
            if rem == 0 {
                return convert(n/1000) + " Thousand"
            }
            return convert(n/1000) + " Thousand " + convert(rem)
        }
        if n < 1000000000 {
            rem := n % 1000000
            if rem == 0 {
                return convert(n/1000000) + " Million"
            }
            return convert(n/1000000) + " Million " + convert(rem)
        }
        rem := n % 1000000000
        if rem == 0 {
            return convert(n/1000000000) + " Billion"
        }
        return convert(n/1000000000) + " Billion " + convert(rem)
    }

    return convert(num)
}
```

```kotlin
class Solution {
    private val belowTwenty = arrayOf(
        "", "One", "Two", "Three", "Four", "Five", "Six", "Seven",
        "Eight", "Nine", "Ten", "Eleven", "Twelve", "Thirteen",
        "Fourteen", "Fifteen", "Sixteen", "Seventeen", "Eighteen", "Nineteen"
    )
    private val tens = arrayOf(
        "", "", "Twenty", "Thirty", "Forty",
        "Fifty", "Sixty", "Seventy", "Eighty", "Ninety"
    )

    fun numberToWords(num: Int): String {
        if (num == 0) {
            return "Zero"
        }
        return convert(num)
    }

    private fun convert(n: Int): String {
        if (n < 20) {
            return belowTwenty[n]
        }
        if (n < 100) {
            val rem = n % 10
            return tens[n / 10] + if (rem != 0) " " + belowTwenty[rem] else ""
        }
        if (n < 1000) {
            val rem = n % 100
            return belowTwenty[n / 100] + " Hundred" + if (rem != 0) " " + convert(rem) else ""
        }
        if (n < 1_000_000) {
            val rem = n % 1000
            return convert(n / 1000) + " Thousand" + if (rem != 0) " " + convert(rem) else ""
        }
        if (n < 1_000_000_000) {
            val rem = n % 1_000_000
            return convert(n / 1_000_000) + " Million" + if (rem != 0) " " + convert(rem) else ""
        }
        val rem = n % 1_000_000_000
        return convert(n / 1_000_000_000) + " Billion" + if (rem != 0) " " + convert(rem) else ""
    }
}
```

```swift
class Solution {
    private let belowTwenty = [
        "", "One", "Two", "Three", "Four", "Five", "Six", "Seven",
        "Eight", "Nine", "Ten", "Eleven", "Twelve", "Thirteen",
        "Fourteen", "Fifteen", "Sixteen", "Seventeen", "Eighteen", "Nineteen"
    ]
    private let tens = [
        "", "", "Twenty", "Thirty", "Forty",
        "Fifty", "Sixty", "Seventy", "Eighty", "Ninety"
    ]

    func numberToWords(_ num: Int) -> String {
        if num == 0 {
            return "Zero"
        }
        return convert(num)
    }

    private func convert(_ n: Int) -> String {
        if n < 20 {
            return belowTwenty[n]
        }
        if n < 100 {
            let rem = n % 10
            return tens[n / 10] + (rem != 0 ? " " + belowTwenty[rem] : "")
        }
        if n < 1000 {
            let rem = n % 100
            return belowTwenty[n / 100] + " Hundred" + (rem != 0 ? " " + convert(rem) : "")
        }
        if n < 1_000_000 {
            let rem = n % 1000
            return convert(n / 1000) + " Thousand" + (rem != 0 ? " " + convert(rem) : "")
        }
        if n < 1_000_000_000 {
            let rem = n % 1_000_000
            return convert(n / 1_000_000) + " Million" + (rem != 0 ? " " + convert(rem) : "")
        }
        let rem = n % 1_000_000_000
        return convert(n / 1_000_000_000) + " Billion" + (rem != 0 ? " " + convert(rem) : "")
    }
}
```

```rust
impl Solution {
    pub fn number_to_words(num: i32) -> String {
        if num == 0 {
            return "Zero".to_string();
        }
        Self::convert(num as usize)
    }

    fn convert(n: usize) -> String {
        const BELOW_TWENTY: [&str; 20] = [
            "", "One", "Two", "Three", "Four", "Five", "Six", "Seven",
            "Eight", "Nine", "Ten", "Eleven", "Twelve", "Thirteen",
            "Fourteen", "Fifteen", "Sixteen", "Seventeen", "Eighteen", "Nineteen",
        ];
        const TENS: [&str; 10] = [
            "", "", "Twenty", "Thirty", "Forty",
            "Fifty", "Sixty", "Seventy", "Eighty", "Ninety",
        ];

        if n < 20 {
            return BELOW_TWENTY[n].to_string();
        }
        if n < 100 {
            let rem = n % 10;
            if rem == 0 {
                return TENS[n / 10].to_string();
            }
            return format!("{} {}", TENS[n / 10], BELOW_TWENTY[rem]);
        }
        if n < 1000 {
            let rem = n % 100;
            if rem == 0 {
                return format!("{} Hundred", BELOW_TWENTY[n / 100]);
            }
            return format!("{} Hundred {}", BELOW_TWENTY[n / 100], Self::convert(rem));
        }
        if n < 1_000_000 {
            let rem = n % 1000;
            if rem == 0 {
                return format!("{} Thousand", Self::convert(n / 1000));
            }
            return format!("{} Thousand {}", Self::convert(n / 1000), Self::convert(rem));
        }
        if n < 1_000_000_000 {
            let rem = n % 1_000_000;
            if rem == 0 {
                return format!("{} Million", Self::convert(n / 1_000_000));
            }
            return format!("{} Million {}", Self::convert(n / 1_000_000), Self::convert(rem));
        }
        let rem = n % 1_000_000_000;
        if rem == 0 {
            return format!("{} Billion", Self::convert(n / 1_000_000_000));
        }
        format!("{} Billion {}", Self::convert(n / 1_000_000_000), Self::convert(rem))
    }
}
```

```typescript
class Solution {
    /**
     * @param {number} num
     * @return {string}
     */
    numberToWords(num: number): string {
        if (num === 0) {
            return 'Zero';
        }

        const belowTwenty = [
            '', 'One', 'Two', 'Three', 'Four', 'Five', 'Six', 'Seven',
            'Eight', 'Nine', 'Ten', 'Eleven', 'Twelve', 'Thirteen',
            'Fourteen', 'Fifteen', 'Sixteen', 'Seventeen', 'Eighteen', 'Nineteen',
        ];
        const tens = [
            '', '', 'Twenty', 'Thirty', 'Forty',
            'Fifty', 'Sixty', 'Seventy', 'Eighty', 'Ninety',
        ];

        const convert = (n: number): string => {
            if (n < 20) {
                return belowTwenty[n];
            }
            if (n < 100) {
                const rem = n % 10;
                return tens[Math.floor(n / 10)] + (rem ? ' ' + belowTwenty[rem] : '');
            }
            if (n < 1000) {
                const rem = n % 100;
                return (
                    belowTwenty[Math.floor(n / 100)] +
                    ' Hundred' +
                    (rem ? ' ' + convert(rem) : '')
                );
            }
            if (n < 1000000) {
                const rem = n % 1000;
                return (
                    convert(Math.floor(n / 1000)) +
                    ' Thousand' +
                    (rem ? ' ' + convert(rem) : '')
                );
            }
            if (n < 1000000000) {
                const rem = n % 1000000;
                return (
                    convert(Math.floor(n / 1000000)) +
                    ' Million' +
                    (rem ? ' ' + convert(rem) : '')
                );
            }
            const rem = n % 1000000000;
            return (
                convert(Math.floor(n / 1000000000)) +
                ' Billion' +
                (rem ? ' ' + convert(rem) : '')
            );
        };

        return convert(num);
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(\log_{10} n)$
- Space complexity: $O(\log_{10} n)$

> Where $n$ is the input integer `num`. Because $0 \le n \le 2^{31} - 1$, there are at most 10 digits and 4 thousand-groups, so both time and space are effectively $O(1)$.

---

## 2. Iterative Grouping by Thousands

### Intuition

Every 3-digit chunk of a number is spoken using the exact same rules (`0` through `999`), followed by its group scale (`Billion`, `Million`, `Thousand`, or none). Instead of recursing, we can walk through the four divisors `10^9`, `10^6`, `10^3`, and `1` from most significant to least significant. Skipping any group whose value is `0` and collecting words into a list lets us join everything with a single space at the end, avoiding both recursion and intermediate string concatenations.

### Algorithm

1. If `num == 0`, return `"Zero"`.
2. Prepare lookup tables for `belowTwenty`, `tens`, `scales = ["Billion", "Million", "Thousand", ""]`, and `divisors = [1000000000, 1000000, 1000, 1]`.
3. Initialize an empty list `words` and iterate over the four `(divisor, scale)` pairs:
   - Compute `chunk = num / divisor` and update `num %= divisor`.
   - If `chunk == 0`, continue to the next group.
   - If `chunk >= 100`, append `belowTwenty[chunk / 100]` and `"Hundred"`, then set `chunk %= 100`.
   - If `chunk >= 20`, append `tens[chunk / 10]`, then set `chunk %= 10`.
   - If `chunk > 0`, append `belowTwenty[chunk]`.
   - If `scale` is non-empty, append `scale`.
4. Join `words` with `" "` and return the resulting string.

::tabs-start

```python
class Solution:
    def numberToWords(self, num: int) -> str:
        if num == 0:
            return "Zero"

        below_twenty = [
            "", "One", "Two", "Three", "Four", "Five", "Six", "Seven",
            "Eight", "Nine", "Ten", "Eleven", "Twelve", "Thirteen",
            "Fourteen", "Fifteen", "Sixteen", "Seventeen", "Eighteen", "Nineteen",
        ]
        tens = [
            "", "", "Twenty", "Thirty", "Forty",
            "Fifty", "Sixty", "Seventy", "Eighty", "Ninety",
        ]
        scales = ["Billion", "Million", "Thousand", ""]
        divisors = [1_000_000_000, 1_000_000, 1_000, 1]

        words = []
        for divisor, scale in zip(divisors, scales):
            chunk, num = divmod(num, divisor)
            if chunk == 0:
                continue
            if chunk >= 100:
                words.append(below_twenty[chunk // 100])
                words.append("Hundred")
                chunk %= 100
            if chunk >= 20:
                words.append(tens[chunk // 10])
                chunk %= 10
            if chunk > 0:
                words.append(below_twenty[chunk])
            if scale:
                words.append(scale)

        return " ".join(words)
```

```java
public class Solution {
    public String numberToWords(int num) {
        if (num == 0) {
            return "Zero";
        }

        String[] belowTwenty = {
            "", "One", "Two", "Three", "Four", "Five", "Six", "Seven",
            "Eight", "Nine", "Ten", "Eleven", "Twelve", "Thirteen",
            "Fourteen", "Fifteen", "Sixteen", "Seventeen", "Eighteen", "Nineteen"
        };
        String[] tens = {
            "", "", "Twenty", "Thirty", "Forty",
            "Fifty", "Sixty", "Seventy", "Eighty", "Ninety"
        };
        String[] scales = {"Billion", "Million", "Thousand", ""};
        int[] divisors = {1_000_000_000, 1_000_000, 1_000, 1};

        List<String> words = new ArrayList<>();
        for (int i = 0; i < 4; i++) {
            int chunk = num / divisors[i];
            num %= divisors[i];
            if (chunk == 0) {
                continue;
            }
            if (chunk >= 100) {
                words.add(belowTwenty[chunk / 100]);
                words.add("Hundred");
                chunk %= 100;
            }
            if (chunk >= 20) {
                words.add(tens[chunk / 10]);
                chunk %= 10;
            }
            if (chunk > 0) {
                words.add(belowTwenty[chunk]);
            }
            if (!scales[i].isEmpty()) {
                words.add(scales[i]);
            }
        }

        return String.join(" ", words);
    }
}
```

```cpp
class Solution {
public:
    string numberToWords(int num) {
        if (num == 0) {
            return "Zero";
        }

        const vector<string> belowTwenty = {
            "", "One", "Two", "Three", "Four", "Five", "Six", "Seven",
            "Eight", "Nine", "Ten", "Eleven", "Twelve", "Thirteen",
            "Fourteen", "Fifteen", "Sixteen", "Seventeen", "Eighteen", "Nineteen"
        };
        const vector<string> tens = {
            "", "", "Twenty", "Thirty", "Forty",
            "Fifty", "Sixty", "Seventy", "Eighty", "Ninety"
        };
        const vector<string> scales = {"Billion", "Million", "Thousand", ""};
        const vector<int> divisors = {1000000000, 1000000, 1000, 1};

        vector<string> words;
        for (int i = 0; i < 4; i++) {
            int chunk = num / divisors[i];
            num %= divisors[i];
            if (chunk == 0) {
                continue;
            }
            if (chunk >= 100) {
                words.push_back(belowTwenty[chunk / 100]);
                words.push_back("Hundred");
                chunk %= 100;
            }
            if (chunk >= 20) {
                words.push_back(tens[chunk / 10]);
                chunk %= 10;
            }
            if (chunk > 0) {
                words.push_back(belowTwenty[chunk]);
            }
            if (!scales[i].empty()) {
                words.push_back(scales[i]);
            }
        }

        string res;
        for (int i = 0; i < (int)words.size(); i++) {
            if (i > 0) {
                res += " ";
            }
            res += words[i];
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
    numberToWords(num) {
        if (num === 0) {
            return 'Zero';
        }

        const belowTwenty = [
            '', 'One', 'Two', 'Three', 'Four', 'Five', 'Six', 'Seven',
            'Eight', 'Nine', 'Ten', 'Eleven', 'Twelve', 'Thirteen',
            'Fourteen', 'Fifteen', 'Sixteen', 'Seventeen', 'Eighteen', 'Nineteen',
        ];
        const tens = [
            '', '', 'Twenty', 'Thirty', 'Forty',
            'Fifty', 'Sixty', 'Seventy', 'Eighty', 'Ninety',
        ];
        const scales = ['Billion', 'Million', 'Thousand', ''];
        const divisors = [1000000000, 1000000, 1000, 1];

        const words = [];
        for (let i = 0; i < 4; i++) {
            let chunk = Math.floor(num / divisors[i]);
            num %= divisors[i];
            if (chunk === 0) {
                continue;
            }
            if (chunk >= 100) {
                words.push(belowTwenty[Math.floor(chunk / 100)], 'Hundred');
                chunk %= 100;
            }
            if (chunk >= 20) {
                words.push(tens[Math.floor(chunk / 10)]);
                chunk %= 10;
            }
            if (chunk > 0) {
                words.push(belowTwenty[chunk]);
            }
            if (scales[i]) {
                words.push(scales[i]);
            }
        }

        return words.join(' ');
    }
}
```

```csharp
public class Solution {
    public string NumberToWords(int num) {
        if (num == 0) {
            return "Zero";
        }

        string[] belowTwenty = {
            "", "One", "Two", "Three", "Four", "Five", "Six", "Seven",
            "Eight", "Nine", "Ten", "Eleven", "Twelve", "Thirteen",
            "Fourteen", "Fifteen", "Sixteen", "Seventeen", "Eighteen", "Nineteen"
        };
        string[] tens = {
            "", "", "Twenty", "Thirty", "Forty",
            "Fifty", "Sixty", "Seventy", "Eighty", "Ninety"
        };
        string[] scales = { "Billion", "Million", "Thousand", "" };
        int[] divisors = { 1000000000, 1000000, 1000, 1 };

        var words = new List<string>();
        for (int i = 0; i < 4; i++) {
            int chunk = num / divisors[i];
            num %= divisors[i];
            if (chunk == 0) {
                continue;
            }
            if (chunk >= 100) {
                words.Add(belowTwenty[chunk / 100]);
                words.Add("Hundred");
                chunk %= 100;
            }
            if (chunk >= 20) {
                words.Add(tens[chunk / 10]);
                chunk %= 10;
            }
            if (chunk > 0) {
                words.Add(belowTwenty[chunk]);
            }
            if (scales[i].Length > 0) {
                words.Add(scales[i]);
            }
        }

        return string.Join(" ", words);
    }
}
```

```go
func numberToWords(num int) string {
    if num == 0 {
        return "Zero"
    }

    belowTwenty := []string{
        "", "One", "Two", "Three", "Four", "Five", "Six", "Seven",
        "Eight", "Nine", "Ten", "Eleven", "Twelve", "Thirteen",
        "Fourteen", "Fifteen", "Sixteen", "Seventeen", "Eighteen", "Nineteen",
    }
    tens := []string{
        "", "", "Twenty", "Thirty", "Forty",
        "Fifty", "Sixty", "Seventy", "Eighty", "Ninety",
    }
    scales := []string{"Billion", "Million", "Thousand", ""}
    divisors := []int{1000000000, 1000000, 1000, 1}

    words := []string{}
    for i := 0; i < 4; i++ {
        chunk := num / divisors[i]
        num %= divisors[i]
        if chunk == 0 {
            continue
        }
        if chunk >= 100 {
            words = append(words, belowTwenty[chunk/100], "Hundred")
            chunk %= 100
        }
        if chunk >= 20 {
            words = append(words, tens[chunk/10])
            chunk %= 10
        }
        if chunk > 0 {
            words = append(words, belowTwenty[chunk])
        }
        if scales[i] != "" {
            words = append(words, scales[i])
        }
    }

    return strings.Join(words, " ")
}
```

```kotlin
class Solution {
    fun numberToWords(num: Int): String {
        if (num == 0) {
            return "Zero"
        }

        val belowTwenty = arrayOf(
            "", "One", "Two", "Three", "Four", "Five", "Six", "Seven",
            "Eight", "Nine", "Ten", "Eleven", "Twelve", "Thirteen",
            "Fourteen", "Fifteen", "Sixteen", "Seventeen", "Eighteen", "Nineteen"
        )
        val tens = arrayOf(
            "", "", "Twenty", "Thirty", "Forty",
            "Fifty", "Sixty", "Seventy", "Eighty", "Ninety"
        )
        val scales = arrayOf("Billion", "Million", "Thousand", "")
        val divisors = intArrayOf(1_000_000_000, 1_000_000, 1_000, 1)

        val words = mutableListOf<String>()
        var remaining = num
        for (i in 0 until 4) {
            var chunk = remaining / divisors[i]
            remaining %= divisors[i]
            if (chunk == 0) {
                continue
            }
            if (chunk >= 100) {
                words.add(belowTwenty[chunk / 100])
                words.add("Hundred")
                chunk %= 100
            }
            if (chunk >= 20) {
                words.add(tens[chunk / 10])
                chunk %= 10
            }
            if (chunk > 0) {
                words.add(belowTwenty[chunk])
            }
            if (scales[i].isNotEmpty()) {
                words.add(scales[i])
            }
        }

        return words.joinToString(" ")
    }
}
```

```swift
class Solution {
    func numberToWords(_ num: Int) -> String {
        if num == 0 {
            return "Zero"
        }

        let belowTwenty = [
            "", "One", "Two", "Three", "Four", "Five", "Six", "Seven",
            "Eight", "Nine", "Ten", "Eleven", "Twelve", "Thirteen",
            "Fourteen", "Fifteen", "Sixteen", "Seventeen", "Eighteen", "Nineteen"
        ]
        let tens = [
            "", "", "Twenty", "Thirty", "Forty",
            "Fifty", "Sixty", "Seventy", "Eighty", "Ninety"
        ]
        let scales = ["Billion", "Million", "Thousand", ""]
        let divisors = [1_000_000_000, 1_000_000, 1_000, 1]

        var words: [String] = []
        var remaining = num
        for i in 0..<4 {
            var chunk = remaining / divisors[i]
            remaining %= divisors[i]
            if chunk == 0 {
                continue
            }
            if chunk >= 100 {
                words.append(belowTwenty[chunk / 100])
                words.append("Hundred")
                chunk %= 100
            }
            if chunk >= 20 {
                words.append(tens[chunk / 10])
                chunk %= 10
            }
            if chunk > 0 {
                words.append(belowTwenty[chunk])
            }
            if !scales[i].isEmpty {
                words.append(scales[i])
            }
        }

        return words.joined(separator: " ")
    }
}
```

```rust
impl Solution {
    pub fn number_to_words(num: i32) -> String {
        if num == 0 {
            return "Zero".to_string();
        }

        let below_twenty = [
            "", "One", "Two", "Three", "Four", "Five", "Six", "Seven",
            "Eight", "Nine", "Ten", "Eleven", "Twelve", "Thirteen",
            "Fourteen", "Fifteen", "Sixteen", "Seventeen", "Eighteen", "Nineteen",
        ];
        let tens = [
            "", "", "Twenty", "Thirty", "Forty",
            "Fifty", "Sixty", "Seventy", "Eighty", "Ninety",
        ];
        let scales = ["Billion", "Million", "Thousand", ""];
        let divisors = [1_000_000_000, 1_000_000, 1_000, 1];

        let mut words = Vec::new();
        let mut remaining = num as usize;
        for i in 0..4 {
            let mut chunk = remaining / divisors[i];
            remaining %= divisors[i];
            if chunk == 0 {
                continue;
            }
            if chunk >= 100 {
                words.push(below_twenty[chunk / 100]);
                words.push("Hundred");
                chunk %= 100;
            }
            if chunk >= 20 {
                words.push(tens[chunk / 10]);
                chunk %= 10;
            }
            if chunk > 0 {
                words.push(below_twenty[chunk]);
            }
            if !scales[i].is_empty() {
                words.push(scales[i]);
            }
        }

        words.join(" ")
    }
}
```

```typescript
class Solution {
    /**
     * @param {number} num
     * @return {string}
     */
    numberToWords(num: number): string {
        if (num === 0) {
            return 'Zero';
        }

        const belowTwenty = [
            '', 'One', 'Two', 'Three', 'Four', 'Five', 'Six', 'Seven',
            'Eight', 'Nine', 'Ten', 'Eleven', 'Twelve', 'Thirteen',
            'Fourteen', 'Fifteen', 'Sixteen', 'Seventeen', 'Eighteen', 'Nineteen',
        ];
        const tens = [
            '', '', 'Twenty', 'Thirty', 'Forty',
            'Fifty', 'Sixty', 'Seventy', 'Eighty', 'Ninety',
        ];
        const scales = ['Billion', 'Million', 'Thousand', ''];
        const divisors = [1000000000, 1000000, 1000, 1];

        const words: string[] = [];
        for (let i = 0; i < 4; i++) {
            let chunk = Math.floor(num / divisors[i]);
            num %= divisors[i];
            if (chunk === 0) {
                continue;
            }
            if (chunk >= 100) {
                words.push(belowTwenty[Math.floor(chunk / 100)], 'Hundred');
                chunk %= 100;
            }
            if (chunk >= 20) {
                words.push(tens[Math.floor(chunk / 10)]);
                chunk %= 10;
            }
            if (chunk > 0) {
                words.push(belowTwenty[chunk]);
            }
            if (scales[i]) {
                words.push(scales[i]);
            }
        }

        return words.join(' ');
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(\log_{10} n)$
- Space complexity: $O(\log_{10} n)$

> Where $n$ is the input integer `num`. Because $0 \le n \le 2^{31} - 1$, the loop always runs 4 times and emits a bounded number of words, so both time and space are effectively $O(1)$.

---

## Common Pitfalls

### Emitting Scale Words for Zero Chunks

For numbers with internal zero groups such as `1000007` or `1000000`, forgetting to skip a 3-digit chunk when `chunk == 0` produces invalid output like `"One Million Thousand Seven"`. Always check `if (chunk == 0) continue;` before appending any words or the group scale.

### Extra or Missing Spaces

Building the output by appending a trailing space after every word or chunk often leaves trailing spaces or double spaces on round numbers like `20`, `100`, or `1000`. Collecting words in a list and joining with `" "` at the end (or only inserting a space when a remainder is non-zero) eliminates spacing edge cases.

### Misspelling Lookup Words or Forgetting Zero

Common spelling errors like `"Fourty"` instead of `"Forty"`, `"Ninteen"` instead of `"Nineteen"`, or omitting the explicit `num == 0` check (which should return `"Zero"` rather than an empty string) will cause silent mismatches on edge-case tests.
