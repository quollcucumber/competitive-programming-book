#!/usr/bin/env python3
"""Usage: tools/check.py [section-id|slug ...] [--no-links] [--no-tests] [--no-pdf]
Checks structure, compiles and runs the C++ tests, validates problem links, builds build/<name>.pdf."""
import sys,re,os,json,subprocess,urllib.request,html,time
from concurrent.futures import ThreadPoolExecutor
R=os.path.dirname(os.path.dirname(os.path.abspath(__file__)));os.chdir(R)
sys.path.insert(0,"tools");from outline import S,SLUGS
args=[a for a in sys.argv[1:] if a[0]!="-"];fl=set(sys.argv[1:])-set(args)
slugs=[]
for a in args or [s[0] for s in S]:
    slugs+= [a] if a in SLUGS else [c[0] for i,_,cs in S if i==a for c in cs]
assert slugs,"unknown section"
bad=[];warn=[];os.makedirs("build/cache",exist_ok=True)
def get(u,cache=None):
    p=cache and "build/cache/"+cache
    if p and os.path.exists(p) and time.time()-os.path.getmtime(p)<86400*3:return open(p).read()
    q=urllib.request.Request(u,headers={"User-Agent":"Mozilla/5.0"})
    for t in range(3):
        try:
            d=urllib.request.urlopen(q,timeout=30).read().decode("utf8","replace");break
        except urllib.error.HTTPError as e:
            if e.code in(403,404,410) or t==2:raise
        except Exception:
            if t==2:raise
        time.sleep(2)
    if p:open(p,"w").write(d)
    return d
norm=lambda s:re.sub(r"[^a-z0-9]","",re.sub(r"\\[a-zA-Z]+|&[a-z]+;","",s.replace("\\&","").lower()))
src={}
probs=[]
for s in slugs:
    p=f"chapters/{s}.tex"
    if not os.path.exists(p):bad.append(p+" missing");continue
    t=src[s]=open(p).read()
    if f"\\label{{ch:{s}}}" not in t:bad.append(f"{s}: missing \\label{{ch:{s}}}")
    for m in ("\\chapter{","\\chapterinfo{","\\begin{example}","\\begin{pitfall}","\\begin{problems}","\\cppfile{"):
        if m not in t:bad.append(f"{s}: missing {m}")
    for r in re.findall(r"\\chref\{([^}]*)\}",t):
        if r not in SLUGS:bad.append(f"{s}: \\chref to unknown {r}")
    for f in re.findall(r"\\cppfile\{([^}]*)\}",t):
        if not os.path.exists("code/"+f):bad.append(f"{s}: code/{f} missing")
    for f in re.findall(r"\\href\{([^}]*)\}",t):warn.append(f"{s}: raw \\href {f}")
    ps=re.findall(r"\\prob\{([^}]*)\}\{((?:[^{}]|\{[^{}]*\})*)\}\{([^}]*)\}\{([^}]*)\}",t)
    if len(ps)!=t.count("\\prob{"):bad.append(f"{s}: could not parse every \\prob line")
    if len(ps)<5:warn.append(f"{s}: only {len(ps)} problems")
    probs+=[(s,)+x for x in ps]
if "--no-links" not in fl:
    cf={};atc={};cses={};lc=""
    if any("codeforces" in p[3] for p in probs):
        for x in json.loads(get("https://codeforces.com/api/problemset.problems","cf.json"))["result"]["problems"]:cf[f"{x['contestId']}/{x['index']}"]=x
    if any("atcoder" in p[3] for p in probs):
        for x in json.loads(get("https://kenkoooo.com/atcoder/resources/problems.json","atc.json")):atc[x["id"]]=x
    if any("cses" in p[3] for p in probs):
        cses=dict(re.findall(r'/problemset/task/(\d+)/?">([^<]*)<',get("https://cses.fi/problemset/","cses.html")))
    def link(p):
        s,j,n,u,l=p;u=u.replace("\\_","_").replace("\\%","%").replace("\\&","&").replace("\\#","#");w=f"{s}: {n} {u}"
        def nm(real):
            a,b=norm(n),norm(html.unescape(real))
            if a and b and a not in b and b not in a:bad.append(f"{w}: judge calls it '{real}'")
        try:
            if "codeforces.com" in u:
                m=re.search(r"problemset/problem/(\d+)/(\w+)$",u) or re.search(r"/contest/(\d+)/problem/(\w+)$",u)
                x=m and cf.get(m[1]+"/"+m[2])
                if not x:bad.append(w+": not in the Codeforces problemset");return
                nm(x["name"])
                if str(x.get("rating",l))!=l:bad.append(f"{w}: rating is {x.get('rating')}, not {l}")
            elif "atcoder.jp" in u:
                m=re.search(r"contests/([^/]+)/tasks/(\w+)$",u);x=m and atc.get(m[2])
                if not x or x["contest_id"]!=m[1] and m[1] not in get(u):bad.append(w+": not on AtCoder");return
                nm(x["name"])
            elif "cses.fi" in u:
                m=re.search(r"task/(\d+)/?$",u)
                if not m or m[1] not in cses:bad.append(w+": not on CSES");return
                nm(cses[m[1]])
            elif "judge.yosupo.jp" in u:
                k=u.rstrip("/").split("/")[-1]
                t=get("https://api.github.com/repos/yosupo06/library-checker-problems/git/trees/master?recursive=1","lc.json")
                if f"/{k}/info.toml" not in t:bad.append(w+": not on Library Checker")
            elif "spoj.com" in u:warn.append(w+": SPOJ blocks scripts, confirm by web search")
            else:
                d=get(u);m=re.search(r"<title>(.*?)</title>",d,re.S)
                title=m[1].strip() if m else ""
                if norm(n) not in norm(html.unescape(re.sub("<[^>]+>","",d))):bad.append(f"{w}: name not on the page (title '{title}')")
        except Exception as e:bad.append(f"{w}: {e}")
    with ThreadPoolExecutor(8) as ex:list(ex.map(link,probs))
    seen={}
    for p in probs:
        if (p[0],p[3]) in seen:bad.append(f"{p[0]}: duplicate {p[3]}")
        seen[p[0],p[3]]=1
if "--no-tests" not in fl:
    os.makedirs("build/tests",exist_ok=True)
    def run(f):
        b="build/tests/"+f[:-4]
        c=subprocess.run(["g++","-std=c++17","-O2","-Wall","-Wextra","-Icode","tests/"+f,"-o",b],capture_output=True,text=True)
        if c.returncode:bad.append(f"tests/{f}: compile error\n{c.stderr[:1500]}");return
        if c.stderr:warn.append(f"tests/{f}: {c.stderr[:400]}")
        try:
            r=subprocess.run([b],capture_output=True,text=True,timeout=120)
            if r.returncode:bad.append(f"tests/{f}: exit {r.returncode} {(r.stdout+r.stderr)[-500:]}")
        except subprocess.TimeoutExpired:bad.append(f"tests/{f}: over 120s")
    fs=[]
    for s in src:
        fs+=[f for f in sorted(os.listdir("tests")) if f==s+".cpp" or f.startswith(s+"__") and f.endswith(".cpp")]
        tt="".join(open("tests/"+f).read() for f in fs)
        for f in sorted(os.listdir("code/"+s)) if os.path.isdir("code/"+s) else []:
            if f"{s}/{f}" not in tt:bad.append(f"code/{s}/{f} is not included by any test")
            if f"{s}/{f}" not in src[s]:bad.append(f"code/{s}/{f} is not shown in the chapter")
            if not open(f"code/{s}/{f}").read().startswith("#pragma once\n#include <bits/stdc++.h>\nusing namespace std;\n\n"):
                bad.append(f"code/{s}/{f}: must start with the standard 4 lines (they are hidden in the PDF)")
            for i,x in enumerate(open(f"code/{s}/{f}"),1):
                if len(x.rstrip())>92:bad.append(f"code/{s}/{f}:{i} longer than 92 columns")
    with ThreadPoolExecutor(os.cpu_count()) as ex:list(ex.map(run,fs))
if "--no-pdf" not in fl and args:
    n="_".join(args)[:60]
    stubs="".join(f"\\@namedef{{r@ch:{k}}}{{{{??}}{{1}}{{}}{{}}{{}}}}\n" for k in SLUGS if k not in src)
    open(f"build/{n}.tex","w").write("\\documentclass[11pt,openany]{book}\\usepackage{book}\n\\makeatletter\n"+stubs+"\\makeatother\\begin{document}\n"+"".join(f"\\input{{chapters/{s}}}\n" for s in src)+"\\end{document}\n")
    for _ in "12":subprocess.run(["pdflatex","-interaction=nonstopmode","-file-line-error","-output-directory=build",f"build/{n}.tex"],capture_output=True)
    lg=open(f"build/{n}.log",errors="replace").read()
    for m in re.findall(r"^(?:\./)?\S+:\d+: .*(?:\n.*){0,2}|^! .*",lg,re.M):bad.append("LaTeX "+m)
    for m in re.findall(r"Reference `[^']*'.*undefined",lg):bad.append(m)
    for w,m in re.findall(r"Overfull \\hbox \(([\d.]+)pt too wide\)(.*)",lg):
        if float(w)>6:bad.append(f"overfull by {w}pt{m}")
    print("PDF: build/"+n+".pdf",(re.findall(r"\((\d+ pages)",lg) or ["not built"])[-1])
for w in warn:print("warn:",w)
for b in bad:print("FAIL:",b)
print(f"{len(slugs)} chapters, {len(probs)} problems, {len(bad)} failures, {len(warn)} warnings");sys.exit(bool(bad))
