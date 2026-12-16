<br>
<details class="hint-accordion">
    <summary>Recommended Time & Space Complexity</summary>
    <p><code>O(n log(S + 1))</code> time and <code>O(1)</code> extra space for total weight S.</p>
</details>

<br>
<details class="hint-accordion">
    <summary>Hint 1</summary>
    <p>What capacity is obviously too small for the heaviest package? What capacity would ship everything in one day?</p>
</details>

<br>
<details class="hint-accordion">
    <summary>Hint 2</summary>
    <p>For a trial capacity, load packages in their original order until the next one would overflow. Then start a new day.</p>
</details>

<br>
<details class="hint-accordion">
    <summary>Hint 3</summary>
    <p>Binary search between the heaviest weight and the total. If the trial needs at most the allowed days, keep that capacity and try smaller ones.</p>
</details>
