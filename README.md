# CS-300-Data-Structures-and-Algorithms
SNHU CS 300 portfolio work: data structures, runtime analysis, and C++ course advising program.
# CS 300 Portfolio Reflection

## Overview

This repository contains portfolio artifacts from CS 300: Data Structures and Algorithms. The work focuses on designing and building an advising assistance program for the Computer Science department at ABCU. The goal of the program was to help academic advisors load course data, print the Computer Science curriculum in alphanumeric order, and look up individual courses with their prerequisites.

## What was the problem I was solving?

The main problem was choosing and applying the right data structure for course advising software. The program needed to read course information from a file, store each course with its title and prerequisites, print a sorted course list, and search for a specific course. This meant the solution had to balance file parsing, validation, searching, and ordered output.

## How did I approach the problem?

I approached the problem by comparing vectors, hash tables, and binary search trees. Each structure has different strengths: vectors are simple and easy to traverse, hash tables are strong for fast lookup, and binary search trees support ordered traversal naturally. Understanding these tradeoffs helped me see that data structures are not just syntax choices. They shape how efficiently a program can solve the problem it was built for.

## How did I overcome roadblocks?

One roadblock was learning how small input-format issues can break a program. For example, extra spaces in a CSV file can cause prerequisite validation to fail if tokens are not trimmed before comparison. I handled this by adding helper functions for parsing, trimming whitespace, and normalizing course numbers. Another challenge was connecting the design work from pseudocode to actual C++ code. I worked through that by breaking the program into smaller responsibilities: loading data, validating prerequisites, inserting courses, printing the sorted list, and searching for course details.

## How did this expand my approach to software design?

This project helped me think more carefully about the design before writing code. Earlier in the course, I focused mainly on getting individual functions to work. By the end, I was thinking more about how the full program fits together, how a user moves through the menu, how bad input should be handled, and how the chosen data structure affects future changes. The project also made Big O analysis feel more practical because I could connect runtime concepts directly to the user requirements.

## How did this evolve the way I write maintainable programs?

My code became more readable and adaptable by using clear function names, a `Course` structure, a `BinarySearchTree` class, and helper functions for repeated tasks. Instead of placing all logic inside `main()`, I separated the program into pieces that each have one job. This makes the code easier to test, explain, and update. I also learned to use comments more intentionally, especially around sections that explain why a method exists rather than restating every line of code.

## Portfolio Artifacts

- `CS300_Runtime_Analysis.md`: Runtime and memory analysis from Project One.
- `ProjectTwo.cpp`: Working C++ advising assistance program from Project Two.
