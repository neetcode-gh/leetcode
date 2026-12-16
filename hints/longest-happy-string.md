<br>
<details class="hint-accordion">
    <summary>Recommended Time & Space Complexity</summary>
    <p><code>O(a + b + c)</code> time and <code>O(1)</code> extra space beyond the output.</p>
</details>

<br>
<details class="hint-accordion">
    <summary>Hint 1</summary>
    <p>Which letter would be hardest to use up if you saved it for the end?</p>
</details>

<br>
<details class="hint-accordion">
    <summary>Hint 2</summary>
    <p>Try the most abundant remaining letter unless it would make three in a row.</p>
</details>

<br>
<details class="hint-accordion">
    <summary>Hint 3</summary>
    <p>When blocked, use the most abundant alternative once, then reconsider all three counts. Stop when no legal letter remains, even if some copies are unused.</p>
</details>
