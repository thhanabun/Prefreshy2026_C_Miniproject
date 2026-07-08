\documentclass[12pt,a4paper]{article}
\setlength{\headheight}{24pt}

\usepackage[
  a4paper,
  bindingoffset=0.2in,
  left=0.9in,
  right=0.9in,
  top=0.9in,
  bottom=1in,
  footskip=38pt
]{geometry}
\usepackage{fontspec}
\usepackage{amsmath}
\usepackage{xcolor}
\usepackage{array}
\usepackage{tabularx}
\usepackage{booktabs}
\usepackage{fancyhdr}
\usepackage{lastpage}
\usepackage{graphicx}
\usepackage{listings}
\usepackage{enumitem}
\usepackage{titlesec}

\newcommand{\labtitle}{Mini Project: Ranking System}
\newcommand{\labday}{Pre-freshy 2026}
\newcommand{\labcourse}{C Programming / Pre-freshy 2026}

\newcolumntype{L}[1]{>{\raggedright\arraybackslash}m{#1}}
\newcommand{\RowStrut}{\rule{0pt}{1.55em}}
\newcommand{\TallRowStrut}{\rule{0pt}{1.85em}}
\renewcommand{\arraystretch}{1.18}
\setlength{\tabcolsep}{7pt}

\XeTeXlinebreaklocale "th"
\XeTeXlinebreakskip = 0pt plus 2pt minus 1pt

\setmainfont[
  Mapping=tex-text,
  Scale=1.00,
  Path=fonts/,
  UprightFont=Sarabun-Regular.ttf,
  BoldFont=Sarabun-Bold.ttf
]{Sarabun}
\setsansfont[
  Mapping=tex-text,
  Scale=1.00,
  Path=fonts/,
  UprightFont=Sarabun-Regular.ttf,
  BoldFont=Sarabun-Bold.ttf
]{Sarabun}

\definecolor{codebg}{RGB}{248,248,248}
\definecolor{rulegray}{RGB}{180,180,180}
\definecolor{accent}{RGB}{35,35,35}

\pagestyle{fancy}
\fancyhf{}
\fancyhead[L]{\labtitle}
\fancyhead[R]{หน้าที่ | \thepage}
\fancyfoot[L]{\raisebox{3ex}{\labcourse}}
\fancyfoot[R]{\includegraphics[trim={0.4cm 0.4cm 0.4cm 0.4cm},clip,width=0.10\textwidth]{example/example/kmutt_logo.png}}
\renewcommand{\headrulewidth}{0.4pt}
\renewcommand{\footrulewidth}{0.4pt}

\titleformat{\section}
  {\large\bfseries}
  {}
  {0pt}
  {}
\titlespacing*{\section}{0pt}{0.65em}{0.28em}

\setlist[itemize]{leftmargin=2.0em,labelsep=0.65em,itemsep=0.22em,topsep=0.20em,parsep=0pt}
\setlist[enumerate]{leftmargin=2.4em,labelsep=0.75em,itemsep=0.18em,topsep=0.12em,parsep=0pt,widest=4}
\setlength{\parindent}{1.5em}
\setlength{\parskip}{0.20em}
\setlength{\emergencystretch}{3em}
\hbadness=10000
\sloppy

\lstdefinestyle{plaincode}{
  backgroundcolor=\color{codebg},
  basicstyle=\ttfamily\footnotesize,
  frame=single,
  rulecolor=\color{rulegray},
  breaklines=true,
  columns=fullflexible,
  keepspaces=true,
  showstringspaces=false
}
\lstset{style=plaincode}

\begin{document}

\noindent
{\huge\bfseries \labtitle}\\[5mm]
{\Large\bfseries Team Ranking with C}\\[2mm]
{\Large\bfseries \labday}

\section{ไฟล์ที่มีให้}

โปรเจกต์นี้มีไฟล์ตั้งต้นให้ 2 ไฟล์ คือ \texttt{template.c} และ \texttt{input.txt}

\begin{center}
\begin{tabularx}{0.92\linewidth}{|>{\ttfamily}L{0.22\linewidth}|X|}
\hline
template.c & \RowStrut มี main program, \texttt{struct}, และโครง function \\
\hline
input.txt & \RowStrut ข้อมูลทีมเริ่มต้นที่โปรแกรมใช้โหลดเข้า array \\
\hline
\end{tabularx}
\end{center}

\section{Struct: team}

\begin{lstlisting}[language=C]
typedef struct {
    char name[100];
    float points;
    int win;
    int lose;
    int draw;
    int goaldiff;
} team;
\end{lstlisting}

\begin{center}
\begin{tabularx}{0.92\linewidth}{|>{\ttfamily}L{0.22\linewidth}|X|}
\hline
name & \TallRowStrut ชื่อทีม \\
\hline
points & \TallRowStrut คะแนน ranking ปัจจุบัน \\
\hline
win & \TallRowStrut จำนวนครั้งที่ชนะ \\
\hline
lose & \TallRowStrut จำนวนครั้งที่แพ้ \\
\hline
draw & \TallRowStrut จำนวนครั้งที่เสมอ \\
\hline
goaldiff & \TallRowStrut ผลต่างประตูรวม หรือ goal difference \\
\hline
\end{tabularx}
\end{center}

\section{input.txt}

ไฟล์ \texttt{input.txt} เก็บข้อมูลทีมเริ่มต้น โดยหนึ่งบรรทัดแทนหนึ่งทีม

\begin{lstlisting}
teamName points
\end{lstlisting}

ตัวอย่างข้อมูล

\begin{lstlisting}
Thailand 1200.00
Japan 1850.50
Brazil 2100.75
\end{lstlisting}

จากข้อมูลนี้ โปรแกรมจะอ่านชื่อทีมเข้า field \texttt{name} และอ่านคะแนนเริ่มต้นเข้า field \texttt{points}
ส่วน \texttt{win}, \texttt{lose}, \texttt{draw}, และ \texttt{goaldiff} จะถูกตั้งค่าเริ่มต้นเป็น 0 ในโปรแกรม

\newpage

\section{Function: readTable}

\begin{lstlisting}[language=C]
int readTable(team teams[], char filename[]);
\end{lstlisting}

\begin{center}
\begin{tabularx}{0.92\linewidth}{|L{0.20\linewidth}|X|}
\hline
รับอะไร & \TallRowStrut \texttt{teams[]} คือ array สำหรับเก็บข้อมูลทีม และ \texttt{filename} คือชื่อไฟล์ที่จะอ่าน \\
\hline
ทำงานยังไง & \TallRowStrut อ่าน \texttt{name} และ \texttt{points} จากไฟล์ แล้วกำหนดค่าเริ่มต้นของ \texttt{win}, \texttt{lose}, \texttt{draw}, และ \texttt{goaldiff} เป็น 0 \\
\hline
ได้อะไร & \TallRowStrut ได้ array \texttt{teams[]} ที่มีข้อมูลทีมเริ่มต้น และ return ค่า \texttt{teamCount} ซึ่งคือจำนวนทีมที่อ่านได้ \\
\hline
\end{tabularx}
\end{center}

\section{Function: printTable}

\begin{lstlisting}[language=C]
void printTable(team teams[], int teamCount);
\end{lstlisting}

function นี้รับ array ของทีมและจำนวนทีม จากนั้นวน loop ตั้งแต่ index \texttt{0} ถึง \texttt{teamCount - 1}
เพื่อแสดงข้อมูลทีมทั้งหมดออกมาเป็นตาราง ranking

\begin{center}
\begin{tabular}{|c|c|c|c|c|c|}
\hline
Team name & points & wins & loses & draws & GD \\
\hline
Thailand & 1200.00 & 0 & 0 & 0 & 0 \\
\hline
Japan & 1850.50 & 0 & 0 & 0 & 0 \\
\hline
\end{tabular}
\end{center}

\section{Todo Task}

ให้น้อง ๆ เติม logic ใน function ต่อไปนี้

\begin{enumerate}
  \item \texttt{findTeam}:\\[-0.1em]
        ระบบตรวจสอบว่าทีมที่ต้องการมีอยู่ใน array หรือไม่ และอยู่ที่ index ใด
  \item \texttt{calculateUpdateScore}:\\[-0.1em]
        ระบบคำนวณคะแนนหลังการแข่งขัน
  \item \texttt{updateTable}:\\[-0.1em]
        ระบบอัปเดตตารางหลังการแข่งขัน ทั้งผลแพ้-ชนะ สถิติ และคะแนน ranking ของทีม
  \item \texttt{addTeam}:\\[-0.1em]
        ระบบเพิ่มทีมใหม่ พร้อมคะแนนเริ่มต้น
\end{enumerate}

\newpage

\section{Ranking Formula}

สามารถใช้สูตรพื้นฐานต่อไปนี้ในการคำนวณคะแนนหลังการแข่งขัน

\vspace{-0.35em}
\begin{align*}
  \text{updateScore}
    &= 1.0 + (\text{pointsDiff} \times 0.01)
       + (\text{goalDiff} \times 0.5) \\
  \text{pointsDiff}
    &= |\text{pointsTeam1} - \text{pointsTeam2}| \\
  \text{goalDiff}
    &= |\text{goalTeam1} - \text{goalTeam2}|
\end{align*}
\vspace{-0.9em}

น้อง ๆ สามารถคิดสูตร ranking เองได้ ถ้าสามารถอธิบายเหตุผลของสูตรได้ชัดเจน

\section{Challenge Task}

\begin{itemize}
  \item \texttt{deleteTeam}: ระบบลบทีม
  \item \texttt{sortTeams}: ระบบเรียงอันดับทีม
\end{itemize}

เงื่อนไขการเรียงที่แนะนำคือ points, goal difference, และชื่อทีม

\section{Edge Cases ที่ควร Handle}

\begin{itemize}
  \item ชื่อทีมที่รับเข้ามาไม่มีอยู่ในตาราง
  \item เพิ่มทีมที่มีอยู่แล้วในระบบ
  \item คะแนนเริ่มต้นติดลบ
  \item จำนวนประตูติดลบ
  \item ทีมเดียวกันถูกนำมาแข่งกันเอง
  \item ตารางทีมเต็ม หรือไม่มีทีมอยู่ในตาราง
\end{itemize}

\newpage
\begingroup
\small
\setlength{\parskip}{0.15em}
\setlist[itemize]{leftmargin=1.8em,itemsep=0.05em,topsep=0.15em,parsep=0pt}
\lstset{basicstyle=\ttfamily\footnotesize}

\section{Struct คืออะไร และใช้งานยังไง}

\texttt{struct} ในภาษา C คือชนิดข้อมูลที่รวมข้อมูลหลายอย่างไว้ในก้อนเดียวกัน
เหมาะกับข้อมูลที่เป็นของสิ่งเดียวกัน เช่น หนึ่งทีมมีชื่อทีม คะแนน สถิติชนะ แพ้ เสมอ และ goal difference
ถ้าแยกเป็นตัวแปรหลายชุด code จะดูยาก แต่ถ้าใช้ \texttt{struct} เราจะมองข้อมูลหนึ่งทีมเป็น ``หนึ่งก้อน'' ได้ชัดเจน

\begin{lstlisting}[language=C]
typedef struct {
    char name[100];
    float points;
    int win;
    int lose;
    int draw;
    int goaldiff;
} team;
\end{lstlisting}

คำว่า \texttt{typedef} ทำให้เราใช้ชื่อ \texttt{team} เป็นชนิดข้อมูลได้เลย เช่น

\begin{lstlisting}[language=C]
team thailand;
\end{lstlisting}

การ access field ข้างใน \texttt{struct} ใช้เครื่องหมายจุด \texttt{.}
รูปแบบคือ \texttt{variable.field}

\begin{lstlisting}[language=C]
strcpy(thailand.name, "Thailand");
thailand.points = 1200.00;
thailand.win = 0;
thailand.lose = 0;
thailand.draw = 0;
thailand.goaldiff = 0;
\end{lstlisting}

เช่น \texttt{thailand.points} คือคะแนนของ \texttt{thailand}
และ \texttt{thailand.win} คือจำนวนครั้งที่ทีมนี้ชนะ
ให้น้องจำง่าย ๆ ว่า จุด \texttt{.} แปลว่า ``เข้าไปหยิบช่องข้อมูลของตัวนี้''

ถ้ามีหลายทีม ให้ใช้ array ของ \texttt{team}

\begin{lstlisting}[language=C]
team teams[100];
\end{lstlisting}

\texttt{teams[0]} คือทีมตัวที่ 1, \texttt{teams[1]} คือทีมตัวที่ 2
และแต่ละช่องใน array ก็เป็น \texttt{struct team} หนึ่งตัว ดังนั้นจึง access field ได้แบบนี้

\begin{lstlisting}[language=C]
strcpy(teams[0].name, "Thailand");
teams[0].points = 1200.00;

strcpy(teams[1].name, "Japan");
teams[1].points = 1850.50;
\end{lstlisting}

อ่านจากซ้ายไปขวาได้ว่า \texttt{teams[0].points} คือ ``คะแนนของทีมที่อยู่ index 0''
และ \texttt{teams[i].goaldiff} คือ ``goal difference ของทีมที่อยู่ index i''

\begin{itemize}
  \item ข้อมูลของทีมหนึ่งทีมอยู่รวมกัน ไม่กระจัดกระจายเป็นหลายตัวแปร
  \item ส่งข้อมูลเข้า function ได้ง่าย เช่นส่ง \texttt{teams[]} เข้า \texttt{printTable}
  \item เวลา loop ผ่าน array เราจัดการทีมทีละทีมด้วย \texttt{teams[i]}
  \item code อ่านง่าย เพราะ field บอกความหมายชัด เช่น \texttt{points}, \texttt{win}, \texttt{goaldiff}
\end{itemize}

สรุปคือ \texttt{struct} ใช้อธิบายว่า ``หนึ่งทีมมีข้อมูลอะไรบ้าง''
ส่วน array ของ \texttt{struct} ใช้เก็บ ``ทีมหลายทีม'' ไว้ใน ranking table เดียวกัน

\endgroup

\end{document}
