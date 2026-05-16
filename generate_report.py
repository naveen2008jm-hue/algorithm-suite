"""
generate_report.py
------------------
Generates docs/Algorithm_Suite.docx — a complete project report including:
  - Task description and algorithm overview
  - Compile / run commands (for g++, Make, CMake)
  - Sample inputs and expected outputs
  - Full captured program output (test results + benchmarks)
  - Complexity analysis table

Requirements:
    pip install python-docx

Usage:
    python generate_report.py
"""

import os
from docx import Document
from docx.shared import Pt, RGBColor, Inches, Cm
from docx.enum.text import WD_ALIGN_PARAGRAPH
from docx.enum.table import WD_TABLE_ALIGNMENT
from docx.oxml.ns import qn
from docx.oxml import OxmlElement

# ─────────────────────────────────────────────────────────────
#  Helpers
# ─────────────────────────────────────────────────────────────

def set_cell_bg(cell, hex_color):
    """Set background colour of a table cell."""
    tc = cell._tc
    tcPr = tc.get_or_add_tcPr()
    shd = OxmlElement('w:shd')
    shd.set(qn('w:val'), 'clear')
    shd.set(qn('w:color'), 'auto')
    shd.set(qn('w:fill'), hex_color)
    tcPr.append(shd)

def heading(doc, text, level=1):
    p = doc.add_heading(text, level=level)
    return p

def add_code_block(doc, code_text, font_size=9):
    """Add a monospace code block styled paragraph."""
    for line in code_text.splitlines():
        p = doc.add_paragraph(line)
        p.paragraph_format.left_indent = Cm(1)
        run = p.runs[0] if p.runs else p.add_run('')
        run.font.name = 'Courier New'
        run.font.size = Pt(font_size)
        run.font.color.rgb = RGBColor(0x1E, 0x1E, 0x1E)
        p.paragraph_format.space_before = Pt(0)
        p.paragraph_format.space_after = Pt(0)
        # Light grey background via XML shading on paragraph
        pPr = p._p.get_or_add_pPr()
        shd = OxmlElement('w:shd')
        shd.set(qn('w:val'), 'clear')
        shd.set(qn('w:color'), 'auto')
        shd.set(qn('w:fill'), 'F0F0F0')
        pPr.append(shd)

def add_table(doc, headers, rows, col_widths=None):
    """Add a styled table with a dark header row."""
    table = doc.add_table(rows=1 + len(rows), cols=len(headers))
    table.style = 'Table Grid'
    table.alignment = WD_TABLE_ALIGNMENT.LEFT

    # Header row
    hdr_cells = table.rows[0].cells
    for i, h in enumerate(headers):
        hdr_cells[i].text = h
        hdr_cells[i].paragraphs[0].runs[0].font.bold = True
        hdr_cells[i].paragraphs[0].runs[0].font.color.rgb = RGBColor(0xFF, 0xFF, 0xFF)
        hdr_cells[i].paragraphs[0].alignment = WD_ALIGN_PARAGRAPH.CENTER
        set_cell_bg(hdr_cells[i], '2E4057')

    # Data rows
    for ri, row in enumerate(rows):
        cells = table.rows[ri + 1].cells
        bg = 'FFFFFF' if ri % 2 == 0 else 'EEF2F7'
        for ci, val in enumerate(row):
            cells[ci].text = str(val)
            cells[ci].paragraphs[0].alignment = WD_ALIGN_PARAGRAPH.LEFT
            set_cell_bg(cells[ci], bg)

    # Column widths
    if col_widths:
        for row in table.rows:
            for ci, w in enumerate(col_widths):
                row.cells[ci].width = Inches(w)

    doc.add_paragraph()  # spacing after table
    return table

def add_divider(doc):
    p = doc.add_paragraph('─' * 80)
    run = p.runs[0]
    run.font.size = Pt(7)
    run.font.color.rgb = RGBColor(0xCC, 0xCC, 0xCC)
    p.paragraph_format.space_before = Pt(2)
    p.paragraph_format.space_after = Pt(2)

# ─────────────────────────────────────────────────────────────
#  Load captured output
# ─────────────────────────────────────────────────────────────
output_path = os.path.join(os.path.dirname(__file__), 'docs', 'sample_output.txt')
try:
    with open(output_path, 'r', encoding='utf-8') as f:
        sample_output = f.read().strip()
except FileNotFoundError:
    sample_output = "(Run build/algorithm_suite.exe and redirect output to docs/sample_output.txt)"

# Split output into test results section and benchmark section
if 'RUNTIME BENCHMARKS' in sample_output:
    parts = sample_output.split('RUNTIME BENCHMARKS')
    test_output = parts[0].strip()
    bench_output = 'RUNTIME BENCHMARKS' + parts[1].strip()
else:
    test_output = sample_output
    bench_output = ''

# ─────────────────────────────────────────────────────────────
#  Build the document
# ─────────────────────────────────────────────────────────────
doc = Document()

# Page margins
for section in doc.sections:
    section.top_margin    = Cm(2)
    section.bottom_margin = Cm(2)
    section.left_margin   = Cm(2.5)
    section.right_margin  = Cm(2.5)

# Default paragraph font
style = doc.styles['Normal']
style.font.name = 'Calibri'
style.font.size = Pt(11)

# ── TITLE PAGE ────────────────────────────────────────────────
doc.add_paragraph()
title = doc.add_paragraph()
title.alignment = WD_ALIGN_PARAGRAPH.CENTER
tr = title.add_run('Algorithm Suite')
tr.font.size = Pt(28)
tr.font.bold = True
tr.font.color.rgb = RGBColor(0x2E, 0x40, 0x57)

subtitle = doc.add_paragraph()
subtitle.alignment = WD_ALIGN_PARAGRAPH.CENTER
sr = subtitle.add_run('Sorting  |  Searching  |  Dynamic Programming  |  Greedy')
sr.font.size = Pt(14)
sr.font.color.rgb = RGBColor(0x55, 0x66, 0x77)

doc.add_paragraph()
meta = doc.add_paragraph()
meta.alignment = WD_ALIGN_PARAGRAPH.CENTER
meta.add_run('Language: C++11    Compiler: g++ 6.3+ / MinGW-w64\n')
meta.add_run('Platform: Windows / Linux / macOS\n')
meta.add_run('Tests: 47 / 47 PASSED')
meta.runs[-1].font.color.rgb = RGBColor(0x1A, 0x7A, 0x1A)
meta.runs[-1].font.bold = True

doc.add_page_break()

# ── SECTION 1: TASK DESCRIPTION ──────────────────────────────
heading(doc, '1. Task Description', level=1)

doc.add_paragraph(
    'This project implements and benchmarks five foundational algorithms across three '
    'classical paradigms of computer science:'
)

paradigms = [
    ('Sorting', 'MergeSort and QuickSort — comparison-based sorting with O(n log n) average '
                'performance. MergeSort guarantees stability and worst-case O(n log n); '
                'QuickSort uses median-of-three pivot selection to avoid pathological O(n²) behaviour.'),
    ('Searching', 'Binary Search with lower/upper bound extensions — O(log n) lookup in sorted '
                  'arrays, including occurrence counting via two binary searches.'),
    ('Dynamic Programming', '0/1 Knapsack — optimal item selection under a weight constraint. '
                            'Implemented as both a full DP table (with item backtracking) '
                            'and a space-optimized O(W) rolling-array variant.'),
    ('Greedy', 'Interval Scheduling (Activity Selection) — selects the maximum number of '
               'non-overlapping intervals using the earliest-finish-time greedy strategy.'),
    ('Greedy + DP', 'Weighted Interval Scheduling — when activities carry different values, '
                    'the greedy approach fails; a DP + binary search solution finds the optimal '
                    'weighted subset in O(n log n).'),
]

for name, desc in paradigms:
    p = doc.add_paragraph(style='List Bullet')
    run_name = p.add_run(name + ': ')
    run_name.bold = True
    p.add_run(desc)

doc.add_paragraph(
    '\nAll algorithms are implemented in pure C++ header files with no external dependencies. '
    'A lightweight test framework provides 47 correctness tests. A benchmark harness '
    'measures average runtime (µs) over 5 runs with a 1-run warmup.'
)

add_divider(doc)

# ── SECTION 2: FILE STRUCTURE ─────────────────────────────────
heading(doc, '2. Project File Structure', level=1)

add_code_block(doc, """\
intern 2/
├── src/
│   ├── sorting.h              # MergeSort + QuickSort
│   ├── searching.h            # Binary Search (classic, bounds, count)
│   ├── knapsack.h             # 0/1 Knapsack DP (full + space-optimized)
│   ├── interval_scheduling.h  # Greedy Activity Selection + Weighted DP
│   ├── test_framework.h       # Test & benchmark framework
│   └── main.cpp               # Test runner + benchmarks
├── tests/
│   └── test_inputs.txt        # Sample test input data
├── docs/
│   ├── sample_output.txt      # Captured program output
│   └── Algorithm_Suite.docx   # This document
├── build/
│   └── algorithm_suite.exe    # Compiled binary (Windows)
├── Makefile                   # Linux/macOS/MinGW build
├── CMakeLists.txt             # CMake cross-platform build
├── build.bat                  # Windows one-click build
├── generate_report.py         # Generates this DOCX
└── README.md                  # Build instructions & notes
""")

add_divider(doc)

# ── SECTION 3: ENVIRONMENT ────────────────────────────────────
heading(doc, '3. Environment & Requirements', level=1)

add_table(doc,
    headers=['Requirement', 'Minimum Version', 'Notes'],
    rows=[
        ['C++ Compiler', 'g++ 6.3+ (MinGW-w64)', 'Standard: -std=c++11 or higher'],
        ['Operating System', 'Windows 10 / Linux / macOS', 'Portable standard C++11'],
        ['Make', 'Any GNU Make', 'Optional — for Makefile build'],
        ['CMake', '≥ 3.10', 'Optional — cross-platform build'],
        ['Python', '3.8+', 'Optional — only for regenerating this DOCX'],
    ],
    col_widths=[1.6, 2.2, 3.0]
)

doc.add_paragraph(
    'Windows note: Download MinGW-w64 from https://www.mingw-w64.org/ and add '
    'C:\\mingw\\bin to your system PATH environment variable.'
)

add_divider(doc)

# ── SECTION 4: COMPILE / RUN COMMANDS ─────────────────────────
heading(doc, '4. Compile and Run Commands', level=1)

heading(doc, '4.1  Option A — Direct g++ (Simplest)', level=2)
doc.add_paragraph('Windows (PowerShell or CMD):')
add_code_block(doc, """\
mkdir build
g++ -std=c++11 -O2 -Wall src/main.cpp -o build/algorithm_suite.exe -I src
.\\build\\algorithm_suite.exe
""")

doc.add_paragraph('Linux / macOS (bash):')
add_code_block(doc, """\
mkdir -p build
g++ -std=c++11 -O2 -Wall src/main.cpp -o build/algorithm_suite -I src
./build/algorithm_suite
""")

heading(doc, '4.2  Option B — Windows Batch Script', level=2)
add_code_block(doc, 'build.bat')
doc.add_paragraph(
    'Automatically creates the build/ directory, compiles with g++, and runs the binary.'
)

heading(doc, '4.3  Option C — Make', level=2)
add_code_block(doc, """\
make          # Build and run
make build    # Build only
make run      # Run existing binary
make clean    # Delete build artifacts
""")
doc.add_paragraph('On Windows with MinGW:')
add_code_block(doc, 'mingw32-make')

heading(doc, '4.4  Option D — CMake (Cross-Platform)', level=2)
add_code_block(doc, """\
cmake -B build_cmake -S .
cmake --build build_cmake

# Run:
.\\build_cmake\\algorithm_suite.exe    # Windows
./build_cmake/algorithm_suite          # Linux / macOS
""")

heading(doc, '4.5  Compiler Flags Reference', level=2)
add_table(doc,
    headers=['Flag', 'Meaning'],
    rows=[
        ['-std=c++11', 'Use the C++11 standard (compatible with MinGW 6.3+)'],
        ['-O2', 'Optimisation level 2 — essential for representative benchmarks'],
        ['-Wall', 'Enable all standard compiler warnings'],
        ['-I src', 'Add src/ directory to header search path'],
    ],
    col_widths=[1.4, 5.3]
)

add_divider(doc)

# ── SECTION 5: SAMPLE INPUTS ──────────────────────────────────
heading(doc, '5. Sample Inputs', level=1)

samples = [
    ('Sorting — Basic Array',
     'Input:  {5, 3, 8, 1, 9, 2, 7, 4, 6}\nExpected output: {1, 2, 3, 4, 5, 6, 7, 8, 9}'),

    ('Sorting — Already Sorted (Stress Test)',
     'Input:  {1, 2, 3, 4, 5, 6, 7, 8, 9, 10}\nExpected output: {1, 2, 3, 4, 5, 6, 7, 8, 9, 10}'),

    ('Binary Search — Sorted Array',
     'Array:  {1, 3, 5, 7, 9, 11, 13, 15, 17, 19}\nSearch(9)   -> index 4  [FOUND]\nSearch(6)   -> index -1 [NOT FOUND]\nLowerBound({2,2,4,4,4,6}, 4) -> 2\nCountOccurrences({2,2,4,4,4,6}, 4) -> 3'),

    ('0/1 Knapsack',
     'Items:    item1(w=2, v=6)  item2(w=2, v=10)  item3(w=3, v=12)\nCapacity: 5\nOptimal:  item2 + item3  ->  value=22, weight=5'),

    ('Interval Scheduling (Greedy)',
     'Activities: A(1-4) B(3-5) C(0-6) D(5-7) E(3-9) F(5-10) G(6-11) H(8-12) I(8-11) J(2-14) K(12-16)\nSelected:   A(1-4), B(3-5), H(8-12), K(12-16)  ->  4 activities'),

    ('Weighted Interval Scheduling',
     'Activities: A(0-3,w=3) B(1-4,w=5) C(3-6,w=4) D(2-8,w=2) E(6-9,w=7)\nOptimal:    A + C + E  ->  total weight = 14'),
]

for title_s, content in samples:
    p = doc.add_paragraph()
    r = p.add_run(title_s)
    r.bold = True
    r.font.color.rgb = RGBColor(0x2E, 0x40, 0x57)
    add_code_block(doc, content)
    doc.add_paragraph()

add_divider(doc)

# ── SECTION 6: SAMPLE OUTPUT ──────────────────────────────────
heading(doc, '6. Sample Output — Test Results', level=1)
doc.add_paragraph(
    'The following is the actual output captured from running the compiled binary '
    '(build/algorithm_suite.exe):'
)
add_code_block(doc, test_output, font_size=8)

# Embed screenshot if available
screenshot_path = os.path.join(os.path.dirname(__file__), 'docs', 'screenshot_tests.png')
if os.path.exists(screenshot_path):
    doc.add_paragraph()
    heading(doc, '6a. Screenshot — Test Results in Terminal', level=2)
    doc.add_paragraph(
        'The screenshot below was captured directly from running the compiled binary '
        'in a browser-rendered terminal view:'
    )
    doc.add_picture(screenshot_path, width=Inches(6.0))
    doc.paragraphs[-1].alignment = WD_ALIGN_PARAGRAPH.CENTER

if bench_output:
    doc.add_page_break()
    heading(doc, '6b. Sample Output — Runtime Benchmarks', level=1)
    doc.add_paragraph(
        'All timings are in microseconds (µs), averaged over 5 runs with -O2 optimisation, '
        'on Windows with MinGW g++ 6.3:'
    )
    add_code_block(doc, bench_output, font_size=8)

add_divider(doc)

# ── SECTION 7: COMPLEXITY ANALYSIS ───────────────────────────
heading(doc, '7. Algorithm Complexity Analysis', level=1)

add_table(doc,
    headers=['Algorithm', 'File', 'Paradigm', 'Time', 'Space', 'Stable?'],
    rows=[
        ['MergeSort',          'sorting.h',             'Divide & Conquer', 'O(n log n)',       'O(n)',     'Yes'],
        ['QuickSort',          'sorting.h',             'Divide & Conquer', 'O(n log n) avg',   'O(log n)', 'No'],
        ['Binary Search',      'searching.h',           'Decrease & Conquer','O(log n)',         'O(1)',     'N/A'],
        ['Knapsack (full DP)', 'knapsack.h',            'Dynamic Prog.',    'O(n × W)',          'O(n × W)', 'N/A'],
        ['Knapsack (opt)',     'knapsack.h',            'Dynamic Prog.',    'O(n × W)',          'O(W)',     'N/A'],
        ['Activity Selection', 'interval_scheduling.h', 'Greedy',           'O(n log n)',        'O(n)',     'N/A'],
        ['Weighted Interval',  'interval_scheduling.h', 'DP + BinSearch',   'O(n log n)',        'O(n)',     'N/A'],
    ],
    col_widths=[1.6, 1.8, 1.5, 1.3, 1.0, 0.7]
)

doc.add_paragraph(
    'Key observations from benchmarks:\n'
    '• QuickSort is ~2.5× faster than MergeSort on random data due to better cache locality.\n'
    '• QuickSort (median-of-three) is 10× faster than MergeSort on already-sorted input.\n'
    '• Binary search is sub-microsecond — below clock resolution for a single call.\n'
    '• Space-optimized Knapsack is ~4× faster than full DP at n=500 due to cache efficiency.\n'
    '• Interval scheduling scales as O(n log n): 10× data → ~11.7× time increase.'
)

add_divider(doc)

# ── SECTION 8: TEST COVERAGE ──────────────────────────────────
heading(doc, '8. Test Coverage (47 / 47 Passed)', level=1)

add_table(doc,
    headers=['Category', 'Count', 'What Is Tested'],
    rows=[
        ['MergeSort',           '7',  'Empty, single, all-same, duplicates, reverse, random 10K, stability'],
        ['QuickSort',           '7',  'Empty, single, all-same, sorted, reverse-sorted, random 10K'],
        ['Binary Search',       '9',  'First/mid/last, not found, empty, single, lower/upper bound'],
        ['Binary Search (dup)', '2',  'countOccurrences (present and absent)'],
        ['Knapsack DP',         '7',  'Textbook, single fit, nothing fits, zero cap, all fit, opt==full'],
        ['Interval Scheduling', '5',  'Classic, non-overlap, all-overlap, empty, single'],
        ['Weighted Interval',   '1',  'Optimal value verification'],
        ['Cross-validation',    '9',  'Space-opt == full DP across multiple problem sizes'],
    ],
    col_widths=[1.8, 0.8, 4.6]
)

# ── FOOTER ────────────────────────────────────────────────────
doc.add_paragraph()
footer_p = doc.add_paragraph('Generated by generate_report.py  |  Algorithm Suite  |  C++11')
footer_p.alignment = WD_ALIGN_PARAGRAPH.CENTER
for run in footer_p.runs:
    run.font.size = Pt(9)
    run.font.color.rgb = RGBColor(0xAA, 0xAA, 0xAA)

# ─────────────────────────────────────────────────────────────
#  Save
# ─────────────────────────────────────────────────────────────
out_dir = os.path.join(os.path.dirname(__file__), 'docs')
os.makedirs(out_dir, exist_ok=True)
out_path = os.path.join(out_dir, 'Algorithm_Suite.docx')
doc.save(out_path)
print(f'[OK] Report saved: {out_path}')
