<br>
<details class="hint-accordion">
    <summary>Recommended Time & Space Complexity</summary>
    <p><code>O(n + m log(m + 1) + m log(n + 1))</code> time and <code>O(n + m)</code> space for n rooms and m meetings.</p>
</details>

<br>
<details class="hint-accordion">
    <summary>Hint 1</summary>
    <p>Sort by original start time. Which room do you prefer when several are free? What if every room is occupied?</p>
</details>

<br>
<details class="hint-accordion">
    <summary>Hint 2</summary>
    <p>Use a min-heap of free room numbers and another of busy rooms ordered by finish time, then room number. Release all rooms finishing by the meeting's start.</p>
</details>

<br>
<details class="hint-accordion">
    <summary>Hint 3</summary>
    <p>If no room is free, take the earliest finishing one and add the meeting's original duration to that finish time. Count uses per room and break final ties by the smallest index.</p>
</details>
