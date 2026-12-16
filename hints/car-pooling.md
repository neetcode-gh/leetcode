<br>
<details class="hint-accordion">
    <summary>Recommended Time & Space Complexity</summary>
    <p><code>O(n + R)</code> time and <code>O(R)</code> space for n trips and R possible stops.</p>
</details>

<br>
<details class="hint-accordion">
    <summary>Hint 1</summary>
    <p>The passenger count changes only at pickups and drop-offs. What happens when both occur at the same location?</p>
</details>

<br>
<details class="hint-accordion">
    <summary>Hint 2</summary>
    <p>Record each trip as a positive change at its start and a negative change at its end.</p>
</details>

<br>
<details class="hint-accordion">
    <summary>Hint 3</summary>
    <p>Accumulate the net changes in location order. Check capacity after applying each stop's combined change so seats freed there can be reused.</p>
</details>
