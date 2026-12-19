## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Basic Math / Rates** - Converting how fast each hand moves into degrees per minute
- **Modular Arithmetic** - Treating `12` as `0` on a circular dial
- **Floating Point vs. Integer Arithmetic** - Knowing when to avoid fractions by changing the unit

---

## 1. Compute Each Hand's Angle

### Intuition

Measure both hands as angles clockwise from the `12` mark. A full turn is `360` degrees.

The minute hand turns `360` degrees in `60` minutes, so it sits at `minutes * 6` degrees. The hour hand turns `360` degrees in `12` hours, which is `30` degrees per hour, and it keeps moving during the hour: `30` degrees per `60` minutes is `0.5` degrees per minute. So it sits at `(hour % 12) * 30 + minutes * 0.5` degrees. The `% 12` makes hour `12` sit at `0`.

The gap between the two angles is `diff = |hourAngle - minuteAngle|`. That is one way around the dial, and the other way is `360 - diff`. The answer is the smaller of the two.

### Algorithm

1. Compute `hourAngle = (hour % 12) * 30 + minutes * 0.5`.
2. Compute `minuteAngle = minutes * 6`.
3. Let `diff = |hourAngle - minuteAngle|`.
4. Return `min(diff, 360 - diff)`.

::tabs-start

```python
class Solution:
    def angleClock(self, hour: int, minutes: int) -> float:
        hour_angle = (hour % 12) * 30 + minutes * 0.5
        minute_angle = minutes * 6
        diff = abs(hour_angle - minute_angle)
        return min(diff, 360 - diff)
```

```java
public class Solution {
    public double angleClock(int hour, int minutes) {
        double hourAngle = (hour % 12) * 30 + minutes * 0.5;
        double minuteAngle = minutes * 6;
        double diff = Math.abs(hourAngle - minuteAngle);
        return Math.min(diff, 360 - diff);
    }
}
```

```cpp
class Solution {
public:
    double angleClock(int hour, int minutes) {
        double hourAngle = (hour % 12) * 30 + minutes * 0.5;
        double minuteAngle = minutes * 6;
        double diff = abs(hourAngle - minuteAngle);
        return min(diff, 360 - diff);
    }
};
```

```javascript
class Solution {
    /**
     * @param {number} hour
     * @param {number} minutes
     * @return {number}
     */
    angleClock(hour, minutes) {
        const hourAngle = (hour % 12) * 30 + minutes * 0.5;
        const minuteAngle = minutes * 6;
        const diff = Math.abs(hourAngle - minuteAngle);
        return Math.min(diff, 360 - diff);
    }
}
```

```csharp
public class Solution {
    public double AngleClock(int hour, int minutes) {
        double hourAngle = (hour % 12) * 30 + minutes * 0.5;
        double minuteAngle = minutes * 6;
        double diff = Math.Abs(hourAngle - minuteAngle);
        return Math.Min(diff, 360 - diff);
    }
}
```

```go
func angleClock(hour int, minutes int) float64 {
    hourAngle := float64(hour%12*30) + float64(minutes)*0.5
    minuteAngle := float64(minutes * 6)
    diff := math.Abs(hourAngle - minuteAngle)
    return math.Min(diff, 360-diff)
}
```

```kotlin
class Solution {
    fun angleClock(hour: Int, minutes: Int): Double {
        val hourAngle = (hour % 12) * 30 + minutes * 0.5
        val minuteAngle = minutes * 6.0
        val diff = Math.abs(hourAngle - minuteAngle)
        return minOf(diff, 360 - diff)
    }
}
```

```swift
class Solution {
    func angleClock(_ hour: Int, _ minutes: Int) -> Double {
        let hourAngle = Double((hour % 12) * 30) + Double(minutes) * 0.5
        let minuteAngle = Double(minutes * 6)
        let diff = abs(hourAngle - minuteAngle)
        return min(diff, 360 - diff)
    }
}
```

```rust
impl Solution {
    pub fn angle_clock(hour: i32, minutes: i32) -> f64 {
        let hour_angle = ((hour % 12) * 30) as f64 + minutes as f64 * 0.5;
        let minute_angle = (minutes * 6) as f64;
        let diff = (hour_angle - minute_angle).abs();
        diff.min(360.0 - diff)
    }
}
```

```typescript
class Solution {
    /**
     * @param {number} hour
     * @param {number} minutes
     * @return {number}
     */
    angleClock(hour: number, minutes: number): number {
        const hourAngle = (hour % 12) * 30 + minutes * 0.5;
        const minuteAngle = minutes * 6;
        const diff = Math.abs(hourAngle - minuteAngle);
        return Math.min(diff, 360 - diff);
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(1)$
- Space complexity: $O(1)$

---

## 2. Integer Units of Half a Degree

### Intuition

The only fraction in the first approach is the hour hand's `0.5` degrees per minute. If we measure angles in half-degrees instead, every position becomes a whole number: the dial has `720` half-degree units, the hour hand moves `1` unit per minute and `60` units per hour, and the minute hand moves `12` units per minute.

Then the hour hand is at `(hour % 12) * 60 + minutes` and the minute hand at `minutes * 12`. We do the whole comparison with integers, taking the smaller of `diff` and `720 - diff`, and divide by `2` once at the end to get degrees. The only floating-point step is that final division.

### Algorithm

1. Compute `hourUnits = (hour % 12) * 60 + minutes`.
2. Compute `minuteUnits = minutes * 12`.
3. Let `diff = |hourUnits - minuteUnits|`.
4. Let `best = min(diff, 720 - diff)`.
5. Return `best / 2` as a floating-point number.

::tabs-start

```python
class Solution:
    def angleClock(self, hour: int, minutes: int) -> float:
        hour_units = (hour % 12) * 60 + minutes
        minute_units = minutes * 12
        diff = abs(hour_units - minute_units)
        return min(diff, 720 - diff) / 2
```

```java
public class Solution {
    public double angleClock(int hour, int minutes) {
        int hourUnits = (hour % 12) * 60 + minutes;
        int minuteUnits = minutes * 12;
        int diff = Math.abs(hourUnits - minuteUnits);
        return Math.min(diff, 720 - diff) / 2.0;
    }
}
```

```cpp
class Solution {
public:
    double angleClock(int hour, int minutes) {
        int hourUnits = (hour % 12) * 60 + minutes;
        int minuteUnits = minutes * 12;
        int diff = abs(hourUnits - minuteUnits);
        return min(diff, 720 - diff) / 2.0;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number} hour
     * @param {number} minutes
     * @return {number}
     */
    angleClock(hour, minutes) {
        const hourUnits = (hour % 12) * 60 + minutes;
        const minuteUnits = minutes * 12;
        const diff = Math.abs(hourUnits - minuteUnits);
        return Math.min(diff, 720 - diff) / 2;
    }
}
```

```csharp
public class Solution {
    public double AngleClock(int hour, int minutes) {
        int hourUnits = (hour % 12) * 60 + minutes;
        int minuteUnits = minutes * 12;
        int diff = Math.Abs(hourUnits - minuteUnits);
        return Math.Min(diff, 720 - diff) / 2.0;
    }
}
```

```go
func angleClock(hour int, minutes int) float64 {
    hourUnits := (hour%12)*60 + minutes
    minuteUnits := minutes * 12
    diff := hourUnits - minuteUnits
    if diff < 0 {
        diff = -diff
    }
    if 720-diff < diff {
        diff = 720 - diff
    }
    return float64(diff) / 2.0
}
```

```kotlin
class Solution {
    fun angleClock(hour: Int, minutes: Int): Double {
        val hourUnits = (hour % 12) * 60 + minutes
        val minuteUnits = minutes * 12
        val diff = Math.abs(hourUnits - minuteUnits)
        return minOf(diff, 720 - diff) / 2.0
    }
}
```

```swift
class Solution {
    func angleClock(_ hour: Int, _ minutes: Int) -> Double {
        let hourUnits = (hour % 12) * 60 + minutes
        let minuteUnits = minutes * 12
        let diff = abs(hourUnits - minuteUnits)
        return Double(min(diff, 720 - diff)) / 2.0
    }
}
```

```rust
impl Solution {
    pub fn angle_clock(hour: i32, minutes: i32) -> f64 {
        let hour_units = (hour % 12) * 60 + minutes;
        let minute_units = minutes * 12;
        let diff = (hour_units - minute_units).abs();
        diff.min(720 - diff) as f64 / 2.0
    }
}
```

```typescript
class Solution {
    /**
     * @param {number} hour
     * @param {number} minutes
     * @return {number}
     */
    angleClock(hour: number, minutes: number): number {
        const hourUnits = (hour % 12) * 60 + minutes;
        const minuteUnits = minutes * 12;
        const diff = Math.abs(hourUnits - minuteUnits);
        return Math.min(diff, 720 - diff) / 2;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(1)$
- Space complexity: $O(1)$

---

## Common Pitfalls

### Forgetting That the Hour Hand Moves

The hour hand does not sit exactly on the hour mark unless `minutes` is `0`. At `9:45` it is `22.5` degrees past `9`, not on it. Leaving out the `minutes * 0.5` term gives wrong answers for every time that is not on the hour.

### Dropping the Half Degree With Integer Division

In languages like Java, C++ or Go, writing the hour hand's movement as `minutes / 2` uses integer division and throws away the half degree. At `3:15` the hour hand is at `97.5` degrees, but integer division puts it at `97`, so the answer comes out as `7` instead of `7.5`. Multiply by `0.5` in floating point, or work in half-degree units as in the second approach.

### Returning the Larger Angle

The difference of the two angles can be more than `180` degrees, which is the long way around. Always return the minimum of `diff` and `360 - diff` (or `720 - diff` in half-degree units). For `12:59`, `diff` is `324.5` and the answer is `35.5`.
