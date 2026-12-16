<br>
<details class="hint-accordion">
    <summary>Recommended Time & Space Complexity</summary>
    <p><code>O(n)</code> worst-case time and <code>O(1)</code> extra space.</p>
</details>

<br>
<details class="hint-accordion">
    <summary>Hint 1</summary>
    <p>A rotation usually leaves one sorted half. What can you infer when both endpoints and the middle are identical?</p>
</details>

<br>
<details class="hint-accordion">
    <summary>Hint 2</summary>
    <p>Check the midpoint for a match first. If all three values agree after that check, both endpoints are safe to discard.</p>
</details>

<br>
<details class="hint-accordion">
    <summary>Hint 3</summary>
    <p>Otherwise identify a sorted half by comparing its endpoint with the midpoint. Keep it only if its range can contain the target. Repeated ties can force a linear scan.</p>
</details>
