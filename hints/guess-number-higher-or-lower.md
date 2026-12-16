<br>
<details class="hint-accordion">
    <summary>Recommended Time & Space Complexity</summary>
    <p><code>O(log n)</code> calls and <code>O(1)</code> extra space.</p>
</details>

<br>
<details class="hint-accordion">
    <summary>Hint 1</summary>
    <p>Which guess rules out about half of the remaining possibilities even when it misses?</p>
</details>

<br>
<details class="hint-accordion">
    <summary>Hint 2</summary>
    <p>The API tells you how your guess compares with the secret number. A result of <code>-1</code> means you guessed too high.</p>
</details>

<br>
<details class="hint-accordion">
    <summary>Hint 3</summary>
    <p>Search the inclusive range 1 through <code>n</code>. Call <code>guess</code> once per midpoint. Return on zero, discard the upper half on <code>-1</code> and the lower half on <code>1</code>, including the failed guess.</p>
</details>
