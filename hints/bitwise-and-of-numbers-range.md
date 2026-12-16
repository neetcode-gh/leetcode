<br>
<details class="hint-accordion">
    <summary>Recommended Time & Space Complexity</summary>
    <p><code>O(b)</code> time and <code>O(1)</code> extra space for b bits.</p>
</details>

<br>
<details class="hint-accordion">
    <summary>Hint 1</summary>
    <p>A bit survives the AND only if it stays set throughout the entire interval. Look at the endpoints in binary.</p>
</details>

<br>
<details class="hint-accordion">
    <summary>Hint 2</summary>
    <p>At the highest position where the endpoints differ, the range crosses a boundary where all lower bits become zero.</p>
</details>

<br>
<details class="hint-accordion">
    <summary>Hint 3</summary>
    <p>Shift both endpoints right together until they agree. Count the shifts and move the common prefix left by that count to restore the original positions.</p>
</details>
