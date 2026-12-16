<br>
<details class="hint-accordion">
    <summary>Recommended Time & Space Complexity</summary>
    <p><code>O(log n)</code> API calls and <code>O(1)</code> extra space with iterative searches.</p>
</details>

<br>
<details class="hint-accordion">
    <summary>Hint 1</summary>
    <p>At a position before the last index, what do the values there and one step to the right tell you about the peak?</p>
</details>

<br>
<details class="hint-accordion">
    <summary>Hint 2</summary>
    <p>Find the peak by binary search. On a rising slope the peak is farther right. On a falling slope it may be the current index.</p>
</details>

<br>
<details class="hint-accordion">
    <summary>Hint 3</summary>
    <p>Search the increasing side including the peak first, since you need the smallest index. Only then search the decreasing side with reversed comparisons. Reuse each fetched value within its iteration.</p>
</details>
