# Algorithms and Data Structures for Competitive Programming

A free book that goes from two pointers and prefix sums to link-cut trees, top trees and matroid intersection.

**[Download the PDF](algorithms-and-data-structures.pdf)**

Each chapter explains one topic from the start, works through a small example, gives reasons for why the method is correct, shows C++17 code, and ends with links to practice problems. The problem lists contain no hints.

## What is in this repository

| Path | Contents |
| --- | --- |
| `chapters/` | LaTeX source, one file per chapter |
| `code/` | Every listing in the book, ready to copy |
| `tests/` | Programs that compare the listings with brute force |
| `front/` | Cover, introduction and lookup table |
| `tools/` | Chapter list, build script and checker |

## Building it

You need Python 3, g++ and a TeX distribution. On Ubuntu:

```
sudo apt-get install texlive-latex-extra texlive-pictures texlive-science texlive-fonts-recommended texlive-fonts-extra texlive-plain-generic lmodern tex-gyre
python3 tools/build.py
```

`python3 tools/check.py link-cut-tree` tests the code, problem links and layout of one chapter. With no arguments it runs the tests and link checks for all of them.
