# Semester 5 coursework at IIIT Vadodara

Study guides, worked examples and lab programs for five computer science subjects. Each subject has a `notes/` folder. The four subjects with programming exercises also have a `labs/` folder.

| Subject | Start here | Practice |
| --- | --- | --- |
| Artificial Intelligence | [Theory guide](artificial-intelligence/notes/theory-explained.pdf) · [Formula sheet](artificial-intelligence/notes/formula-sheet.pdf) | [Worked questions](artificial-intelligence/notes/worked-questions.pdf) · [Labs](artificial-intelligence/labs/) |
| Computer Networks | [Revision sheet](computer-networks/notes/cheat-sheet.pdf) | [Worked papers](computer-networks/notes/) · [Labs](computer-networks/labs/) |
| Cryptography | [Pre-midterm numericals](cryptography/notes/pre-mid-numericals.pdf) · [Post-midterm guide](cryptography/notes/post-mid-from-zero.pdf) | [Revision sheet](cryptography/notes/cheat-sheet.pdf) · [Labs](cryptography/labs/) |
| Formal Languages and Automata Theory | [Regular languages and automata](formal-languages/notes/pre-mid-from-zero.pdf) · [Grammars and computability](formal-languages/notes/post-mid-from-zero.pdf) | [Worked paper](formal-languages/notes/end-sem-paper-solved.pdf) · [Revision sheet](formal-languages/notes/cheat-sheet.pdf) |
| Operating Systems | [Quick revision](operating-systems/notes/quick-revision.pdf) · [Memory and deadlocks](operating-systems/notes/post-mid-refined-study.pdf) | [Practice questions](operating-systems/notes/practice-questions.pdf) · [Labs](operating-systems/labs/) |

## Run a lab

Run each example from the repository root on Linux. The commands below use Python 3, GCC and Make.

**Graph search** compares search strategies on the eight-puzzle.

```bash
python3 artificial-intelligence/labs/lab-01/search_lab.py --problem eight
```

**CPU scheduling** runs round robin on the included task list.

```bash
cd operating-systems/labs/lab-04
make
./q04_round_robin tasks.txt
```

**Error detection** demonstrates CRC and checksums.

```bash
python3 computer-networks/labs/assignment/q1_crc_checksum.py
```

## Lab notes

- The [Bayesian network exercise](artificial-intelligence/labs/lab-04/) uses synthetic grades. The [decision tree exercise](artificial-intelligence/labs/lab-07/) includes the UCI Wine dataset and its citation.
- The [clustering lab](artificial-intelligence/labs/lab-05/) has its own Python requirements. For the [bandit](artificial-intelligence/labs/lab-09/) and [value iteration](artificial-intelligence/labs/lab-10/) labs, install NumPy, SciPy and Matplotlib, then run `./run.sh` in the lab directory.
- For [TCP and UDP](computer-networks/labs/assignment/), start the server first and run the matching client in another terminal. Both use localhost.
- The [file deletion exercise](operating-systems/labs/assignment-02/q17_delete_old_files.sh) deletes files older than seven days. Use a temporary directory with disposable files.
- The cryptography programs are classroom examples. Use established libraries to protect real data.
