# Edge-Case Tests

Compile the max-flow program from the project root:

```powershell
g++ -std=c++17 -O2 -Wall -Wextra -pedantic src/student_course_max_flow.cpp -o student_course_max_flow.exe
```

Run the assignment tests with PowerShell:

```powershell
Get-Content tests/capacity_limit_input.txt | ./student_course_max_flow.exe
Get-Content tests/no_eligibility_input.txt | ./student_course_max_flow.exe
Get-Content tests/multiple_options_input.txt | ./student_course_max_flow.exe
```

Expected maximum assignments:

| Input | Expected result |
|---|---:|
| `capacity_limit_input.txt` | 1 |
| `no_eligibility_input.txt` | 0 |
| `multiple_options_input.txt` | 3 |

Run the facility-placement infeasibility test using the existing greedy executable:

```powershell
Get-Content tests/facility_infeasible_input.txt | ./emergency_facility_greedy.exe
```

Expected result: only 3 of 4 neighborhoods can be covered, so the program must report `All neighborhoods covered: no`.
