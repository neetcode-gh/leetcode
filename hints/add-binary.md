<br>
<details class="hint-accordion">
    <summary>Recommended Time & Space Complexity</summary>
    <p><code>O(m + n)</code> time and space for strings of lengths m and n.</p>
</details>

<br>
<details class="hint-accordion">
    <summary>Hint 1</summary>
    <p>Add digits starting at the right, as you would on paper. How much can two bits and a carry sum to?</p>
</details>

<br>
<details class="hint-accordion">
    <summary>Hint 2</summary>
    <p>Treat an exhausted input as a zero. The sum modulo two is the next result bit.</p>
</details>

<br>
<details class="hint-accordion">
    <summary>Hint 3</summary>
    <p>Carry the integer quotient of the sum divided by two. Continue while either string has bits or there is a carry. Collect digits in reverse order and reverse them once.</p>
</details>
