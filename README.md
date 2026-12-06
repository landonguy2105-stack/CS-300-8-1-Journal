# CS-300-8-1-Journal

# CS 300 Portfolio — Data Structures and Algorithms

**Student:** Landon Dillon  
**Course:** CS 300 — Data Structures and Algorithms  
**Institution:** Southern New Hampshire University

This repo has my portfolio work from CS 300 — mainly the ABCU Advising Program projects where I compared different data structures and built out the final version in C++.

## Portfolio Artifacts

| Artifact | File | Description |
|----------|------|-------------|
| Project One | [Project-One-Runtime-Analysis.docx](Project-One-Runtime-Analysis.docx) | My pseudocode and runtime/memory analysis for vector, hash table, and binary search tree |
| Project Two | [ProjectTwo.cpp](ProjectTwo.cpp) | The finished program that loads course data and prints the CS course list in alphanumeric order |
| Sample Input | [CS 300 ABCU_Advising_Program_Input.csv](CS%20300%20ABCU_Advising_Program_Input.csv) | The CSV file I used to test everything |

## Project Two — How to Run

1. Compile `ProjectTwo.cpp` with any C++17 compiler.
2. Run it and pick option **1** to load the CSV file.
3. Pick option **2** to print the full course list sorted alphanumerically.
4. Pick option **3** to look up a specific course and see its prerequisites.
5. Pick option **9** when you're done.

---

## Module Eight Journal Reflection

### What was the problem you were solving in the projects for this course?

Basically, we were building a course advising tool for ABC University. Advisors needed something that could read course info from a file — course number, title, prerequisites — and then either print out the whole CS program course list in order, or look up one specific course. Project One was about figuring out which data structure made the most sense for that. Project Two was actually building it out in C++.

### How did you approach the problem? Consider why data structures are important to understand.

I worked through it milestone by milestone. Each module had us implement the same advising program with a different structure — first a vector, then a hash table, then a binary search tree. After getting all three working, I wrote up the runtime and memory analysis to compare them, mostly looking at `loadCourses`, `printCourseList`, and `printCourse`.

Understanding data structures really matters here because you're solving the same problem three different ways and getting different results. A vector is straightforward but you have to sort it yourself to get ordered output. A hash table is great for lookups but has no built-in order. A BST gives you both — in-order traversal prints everything sorted, and you can still search efficiently. That's ultimately why I went with it.

### How did you overcome any roadblocks you encountered while going through the activities or project?

Prerequisite validation gave me the most trouble early on. Every time a course had a prerequisite, I had to check that prerequisite actually existed in the file, and doing that with a linear search meant O(n²) in the worst case. I fixed it by reading the file twice — first pass just grabs all the course numbers, second pass builds the actual course objects and checks prerequisites against that list.

I also ran into annoying input bugs in the menu. Mixing `cin >> choice` with `getline` for the filename kept eating input or skipping lines until I figured out I needed to clear the buffer with `cin.ignore()` between them. And course search had to be case-insensitive to match the sample output, which took some extra testing against the provided CSV file to get right.

### How has your work on this project expanded your approach to designing software and developing programs?

I used to just reach for whatever structure I knew best. This project made me actually think about what the program needs to do day-to-day before picking one. The Big-O analysis was a big part of that — once I saw all three structures had the same worst-case load time, it became clear the real difference was what happened after the data was loaded. That shifted my thinking from "what's easiest to code" to "what actually fits the requirements."

### How has your work on this project evolved the way you write programs that are maintainable, readable, and adaptable?

My earlier assignments tended to dump everything into one file. Project Two is more broken up — there's a `Course` struct, a `BinarySearchTree` class, and separate helper functions for parsing the CSV, checking prerequisites, and handling the menu. I left comments on the parts that aren't obvious, like why there's a two-pass file read or how the case-insensitive search works. I also added a destructor and a `Clear()` method so reloading a file doesn't leak memory.

It feels like a small thing, but it makes the code way easier to come back to. If I ever needed to swap the BST for something else, most of the changes would stay inside that one class instead of rewriting the whole program.

**8-2-Journal-Portfolio**
**CS 255 Module Eight Journal**

**DriverPass Project Reflection**

**Briefly summarize the DriverPass project. Who was the client? What type of system did they want you to design?** The DriverPass project was designed to help new drivers prepare for their DMV written and behind-the-wheel tests through advanced driving instruction. The client wanted a web-based system that allows users to take practice exams, schedule lessons, and track their progress. They also wanted the tests to be up to date with DMV policies.

**What did you do particularly well?** I did well organizing the system design in a clear and structured way using diagrams and descriptions to make it easy for the development team and clientele to understand. This allowed them to see how different parts of the system connect and function together.

**If you could choose one part of your work on these documents to revise, what would you pick? How would you improve it?** I would revise my diagrams to include more detail while keeping them simplistic, as I may have done too much in some parts and not enough in others. This would make the flow of actions and interactions easier to follow at a glance.

**How did you interpret the user’s needs and implement them into your system design? Why is it so important to consider the user’s needs when designing?** I focused on the main features the user needed, like scheduling with instructors, test preparation, and progress tracking, and built the system around those functions. Considering the user’s needs is important because the system must be useful, easy to use, and actually solve their problems. It is also important to inform the client about limitations, for example, how none of this is achievable without having access to online servers via wifi/data.

**How do you approach designing software? What techniques or strategies would you use in the future to analyze and design a system? **I start by understanding the problem and user requirements, then create diagrams to plan out the system before building it. In the future, I will continue using UML diagrams, breaking systems into smaller parts, and focusing on clear structure and organization. UML diagrams not only help me break down and plan out the program in a simple way, it will also help the team understand my vision of what I want.
