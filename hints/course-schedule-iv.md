<br>
<details class="hint-accordion">
    <summary>Recommended Time & Space Complexity</summary>
    <p><code>O(n³ + q)</code> time and <code>O(n²)</code> extra space for n courses and q queries.</p>
</details>

<br>
<details class="hint-accordion">
    <summary>Hint 1</summary>
    <p>If course A must precede B, and B must precede C, what can you infer about A and C?</p>
</details>

<br>
<details class="hint-accordion">
    <summary>Hint 2</summary>
    <p>Build a boolean table of prerequisite relationships. A pair <code>[a, b]</code> sets the entry from <code>a</code> to <code>b</code>.</p>
</details>

<br>
<details class="hint-accordion">
    <summary>Hint 3</summary>
    <p>Try each course as an intermediate in the outer loop. Whenever <code>i</code> reaches that course and it reaches <code>j</code>, mark <code>i</code> as a prerequisite of <code>j</code>. Then answer each query by lookup.</p>
</details>
