<br>
<details class="hint-accordion">
    <summary>Recommended Time & Space Complexity</summary>
    <p><code>O(n * S)</code> time and <code>O(S)</code> space for total weight S.</p>
</details>

<br>
<details class="hint-accordion">
    <summary>Hint 1</summary>
    <p>Smashing two stones leaves a difference. What if you wrote a final weight as the difference between two groups of original stones?</p>
</details>

<br>
<details class="hint-accordion">
    <summary>Hint 2</summary>
    <p>The closer one group's sum is to half the total, the smaller the difference. Which sums up to half can you form?</p>
</details>

<br>
<details class="hint-accordion">
    <summary>Hint 3</summary>
    <p>Start with only zero reachable. For each weight, update sums downward so you cannot reuse a stone. If <code>s</code> is the largest reachable sum at most half of <code>S</code>, the gap is <code>S - 2 * s</code>.</p>
</details>
