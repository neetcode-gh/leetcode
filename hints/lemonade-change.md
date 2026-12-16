<br>
<details class="hint-accordion">
    <summary>Recommended Time & Space Complexity</summary>
    <p><code>O(n)</code> time and <code>O(1)</code> extra space.</p>
</details>

<br>
<details class="hint-accordion">
    <summary>Hint 1</summary>
    <p>Which bills can actually be used to make change for future customers?</p>
</details>

<br>
<details class="hint-accordion">
    <summary>Hint 2</summary>
    <p>A ten-dollar payment needs one five. A twenty needs either a ten and a five or three fives.</p>
</details>

<br>
<details class="hint-accordion">
    <summary>Hint 3</summary>
    <p>Prefer giving a ten and a five when possible. Saving fives preserves the ability to serve later tens. Track just the two useful bill counts and fail when neither way can pay the change.</p>
</details>
