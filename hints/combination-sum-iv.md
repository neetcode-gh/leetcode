<br>
<details class="hint-accordion">
    <summary>Recommended Time & Space Complexity</summary>
    <p><code>O(target * n)</code> time and <code>O(target)</code> extra space for n choices.</p>
</details>

<br>
<details class="hint-accordion">
    <summary>Hint 1</summary>
    <p>The sequences <code>[1, 2]</code> and <code>[2, 1]</code> count separately. How do their last choices differ?</p>
</details>

<br>
<details class="hint-accordion">
    <summary>Hint 2</summary>
    <p>Group sequences by their last number. If the last choice is <code>x</code>, the preceding choices must total <code>sum - x</code>.</p>
</details>

<br>
<details class="hint-accordion">
    <summary>Hint 3</summary>
    <p>Start with one way to make zero, the empty sequence. Loop over increasing sums on the outside. For each sum add the counts for every possible last choice that fits.</p>
</details>
