<br>
<details class="hint-accordion">
    <summary>Recommended Time & Space Complexity</summary>
    <p><code>O(n)</code> time and <code>O(1)</code> extra space.</p>
</details>

<br>
<details class="hint-accordion">
    <summary>Hint 1</summary>
    <p>Write down the signs of consecutive comparisons. Where can the alternating run continue?</p>
</details>

<br>
<details class="hint-accordion">
    <summary>Hint 2</summary>
    <p>Track two lengths for subarrays ending here, one ending in a rise and the other in a fall.</p>
</details>

<br>
<details class="hint-accordion">
    <summary>Hint 3</summary>
    <p>On a rise, extend the previous falling length and reset the falling length to one. Reverse the roles on a fall. Equal values reset both to one. Keep the largest length seen.</p>
</details>
