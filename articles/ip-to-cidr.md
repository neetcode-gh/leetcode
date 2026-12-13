## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Bit Manipulation** - Counting trailing zeros, isolating the lowest set bit (`x & -x`), and packing or unpacking 8-bit octets with bit shifts
- **IPv4 and CIDR Notation** - Representing an IPv4 address as a 32-bit unsigned integer where `/k` fixes the top $k$ bits and covers $2^{32 - k}$ aligned addresses
- **Greedy Algorithms** - Selecting the largest valid power-of-two block at the current IP address to minimize the total number of blocks

---

## 1. Greedy Bit Alignment (Iterative Doubling)

### Intuition

A CIDR block with prefix length `k` covers $2^{32 - k}$ consecutive IP addresses, and its base address must be aligned to that block size, meaning its lowest `32 - k` bits are all `0`. To cover `[cur, cur + n - 1]` using as few CIDR blocks as possible, we greedily pick the largest valid CIDR block starting at `cur`.

Two constraints limit how large that block can be: alignment (the number of trailing zero bits `maxBits` of `cur`) and the remaining count `n`. Starting from a block of size `1` (`bits = 0`), we double the block size while it stays within both limits, append the resulting CIDR string, and advance `cur` and `n` by the block size.

### Algorithm

1. Convert `ip` into a 64-bit integer `cur` by folding its four dot-separated octets (`cur = cur * 256 + octet`).
2. Initialize an empty list `res`.
3. While `n > 0`:
   - Count `maxBits`, the number of trailing zero bits in `cur` (`32` if `cur == 0`).
   - Initialize `step = 1` and `bits = 0`.
   - While `step * 2 <= n` and `bits < maxBits`, double `step` (`step <<= 1`) and increment `bits`.
   - Format `cur` and prefix length `32 - bits` into `"a.b.c.d/k"` and append it to `res`.
   - Advance `cur += step` and decrement `n -= step`.
4. Return `res`.

::tabs-start

```python
class Solution:
    def ipToCIDR(self, ip: str, n: int) -> List[str]:
        def to_int(addr: str) -> int:
            val = 0
            for part in addr.split("."):
                val = (val << 8) + int(part)
            return val

        def to_cidr(val: int, prefix: int) -> str:
            parts = [str((val >> shift) & 255) for shift in (24, 16, 8, 0)]
            return ".".join(parts) + "/" + str(prefix)

        def trailing_zeros(val: int) -> int:
            if val == 0:
                return 32
            count = 0
            while (val & 1) == 0:
                val >>= 1
                count += 1
            return count

        cur = to_int(ip)
        res = []

        while n > 0:
            max_bits = trailing_zeros(cur)
            step = 1
            bits = 0
            while step * 2 <= n and bits < max_bits:
                step <<= 1
                bits += 1

            res.append(to_cidr(cur, 32 - bits))
            cur += step
            n -= step

        return res
```

```java
public class Solution {
    public List<String> ipToCIDR(String ip, int n) {
        long cur = toLong(ip);
        List<String> res = new ArrayList<>();

        while (n > 0) {
            int maxBits = trailingZeros(cur);
            int step = 1;
            int bits = 0;

            while (step * 2 <= n && bits < maxBits) {
                step <<= 1;
                bits++;
            }

            res.add(toCIDR(cur, 32 - bits));
            cur += step;
            n -= step;
        }

        return res;
    }

    private long toLong(String ip) {
        long val = 0;
        for (String part : ip.split("\\.")) {
            val = (val << 8) + Integer.parseInt(part);
        }
        return val;
    }

    private int trailingZeros(long val) {
        if (val == 0) {
            return 32;
        }
        int count = 0;
        while ((val & 1L) == 0) {
            val >>= 1;
            count++;
        }
        return count;
    }

    private String toCIDR(long val, int prefix) {
        StringBuilder sb = new StringBuilder();
        for (int shift = 24; shift >= 0; shift -= 8) {
            sb.append((val >> shift) & 255);
            if (shift > 0) {
                sb.append('.');
            }
        }
        sb.append('/').append(prefix);
        return sb.toString();
    }
}
```

```cpp
class Solution {
public:
    vector<string> ipToCIDR(string ip, int n) {
        unsigned long long cur = toInt(ip);
        vector<string> res;

        while (n > 0) {
            int maxBits = trailingZeros(cur);
            int step = 1;
            int bits = 0;

            while (step * 2 <= n && bits < maxBits) {
                step <<= 1;
                bits++;
            }

            res.push_back(toCIDR(cur, 32 - bits));
            cur += step;
            n -= step;
        }

        return res;
    }

private:
    unsigned long long toInt(const string& ip) {
        unsigned long long val = 0;
        unsigned long long part = 0;
        for (char c : ip) {
            if (c == '.') {
                val = (val << 8) + part;
                part = 0;
            } else {
                part = part * 10 + (c - '0');
            }
        }
        return (val << 8) + part;
    }

    int trailingZeros(unsigned long long val) {
        if (val == 0) {
            return 32;
        }
        int count = 0;
        while ((val & 1ULL) == 0) {
            val >>= 1;
            count++;
        }
        return count;
    }

    string toCIDR(unsigned long long val, int prefix) {
        string s;
        for (int shift = 24; shift >= 0; shift -= 8) {
            s += to_string((val >> shift) & 255ULL);
            if (shift > 0) {
                s += '.';
            }
        }
        s += '/' + to_string(prefix);
        return s;
    }
};
```

```javascript
class Solution {
    /**
     * @param {string} ip
     * @param {number} n
     * @return {string[]}
     */
    ipToCIDR(ip, n) {
        const toInt = (addr) => {
            let val = 0;
            for (const part of addr.split('.')) {
                val = val * 256 + Number(part);
            }
            return val;
        };

        const trailingZeros = (val) => {
            if (val === 0) return 32;
            let count = 0;
            while ((val & 1) === 0) {
                val >>>= 1;
                count++;
            }
            return count;
        };

        const toCIDR = (val, prefix) => {
            const parts = [];
            for (let shift = 24; shift >= 0; shift -= 8) {
                parts.push((val >>> shift) & 255);
            }
            return parts.join('.') + '/' + prefix;
        };

        let cur = toInt(ip);
        const res = [];

        while (n > 0) {
            const maxBits = trailingZeros(cur);
            let step = 1;
            let bits = 0;

            while (step * 2 <= n && bits < maxBits) {
                step <<= 1;
                bits++;
            }

            res.push(toCIDR(cur, 32 - bits));
            cur += step;
            n -= step;
        }

        return res;
    }
}
```

```csharp
public class Solution {
    public IList<string> IpToCIDR(string ip, int n) {
        long cur = ToLong(ip);
        var res = new List<string>();

        while (n > 0) {
            int maxBits = TrailingZeros(cur);
            int step = 1;
            int bits = 0;

            while (step * 2 <= n && bits < maxBits) {
                step <<= 1;
                bits++;
            }

            res.Add(ToCIDR(cur, 32 - bits));
            cur += step;
            n -= step;
        }

        return res;
    }

    private long ToLong(string ip) {
        long val = 0;
        foreach (string part in ip.Split('.')) {
            val = (val << 8) + long.Parse(part);
        }
        return val;
    }

    private int TrailingZeros(long val) {
        if (val == 0) {
            return 32;
        }
        int count = 0;
        while ((val & 1L) == 0) {
            val >>= 1;
            count++;
        }
        return count;
    }

    private string ToCIDR(long val, int prefix) {
        var sb = new StringBuilder();
        for (int shift = 24; shift >= 0; shift -= 8) {
            sb.Append((val >> shift) & 255);
            if (shift > 0) {
                sb.Append('.');
            }
        }
        sb.Append('/').Append(prefix);
        return sb.ToString();
    }
}
```

```go
func ipToCIDR(ip string, n int) []string {
    toInt := func(addr string) int64 {
        var val int64
        for _, part := range strings.Split(addr, ".") {
            num, _ := strconv.Atoi(part)
            val = (val << 8) + int64(num)
        }
        return val
    }

    trailingZeros := func(val int64) int {
        if val == 0 {
            return 32
        }
        count := 0
        for (val & 1) == 0 {
            val >>= 1
            count++
        }
        return count
    }

    toCIDR := func(val int64, prefix int) string {
        var sb strings.Builder
        for shift := 24; shift >= 0; shift -= 8 {
            sb.WriteString(strconv.FormatInt((val>>shift)&255, 10))
            if shift > 0 {
                sb.WriteByte('.')
            }
        }
        sb.WriteByte('/')
        sb.WriteString(strconv.Itoa(prefix))
        return sb.String()
    }

    cur := toInt(ip)
    res := []string{}

    for n > 0 {
        maxBits := trailingZeros(cur)
        step := 1
        bits := 0

        for step*2 <= n && bits < maxBits {
            step <<= 1
            bits++
        }

        res = append(res, toCIDR(cur, 32-bits))
        cur += int64(step)
        n -= step
    }

    return res
}
```

```kotlin
class Solution {
    fun ipToCIDR(ip: String, n: Int): List<String> {
        var cur = toLong(ip)
        var remaining = n
        val res = mutableListOf<String>()

        while (remaining > 0) {
            val maxBits = trailingZeros(cur)
            var step = 1
            var bits = 0

            while (step * 2 <= remaining && bits < maxBits) {
                step = step shl 1
                bits++
            }

            res.add(toCIDR(cur, 32 - bits))
            cur += step
            remaining -= step
        }

        return res
    }

    private fun toLong(ip: String): Long {
        var valNum = 0L
        for (part in ip.split(".")) {
            valNum = (valNum shl 8) + part.toLong()
        }
        return valNum
    }

    private fun trailingZeros(value: Long): Int {
        if (value == 0L) return 32
        var cur = value
        var count = 0
        while ((cur and 1L) == 0L) {
            cur = cur shr 1
            count++
        }
        return count
    }

    private fun toCIDR(value: Long, prefix: Int): String {
        val sb = StringBuilder()
        for (shift in 24 downTo 0 step 8) {
            sb.append((value shr shift) and 255L)
            if (shift > 0) sb.append('.')
        }
        sb.append('/').append(prefix)
        return sb.toString()
    }
}
```

```swift
class Solution {
    func ipToCIDR(_ ip: String, _ n: Int) -> [String] {
        var cur = toInt(ip)
        var remaining = n
        var res: [String] = []

        while remaining > 0 {
            let maxBits = trailingZeros(cur)
            var step = 1
            var bits = 0

            while step * 2 <= remaining && bits < maxBits {
                step <<= 1
                bits += 1
            }

            res.append(toCIDR(cur, 32 - bits))
            cur += step
            remaining -= step
        }

        return res
    }

    private func toInt(_ ip: String) -> Int {
        var val = 0
        for part in ip.split(separator: ".") {
            val = (val << 8) + Int(part)!
        }
        return val
    }

    private func trailingZeros(_ val: Int) -> Int {
        if val == 0 {
            return 32
        }
        var cur = val
        var count = 0
        while (cur & 1) == 0 {
            cur >>= 1
            count += 1
        }
        return count
    }

    private func toCIDR(_ val: Int, _ prefix: Int) -> String {
        var parts: [String] = []
        for shift in stride(from: 24, through: 0, by: -8) {
            parts.append(String((val >> shift) & 255))
        }
        return parts.joined(separator: ".") + "/" + String(prefix)
    }
}
```

```rust
impl Solution {
    pub fn ip_to_cidr(ip: String, n: i32) -> Vec<String> {
        let mut cur = Self::to_u64(&ip);
        let mut remaining = n;
        let mut res = Vec::new();

        while remaining > 0 {
            let max_bits = Self::trailing_zeros(cur);
            let mut step = 1;
            let mut bits = 0;

            while step * 2 <= remaining && bits < max_bits {
                step <<= 1;
                bits += 1;
            }

            res.push(Self::to_cidr(cur, 32 - bits));
            cur += step as u64;
            remaining -= step;
        }

        res
    }

    fn to_u64(ip: &str) -> u64 {
        let mut val = 0u64;
        for part in ip.split('.') {
            val = (val << 8) + part.parse::<u64>().unwrap();
        }
        val
    }

    fn trailing_zeros(mut val: u64) -> i32 {
        if val == 0 {
            return 32;
        }
        let mut count = 0;
        while (val & 1) == 0 {
            val >>= 1;
            count += 1;
        }
        count
    }

    fn to_cidr(val: u64, prefix: i32) -> String {
        format!(
            "{}.{}.{}.{}/{}",
            (val >> 24) & 255,
            (val >> 16) & 255,
            (val >> 8) & 255,
            val & 255,
            prefix
        )
    }
}
```

```typescript
class Solution {
    /**
     * @param {string} ip
     * @param {number} n
     * @return {string[]}
     */
    ipToCIDR(ip: string, n: number): string[] {
        const toInt = (addr: string): number => {
            let val = 0;
            for (const part of addr.split('.')) {
                val = val * 256 + Number(part);
            }
            return val;
        };

        const trailingZeros = (val: number): number => {
            if (val === 0) return 32;
            let count = 0;
            while ((val & 1) === 0) {
                val >>>= 1;
                count++;
            }
            return count;
        };

        const toCIDR = (val: number, prefix: number): string => {
            const parts: number[] = [];
            for (let shift = 24; shift >= 0; shift -= 8) {
                parts.push((val >>> shift) & 255);
            }
            return parts.join('.') + '/' + prefix;
        };

        let cur = toInt(ip);
        const res: string[] = [];

        while (n > 0) {
            const maxBits = trailingZeros(cur);
            let step = 1;
            let bits = 0;

            while (step * 2 <= n && bits < maxBits) {
                step <<= 1;
                bits++;
            }

            res.push(toCIDR(cur, 32 - bits));
            cur += step;
            n -= step;
        }

        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(\log^2 n)$
- Space complexity: $O(\log n)$

> At most $O(\log n)$ CIDR blocks are emitted, and each iteration doubles `step` up to $O(\log n)$ times. The space is used by the output list; auxiliary space is $O(1)$.

---

## 2. Lowest Set Bit & Bit Length

### Intuition

Instead of scanning bits one by one and doubling `step` inside every iteration, we can compute the exact block exponent in $O(1)$ time using hardware bit operations. The largest block exponent permitted by alignment at `cur` is its trailing zero count `tz` (`32` when `cur == 0`), which corresponds to the position of the lowest set bit `cur & -cur`.

Meanwhile, the largest power of two not exceeding `n` has exponent $\lfloor \log_2 n \rfloor$, which is one less than the bit length of `n`. Taking `bits = min(tz, maxPow)` directly gives the block size `1 << bits` and prefix length `32 - bits` without any inner loop.

### Algorithm

1. Convert `ip` into a 64-bit integer `cur`.
2. Initialize an empty list `res`.
3. While `n > 0`:
   - Compute `tz`, the number of trailing zero bits in `cur` (`32` if `cur == 0`).
   - Compute `maxPow = floor(log2(n))` using the bit length or leading zero count of `n`.
   - Set `bits = min(tz, maxPow)` and `step = 1 << bits`.
   - Append `toCIDR(cur, 32 - bits)` to `res`.
   - Advance `cur += step` and decrement `n -= step`.
4. Return `res`.

::tabs-start

```python
class Solution:
    def ipToCIDR(self, ip: str, n: int) -> List[str]:
        def to_int(addr: str) -> int:
            val = 0
            for part in addr.split("."):
                val = (val << 8) + int(part)
            return val

        def to_cidr(val: int, prefix: int) -> str:
            return (
                f"{(val >> 24) & 255}.{(val >> 16) & 255}."
                f"{(val >> 8) & 255}.{val & 255}/{prefix}"
            )

        cur = to_int(ip)
        res = []

        while n > 0:
            tz = (cur & -cur).bit_length() - 1 if cur else 32
            max_pow = n.bit_length() - 1
            bits = min(tz, max_pow)
            step = 1 << bits

            res.append(to_cidr(cur, 32 - bits))
            cur += step
            n -= step

        return res
```

```java
public class Solution {
    public List<String> ipToCIDR(String ip, int n) {
        long cur = toLong(ip);
        List<String> res = new ArrayList<>();

        while (n > 0) {
            int tz = cur == 0 ? 32 : Long.numberOfTrailingZeros(cur);
            int maxPow = 31 - Integer.numberOfLeadingZeros(n);
            int bits = Math.min(tz, maxPow);
            int step = 1 << bits;

            res.add(toCIDR(cur, 32 - bits));
            cur += step;
            n -= step;
        }

        return res;
    }

    private long toLong(String ip) {
        long val = 0;
        for (String part : ip.split("\\.")) {
            val = (val << 8) + Integer.parseInt(part);
        }
        return val;
    }

    private String toCIDR(long val, int prefix) {
        return ((val >> 24) & 255) + "." +
               ((val >> 16) & 255) + "." +
               ((val >> 8) & 255) + "." +
               (val & 255) + "/" + prefix;
    }
}
```

```cpp
class Solution {
public:
    vector<string> ipToCIDR(string ip, int n) {
        unsigned long long cur = toInt(ip);
        vector<string> res;

        while (n > 0) {
            int tz = cur == 0 ? 32 : __builtin_ctzll(cur);
            int maxPow = 31 - __builtin_clz(n);
            int bits = min(tz, maxPow);
            int step = 1 << bits;

            res.push_back(toCIDR(cur, 32 - bits));
            cur += step;
            n -= step;
        }

        return res;
    }

private:
    unsigned long long toInt(const string& ip) {
        unsigned long long val = 0;
        unsigned long long part = 0;
        for (char c : ip) {
            if (c == '.') {
                val = (val << 8) + part;
                part = 0;
            } else {
                part = part * 10 + (c - '0');
            }
        }
        return (val << 8) + part;
    }

    string toCIDR(unsigned long long val, int prefix) {
        return to_string((val >> 24) & 255ULL) + "." +
               to_string((val >> 16) & 255ULL) + "." +
               to_string((val >> 8) & 255ULL) + "." +
               to_string(val & 255ULL) + "/" + to_string(prefix);
    }
};
```

```javascript
class Solution {
    /**
     * @param {string} ip
     * @param {number} n
     * @return {string[]}
     */
    ipToCIDR(ip, n) {
        const toInt = (addr) => {
            let val = 0;
            for (const part of addr.split('.')) {
                val = val * 256 + Number(part);
            }
            return val;
        };

        const toCIDR = (val, prefix) => {
            return `${(val >>> 24) & 255}.${(val >>> 16) & 255}.${(val >>> 8) & 255}.${val & 255}/${prefix}`;
        };

        let cur = toInt(ip);
        const res = [];

        while (n > 0) {
            const tz = cur === 0 ? 32 : 31 - Math.clz32((cur & -cur) >>> 0);
            const maxPow = 31 - Math.clz32(n);
            const bits = Math.min(tz, maxPow);
            const step = 1 << bits;

            res.push(toCIDR(cur, 32 - bits));
            cur += step;
            n -= step;
        }

        return res;
    }
}
```

```csharp
public class Solution {
    public IList<string> IpToCIDR(string ip, int n) {
        long cur = ToLong(ip);
        var res = new List<string>();

        while (n > 0) {
            int tz = cur == 0
                ? 32
                : System.Numerics.BitOperations.TrailingZeroCount((ulong)cur);
            int maxPow = 31 - System.Numerics.BitOperations.LeadingZeroCount((uint)n);
            int bits = Math.Min(tz, maxPow);
            int step = 1 << bits;

            res.Add(ToCIDR(cur, 32 - bits));
            cur += step;
            n -= step;
        }

        return res;
    }

    private long ToLong(string ip) {
        long val = 0;
        foreach (string part in ip.Split('.')) {
            val = (val << 8) + long.Parse(part);
        }
        return val;
    }

    private string ToCIDR(long val, int prefix) {
        return $"{(val >> 24) & 255}.{(val >> 16) & 255}.{(val >> 8) & 255}.{val & 255}/{prefix}";
    }
}
```

```go
func ipToCIDR(ip string, n int) []string {
    toInt := func(addr string) int64 {
        var val int64
        for _, part := range strings.Split(addr, ".") {
            num, _ := strconv.Atoi(part)
            val = (val << 8) + int64(num)
        }
        return val
    }

    toCIDR := func(val int64, prefix int) string {
        return strconv.FormatInt((val>>24)&255, 10) + "." +
            strconv.FormatInt((val>>16)&255, 10) + "." +
            strconv.FormatInt((val>>8)&255, 10) + "." +
            strconv.FormatInt(val&255, 10) + "/" +
            strconv.Itoa(prefix)
    }

    cur := toInt(ip)
    res := []string{}

    for n > 0 {
        tz := 32
        if cur != 0 {
            tz = bits.TrailingZeros64(uint64(cur))
        }
        maxPow := bits.Len(uint(n)) - 1
        bitsCount := tz
        if maxPow < bitsCount {
            bitsCount = maxPow
        }
        step := 1 << bitsCount

        res = append(res, toCIDR(cur, 32-bitsCount))
        cur += int64(step)
        n -= step
    }

    return res
}
```

```kotlin
class Solution {
    fun ipToCIDR(ip: String, n: Int): List<String> {
        var cur = toLong(ip)
        var remaining = n
        val res = mutableListOf<String>()

        while (remaining > 0) {
            val tz = if (cur == 0L) 32 else java.lang.Long.numberOfTrailingZeros(cur)
            val maxPow = 31 - Integer.numberOfLeadingZeros(remaining)
            val bits = minOf(tz, maxPow)
            val step = 1 shl bits

            res.add(toCIDR(cur, 32 - bits))
            cur += step
            remaining -= step
        }

        return res
    }

    private fun toLong(ip: String): Long {
        var valNum = 0L
        for (part in ip.split(".")) {
            valNum = (valNum shl 8) + part.toLong()
        }
        return valNum
    }

    private fun toCIDR(value: Long, prefix: Int): String {
        return "${(value shr 24) and 255L}.${(value shr 16) and 255L}." +
            "${(value shr 8) and 255L}.${value and 255L}/$prefix"
    }
}
```

```swift
class Solution {
    func ipToCIDR(_ ip: String, _ n: Int) -> [String] {
        var cur = toInt(ip)
        var remaining = n
        var res: [String] = []

        while remaining > 0 {
            let tz = cur == 0 ? 32 : cur.trailingZeroBitCount
            let maxPow = Int.bitWidth - 1 - remaining.leadingZeroBitCount
            let bits = min(tz, maxPow)
            let step = 1 << bits

            res.append(toCIDR(cur, 32 - bits))
            cur += step
            remaining -= step
        }

        return res
    }

    private func toInt(_ ip: String) -> Int {
        var val = 0
        for part in ip.split(separator: ".") {
            val = (val << 8) + Int(part)!
        }
        return val
    }

    private func toCIDR(_ val: Int, _ prefix: Int) -> String {
        return "\((val >> 24) & 255).\((val >> 16) & 255).\((val >> 8) & 255).\(val & 255)/\(prefix)"
    }
}
```

```rust
impl Solution {
    pub fn ip_to_cidr(ip: String, n: i32) -> Vec<String> {
        let mut cur = Self::to_u64(&ip);
        let mut remaining = n;
        let mut res = Vec::new();

        while remaining > 0 {
            let tz = if cur == 0 {
                32
            } else {
                cur.trailing_zeros() as i32
            };
            let max_pow = 31 - remaining.leading_zeros() as i32;
            let bits = tz.min(max_pow);
            let step = 1 << bits;

            res.push(Self::to_cidr(cur, 32 - bits));
            cur += step as u64;
            remaining -= step;
        }

        res
    }

    fn to_u64(ip: &str) -> u64 {
        let mut val = 0u64;
        for part in ip.split('.') {
            val = (val << 8) + part.parse::<u64>().unwrap();
        }
        val
    }

    fn to_cidr(val: u64, prefix: i32) -> String {
        format!(
            "{}.{}.{}.{}/{}",
            (val >> 24) & 255,
            (val >> 16) & 255,
            (val >> 8) & 255,
            val & 255,
            prefix
        )
    }
}
```

```typescript
class Solution {
    /**
     * @param {string} ip
     * @param {number} n
     * @return {string[]}
     */
    ipToCIDR(ip: string, n: number): string[] {
        const toInt = (addr: string): number => {
            let val = 0;
            for (const part of addr.split('.')) {
                val = val * 256 + Number(part);
            }
            return val;
        };

        const toCIDR = (val: number, prefix: number): string => {
            return `${(val >>> 24) & 255}.${(val >>> 16) & 255}.${(val >>> 8) & 255}.${val & 255}/${prefix}`;
        };

        let cur = toInt(ip);
        const res: string[] = [];

        while (n > 0) {
            const tz = cur === 0 ? 32 : 31 - Math.clz32((cur & -cur) >>> 0);
            const maxPow = 31 - Math.clz32(n);
            const bits = Math.min(tz, maxPow);
            const step = 1 << bits;

            res.push(toCIDR(cur, 32 - bits));
            cur += step;
            n -= step;
        }

        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(\log n)$
- Space complexity: $O(\log n)$

> Each of the $O(\log n)$ CIDR blocks is computed in $O(1)$ time. The space is used by the output list; auxiliary space is $O(1)$.

---

## Common Pitfalls

### Signed 32-Bit Overflow for High IP Addresses

IPv4 addresses with a first octet of `128` or greater (such as `"255.0.0.7"`) exceed $2^{31} - 1$. Storing the IP in a signed 32-bit integer can cause negative values, sign-extension bugs on right shifts, or overflow when incrementing `cur`; use a 64-bit integer (or unsigned right shift `>>>` in JavaScript/TypeScript).

### Infinite Loop on `"0.0.0.0"`

When `cur == 0`, isolating the lowest set bit with `cur & -cur` yields `0`, and a naive loop counting trailing zeros runs forever. Always guard `cur == 0` explicitly and treat its alignment limit as `32` bits so the block size is bounded by `n`.

### Ignoring Block Alignment Requirements

A CIDR block of size $2^k$ can only start at an address whose lowest $k$ bits are `0`. Even when `n = 8`, starting at `"255.0.0.7"` cannot cover all 8 addresses in a single `/29` block because `7` is not divisible by `8` and the block would spill into addresses below `"255.0.0.7"`.
