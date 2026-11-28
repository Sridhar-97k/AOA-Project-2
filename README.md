# Algorithms and Optimization — Project 2

This repository contains the implementation, experiments, tests, planning notes, and LaTeX report for Project 2 in Algorithms and Optimization.

The project studies two optimization problems drawn from practical settings:

1. **Student-to-course assignment:** maximize the number of students assigned to eligible courses while respecting course capacities. This problem is solved exactly by reducing it to a maximum-flow network and running Dinic's algorithm.
2. **Emergency facility placement:** select at most a given number of facilities to cover as many neighborhoods as possible. This problem is modeled as Set Cover and solved with a greedy heuristic.

The implementation is written in standard **C++17** and does not require external C++ libraries.

## Repository contents

```text
.
├── src/
│   ├── student_course_max_flow.cpp      # Dinic maximum-flow solution
│   ├── emergency_facility_greedy.cpp   # Greedy facility-placement solution
│   └── benchmark.cpp                   # Deterministic runtime benchmark
├── examples/
│   ├── student_course_input.txt        # Example flow input
│   └── facility_input.txt              # Example facility input
├── tests/
│   ├── README.md                       # Test descriptions and expected results
│   ├── capacity_limit_input.txt
│   ├── no_eligibility_input.txt
│   ├── multiple_options_input.txt
│   └── facility_infeasible_input.txt
├── report/
│   ├── report.tex                       # IEEE-style LaTeX source
│   ├── references.bib                   # Bibliography
│   ├── report.pdf                       # Compiled report
│   └── README.md                        # Report-specific instructions
├── benchmark_results.csv                # Recorded benchmark output
├── prompts.md                           # Project prompt and tool-use record
├── PROJECT_INSTRUCTIONS.md              # Assignment instructions
├── PHASE_*.md                           # Project planning and development phases
└── .gitignore
```

Compiled executables such as `.exe` files are intentionally ignored by Git. They can be regenerated using the commands below.

## Requirements

### C++ programs

- A compiler supporting C++17. The project was tested with `g++`/MinGW.
- PowerShell, Command Prompt, or a Unix-like shell for running commands.

### Report

- A LaTeX distribution with `pdflatex`.
- `bibtex` for bibliography processing.
- `pgfplots`, `listings`, `booktabs`, `amsmath`, `amssymb`, and `hyperref` LaTeX packages.

The C++ programs and report are independent: compiling the report is not required to build or run the algorithms.

## Building the programs

From the repository root, compile each executable with warnings enabled and optimization turned on:

```powershell
g++ -std=c++17 -O2 -Wall -Wextra -pedantic src/student_course_max_flow.cpp -o student_course_max_flow.exe
g++ -std=c++17 -O2 -Wall -Wextra -pedantic src/emergency_facility_greedy.cpp -o emergency_facility_greedy.exe
g++ -std=c++17 -O2 -Wall -Wextra -pedantic src/benchmark.cpp -o benchmark.exe
```

On Linux or macOS, omit the `.exe` suffix if preferred:

```bash
g++ -std=c++17 -O2 -Wall -Wextra -pedantic src/student_course_max_flow.cpp -o student_course_max_flow
g++ -std=c++17 -O2 -Wall -Wextra -pedantic src/emergency_facility_greedy.cpp -o emergency_facility_greedy
g++ -std=c++17 -O2 -Wall -Wextra -pedantic src/benchmark.cpp -o benchmark
```

## Problem 1: Student-to-course assignment

### Model

There is one vertex for each student and one vertex for each course. The flow network contains:

- a source-to-student edge of capacity `1`;
- an edge from student `s` to course `c` when that assignment is eligible;
- a course-to-sink edge whose capacity is the course capacity.

Each unit of flow represents one valid student-course assignment. Therefore, the maximum flow equals the maximum number of valid assignments.

### Input format

```text
student_count course_count
capacity_1 capacity_2 ... capacity_course_count
eligible_count_for_student_1 course_id ...
eligible_count_for_student_2 course_id ...
...
eligible_count_for_student_student_count course_id ...
```

Course and student identifiers in the input are one-based. Each student's eligibility line begins with the number of eligible courses, followed by those course identifiers.

For example, `examples/student_course_input.txt` contains:

```text
4 3
2 1 1
2 1 2
2 1 3
1 2
2 2 3
```

This describes four students, three courses, and course capacities of 2, 1, and 1.

### Running the program

PowerShell:

```powershell
Get-Content examples/student_course_input.txt | ./student_course_max_flow.exe
```

Unix-like shell:

```bash
./student_course_max_flow < examples/student_course_input.txt
```

The program reports the maximum number of assignments, the number of unassigned students, and the recovered assignment for every student. A typical output includes lines such as:

```text
Maximum assignments: 4
Unassigned students: 0
Assignments:
Student 1 -> Course 1
```

The exact assignment may depend on the order in which eligible edges are added, but it always respects eligibility and course capacities.

### Complexity

The network construction takes linear time in the input representation, `O(|S| + |C| + |E|)`, where `E` is the set of eligible student-course pairs. The implementation uses Dinic's maximum-flow algorithm. The report gives the general bound `O(V^2E)` for the flow computation.

## Problem 2: Emergency facility placement

### Model

Each possible facility covers a subset of neighborhoods. The objective is to select at most `k` facilities that cover as many neighborhoods as possible, ideally all of them. This is the optimization form of Set Cover and is NP-Hard.

The implemented greedy algorithm repeatedly selects the unselected facility that covers the largest number of currently uncovered neighborhoods. It stops when the budget is exhausted or when no facility can add additional coverage.

### Input format

```text
neighborhood_count facility_count budget
covered_count_for_facility_1 neighborhood_id ...
covered_count_for_facility_2 neighborhood_id ...
...
covered_count_for_facility_facility_count neighborhood_id ...
```

Neighborhood and facility identifiers are one-based. Each facility line begins with the number of neighborhoods it covers, followed by those neighborhood identifiers.

For example, `examples/facility_input.txt` contains:

```text
6 4 2
3 1 2 3
3 2 4 5
3 3 5 6
2 1 6
```

This describes six neighborhoods, four possible facilities, and a budget of two facilities.

### Running the program

PowerShell:

```powershell
Get-Content examples/facility_input.txt | ./emergency_facility_greedy.exe
```

Unix-like shell:

```bash
./emergency_facility_greedy < examples/facility_input.txt
```

The program reports the selected facilities, the number of covered neighborhoods, and whether every neighborhood was covered:

```text
Selected facilities: ...
Covered neighborhoods: ...
All neighborhoods covered: yes/no
```

Because this is a heuristic, it may fail to find an optimal cover even when a better selection exists. It is intended to provide a practical, efficient solution rather than an exact optimization guarantee.

### Complexity

The implementation scans unselected facilities and their coverage lists on each greedy iteration. If `L` is the total number of facility-neighborhood incidences, `m` is the number of facilities, and `k` is the facility budget, the report gives the bound `O(min(k,m)L)` with `O(n + m + L)` space, where `n` is the number of neighborhoods.

## Testing

The repository includes focused edge-case inputs for both implementations:

| Test | Expected behavior |
|---|---|
| `capacity_limit_input.txt` | Course capacity limits the result to 1 assignment |
| `no_eligibility_input.txt` | No assignments are possible; result is 0 |
| `multiple_options_input.txt` | Three valid assignments are found |
| `facility_infeasible_input.txt` | Three of four neighborhoods are covered and the program reports `no` |

Run the tests from the repository root after compiling the programs:

```powershell
Get-Content tests/capacity_limit_input.txt | ./student_course_max_flow.exe
Get-Content tests/no_eligibility_input.txt | ./student_course_max_flow.exe
Get-Content tests/multiple_options_input.txt | ./student_course_max_flow.exe
Get-Content tests/facility_infeasible_input.txt | ./emergency_facility_greedy.exe
```

The expected outputs and interpretation of each test are also documented in [`tests/README.md`](tests/README.md).

## Benchmarking

The benchmark executable contains independent implementations of the same Dinic and greedy methods used for the runtime experiment. It generates deterministic synthetic instances and measures only algorithm execution time; instance generation occurs before each timed section.

Benchmark configuration:

- random seed: `20261124`;
- repetitions per input size: `5`;
- input sizes: `100`, `200`, `400`, `800`, and `1200`;
- flow instances: equal numbers of students and courses, course capacity `8`, eligibility probability `0.12`;
- facility instances: equal numbers of neighborhoods and facilities, coverage probability `0.18`, budget equal to one quarter of the size;
- compiler configuration used for the report: C++17, GCC 6.3.0, and `-O2`.

Run the benchmark from the repository root:

```powershell
./benchmark.exe
```

The program writes `benchmark_results.csv` in the current directory and prints a confirmation message. The checked-in CSV contains the results used to generate the report's table and graph. Runtime values depend on hardware, compiler, optimization settings, and system load, so the results should be interpreted as a reproducible comparison rather than universal constants.

## Compiling the report

The report is an IEEE conference-style LaTeX document. From the `report` directory, run:

```powershell
pdflatex -interaction=nonstopmode -halt-on-error report.tex
bibtex report
pdflatex -interaction=nonstopmode -halt-on-error report.tex
pdflatex -interaction=nonstopmode -halt-on-error report.tex
```

The generated file is [`report/report.pdf`](report/report.pdf). The report includes:

- problem formulations and real-world context;
- reductions to Network Flow and Set Cover;
- correctness proofs;
- algorithm pseudocode and complexity analysis;
- implementation details;
- edge-case testing;
- benchmark setup, results, graph, and limitations;
- references;
- code availability and tool-use disclosure appendices.

LaTeX auxiliary files are ignored by Git according to [`.gitignore`](.gitignore).

## Development notes

- The programs read from standard input and write to standard output, which makes them easy to test using redirected files or pipelines.
- Input identifiers are one-based; internal C++ indexing is zero-based.
- Invalid course or neighborhood identifiers are ignored by the implementations when encountered in an eligibility or coverage list.
- The flow program recovers assignments by inspecting the final residual capacities of student-course edges.
- The facility program explicitly reports incomplete coverage instead of claiming success when the budget or available facilities are insufficient.
- The benchmark uses a `volatile` result sink so the compiler cannot remove the measured computation as unused work.

## Academic and tool-use disclosure

The assignment permits the use of language models and online resources but requires exact tools, prompts, and intermediate results to be disclosed. The project records this material in [`prompts.md`](prompts.md) and in the report appendices. All mathematical arguments, implementation behavior, benchmark results, and citations remain the authors' responsibility.

## Authors

- Sridhar Kumar
- Daen P Khan

## Repository

The project repository is available at:

<https://github.com/Sridhar-97k/AOA-Project-2>

