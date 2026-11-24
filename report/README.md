# LaTeX Report

- `report.tex` is the IEEE conference-style manuscript.
- `references.bib` contains initial references for maximum flow, algorithms, and Set Cover.

From this directory, compile with:

```bash
pdflatex report.tex
bibtex report
pdflatex report.tex
pdflatex report.tex
```

Before submission, replace the tool-use disclosure with the exact tools, prompts, and intermediate results required by the assignment, and verify all citations and experimental claims.
