<br>
<details class="hint-accordion">
    <summary>Recommended Time & Space Complexity</summary>
    <p><code>O(n)</code> expected time and <code>O(n)</code> extra space.</p>
</details>

<br>
<details class="hint-accordion">
    <summary>Hint 1</summary>
    <p>Two prefix sums differ by the sum of the values between them. What difference do you need?</p>
</details>

<br>
<details class="hint-accordion">
    <summary>Hint 2</summary>
    <p>If the sum so far is <code>s</code>, each earlier prefix equal to <code>s - k</code> gives a valid starting point.</p>
</details>

<br>
<details class="hint-accordion">
    <summary>Hint 3</summary>
    <p>Start with one occurrence of prefix zero. Add the frequency of <code>s - k</code> before recording <code>s</code> so an empty subarray never counts, even when <code>k = 0</code>.</p>
</details>
