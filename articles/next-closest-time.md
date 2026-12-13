## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Modular Arithmetic (Clock Wrap-Around)** - Converting `"HH:MM"` times to minutes in `[0, 1439]` and wrapping around `24 * 60 = 1440` minutes.
- **String Parsing and Formatting** - Extracting numeric digits from `"HH:MM"` and formatting hours and minutes with leading zeros.
- **Hash Sets and Sorting** - Checking whether candidate digits belong to the allowed set or finding the next larger allowed digit in sorted order.
- **Greedy Lexicographical Construction** - Finding the smallest valid time strictly after the current one by adjusting the rightmost possible digit.

---

## 1. Brute Force

### Intuition

A 24-hour time has only four digit positions, and each position must use one of the four digits present in `time`, giving at most $4^4 = 256$ combinations. We can test every combination that forms a valid hour (`0 <= h < 24`) and minute (`0 <= m < 60`), convert it to minutes since midnight, and measure the forward elapsed time modulo `1440`. Initializing `best = cur` with `bestElapsed = 1440` automatically handles cases where the earliest valid future time is the original time 24 hours later (such as `"11:11"`).

### Algorithm

1. Extract the four digits `t` from `time` and convert the input time to minutes since midnight: `cur = (t[0] * 10 + t[1]) * 60 + t[2] * 10 + t[3]`.
2. Initialize `best = cur` and `bestElapsed = 24 * 60`.
3. Loop over all 4-tuples `(a, b, c, d)` from `t`:
    - Form `h = a * 10 + b` and `m = c * 10 + d`.
    - If `h < 24` and `m < 60`, compute `elapsed = (h * 60 + m - cur + 24 * 60) % (24 * 60)`.
    - If `0 < elapsed < bestElapsed`, update `best = h * 60 + m` and `bestElapsed = elapsed`.
4. Format and return `best` as `"HH:MM"` using `best / 60` and `best % 60` with leading zeros.

::tabs-start

```python
class Solution:
    def nextClosestTime(self, time: str) -> str:
        t = [int(c) for c in time if c != ':']
        cur = int(time[:2]) * 60 + int(time[3:])
        best, bestElapsed = cur, 24 * 60
        for a in t:
            for b in t:
                for c in t:
                    for d in t:
                        h, m = a * 10 + b, c * 10 + d
                        if h < 24 and m < 60:
                            elapsed = (h * 60 + m - cur) % (24 * 60)
                            if 0 < elapsed < bestElapsed:
                                best, bestElapsed = h * 60 + m, elapsed
        return f"{best // 60:02d}:{best % 60:02d}"
```

```java
public class Solution {
    public String nextClosestTime(String time) {
        int[] t = {time.charAt(0) - '0', time.charAt(1) - '0', time.charAt(3) - '0', time.charAt(4) - '0'};
        int cur = (t[0] * 10 + t[1]) * 60 + t[2] * 10 + t[3];
        int best = cur, bestElapsed = 24 * 60;
        for (int a : t) {
            for (int b : t) {
                for (int c : t) {
                    for (int d : t) {
                        int h = a * 10 + b, m = c * 10 + d;
                        if (h < 24 && m < 60) {
                            int elapsed = (h * 60 + m - cur + 24 * 60) % (24 * 60);
                            if (elapsed > 0 && elapsed < bestElapsed) {
                                best = h * 60 + m;
                                bestElapsed = elapsed;
                            }
                        }
                    }
                }
            }
        }
        return String.format("%02d:%02d", best / 60, best % 60);
    }
}
```

```cpp
class Solution {
public:
    string nextClosestTime(string time) {
        vector<int> t = {time[0] - '0', time[1] - '0', time[3] - '0', time[4] - '0'};
        int cur = (t[0] * 10 + t[1]) * 60 + t[2] * 10 + t[3];
        int best = cur, bestElapsed = 24 * 60;
        for (int a : t) {
            for (int b : t) {
                for (int c : t) {
                    for (int d : t) {
                        int h = a * 10 + b, m = c * 10 + d;
                        if (h < 24 && m < 60) {
                            int elapsed = (h * 60 + m - cur + 24 * 60) % (24 * 60);
                            if (elapsed > 0 && elapsed < bestElapsed) {
                                best = h * 60 + m;
                                bestElapsed = elapsed;
                            }
                        }
                    }
                }
            }
        }
        char buf[6];
        snprintf(buf, sizeof(buf), "%02d:%02d", best / 60, best % 60);
        return string(buf);
    }
};
```

```javascript
class Solution {
    /**
     * @param {string} time
     * @return {string}
     */
    nextClosestTime(time) {
        const t = [0, 1, 3, 4].map((i) => time.charCodeAt(i) - 48);
        const cur = (t[0] * 10 + t[1]) * 60 + t[2] * 10 + t[3];
        let best = cur;
        let bestElapsed = 24 * 60;
        for (const a of t) {
            for (const b of t) {
                for (const c of t) {
                    for (const d of t) {
                        const h = a * 10 + b;
                        const m = c * 10 + d;
                        if (h < 24 && m < 60) {
                            const elapsed = (h * 60 + m - cur + 24 * 60) % (24 * 60);
                            if (elapsed > 0 && elapsed < bestElapsed) {
                                best = h * 60 + m;
                                bestElapsed = elapsed;
                            }
                        }
                    }
                }
            }
        }
        const hh = String(Math.floor(best / 60)).padStart(2, '0');
        const mm = String(best % 60).padStart(2, '0');
        return `${hh}:${mm}`;
    }
}
```

```csharp
public class Solution {
    public string NextClosestTime(string time) {
        int[] t = { time[0] - '0', time[1] - '0', time[3] - '0', time[4] - '0' };
        int cur = (t[0] * 10 + t[1]) * 60 + t[2] * 10 + t[3];
        int best = cur, bestElapsed = 24 * 60;
        foreach (int a in t) {
            foreach (int b in t) {
                foreach (int c in t) {
                    foreach (int d in t) {
                        int h = a * 10 + b, m = c * 10 + d;
                        if (h < 24 && m < 60) {
                            int elapsed = (h * 60 + m - cur + 24 * 60) % (24 * 60);
                            if (elapsed > 0 && elapsed < bestElapsed) {
                                best = h * 60 + m;
                                bestElapsed = elapsed;
                            }
                        }
                    }
                }
            }
        }
        return $"{best / 60:D2}:{best % 60:D2}";
    }
}
```

```go
func nextClosestTime(time string) string {
    t := []int{int(time[0] - '0'), int(time[1] - '0'), int(time[3] - '0'), int(time[4] - '0')}
    cur := (t[0]*10+t[1])*60 + t[2]*10 + t[3]
    best, bestElapsed := cur, 24*60
    for _, a := range t {
        for _, b := range t {
            for _, c := range t {
                for _, d := range t {
                    h, m := a*10+b, c*10+d
                    if h < 24 && m < 60 {
                        elapsed := (h*60 + m - cur + 24*60) % (24 * 60)
                        if elapsed > 0 && elapsed < bestElapsed {
                            best, bestElapsed = h*60+m, elapsed
                        }
                    }
                }
            }
        }
    }
    return fmt.Sprintf("%02d:%02d", best/60, best%60)
}
```

```kotlin
class Solution {
    fun nextClosestTime(time: String): String {
        val t = time.filter { it != ':' }.map { it - '0' }
        val cur = (t[0] * 10 + t[1]) * 60 + t[2] * 10 + t[3]
        var best = cur
        var bestElapsed = 24 * 60
        for (a in t) {
            for (b in t) {
                for (c in t) {
                    for (d in t) {
                        val h = a * 10 + b
                        val m = c * 10 + d
                        if (h < 24 && m < 60) {
                            val elapsed = (h * 60 + m - cur + 24 * 60) % (24 * 60)
                            if (elapsed > 0 && elapsed < bestElapsed) {
                                best = h * 60 + m
                                bestElapsed = elapsed
                            }
                        }
                    }
                }
            }
        }
        return "%02d:%02d".format(best / 60, best % 60)
    }
}
```

```swift
class Solution {
    func nextClosestTime(_ time: String) -> String {
        let t = Array(time).compactMap { $0.wholeNumberValue }
        let cur = (t[0] * 10 + t[1]) * 60 + t[2] * 10 + t[3]
        var best = cur
        var bestElapsed = 24 * 60
        for a in t {
            for b in t {
                for c in t {
                    for d in t {
                        let h = a * 10 + b
                        let m = c * 10 + d
                        if h < 24 && m < 60 {
                            let elapsed = (h * 60 + m - cur + 24 * 60) % (24 * 60)
                            if elapsed > 0 && elapsed < bestElapsed {
                                best = h * 60 + m
                                bestElapsed = elapsed
                            }
                        }
                    }
                }
            }
        }
        return String(format: "%02d:%02d", best / 60, best % 60)
    }
}
```

```rust
impl Solution {
    pub fn next_closest_time(time: String) -> String {
        let t: Vec<i32> = time
            .bytes()
            .filter(|&c| c != b':')
            .map(|c| (c - b'0') as i32)
            .collect();
        let cur = (t[0] * 10 + t[1]) * 60 + t[2] * 10 + t[3];
        let mut best = cur;
        let mut best_elapsed = 24 * 60;
        for &a in &t {
            for &b in &t {
                for &c in &t {
                    for &d in &t {
                        let (h, m) = (a * 10 + b, c * 10 + d);
                        if h < 24 && m < 60 {
                            let elapsed = (h * 60 + m - cur + 24 * 60) % (24 * 60);
                            if elapsed > 0 && elapsed < best_elapsed {
                                best = h * 60 + m;
                                best_elapsed = elapsed;
                            }
                        }
                    }
                }
            }
        }
        format!("{:02}:{:02}", best / 60, best % 60)
    }
}
```

```typescript
class Solution {
    /**
     * @param {string} time
     * @return {string}
     */
    nextClosestTime(time: string): string {
        const t: number[] = [0, 1, 3, 4].map((i) => time.charCodeAt(i) - 48);
        const cur = (t[0] * 10 + t[1]) * 60 + t[2] * 10 + t[3];
        let best = cur;
        let bestElapsed = 24 * 60;
        for (const a of t) {
            for (const b of t) {
                for (const c of t) {
                    for (const d of t) {
                        const h = a * 10 + b;
                        const m = c * 10 + d;
                        if (h < 24 && m < 60) {
                            const elapsed = (h * 60 + m - cur + 24 * 60) % (24 * 60);
                            if (elapsed > 0 && elapsed < bestElapsed) {
                                best = h * 60 + m;
                                bestElapsed = elapsed;
                            }
                        }
                    }
                }
            }
        }
        const hh = String(Math.floor(best / 60)).padStart(2, '0');
        const mm = String(best % 60).padStart(2, '0');
        return `${hh}:${mm}`;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(1)$
- Space complexity: $O(1)$

> There are only $4^4 = 256$ digit combinations to try, no matter the input.

---

## 2. Simulation

### Intuition

Instead of generating digit combinations and comparing elapsed times, we can step the clock forward one minute at a time starting from `cur + 1`, wrapping around `24 * 60` at midnight. The first formatted `"HH:MM"` string whose characters are all contained in the original `time` is guaranteed to be the next closest time. Since the original time itself repeats 24 hours later, the loop is guaranteed to finish within `1440` iterations.

### Algorithm

1. Convert `time` to minutes since midnight `cur`, and collect all characters of `time` into a set `allowed`.
2. Repeatedly advance `cur = (cur + 1) % (24 * 60)`.
3. Format `cur` as a zero-padded `"HH:MM"` string `res`.
4. If every character in `res` is in `allowed`, return `res`.

::tabs-start

```python
class Solution:
    def nextClosestTime(self, time: str) -> str:
        cur = int(time[:2]) * 60 + int(time[3:])
        allowed = set(time)
        while True:
            cur = (cur + 1) % (24 * 60)
            res = f"{cur // 60:02d}:{cur % 60:02d}"
            if set(res) <= allowed:
                return res
```

```java
public class Solution {
    public String nextClosestTime(String time) {
        int cur = Integer.parseInt(time.substring(0, 2)) * 60 + Integer.parseInt(time.substring(3));
        Set<Character> allowed = new HashSet<>();
        for (char c : time.toCharArray()) {
            allowed.add(c);
        }
        while (true) {
            cur = (cur + 1) % (24 * 60);
            String res = String.format("%02d:%02d", cur / 60, cur % 60);
            boolean valid = true;
            for (char c : res.toCharArray()) {
                if (!allowed.contains(c)) {
                    valid = false;
                    break;
                }
            }
            if (valid) {
                return res;
            }
        }
    }
}
```

```cpp
class Solution {
public:
    string nextClosestTime(string time) {
        int cur = stoi(time.substr(0, 2)) * 60 + stoi(time.substr(3));
        unordered_set<char> allowed(time.begin(), time.end());
        char buf[6];
        while (true) {
            cur = (cur + 1) % (24 * 60);
            snprintf(buf, sizeof(buf), "%02d:%02d", cur / 60, cur % 60);
            string res(buf);
            bool valid = true;
            for (char c : res) {
                if (!allowed.count(c)) {
                    valid = false;
                    break;
                }
            }
            if (valid) {
                return res;
            }
        }
    }
};
```

```javascript
class Solution {
    /**
     * @param {string} time
     * @return {string}
     */
    nextClosestTime(time) {
        let cur = Number(time.slice(0, 2)) * 60 + Number(time.slice(3));
        const allowed = new Set(time.split(''));
        while (true) {
            cur = (cur + 1) % (24 * 60);
            const hh = String(Math.floor(cur / 60)).padStart(2, '0');
            const mm = String(cur % 60).padStart(2, '0');
            const res = `${hh}:${mm}`;
            if (res.split('').every((c) => allowed.has(c))) {
                return res;
            }
        }
    }
}
```

```csharp
public class Solution {
    public string NextClosestTime(string time) {
        int cur = int.Parse(time.Substring(0, 2)) * 60 + int.Parse(time.Substring(3));
        HashSet<char> allowed = new HashSet<char>(time);
        while (true) {
            cur = (cur + 1) % (24 * 60);
            string res = $"{cur / 60:D2}:{cur % 60:D2}";
            bool valid = true;
            foreach (char c in res) {
                if (!allowed.Contains(c)) {
                    valid = false;
                    break;
                }
            }
            if (valid) {
                return res;
            }
        }
    }
}
```

```go
func nextClosestTime(time string) string {
    cur := (int(time[0]-'0')*10+int(time[1]-'0'))*60 + int(time[3]-'0')*10 + int(time[4]-'0')
    allowed := map[rune]bool{}
    for _, c := range time {
        allowed[c] = true
    }
    for {
        cur = (cur + 1) % (24 * 60)
        res := fmt.Sprintf("%02d:%02d", cur/60, cur%60)
        valid := true
        for _, c := range res {
            if !allowed[c] {
                valid = false
                break
            }
        }
        if valid {
            return res
        }
    }
}
```

```kotlin
class Solution {
    fun nextClosestTime(time: String): String {
        var cur = time.substring(0, 2).toInt() * 60 + time.substring(3).toInt()
        val allowed = time.toSet()
        repeat(24 * 60) {
            cur = (cur + 1) % (24 * 60)
            val res = "%02d:%02d".format(cur / 60, cur % 60)
            if (res.all { it in allowed }) {
                return res
            }
        }
        return time
    }
}
```

```swift
class Solution {
    func nextClosestTime(_ time: String) -> String {
        let t = Array(time).compactMap { $0.wholeNumberValue }
        var cur = (t[0] * 10 + t[1]) * 60 + t[2] * 10 + t[3]
        let allowed = Set(time)
        for _ in 0..<(24 * 60) {
            cur = (cur + 1) % (24 * 60)
            let res = String(format: "%02d:%02d", cur / 60, cur % 60)
            if res.allSatisfy({ allowed.contains($0) }) {
                return res
            }
        }
        return time
    }
}
```

```rust
impl Solution {
    pub fn next_closest_time(time: String) -> String {
        let mut cur = time[..2].parse::<i32>().unwrap() * 60 + time[3..].parse::<i32>().unwrap();
        let allowed: Vec<u8> = time.bytes().collect();
        loop {
            cur = (cur + 1) % (24 * 60);
            let res = format!("{:02}:{:02}", cur / 60, cur % 60);
            if res.bytes().all(|c| allowed.contains(&c)) {
                return res;
            }
        }
    }
}
```

```typescript
class Solution {
    /**
     * @param {string} time
     * @return {string}
     */
    nextClosestTime(time: string): string {
        let cur = Number(time.slice(0, 2)) * 60 + Number(time.slice(3));
        const allowed = new Set<string>(time.split(''));
        while (true) {
            cur = (cur + 1) % (24 * 60);
            const hh = String(Math.floor(cur / 60)).padStart(2, '0');
            const mm = String(cur % 60).padStart(2, '0');
            const res = `${hh}:${mm}`;
            if (res.split('').every((c) => allowed.has(c))) {
                return res;
            }
        }
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(1)$
- Space complexity: $O(1)$

> The loop runs at most $24 \times 60 = 1440$ times, since the original time a day later is always valid.

---

## 3. Greedy

### Intuition

To obtain the smallest valid time strictly after `time`, we should increase the rightmost (least significant) digit position that has a larger valid replacement while keeping all digits to its left unchanged. As we scan from right to left, if a position cannot be increased within its valid clock bound, we reset it to the smallest allowed digit `digits[0]` before moving left—so the moment we do find a valid increase at an earlier position, every position to its right is already minimized. If no position can be increased, all four positions wrap to `digits[0]`, giving the earliest valid time on the next day.

### Algorithm

1. Copy `time` into a mutable array `res` and sort its four digit characters into `digits`.
2. Iterate through the digit positions from right to left: `i` in `[4, 3, 1, 0]`:
    - Set the maximum allowed digit `limit` for position `i`: `'9'` for index `4`, `'5'` for index `3`, `'3'` if `res[0] == '2'` else `'9'` for index `1`, and `'2'` for index `0`.
    - Scan `digits` in ascending order for the first digit `d` with `res[i] < d <= limit`. If found, assign `res[i] = d` and return `res` as a string.
    - Otherwise, reset `res[i] = digits[0]` and continue to the next position on the left.
3. If the loop ends without finding an increase, return `res` (all digits set to `digits[0]`).

::tabs-start

```python
class Solution:
    def nextClosestTime(self, time: str) -> str:
        res = list(time)
        digits = sorted(time[:2] + time[3:])
        for i in (4, 3, 1, 0):
            if i == 4:
                limit = '9'
            elif i == 3:
                limit = '5'
            elif i == 1:
                limit = '3' if res[0] == '2' else '9'
            else:
                limit = '2'
            for d in digits:
                if res[i] < d <= limit:
                    res[i] = d
                    return "".join(res)
            res[i] = digits[0]
        return "".join(res)
```

```java
public class Solution {
    public String nextClosestTime(String time) {
        char[] res = time.toCharArray();
        char[] digits = {res[0], res[1], res[3], res[4]};
        Arrays.sort(digits);
        for (int i : new int[]{4, 3, 1, 0}) {
            char limit = i == 4 ? '9' : i == 3 ? '5' : i == 1 ? (res[0] == '2' ? '3' : '9') : '2';
            for (char d : digits) {
                if (d > res[i] && d <= limit) {
                    res[i] = d;
                    return new String(res);
                }
            }
            res[i] = digits[0];
        }
        return new String(res);
    }
}
```

```cpp
class Solution {
public:
    string nextClosestTime(string time) {
        string res = time;
        string digits = {res[0], res[1], res[3], res[4]};
        sort(digits.begin(), digits.end());
        for (int i : {4, 3, 1, 0}) {
            char limit = i == 4 ? '9' : i == 3 ? '5' : i == 1 ? (res[0] == '2' ? '3' : '9') : '2';
            for (char d : digits) {
                if (d > res[i] && d <= limit) {
                    res[i] = d;
                    return res;
                }
            }
            res[i] = digits[0];
        }
        return res;
    }
};
```

```javascript
class Solution {
    /**
     * @param {string} time
     * @return {string}
     */
    nextClosestTime(time) {
        const res = time.split('');
        const digits = [res[0], res[1], res[3], res[4]].sort();
        for (const i of [4, 3, 1, 0]) {
            let limit = '2';
            if (i === 4) {
                limit = '9';
            } else if (i === 3) {
                limit = '5';
            } else if (i === 1) {
                limit = res[0] === '2' ? '3' : '9';
            }
            for (const d of digits) {
                if (d > res[i] && d <= limit) {
                    res[i] = d;
                    return res.join('');
                }
            }
            res[i] = digits[0];
        }
        return res.join('');
    }
}
```

```csharp
public class Solution {
    public string NextClosestTime(string time) {
        char[] res = time.ToCharArray();
        char[] digits = { res[0], res[1], res[3], res[4] };
        Array.Sort(digits);
        foreach (int i in new[] { 4, 3, 1, 0 }) {
            char limit = i == 4 ? '9' : i == 3 ? '5' : i == 1 ? (res[0] == '2' ? '3' : '9') : '2';
            foreach (char d in digits) {
                if (d > res[i] && d <= limit) {
                    res[i] = d;
                    return new string(res);
                }
            }
            res[i] = digits[0];
        }
        return new string(res);
    }
}
```

```go
func nextClosestTime(time string) string {
    res := []byte(time)
    digits := []byte{res[0], res[1], res[3], res[4]}
    sort.Slice(digits, func(a, b int) bool { return digits[a] < digits[b] })
    for _, i := range []int{4, 3, 1, 0} {
        limit := byte('2')
        if i == 4 {
            limit = '9'
        } else if i == 3 {
            limit = '5'
        } else if i == 1 {
            if res[0] == '2' {
                limit = '3'
            } else {
                limit = '9'
            }
        }
        for _, d := range digits {
            if d > res[i] && d <= limit {
                res[i] = d
                return string(res)
            }
        }
        res[i] = digits[0]
    }
    return string(res)
}
```

```kotlin
class Solution {
    fun nextClosestTime(time: String): String {
        val res = time.toCharArray()
        val digits = charArrayOf(res[0], res[1], res[3], res[4]).sorted()
        for (i in intArrayOf(4, 3, 1, 0)) {
            val limit = when (i) {
                4 -> '9'
                3 -> '5'
                1 -> if (res[0] == '2') '3' else '9'
                else -> '2'
            }
            val d = digits.firstOrNull { it > res[i] && it <= limit }
            if (d != null) {
                res[i] = d
                return String(res)
            }
            res[i] = digits[0]
        }
        return String(res)
    }
}
```

```swift
class Solution {
    func nextClosestTime(_ time: String) -> String {
        var res = Array(time)
        let digits = [res[0], res[1], res[3], res[4]].sorted()
        for i in [4, 3, 1, 0] {
            var limit: Character = "2"
            if i == 4 {
                limit = "9"
            } else if i == 3 {
                limit = "5"
            } else if i == 1 {
                limit = res[0] == "2" ? "3" : "9"
            }
            let cur = res[i]
            if let d = digits.first(where: { $0 > cur && $0 <= limit }) {
                res[i] = d
                return String(res)
            }
            res[i] = digits[0]
        }
        return String(res)
    }
}
```

```rust
impl Solution {
    pub fn next_closest_time(time: String) -> String {
        let mut res = time.into_bytes();
        let mut digits = vec![res[0], res[1], res[3], res[4]];
        digits.sort();
        for i in [4, 3, 1, 0] {
            let limit = match i {
                4 => b'9',
                3 => b'5',
                1 => {
                    if res[0] == b'2' {
                        b'3'
                    } else {
                        b'9'
                    }
                }
                _ => b'2',
            };
            let cur = res[i];
            if let Some(&d) = digits.iter().find(|&&d| d > cur && d <= limit) {
                res[i] = d;
                return String::from_utf8(res).unwrap();
            }
            res[i] = digits[0];
        }
        String::from_utf8(res).unwrap()
    }
}
```

```typescript
class Solution {
    /**
     * @param {string} time
     * @return {string}
     */
    nextClosestTime(time: string): string {
        const res = time.split('');
        const digits = [res[0], res[1], res[3], res[4]].sort();
        for (const i of [4, 3, 1, 0]) {
            let limit = '2';
            if (i === 4) {
                limit = '9';
            } else if (i === 3) {
                limit = '5';
            } else if (i === 1) {
                limit = res[0] === '2' ? '3' : '9';
            }
            for (const d of digits) {
                if (d > res[i] && d <= limit) {
                    res[i] = d;
                    return res.join('');
                }
            }
            res[i] = digits[0];
        }
        return res.join('');
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(1)$
- Space complexity: $O(1)$

> The time always has exactly four digits, so every loop runs a fixed number of times.

---

## Common Pitfalls

### Negative Remainders When Wrapping Across Midnight

In languages like Java, C++, JavaScript, Go, and Rust, `(h * 60 + m - cur) % (24 * 60)` evaluates to a negative number whenever the candidate time is earlier in the day than `cur` (meaning it occurs tomorrow). Add `24 * 60` before taking the modulo so next-day wrap-around durations stay positive in `[0, 1439]`.

### Allowing `elapsed == 0` or Mishandling All-Identical Digits

The result must be strictly after `time`, except that the same time 24 hours later is valid when no other time exists (such as `"00:00"` or `"11:11"`). Allowing `elapsed == 0` wrongly returns the input immediately for every test case, whereas forgetting to default `best = cur` with `bestElapsed = 1440` fails when all four digits are identical.

### Wrong Upper Bound on the Hour's Ones Digit (`res[1]`)

In the greedy approach, index `1` can be up to `'9'` when `res[0]` is `'0'` or `'1'`, but is capped at `'3'` when `res[0] == '2'` so hours `24` through `29` are rejected. Also make sure every position to the right of the incremented index is reset to `digits[0]`, not left at its original value.
