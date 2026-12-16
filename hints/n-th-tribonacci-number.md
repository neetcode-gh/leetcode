<br>
<details class="hint-accordion">
    <summary>Recommended Time & Space Complexity</summary>
    <p><code>O(n)</code> time and <code>O(1)</code> extra space.</p>
</details>

<br>
<details class="hint-accordion">
    <summary>Hint 1</summary>
    <p>How many previous terms do you need for one new Tribonacci number?</p>
</details>

<br>
<details class="hint-accordion">
    <summary>Hint 2</summary>
    <p>Start with <code>0, 1, 1</code>. Handle requests for those initial terms before entering the loop.</p>
</details>

<br>
<details class="hint-accordion">
    <summary>Hint 3</summary>
    <p>Compute the sum of all three values before changing any of them. Drop the oldest value, shift the other two forward, and put the sum in the newest slot.</p>
</details>
