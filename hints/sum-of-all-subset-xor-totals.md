<br>
<details class="hint-accordion">
    <summary>Recommended Time & Space Complexity</summary>
    <p><code>O(n)</code> time and <code>O(1)</code> extra space using fixed-width integers.</p>
</details>

<br>
<details class="hint-accordion">
    <summary>Hint 1</summary>
    <p>Look at just one bit of the subset XOR. Can it ever be on if every input has a zero there?</p>
</details>

<br>
<details class="hint-accordion">
    <summary>Hint 2</summary>
    <p>If an element has that bit set, pair each subset without that element with the same subset including it. Exactly one member of every pair has that bit set in its XOR.</p>
</details>

<br>
<details class="hint-accordion">
    <summary>Hint 3</summary>
    <p>The bitwise OR identifies every bit that can contribute. Each of those bits contributes in half of all subsets. How many subsets is that for <code>n</code> elements?</p>
</details>
