<br>
<details class="hint-accordion">
    <summary>Recommended Time & Space Complexity</summary>
    <p><code>O(n)</code> time and <code>O(1)</code> extra space.</p>
</details>

<br>
<details class="hint-accordion">
    <summary>Hint 1</summary>
    <p>Compare <code>VI</code> and <code>IV</code>. What changes about the contribution of the smaller symbol?</p>
</details>

<br>
<details class="hint-accordion">
    <summary>Hint 2</summary>
    <p>A symbol immediately before a larger one is subtractive in a valid Roman numeral.</p>
</details>

<br>
<details class="hint-accordion">
    <summary>Hint 3</summary>
    <p>Map symbols to values. Subtract the current value when it is smaller than the next one, and add it otherwise. The final symbol is always added.</p>
</details>
