#!/usr/bin/env python3
"""Builds the whole book: build/main.tex -> algorithms-and-data-structures.pdf"""
import os,re,shutil,subprocess,sys
os.chdir(os.path.dirname(os.path.dirname(os.path.abspath(__file__))));sys.path.insert(0,"tools")
from outline import S
o=["\\documentclass[11pt,openany]{book}\\usepackage{book}",
"\\hypersetup{pdftitle={Algorithms and Data Structures for Competitive Programming}}",
"\\begin{document}\\frontmatter\\input{front/title}\\input{front/intro}{\\setlength{\\parskip}{0pt}\\tableofcontents}\\mainmatter"]
last=None;n=0
for _,p,cs in S:
    if p!=last:o.append(f"\\part{{{p}}}");last=p
    for c in cs:
        if os.path.exists(f"chapters/{c[0]}.tex"):o.append(f"\\input{{chapters/{c[0]}}}");n+=1
        else:print("missing",c[0])
o.append("\\part{Appendix}\\input{front/lookup}\\end{document}")
os.makedirs("build",exist_ok=True);open("build/main.tex","w").write("\n".join(o))
for _ in range(3):subprocess.run(["pdflatex","-interaction=nonstopmode","-file-line-error","-output-directory=build","build/main.tex"],capture_output=True)
lg=open("build/main.log",errors="replace").read()
er=re.findall(r"^(?:\./)?\S+:\d+: .*|^! .*|.*(?:undefined|multiply defined).*",lg,re.M)
print("\n".join(er[:60]));print(n,"chapters;",(re.findall(r"\((\d+ pages.*)\)",lg) or ["no PDF"])[-1])
shutil.copy("build/main.pdf","algorithms-and-data-structures.pdf");sys.exit(bool(er))
