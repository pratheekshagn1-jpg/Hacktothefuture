1.  **Define Structures:** Create structures for Patient (to hold ID,
    severity, times, and status) and Doctor (to hold name,
    specialization, and availability).

2.  **Open Files:** Open patients.csv for reading and submission.json
    for writing. Exit if either file fails to open.

3.  **Skip Header:** Read and discard the first line of the CSV file to
    skip the column headers.

4.  **Read Patient Data:** \* Loop through the CSV file line by line.

    -   Extract the patient\'s ID, severity, arrival time, treatment
        duration, and required specialization.

    -   Set the patient\'s treated status to \$0\$ (false).

    -   Increment the total patient count.

5.  **Initialize Doctors:** Hardcode three doctors into an array:
    \"Doctor_T\" (TRAUMA), \"Doctor_C\" (CARDIO), and \"Doctor_G\"
    (GENERAL). Set each doctor\'s initial available_time to \$0\$.

6.  **Set Timers:** Initialize a current_time variable to \$0\$ and a
    total_risk variable to \$0\$.

```{=html}
<!-- -->
```
7.  **Check Completion:** Loop continuously as long as there is at least
    one patient whose treated status is \$0\$.

8.  **Iterate Doctors:** For the current time step, check each doctor in
    the array one by one.

9.  **Check Availability:** If the doctor\'s available_time is less than
    or equal to current_time, they are free to take a patient.

10. **Select the Best Patient:** Call the select_patient function for
    the available doctor:

    -   Loop through all patients.

    -   Ignore patients who are already treated or haven\'t arrived yet
        (\$Arrival \> Current\\\_Time\$).

    -   Check compatibility: The patient\'s required specialization must
        match the doctor\'s, **OR** the doctor\'s specialization must be
        \"GENERAL\".

    -   Calculate wait time: \$Waiting = Current\\\_Time - Arrival\$.

    -   Calculate priority score: \$Priority = Severity \\times
        Waiting\$.

    -   Select the compatible patient with the highest priority score.

11. **Assign Treatment:** If a valid patient was found:

    -   Record the start_time (which is the current_time).

    -   Calculate the end_time (\$Current\\\_Time +
        Treatment\\\_Duration\$).

    -   Update the doctor\'s available_time to match this end_time.

    -   Mark the patient as treated (\$1\$) and store the doctor\'s
        name.

    -   Calculate the risk for this patient (\$Severity \\times
        Waiting\$) and add it to total_risk.

12. **Advance Time:** Once all doctors have been checked for the current
    minute, increment current_time by \$1\$.

```{=html}
<!-- -->
```
13. **Format JSON:** Print the opening brackets for a JSON array to both
    the terminal and submission.json.

14. **Output Patient Records:** Loop through the array of treated
    patients:

    -   Print their ID, assigned doctor, start time, and end time in
        JSON format.

    -   Add commas between entries (skipping the comma on the final
        patient).

15. **Output Total Risk:** Print the final accumulated total_risk
    integer at the bottom of the JSON structure.

16. **Cleanup:** Close the file pointers and terminate the program.
