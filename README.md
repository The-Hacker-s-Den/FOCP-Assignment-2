# The Sealed Diary

**Detecting Tampering with Chained Checksums**

**CS-110: Fundamentals of Computer Programming — Assignment 02**

NUST Islamabad · SEECS · BESE-17 A · 29 November 2026

**Instructor:** Dr. Momina Moetesum

**CLO 2:** Solve given real-world problem by applying appropriate programming concepts and techniques.

Github Repo Link: <https://github.com/The-Hacker-s-Den/FOCP-Assignment-2>

## 1. Project overview

The Sealed Diary is a menu-driven C++ console application that demonstrates data integrity using chained checksums. It stores up to ten diary entries in parallel arrays. Every entry has a date and time, text, a numerical seal and a link to the previous entry's seal. Verification detects inconsistencies and reports the first affected entry and the reason for failure. The application is an educational demonstration, not a secure personal diary.

## 2. Features and usage

| Option | Function        | Purpose                                                                                  |
|--------|-----------------|------------------------------------------------------------------------------------------|
| 1      | Add Entry       | Append a nonempty entry in sequence; reject additions when full.                         |
| 2      | Display Entries | Show entry number, date, time, text and both seals.                                      |
| 3      | Verify Entries  | Check the stored links and recomputed checksums.                                         |
| 4      | Tamper Entry    | Modify an existing entry; optionally re-seal it or update the next link for experiments. |
| 5      | Seed Value      | Display the fixed group seed and three sample seals.                                     |
| 6      | Exit            | Close the application.                                                                   |
| 7      | Credits         | Display the developers and course information.                                           |
| 8      | Help            | Display usage instructions.                                                              |

## 3. Build and run

- Requirements: Windows, a C++11 or later compiler with Windows API support (Microsoft Visual Studio recommended).

- Create or open a C++ Console App project in Visual Studio and add the supplied .cpp file. If the project requires precompiled headers, disable that setting for this source file.

- Build the solution, then run it with Ctrl+F5. Select a numbered menu option and follow the prompts.

- The program loads four sample entries on startup. To run the manual T1 test from an empty diary, temporarily comment out the fill_entries(...) call and the following loop initializing previous seals in main().

- No external libraries or database are required. Entries are stored in memory and changes are lost when the program exits.

## 4. Data storage and implementation

| Component           | Purpose                                                    |
|---------------------|------------------------------------------------------------|
| DATEE dates\[MAX\]  | Date and time of each entry.                               |
| string texts\[MAX\] | Entry contents; empty string indicates an unused position. |
| actual_seals\[MAX\] | Stored numerical seals.                                    |
| seals\[MAX\]        | Recomputed seals used during verification.                 |
| prevSeals\[MAX\]    | Stored previous-entry seal links.                          |
| MAX                 | Fixed capacity of 10.                                      |

The fixed group seed is calculated from the last four digits of the three members' registration numbers: 6378 + 4654 + 1944 = 12976.

### Seal algorithm (Task 1)

The algorithm starts with an unsigned integer result of zero. For every character at position j, it adds the character's numeric value multiplied by (j + 1), plus the group seed.

```cpp
unsigned int generateSeal(string text, unsigned int seed_value) {
    unsigned int result = 0;
    for (int j = 0; j < text.length(); j++) {
        result += (text[j] * (j + 1)) + seed_value;
    }
    return result;
}
```

| Input | Expected seal |
|-------|---------------|
| Hello | 66465         |
| Hellp | 66470         |
| hello | 66497         |

The same nonempty input and seed produce the same seal. Changing the final character or capitalization changes the seal in these examples. The function is seed-dependent for these inputs, but the differences are small and collisions are possible; it is not a cryptographic hash.
### Preliminary Test — Seal Generation (Task 1)

The three strings produce different seals despite having only minor differences in their characters. Changing the last character or changing the capitalization affects the numerical checksum. The algorithm is deterministic, meaning that identical input and seed values always produce the same seal.

![Seal generation demonstration](media/image2.png)


### Adding and displaying entries (Task 2)

write_diary() validates capacity, index and nonempty text, captures the current date and time, and computes only the new entry's seal. dateToString() serializes the date. display_entries() shows all occupied records. The first entry uses previous seal 0; every later entry uses the stored seal of its predecessor.

```cpp
string combined = dateToString(dates[index])
    + texts[index] + to_string(prevSeals[index]);
actual_seals[index] = generateSeal(combined, seed_value);
```

### Verification (Task 3)

verify_diary() walks through the occupied entries in order. First it checks whether the stored previous seal equals the preceding stored current seal (or zero for the first entry). Then it recomputes the entry's seal using the stored date, text and previous seal. If either check fails, it prints the entry number and reason and returns false immediately. If every entry passes, it returns true.

### Tampering and chain effect (Task 4)

tamper_entry() validates the chosen existing entry and replaces only its text, retaining its date. The user can leave the old seal unchanged, recalculate only that entry's seal, or also update the following entry's previous-seal link.

If entry 2 is modified without re-sealing, its stored checksum normally differs from the recomputed one. If entry 2 is re-sealed, entry 3 may fail because its previous-seal link still references the old seal. Updating entry 3's previous seal repairs that link but changes the input to its own checksum, which may still fail. Verification stops at the first inconsistency. This demonstrates the chain effect; it does not guarantee detection of every possible modification.

## 5. Test cases and evidence

The following test cases were executed to evaluate the functionality, integrity verification, tamper detection and input validation of the Sealed Diary application. The actual results were compared with the expected results and documented through screenshots. All compulsory test cases produced the expected outcomes.

| Test ID           | Input / Action                                                                                          | Expected Result                                                               | Actual Result                                                             | Status |
|-------------------|---------------------------------------------------------------------------------------------------------|-------------------------------------------------------------------------------|---------------------------------------------------------------------------|--------|
| T1                | Manually add four diary entries and select Verify.                                                      | All four entries should pass integrity verification.                          | All four entries were reported intact. Diary verification was successful. | Pass   |
| T2                | Modify entry 2 to I skipped my C++ class. without recalculating its seal.                               | Seal mismatch should be detected at entry 2.                                  | Entry 2: Seal Mismatch! Tampering detected.                               | Pass   |
| T3                | Modify entry 2 to I studied python instead of c++. Recalculate its seal without updating the next link. | Broken previous-seal link should be detected at entry 3.                      | Entries 1 and 2 passed verification. Entry 3: Broken Previous Seal Link!  | Pass   |
| T4(A)             | Fill all ten entries and attempt to add another entry.                                                  | The program should reject the eleventh addition.                              | The diary is full! Cannot add more entries.                               | Pass   |
| T4(B)             | Enter 99 as the main menu choice.                                                                       | The program should reject the invalid option.                                 | Invalid choice. Please try again.                                         | Pass   |
| T4(C)             | Select Tamper Entry and enter index 11.                                                                 | The program should reject the invalid entry index.                            | Invalid entry number. Exiting to main menu.                               | Pass   |
| T4(D)             | Enter abc as the main menu choice.                                                                      | Non-numeric input should be rejected.                                         | Invalid choice. Please try again.                                         | Pass   |
| Additional Task 4 | Re-seal entry 2 and update entry 3's previous-seal link.                                                | The link should be repaired, but entry 3's checksum should fail verification. | Entry 3: Seal Mismatch! Tampering detected.                               | Pass   |
### T1 — Add four entries, then Verify

Temporarily disable the fill_entries() call and its associated previous-seal initialization loop in main() so that the diary starts empty. Check whether correctly added and sealed entries pass integrity verification. All entries pass verification because their stored seals match the recalculated seals and their previous-seal links are correctly established.

![T1 adding fourth entry](media/image3.png)


![T1 display four entries](media/image4.png)


![T1 successful verification](media/image5.png)

### T2 — Tamper with the text of entry 2, then Verify

Check whether the system detects unauthorized modification of an entry. The text of entry 2 was modified, but its original seal remained unchanged. During verification, the recalculated seal differs from the stored seal, resulting in a seal mismatch.

![T2 text modification](media/image6.png)


![T2 seal mismatch](media/image7.png)


### T3 — Tamper with entry 2 and re-seal only that entry

Demonstrate that recalculating a modified entry's seal does not necessarily hide tampering because the subsequent entry depends on its original seal. Entry 2 passes verification because its seal has been recalculated using the modified text. However, entry 3 still stores the old seal of entry 2 as its previous seal. Therefore, the previous-seal link verification fails.

![T3 individual resealing](media/image8.png)


![T3 broken link](media/image9.png)

### Additional Test — Update the next entry's previous seal

Updating the previous seal of entry 3 repairs the broken link. However, the current seal of entry 3 was originally calculated using the old previous seal. Consequently, its stored seal no longer matches the recalculated seal, and tampering remains detectable.

![Additional experiment link update](media/image10.png)


![Additional experiment seal mismatch](media/image11.png)

### T4 — Full diary and invalid input
### T4(A) — Attempt to add an eleventh entry

The program rejects additional entries when the maximum capacity of ten entries is reached, preventing out-of-bounds array access.

![T4 adding tenth entry](media/image12.png)


![T4 display entries part one](media/image13.png)


![T4 display entries part two](media/image14.png)


![T4 diary full](media/image15.png)

### T4(B) — Invalid menu option

Since 99 does not correspond to any valid switch case, the default case executes and displays an error message.

![T4 invalid numeric choice](media/image16.png)


### T4(C) — Invalid entry index

Entry 11 falls outside the valid array range. The program rejects the input without modifying any diary entries.

![T4 invalid index](media/image17.png)

### T4(D) — Non-numeric menu input

This tests the cin.clear() and cin.ignore() improvement. The program detects the input failure, resets the error flag using cin.clear(), discards the incorrect input using cin.ignore() and returns zero to trigger the default switch case.

![T4 nonnumeric choice](media/image18.png)

### Credits Screen:

![Credits screen](media/image19.png)

### Help Screen:

![Help screen](media/image20.png)


## 6. Limitations

The checksum algorithm is arithmetic-based and susceptible to collisions. It does not encrypt entries, authenticate users or prevent a person with unrestricted write access from recomputing the entire chain. The current implementation is Windows-specific and uses temporary memory rather than permanent storage. Although the system handles invalid menu choices, non-numeric menu input and out-of-range entry indices, it is intended primarily for educational purposes rather than real-world cryptographic security.

## 7. Developers and contribution table

| Member | Registration number | Functions contributed |
|---|---|---|
| Shaheer Ahmad Mirza | 586378 | Developed the initial program structure and starter files, implemented the diary seal generation and seed configuration mechanism, designed the seed prompt banner, and established the foundational structure of the application. |
| Rameen Arjmand | 584654 | Developed the write_diary() and tamper_entry() functions, implemented chained checksums and previous-seal linking, enhanced integrity verification and tamper detection, implemented individual re-sealing and the chain-link experiment, developed and integrated the credits() and help() functions, improved input validation, and refined console output formatting. |
| Hania Nauman | 591944 | Developed the display_entries() function for displaying stored diary entries, implemented the initial verify_diary() function for integrity checking, developed and integrated the main menu, established menu-driven function execution, and contributed to the initial diary verification mechanism. |

## 8. Conclusion

The Sealed Diary successfully demonstrates the concept of data integrity through chained checksums. The application implements deterministic seal generation, sequential entry management, previous-seal linking, integrity verification and tampering detection using fundamental C++ programming concepts. All compulsory test cases produced the expected results, demonstrating the application's ability to detect modified entries, identify broken seal links and reject invalid inputs. The additional tampering experiment further demonstrates that repairing a broken link does not necessarily restore the integrity of the chain. Overall, the project fulfils the assignment requirements and provides a practical understanding of checksum-based tamper detection.
