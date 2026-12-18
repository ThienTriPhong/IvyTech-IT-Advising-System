# Ivy Tech IT Academic Advising System (C++)

**Individual Data Structures final project**  
**Updated academic reference review:** December 17, 2026

## Overview

A small, console-based C++ application for exploring nine Ivy Tech School of Information Technology pathways. It asks seven questions about a student's educational goals and interests, then displays a primary and alternative program, an appropriate credential direction, introductory courses, learning outcomes, and official program web pages.

## Files

- `main.cpp` — entire application; no external libraries needed.
- `README.md` — documentation and testing instructions.

## Build and run

Requires a C++11 compiler. In the VS Code terminal, open the folder containing `main.cpp`.

**Windows (MinGW g++):**

```powershell
g++ -std=c++11 -Wall -Wextra main.cpp -o main.exe
.\main.exe
```

**macOS/Linux:**

```bash
g++ -std=c++11 -Wall -Wextra main.cpp -o advising
./advising
```

## Inputs and outputs

**Inputs:** A menu selection, seven numbered questionnaire answers, or a program code such as `SDEV` when browsing.

**Outputs:** A primary and alternative program, certificate or associate-degree pathway depending on the first question, sample introductory courses, extra course options when the student has prior coursework, program skills, and the official program website. Menu errors trigger another prompt.

**Main menu:**

1. Start advising questionnaire
2. View all IT programs
3. Search program by code
4. Exit

## Course concepts demonstrated

- `struct` — `ProgramInfo`, `Question`, and `DecisionNode` hold related data.
- `class` — `AdvisingSystem` organizes the application.
- `std::map` — stores nine academic programs and matching scores.
- `std::vector` — stores questions, answers, courses, outcomes, and tree nodes.
- **Binary tree & recursion** — `bestMatch()` recursively compares the highest-scoring candidate from the two branches of each tree node; the leaves represent programs. This is a *selection tree*, not a question-by-question branch tree.
- **Searching** — finds individual programs using `map::find()`.
- **Input validation** — checks choices without terminating on invalid text.

### How recommendations are calculated

All seven questions are always asked. Questions 2, 3, 5, and 6 add points to programs according to interests and goals. A binary selection tree finds the highest-scoring program, and runs again while excluding it to find an alternative. Equal scores are resolved consistently by program code. These are simple, course-project matching rules.

Question 1 chooses the certificate or associate-degree information shown. Question 4 changes programming-experience guidance. Question 7 determines whether additional courses are displayed. Because the student has not entered the specific courses already taken, the program does not remove individual prerequisites or audit degree completion.

## Instructor materials and Ivy Tech research

This application was designed using the instructor's **SoIT Presentation 2024** advising flowchart, especially the question of one-year versus two-year paths and its branches for networking, cloud, cybersecurity, IT support, software, and data. The **DEGREE OUTCOMES** document was used to determine the nine academic fields and short learning-outcome summaries. The provided presentation predates some 2026 curriculum changes.

Ivy Tech currently describes an **IT Infrastructure and Operations** certificate/technical certificate as a shared entry pathway for Cloud Technologies, Cybersecurity, Network Infrastructure, and IT Support. The project therefore uses this shared certificate direction for those four specializations. For Applied Artificial Intelligence, it lists the Technical Certificate rather than the restricted employer-sponsored professional certificate. Other credential titles were checked against the corresponding Ivy Tech program page.

**Official Ivy Tech sources:**

- IT realignment and new AI programs: https://www.ivytech.edu/programs/all-academic-programs/school-of-information-technology/it-program-realignment-and-ai-faqs/
- All academic programs: https://www.ivytech.edu/programs/all-academic-programs/
- Program-specific Ivy Tech URLs are displayed in the application and stored in `loadPrograms()`.
- Ivy+ IT Academy course crosswalk (examples including SVAD 150, NETI 109, CSIA 105, and DBMS 130): https://www.ivytech.edu/classes/skills-training-classes/ivy-it-academy/

**Scope:** Course names are educational starting-point examples drawn from the professor's flowchart and Ivy Tech course references; they are *not* a full degree requirement list, prerequisite evaluator, guaranteed campus offering, or registration schedule. This is a class project, not a production advising system. The application UI intentionally stays short and free of repeated warning messages.

## Manual test cases

Run the application and select menu option `1`. Enter each test's seven answers in order.

| Expected primary program | Q1-Q7 answers |
|---|---|
| AAIT | 2, 1, 1, 1, 1, 2, 1 |
| CLDT | 2, 1, 1, 1, 4, 2, 1 |
| CSCI | 2, 1, 1, 1, 2, 5, 1 |
| CSIA | 2, 1, 1, 1, 2, 2, 1 |
| DATA | 2, 2, 1, 1, 5, 3, 1 |
| INFM | 2, 1, 3, 1, 5, 5, 1 |
| ITSP | 2, 1, 2, 1, 5, 4, 1 |
| NETI | 2, 1, 2, 1, 2, 2, 1 |
| SDEV | 2, 1, 1, 1, 1, 1, 1 |

Additional checks:

- Enter `abc`, `0`, or `99` at the main menu: error message, then another prompt.
- Enter `3` at the main menu, then `sdev`: opens Software Development (case-insensitive).
- Enter `2` at the main menu: all nine programs appear.
- For certificate/degree/exploring answers to Question 1: the credential section changes.
- For "No introductory courses" versus "Some courses" in Question 7: the additional course section changes.
- Enter `4`: program exits normally.

## Final assignment packaging

Use the professor's Module 8A Word submission template. Include README documentation, a flowchart of the actual program, a UML class diagram and use case diagram, plain-text contents of `main.cpp`, real screenshots of the running application, and the optional GitHub repository URL.
