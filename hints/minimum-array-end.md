<br>
<details class="hint-accordion">
    <summary>Recommended Time & Space Complexity</summary>
    <p><code>O(log(n + 1) + log(x + 1))</code> time and <code>O(1)</code> extra space using fixed-width integers.</p>
</details>

<br>
<details class="hint-accordion">
    <summary>Hint 1</summary>
    <p>Which bits must be set in every element for the final AND to equal <code>x</code>? What is the smallest possible first element?</p>
</details>

<br>
<details class="hint-accordion">
    <summary>Hint 2</summary>
    <p>Treat the zero bits of <code>x</code> as free positions. For <code>x = 5</code>, the first four possibilities are 5, 7, 13 and 15.</p>
</details>

<br>
<details class="hint-accordion">
    <summary>Hint 3</summary>
    <p>Start counting at zero. To get the nth value directly, place the bits of <code>n - 1</code> from low to high into the zero positions of <code>x</code>, leaving every original one intact. Use a wide enough integer.</p>
</details>
