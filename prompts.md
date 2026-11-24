# Project 2 Prompt Log

This file documents prompts used during the development of Project

- **Used prompts:** prompts that actually appeared in the project-development conversation.



## Used Prompts

### Project instructions

> ### Verify the Network Flow proof

> Review the student-to-course reduction to maximum flow. Check the construction, both directions of the correctness proof, the integrality argument, and the polynomial construction-time analysis. Identify any incorrect or missing claims without rewriting the proof yet.

### Verify the NP-Hardness proof

> Review the emergency facility placement reduction from Set Cover. Check whether the transformation is stated in the correct direction for proving NP-Hardness, whether the yes-instance equivalence is complete, and whether the optimization and decision versions are distinguished correctly.

### Review the greedy heuristic

> Review the greedy emergency facility-placement algorithm. Check tie handling, infeasible instances, duplicate neighborhood identifiers, budget limits, output validity, and running-time analysis. Suggest tests for every issue found.

### Review the C++ implementation

> Review the C++17 student-course max-flow implementation for residual-edge indexing errors, incorrect flow recovery, invalid input handling, integer-capacity issues, and edge cases. Return findings grouped by severity and include a minimal test case for each bug.

### Validate the benchmark

> Review the benchmark harness and benchmark_results.csv. Check whether the benchmark measures the actual algorithm implementations, uses deterministic inputs, avoids compiler optimization eliminating work, reports enough input parameters, and provides evidence for the stated theoretical trends.

### Review the LaTeX report against the rubric

> Audit the complete LaTeX report against every project requirement. For each rubric item, identify the exact section or appendix evidence, mark it complete or incomplete, and list only the changes required before submission.

### Check academic disclosure completeness

> Review the prompt log and tool-use appendix for academic disclosure compliance. Identify prompts, tools, intermediate results, or generated artifacts that are missing. Do not invent historical prompts; clearly distinguish retrospective notes from prompts that were actually used.

## Tool and Result Log

The following records the tools used during project development and the resulting artifacts. Prompts without a recorded execution result remain marked as suggested or unverified.

| Tool | Purpose | Result or artifact |
|---|---|---|
| `view_image` | Read the JPEG project instructions | Created `PROJECT_INSTRUCTIONS.md`. |
| `apply_patch` | Create and update project files | Created Markdown planning files, C++ source files, tests, LaTeX sources, and the prompt log. |
| `g++` | Compile the C++17 implementations and benchmark | The programs compiled successfully. |
| C++ edge-case tests | Check assignment capacity, no eligibility, multiple options, and infeasible facility coverage | All documented expected results passed. |
| C++ benchmark harness | Measure algorithm runtime on deterministic generated inputs | Created `benchmark_results.csv` using seed `20261124` and five repetitions per size. |
| `pdflatex` and `bibtex` | Build the IEEE-style report | Created `report/report.pdf` with the bibliography and appendices. |
| `pdftoppm` and image inspection | Check PDF layout visually | Verified the report columns, table, graph, proofs, prompt appendix, and runtime-code appendix. |
| Firecrawl web search | Find authoritative sources for the real-world application settings | Added university registration/capacity and FEMA planning references to `report/references.bib`. |

## Prompt Result Status

The prompts listed above are retained as recorded in this file. The project authors should confirm which prompts were actually submitted and add the corresponding result and artifact details before submission. Any prompt that was not submitted should remain clearly identified as suggested or unverified rather than being presented as historical evidence.

