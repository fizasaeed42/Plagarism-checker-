# Software Requirements Summary: Plagiarism Checker

This document summarizes the repository as the sole source for a future Software Requirements Specification (SRS). It distinguishes evidence found in the repository from deductions and unresolved information.

**Evidence labels**
- **[Confirmed]** means the statement is directly supported by repository source or files.
- **[Inferred]** means it is a reasonable conclusion based on the confirmed evidence.
- **[Unknown]** means the repository does not provide enough evidence to decide.

## 1. Overview

**Project name**
- [Confirmed] The project identifies itself in the browser title and heading as “Plagiarism Checker” (`index.html`, lines 2-4 and 131).
- [Confirmed] The C++ console source implements a plagiarism/similarity checker under the project name context (`main.cpp`).

**Purpose and problem solved**
- [Confirmed] The project accepts text from two documents and reports a percentage similarity (`main.cpp`, lines 160-186; `index.html`, lines 9-125).
- [Confirmed] The web implementation also reports a risk level, matched-word count, and a short assessment (`index.html`, lines 91-125).
- [Confirmed] The C++ implementation reports the word count, common words, matched-word set, similarity, maximum word count, and a generated-report message (`main.cpp`, lines 153-212).
- [Inferred] The intended problem is a laboratory-level demonstration of text comparison and OOP concepts, because the repository is a compact student-style console and web implementation and contains no production integration or documentation.

**Scope**
- [Confirmed] Scope is limited to local text comparison of two supplied inputs (`main.cpp`, lines 142-143 and 160-186; `index.html`, lines 136-147).
- [Confirmed] The C++ implementation reads files, compares whitespace-delimited strings, prints to the console, and writes `result.txt` (`main.cpp`, lines 46-60 and 187-200).
- [Confirmed] The web implementation loads text files into text areas, allows pasted text, compares browser-side text, and updates the page dynamically (`index.html`, lines 67-125 and 156-182).
- [Confirmed] It is not a database-backed document management system; no database code or API layer exists (`main.cpp`; `index.html`; repository file list).
- [Unknown] A production similarity threshold, allowed similarity result, grading policy, or legal definition of plagiarism is not specified.
- [Unknown] Whether the project is intended to support files, pasted documents, both, or both as separate implementations is only partially specified by the code.

**Intended users**
- [Confirmed] The C++ implementation has no sign-in or role selection and treats the operator as a local console user (`main.cpp`, lines 130-219).
- [Confirmed] The web implementation has a single page containing document selectors and a comparison button, with no login or role screen (`index.html`, lines 128-152).
- [Inferred] The intended users are lab students, instructors, or demonstrators evaluating an educational similarity concept.
- [Unknown] The repository does not identify the organization, course, or target users explicitly.

## 2. Technology Stack

**Languages and formats**
- [Confirmed] C++ is used by `main.cpp`, with standard C++ library headers (`iostream`, `string`, `fstream`, `sstream`, `vector`, `set`) (`main.cpp`, lines 1-6).
- [Confirmed] HTML5 is used for the browser interface (`index.html`, line 1).
- [Confirmed] JavaScript is embedded directly in `index.html`; there is no separate `.js` file (`index.html`, lines 7-127 and 154-182).
- [Confirmed] CSS is used for presentation in `style.css` (`style.css`, lines 1-71).
- [Confirmed] Text output is written to `result.txt` by the C++ program (`main.cpp`, lines 187-195).

**C++ standard**
- [Confirmed] `override` is used, so the source requires at least C++11 (`main.cpp`, line 124).
- [Confirmed] The source also uses standard C++ features such as range-based `for`, which requires C++11 (`main.cpp`, lines 192 and 198).
- [Unknown] The repository has no project file or build configuration declaring a required standard or supported compiler.
- [Confirmed] The source successfully compiled in C++11 with g++ during repository analysis, but this compiler result is not a repository requirement or compatibility claim.
- [Unknown] The code could compile under later standards, but no repository build matrix establishes it.

**Libraries and APIs**
- [Confirmed] C++ standard library components used by the program are `iostream`, `string`, `fstream`, `sstream`, `vector`, and `set` (`main.cpp`, lines 1-6).
- [Confirmed] The browser uses the native DOM API (`document.getElementById`) and `FileReader` (`index.html`, lines 11-18 and 156-182).
- [Confirmed] No third-party JavaScript, CSS, C++ library, framework, or package manifest is present.
- [Confirmed] No external network service or API endpoint is referenced (`index.html`; `main.cpp`; `style.css`).

**Compiler and tools**
- [Confirmed] No compiler, IDE, makefile, CMake file, or build script is committed.
- [Confirmed] `plagiarism.exe` is present and is identified by the local file utility as a 64-bit Windows PE executable (`plagiarism.exe`; repository file list). This is a binary artifact, not source evidence.
- [Unknown] The compiler that produced `plagiarism.exe`, the compiler version, and the source revision represented by the executable are not stated in the repository.
- [Unknown] The repository does not specify browser support or browser versions.

**Runtime deployment**
- [Confirmed] The web page is a static HTML/CSS/JavaScript page and has no server-side deployment configuration (`index.html`; `style.css`).
- [Confirmed] The C++ program is a native console executable, as indicated by its `main` entry point and console I/O (`main.cpp`, lines 130-219).

## 3. Architecture

### 3.1 Components

**C++ component architecture**
- [Confirmed] `Document` owns private text and exposes constructors, a destructor, setters, getters, file loading, word extraction, and word counting (`main.cpp`, lines 17-87).
- [Confirmed] `PlagiarismChecker` performs similarity calculation and provides overloaded `checkSimilarity` methods (`main.cpp`, lines 101-112).
- [Confirmed] `ReportGenerator` prints a fixed report-generation message (`main.cpp`, lines 113-120).
- [Confirmed] `StudentDocument` derives from both `Document` and `ReportGenerator` and overrides `displayText` (`main.cpp`, lines 121-128).
- [Confirmed] `main` coordinates file loading, comparison, console output, result file writing, and demonstration calls (`main.cpp`, lines 130-219).
- [Confirmed] A module-level templated `maximum` function returns the larger of two values of the same template type (`main.cpp`, lines 8-16).
- [Confirmed] Friend functions access private `Document::text` (`main.cpp`, lines 89-98).

**Web component architecture**
- [Confirmed] The HTML document contains the title, headings, labels, two file inputs, two text areas, a comparison button, and two result containers (`index.html`, lines 128-151).
- [Confirmed] `checkPlagiarism()` reads both text areas, normalizes them, splits and filters words, calculates similarity, and updates the DOM (`index.html`, lines 9-125).
- [Confirmed] One change listener loads the first selected file into `doc1`; a second loads the second file into `doc2` (`index.html`, lines 156-182).
- [Confirmed] `style.css` provides the visual layout and styling for the page (`style.css`).

### 3.2 C++ data flow

```mermaid
flowchart TD
    A[Operator starts console program] --> B[Construct StudentDocument doc1]
    B --> C[Construct StudentDocument doc2]
    C --> D[Load sample1.txt into doc1]
    D --> E[Load sample2.txt into doc2]
    E --> F[Split text into whitespace-delimited words]
    F --> G[Count document 1 and document 2 words]
    F --> H[For each doc1 word, search doc2 words]
    H --> I[Count matching occurrences and unique set of matched words]
    I --> J[Divide common count by doc1 word count]
    J --> K[Print console report]
    J --> L[Write result.txt]
```

**C++ flow evidence**
- [Confirmed] `main` constructs two documents and calls fixed filenames `sample1.txt` and `sample2.txt` (`main.cpp`, lines 134-143).
- [Confirmed] `getWords` uses `stringstream` and whitespace extraction (`main.cpp`, lines 66-75).
- [Confirmed] Comparison uses nested loops and stops searching a `words2` value after the first match (`main.cpp`, lines 163-175).
- [Confirmed] Results are shown on console and written to `result.txt` (`main.cpp`, lines 177-200).

### 3.3 Web data flow

```mermaid
flowchart TD
    A[User pastes text or selects files] --> B[FileReader loads selected files when used]
    B --> C[Text area values update]
    A --> C
    C --> D[User activates Check Plagiarism]
    D --> E[Read both text areas]
    E --> F[Convert both texts to lowercase]
    F --> G[Split on whitespace]
    G --> H[Remove exact ignore-word matches]
    H --> I[Count doc1 words found in doc2]
    I --> J[Divide common count by filtered doc1 word count]
    J --> K[Map percentage to risk level]
    K --> L[Update result and report DOM elements]
```

**Web flow evidence**
- [Confirmed] File selection populates text areas through `FileReader` (`index.html`, lines 156-182).
- [Confirmed] Manual pasted text and loaded text share the same text-area values (`index.html`, lines 138-144).
- [Confirmed] The browser performs normalization, filtering, matching, percentage calculation, and DOM output locally (`index.html`, lines 9-125).

### 3.4 C++ class diagram

```mermaid
classDiagram
    class Document {
        -string text
        +static int totalDocuments
        +Document()
        +~Document()
        +bool operator==(Document& other)
        +void setText(string)
        +void displayText() virtual
        +void loadFile(string)
        +string getText()
        +vector~string~ getWords()
        +int wordCount()
        +friend showText(Document)
        +friend showDocument(Document&)
    }

    class PlagiarismChecker {
        +double checkSimilarity(int, int)
        +double checkSimilarity(double, double)
    }

    class ReportGenerator {
        +void generateReport()
    }

    class StudentDocument {
        +void displayText() override
    }

    Document <|-- StudentDocument
    ReportGenerator <|-- StudentDocument
```

[Confirmed] The diagram reflects actual C++ declarations and methods (`main.cpp`, lines 17-128).

### 3.5 OOP and language-concept assessment

| Concept | Repository usage | Real work or demonstration | Status and evidence |
|---|---|---|---|
| Encapsulation | `Document::text` is private; public accessors and mutators manage it | Real for text storage and access | [Confirmed] (`main.cpp`, lines 19-20, 35-37, 62-64) |
| Abstraction | Separate classes for document, checker, and report, plus public methods | Partial; the classes separate operations but lack formal interface documentation | [Confirmed] (`main.cpp`, lines 17-128) |
| Inheritance | `StudentDocument` publicly inherits `Document` and `ReportGenerator` | Real inheritance; used to produce the student display and report call | [Confirmed] (`main.cpp`, lines 121-128) |
| Overloading | `checkSimilarity` has `int,int` and `double,double` overloads | Real but only the `int,int` overload is called from `main` | [Confirmed] (`main.cpp`, lines 103-111, 179-183) |
| Overriding | `StudentDocument::displayText()` overrides `Document::displayText()` | Real and invoked after loading | [Confirmed] (`main.cpp`, lines 124-127, 155) |
| Virtual functions | `Document::displayText()` is virtual | Real polymorphism is demonstrated through a `Document*` pointing to `StudentDocument` | [Confirmed] (`main.cpp`, lines 39-45, 138-144) |
| Pure virtual functions | None | Missing; no pure virtual declaration or abstract class | [Confirmed] The source has no `= 0` declaration (`main.cpp`) |
| Operator overloading | `Document::operator==` compares text strings | Real and used to identify equal raw text | [Confirmed] (`main.cpp`, lines 31-34, 145-152) |
| Constructors | Default constructor initializes empty text and increments the static counter | Real; invoked for both student documents | [Confirmed] (`main.cpp`, lines 22-26, 135-136) |
| Destructors | `Document::~Document` exists but contains no cleanup behavior | Demonstration only | [Confirmed] (`main.cpp`, lines 27-30) |
| Static members | `Document::totalDocuments` is incremented by constructors and displayed | Real for counting constructed `Document` objects | [Confirmed] (`main.cpp`, lines 88, 100) |
| Friend functions | `showText` and `showDocument` access private text | Real demonstration | [Confirmed] (`main.cpp`, lines 89-98) |
| Templates | `maximum(T,T)` generic function is used for word counts | Real comparison logic | [Confirmed] (`main.cpp`, lines 8-16, 203-207) |
| Composition | `main` owns/aggregates `StudentDocument` objects and a checker; no composition relationship is modeled as a class attribute | Partial/direct object ownership only | [Confirmed] (`main.cpp`, lines 134-136) |
| Exception handling | `loadFile` throws a C-style string and `main` catches C-style strings | Partial; catches only this exact throw type and does not handle other failures | [Confirmed] (`main.cpp`, lines 48-53, 215-218) |
| File handling | C++ `ifstream` loads documents and `ofstream` writes report | Real in C++; no input files are committed | [Confirmed] (`main.cpp`, lines 46-60, 187-195) |

[Unknown] The use of each OOP concept as an explicit lab requirement is not documented in a requirement file.

## 4. User Roles and Permissions

- [Confirmed] The C++ implementation does not implement authentication, authorization, or per-user permissions (`main.cpp`).
- [Confirmed] The web implementation does not implement authentication, authorization, or per-user permissions (`index.html`).
- [Inferred] A single local operator role is the only demonstrable role.
- [Confirmed] The web operator can paste text, select a local file for either document, and trigger a check (`index.html`, lines 136-147).
- [Confirmed] The C++ operator starts a fixed process and has no interactive document-prompt menu (`main.cpp`, lines 130-219).
- [Unknown] Whether teachers, students, and administrators should be separate roles is not decided by the repository.
- [Unknown] Privacy, sharing, document retention, and administrator permissions are not defined.

## 5. Functional Features

| ID | Description | Version | Role | Preconditions | Inputs | Processing | Output | Validation and error handling | Status | Evidence |
|---|---|---|---|---|---|---|---|---|---|---|
| F-01 | Load C++ document text from a file | C++ | Local console operator | Working directory contains a readable file | Fixed filename `sample1.txt` or `sample2.txt` | Open file; read each line; append line plus trailing space | Populate private `text` | Throws `File not found!` if `ifstream` cannot open; catch prints it | [Partially implemented] / missing required files | `main.cpp` lines 46-60, 142-143, 215-218 |
| F-02 | Load web document text from a selected file | Web | Browser operator | A file is selected and browser supports `FileReader` | `file1` or `file2` file input | `readAsText` and assign result to corresponding text area | Filled textarea | No explicit cancellation, unsupported-API, read-error, or file-type validation | [Implemented with limitations] | `index.html` lines 156-182 |
| F-03 | Enter/paste document text manually | Web | Browser operator | Browser page is open | Text in `doc1` or `doc2` | DOM stores raw textarea value | Text remains editable | No format or length validation | [Implemented] | `index.html` lines 138-144 |
| F-04 | Compare C++ documents for raw text equality | C++ | Local console operator | Both files have loaded | Private text strings | `operator==` compares complete text strings | “Documents are same” or “Documents are different” | No normalization before comparison | [Implemented] | `main.cpp` lines 31-34, 145-152 |
| F-05 | Count whitespace-delimited C++ words | C++ | Local console operator | A document has loaded | Loaded text | Use `stringstream >> word` repeatedly | Integer word count | Empty text returns zero | [Implemented] | `main.cpp` lines 77-87 |
| F-06 | Count web words after ignore filtering | Web | Browser operator | Page is open | Both textarea values | Lowercase, trim, split on whitespace, remove exact ignore words | Filtered arrays and denominator for document 1 | Empty document 1 produces similarity 0 without percentage division | [Implemented] | `index.html` lines 67-90 |
| F-07 | Find common C++ words | C++ | Local console operator | Both files have loaded | Word vectors | Nested loop: for each `words1` item, find an exact match in `words2` and stop after first match | Integer `common`; `set<string> commonWords` for unique matches | Case, punctuation, and repeated-word semantics are exact-string based | [Implemented] | `main.cpp` lines 160-175 |
| F-08 | Find common web words | Web | Browser operator | Text exists | Filtered word arrays | Increment once for each occurrence in filtered `words1` when `words2.includes(word)` | Integer matched keyword count | Repeated `doc1` words count repeatedly; ignore list applied before matching | [Implemented] | `index.html` lines 75-83 |
| F-09 | Calculate C++ similarity | C++ | Local console operator | Documents loaded | Common count and document 1 word count | `common / doc1.wordCount() * 100` | Double similarity percentage | No guard for zero document 1 words; integer overload behavior may yield infinity/NaN or an invalid result | [Partially implemented] | `main.cpp` lines 104-107, 178-186 |
| F-10 | Calculate web similarity | Web | Browser operator | Button is activated | Common count and filtered document 1 length | `common / words1.length * 100`, guard by `words1.length > 0` | Rounded percentage through `toFixed(0)` | Empty filtered document 1 gives 0; no upper bound if common count exceeds denominator | [Implemented] | `index.html` lines 85-107 |
| F-11 | Map web similarity to risk level | Web | Browser operator | Similarity has been calculated | Similarity percentage | >=75 high, >=40 moderate, otherwise low | Risk level text | Fixed thresholds only | [Implemented] | `index.html` lines 91-104 |
| F-12 | Write C++ result file | C++ | Local console operator | Comparison succeeds | Similarity and unique matched set | Open `result.txt` and overwrite it | Similarity and matched words | No check that `ofstream` opened successfully | [Implemented with limitations] | `main.cpp` lines 187-195 |
| F-13 | Display C++ report | C++ | Local console operator | Comparison or loading completed | Document and comparison data | Print console text and report message | Console lines | Missing-file case only prints catch message | [Implemented] | `main.cpp` lines 153-212 |
| F-14 | Display web report | Web | Browser operator | Button is activated | Similarity, common count, and level | Write HTML into `#result` and `#report` | Percentage and report panel | Uses HTML concatenation from fixed strings only; no dynamic input is injected as HTML | [Implemented] | `index.html` lines 106-125 |
| F-15 | Return maximum of document word counts | C++ | Local console operator | Both documents loaded | Document 1 and document 2 word counts | Template `maximum` compares values | Maximum count printed | No special empty-document handling | [Implemented] | `main.cpp` lines 203-207 |
| F-16 | Demonstrate virtual dispatch | C++ | Lab operator | `doc1` loaded | Pointer from base `Document*` to `StudentDocument` | Call virtual `displayText` | Student-prefixed text and document counter | Demonstration only, despite real behavior | [Implemented as demonstration] | `main.cpp` lines 138-144 |
| F-17 | Demonstrate static/friend/template behavior | C++ | Lab operator | Program constructs documents | Constructed objects and document text | Increment static count; call friend functions; call template maximum | Console-only output | No relation to report accuracy | [Implemented as demonstration] | `main.cpp` lines 92-100, 203-212 |

**Fully implemented features**
- [Confirmed] Web text entry, file loading, lowercasing, ignore-word filtering, common-word counting, similarity, levels, and DOM report output are implemented (`index.html`, lines 9-125 and 156-182).
- [Confirmed] C++ file loading, word extraction, exact matching, console reporting, and `result.txt` writing are implemented (`main.cpp`, lines 46-60 and 160-212).

**Partial, placeholder, or unused features**
- [Confirmed] `PlagiarismChecker::checkSimilarity(double,double)` is present but is not called; only the `int,int` overload is called (`main.cpp`, lines 108-111 and 179-183).
- [Confirmed] `setText` and `getText` are public but are not called in `main` (`main.cpp`, lines 35-37 and 62-64).
- [Confirmed] `showText` is called once before files are loaded, so it prints an empty string and does not add to the report (`main.cpp`, lines 137 and 92-95).
- [Confirmed] `ReportGenerator::generateReport` prints only a fixed placeholder message rather than a calculated report (`main.cpp`, lines 113-120 and 212).
- [Confirmed] The C++ destructor is empty (`main.cpp`, lines 27-30).
- [Unknown] The executable may contain additional behavior not represented in this source, but repository evidence cannot establish it and it must not be assumed.

## 6. Main Use Cases and Workflows

### UC-01: Web pasted-text comparison
- [Confirmed] The user opens `index.html`, enters text in both text areas, and clicks **Check Plagiarism** (`index.html`, lines 128-147).
- [Confirmed] The system lowercases text, splits on whitespace, removes ignore words, counts `doc1` words found in `doc2`, calculates the percentage, and renders the report (`index.html`, lines 9-125).
- **Alternative path:** The user edits the text or loads a file, then clicks again.
- **Failure path:** Empty `doc1` yields `0%` because the function sets similarity to zero without a division (`index.html`, lines 85-90).
- **Failure path:** Empty `doc2` yields `0%` if `doc1` has words (`index.html`, lines 75-90).

### UC-02: Web file comparison
- [Confirmed] The user chooses one file for each file input (`index.html`, lines 136-142).
- [Confirmed] Each change event loads the file's text into the corresponding textarea (`index.html`, lines 156-182).
- **Alternative path:** The user manually overwrites loaded text before comparison.
- **Failure path:** Selecting no file or canceling a file chooser is not explicitly handled (`index.html`, lines 158 and 172).
- **Failure path:** Browser file-read failures are not handled by `onerror` or exceptions (`index.html`, lines 160-167 and 174-181).

### UC-03: C++ fixed-file comparison
- [Confirmed] The operator compiles `main.cpp` and runs the executable from a directory containing `sample1.txt` and `sample2.txt` (`main.cpp`, lines 142-143).
- [Confirmed] The program loads each file, compares exact text and words, prints the report, and overwrites `result.txt` (`main.cpp`, lines 142-212).
- **Failure path:** Missing `sample1.txt` or `sample2.txt` throws `File not found!`, and the catch prints the message (`main.cpp`, lines 48-53 and 215-218).
- [Confirmed] The repository does not contain either sample file.
- **Failure path:** If the result file cannot be opened, the code does not detect or report that problem (`main.cpp`, lines 187-195).

### UC-04: Identical documents
- **C++:** [Confirmed] Documents are reported as identical only when their raw text strings are exactly equal, including case and punctuation because `operator==` uses `text == other.text` (`main.cpp`, lines 31-34).
- **C++:** [Confirmed] Similarity can still be 100% for other exact matching word lists only if every `doc1` word is found in `doc2` (`main.cpp`, lines 164-183).
- **Web:** [Confirmed] Capital differences disappear because both texts are lowercased (`index.html`, lines 11-19).
- **Web:** [Confirmed] Punctuation is not removed, so punctuation is part of a whitespace-delimited token (`index.html`, lines 67-74).
- **Web:** [Confirmed] Ignored words are removed from both document arrays, so their presence does not reduce similarity (`index.html`, lines 20-74).

### UC-05: Capital and punctuation differences
- [Confirmed] C++ comparisons are case-sensitive and punctuation-sensitive: `Apple` differs from `apple`, and `word` differs from `word,` (`main.cpp`, lines 66-75 and 168-172).
- [Confirmed] C++ raw equality is also case-sensitive (`main.cpp`, lines 31-34).
- [Confirmed] Web comparisons ignore capital letters but do not strip punctuation (`index.html`, lines 11-19 and 67-74).
- [Inferred] A sentence differing only by capitalization will compare differently in C++ but may compare identically in web after lowercasing.

### UC-06: Repeated words
- [Confirmed] C++ increments `common` once for each occurrence of a `words1` word that matches any `words2` position; the loop breaks after the first match for that occurrence (`main.cpp`, lines 164-172).
- [Confirmed] C++ stores matched words only once in `set<string>` (`main.cpp`, lines 163 and 192-195).
- [Confirmed] Web increments `common` once for each occurrence in filtered `words1` that exists anywhere in filtered `words2` (`index.html`, lines 77-82).
- [Inferred] The repeated-word behavior can count a repeated `doc1` word against a single occurrence in `doc2`; neither implementation enforces a one-to-one occurrence count.

### UC-07: Empty or ignore-only content
- [Confirmed] C++ word count is zero for empty text and `checkSimilarity(int,int)` has no zero-denominator guard (`main.cpp`, lines 77-87 and 104-107).
- [Confirmed] Web sets similarity to zero when filtered `doc1` has no words (`index.html`, lines 85-90).
- [Confirmed] Web ignore-only document text produces an empty filtered word array and the 0% result if no remaining words exist (`index.html`, lines 67-74 and 85-90).
- [Unknown] An ignore-only C++ document has no ignore-word filtering and is counted as normal words (`main.cpp`, lines 66-75).

## 7. Data

### 7.1 Files

| File or input | Type | Purpose | Constraints | Status |
|---|---|---|---|---|
| `main.cpp` | C++ source | Console implementation | Requires C++11 or later for `override` and range-based loops | [Confirmed] |
| `index.html` | HTML/embedded JavaScript | Web implementation | Requires DOM and `FileReader` support | [Confirmed] |
| `style.css` | CSS | Web presentation | Relative link from `index.html` | [Confirmed] |
| `result.txt` | Text output | C++ similarity and matched words | Overwritten in C++ working directory; current repository value is “Similarity: 0%” | [Confirmed] |
| `plagiarism.exe` | Windows PE32+ executable | Prebuilt binary artifact | 64-bit; source relationship unknown | [Confirmed artifact only] |
| `sample1.txt` | C++ text input | First document | Not committed; fixed relative path | [Missing] |
| `sample2.txt` | C++ text input | Second document | Not committed; fixed relative path | [Missing] |

### 7.2 C++ in-memory data

- [Confirmed] `Document::text` is a private `std::string` (`main.cpp`, lines 19-20).
- [Confirmed] `Document::totalDocuments` is a public static `int`, initialized to zero (`main.cpp`, lines 88 and 100).
- [Confirmed] `getWords()` returns `std::vector<std::string>` (`main.cpp`, lines 66-75).
- [Confirmed] `common` is an `int` matching-occurrence count (`main.cpp`, lines 162-172).
- [Confirmed] `commonWords` is `std::set<std::string>`, which removes duplicates and lexicographically orders output iteration (`main.cpp`, lines 163 and 192-200).
- [Confirmed] `similarity` is a `double` (`main.cpp`, lines 178-186).
- [Confirmed] `checker`, `doc1`, and `doc2` are local objects (`main.cpp`, lines 134-136).
- [Confirmed] `ptr` is a `Document*` pointing to `doc1`, used to demonstrate virtual dispatch (`main.cpp`, lines 138-144).
- [Unknown] Maximum text size and maximum word count are not declared or validated.
- [Unknown] Encoding is not specified beyond `std::string` and standard stream behavior.

### 7.3 Web in-memory data

- [Confirmed] `text1` and `text2` are strings, lowercased from textarea values (`index.html`, lines 11-19).
- [Confirmed] `ignoreWords` is an array of exact string tokens (`index.html`, lines 20-66).
- [Confirmed] `words1` and `words2` are JavaScript arrays produced by whitespace splitting and filtering (`index.html`, lines 67-74).
- [Confirmed] `common` is a numeric count (`index.html`, lines 75-83).
- [Confirmed] `similarity` is a JavaScript number and `level` is a string (`index.html`, lines 85-104).
- [Confirmed] File contents live in text-area values after `FileReader.onload` (`index.html`, lines 162-167 and 176-181).
- [Unknown] Maximum browser input size is not constrained.
- [Unknown] Character encoding is not configured explicitly for file reads.

### 7.4 Database and conceptual ER model

- [Confirmed] No SQL, database driver, schema, migration, ORM, or data-service code exists in the repository.
- [Confirmed] No persistent document or user entity is implemented.
- [Inferred] The conceptual ER diagram below describes only code-level entities and report artifacts; it is not a database schema.

```mermaid
erDiagram
    DOCUMENT {
        string text
        int wordCount
    }
    PLAGIARISM_CHECKER {
        int commonWordCount
        double similarity
    }
    MATCHED_WORD {
        string word
    }
    REPORT {
        double webSimilarity
        string riskLevel
        int matchedKeywordCount
    }
    DOCUMENT ||--o{ MATCHED_WORD : "contributes"
    DOCUMENT ||--|| PLAGIARISM_CHECKER : "is compared"
    PLAGIARISM_CHECKER ||--|| REPORT : "produces"
```

[Confirmed limitation] This diagram has no physical database implementation and therefore has no primary keys, foreign keys, transactions, or persistence in the repository.

## 8. Interfaces

### 8.1 Console interface

- [Confirmed] Console output includes the polymorphism test label, document text, document counts, common-word count, similarity, matched words, maximum word count, friend output, and report message (`main.cpp`, lines 140-212).
- [Confirmed] Console input is not implemented through `cin`; filenames are fixed constants in source (`main.cpp`, lines 142-143).
- [Confirmed] The console catch prints “File not found!” for a missing file (`main.cpp`, lines 215-218).
- [Confirmed] Output is never cleared or formatted into sections beyond text labels and line breaks.

### 8.2 Web screen and controls

- [Confirmed] The page displays an `<h1>` titled “Plagiarism Checker” (`index.html`, lines 131).
- [Confirmed] The form-like controls are two file inputs and two text areas (`index.html`, lines 136-144).
- [Confirmed] A full-width button calls `checkPlagiarism()` by inline `onclick` (`index.html`, lines 145-147).
- [Confirmed] Result text is initially 0% and is changed by JavaScript (`index.html`, lines 148-151).
- [Confirmed] The report container is initially empty (`index.html`, line 151).
- [Confirmed] CSS provides an 80%-width centered container, white card, fixed 150-pixel text area height, blue button, and green result text (`style.css`, lines 12-71).

### 8.3 Files read and written

- [Confirmed] C++ reads `sample1.txt` and `sample2.txt` relative to the process working directory (`main.cpp`, lines 142-143).
- [Confirmed] C++ writes `result.txt` relative to the process working directory (`main.cpp`, line 187).
- [Confirmed] The web reads selected local files through `FileReader` (`index.html`, lines 160-181).
- [Confirmed] The web writes no file and has no download or save feature (`index.html`).

### 8.4 APIs, external services, and hardware

- [Confirmed] **API endpoints:** Not applicable. No HTTP client, server, route, or API endpoint exists in the repository.
- [Confirmed] **External services:** Not applicable. The web and C++ implementations perform only local processing.
- [Confirmed] **Hardware interfaces:** Not applicable. The source uses only console, DOM, and local file APIs.
- [Confirmed] **Network services:** Not applicable. No network call or dependency is present.

## 9. Business Rules

### 9.1 C++ rules

- [Confirmed] Word splitting uses `std::stringstream >> word`, so whitespace is the separator and punctuation remains attached to words (`main.cpp`, lines 66-75).
- [Confirmed] Capitalization is significant; matching uses exact C++ string equality (`main.cpp`, lines 168-172).
- [Confirmed] Punctuation is significant because there is no punctuation normalization (`main.cpp`, lines 66-75).
- [Confirmed] No ignored-word list exists in the C++ implementation (`main.cpp`).
- [Confirmed] Repeated matching occurrences in `words1` are counted separately, while `commonWords` deduplicates them (`main.cpp`, lines 163-172).
- [Confirmed] Similarity is `common occurrence count / document 1 word count * 100` (`main.cpp`, lines 178-183).
- [Confirmed] There is no C++ risk-level classification, only a numeric percentage (`main.cpp`, lines 184-186).
- [Confirmed] The exact-text equality rule is independent of the word similarity calculation (`main.cpp`, lines 31-34 and 145-152).
- [Confirmed] The maximum rule is a template-based maximum of document 1 and document 2 word counts (`main.cpp`, lines 203-207).

### 9.2 Web rules

- [Confirmed] Both texts are converted to lowercase before splitting (`index.html`, lines 11-19).
- [Confirmed] Trimming occurs before whitespace splitting (`index.html`, lines 67-74).
- [Confirmed] Word splitting uses `/\s+/`, so spaces, tabs, and line breaks separate words (`index.html`, lines 67-74).
- [Confirmed] Punctuation is not removed or normalized (`index.html`, lines 67-74).
- [Confirmed] The ignored-word list has subject/report terms and common function words, including name, subject, course, section, teacher, instructor, student, department, university, lab, report, title, and a set of common words such as `is`, `of`, `and`, `the`, and `with` (`index.html`, lines 20-66).
- [Confirmed] Ignored words are removed from both arrays before common-word matching (`index.html`, lines 67-74).
- [Confirmed] Common count increments once for each filtered `words1` token found anywhere in `words2` (`index.html`, lines 75-83).
- [Confirmed] The repeated-word denominator is the filtered length of `words1`, not the filtered length of `words2` (`index.html`, lines 87-90).
- [Confirmed] Similarity is `(common / words1.length) * 100` (`index.html`, lines 85-90).
- [Confirmed] Empty filtered `words1` returns 0% rather than an undefined or infinite result (`index.html`, lines 85-90).
- [Confirmed] The web uses fixed thresholds: 75% or greater is high, 40% through below 75% is moderate, and below 40% is low (`index.html`, lines 91-104).
- [Confirmed] Displayed percentage is rounded to zero decimal places with `toFixed(0)` (`index.html`, lines 106-107).
- [Inferred] Because web matching is set-like in `words2` while repeated in `words1`, the result is more occurrence-sensitive on `doc1` than on `doc2`.

### 9.3 Differences between implementations

- [Confirmed] C++ performs exact case-sensitive matching; web lowercases text (`main.cpp`, lines 168-172; `index.html`, lines 11-19).
- [Confirmed] C++ has no ignore list; web removes configured ignore words (`main.cpp`, lines 66-75; `index.html`, lines 20-74).
- [Confirmed] C++ denominator is raw document 1 word count; web denominator is filtered document 1 length (`main.cpp`, lines 178-183; `index.html`, lines 67-90).
- [Confirmed] C++ reports unique matched words via `set`; web reports only a matched-keyword count (`main.cpp`, lines 163 and 192-200; `index.html`, lines 114-115).
- [Confirmed] C++ can report exact raw equality separately; web has no raw equality branch (`main.cpp`, lines 145-152; `index.html`, lines 9-125).
- [Confirmed] C++ has no high/moderate/low result levels; web has them (`main.cpp`, lines 184-186; `index.html`, lines 91-125).

## 10. Non-Functional Characteristics

### Security
- [Confirmed] The web runs text processing and file reading in the browser and does not upload text through a visible network request (`index.html`, lines 156-182).
- [Confirmed] The C++ program reads and writes local files only (`main.cpp`, lines 46-60 and 187-195).
- [Confirmed] No authentication, encryption, access control, audit trail, or privacy control is present.
- [Unknown] Browser security behavior depends on the hosting context and browser, but no server or security policy is defined.
- [Confirmed] The web builds report HTML by concatenating fixed strings rather than inserting textarea content into HTML, but there is no general input-sanitization framework (`index.html`, lines 108-125).

### Performance
- [Confirmed] C++ common-word matching is a nested loop over `words1` and `words2`, making the worst-case complexity O(n*m) before set insertion (`main.cpp`, lines 164-175).
- [Confirmed] C++ calls `wordCount()` repeatedly for document 1 and document 2 (`main.cpp`, lines 158-159 and 180-207).
- [Confirmed] Web matching uses one loop over `words1` and `Array.includes` for `words2`, with implementation-dependent array-search cost but generally O(n*m) worst case (`index.html`, lines 77-83).
- [Unknown] No performance benchmark or scalability target exists.

### Reliability
- [Confirmed] C++ reports one C-style missing-file error through a `catch`, but it does not recover or retry (`main.cpp`, lines 215-218).
- [Confirmed] C++ output-file success is not checked (`main.cpp`, lines 187-195).
- [Confirmed] C++ zero-length document handling is not guarded in `checkSimilarity(int,int)` (`main.cpp`, lines 104-107).
- [Confirmed] Web empty document 1 is guarded for the similarity formula (`index.html`, lines 85-90).
- [Confirmed] Web file read and cancellation errors are not handled explicitly (`index.html`, lines 156-182).
- [Confirmed] No logging, diagnostics, retry behavior, or persistence/recovery mechanism exists.

### Usability
- [Confirmed] The web uses a clear heading and labeled controls (`index.html`, lines 131-146).
- [Confirmed] The web has one primary button and one result/report area (`index.html`, lines 145-151).
- [Confirmed] CSS provides basic spacing and contrast (`style.css`, lines 7-66).
- [Confirmed] The web page has no responsive media queries or explicit mobile layout behavior (`style.css`).
- [Confirmed] The C++ interface is label-based console text with no prompt or interactive menu (`main.cpp`, lines 153-212).
- [Confirmed] No accessibility attributes, keyboard-specific help, ARIA attributes, or validation messages are present in the web markup.

### Scalability
- [Confirmed] Processing is limited to two in-memory/text-area or file inputs.
- [Confirmed] No batching, concurrent jobs, queues, distributed processing, database, or API server exists.
- [Inferred] The nested-loop algorithms are suitable for laboratory-sized text, not large-scale document analysis.

### Maintainability
- [Confirmed] The C++ code is compact and decomposes comparison, document data, report generation, and entry point into classes/functions (`main.cpp`, lines 8-219).
- [Confirmed] The web HTML mixes structure, CSS link, JavaScript logic, and event handlers in one file (`index.html`).
- [Confirmed] No build automation, test framework, documentation, configuration file, or source comments beyond the empty destructor comment and normal C++ comments are present.
- [Unknown] Maintainability goals and coding standards are not documented.

### Compatibility
- [Confirmed] The C++ source is expected to be native and depends on standard C++ streams and containers.
- [Confirmed] The web uses standard HTML, CSS, JavaScript, DOM APIs, and `FileReader`.
- [Confirmed] No browser compatibility target is declared.
- [Confirmed] No C++ standard or Windows/Linux compiler target is declared.
- [Confirmed] The committed executable is a Windows PE binary, but it is not proof of cross-platform source compatibility (`plagiarism.exe`).

## 11. Setup and Operating Environment

### C++ source compilation and execution
- [Confirmed] Required source is `main.cpp` (`main.cpp`).
- [Confirmed] The source uses `override`, so C++11 or later is the minimum evidenced standard (`main.cpp`, line 124).
- [Inferred] A typical compilation command is `g++ -std=c++11 main.cpp -o plagiarism`, but this command is not committed by the repository.
- [Confirmed] The program expects `sample1.txt` and `sample2.txt` in the process working directory (`main.cpp`, lines 142-143).
- [Confirmed] Those files are not committed, so an out-of-the-box source run cannot compare documents until they are supplied.
- [Confirmed] The program writes `result.txt` in the process working directory (`main.cpp`, line 187).
- [Confirmed] A missing-file run prints `File not found!` and returns normally after the catch (`main.cpp`, lines 215-219).
- [Unknown] Windows, Linux, and macOS compilation procedures are not documented.
- [Unknown] IDE setup instructions are not documented.

### Web page
- [Confirmed] Open `index.html` directly in a browser or serve the repository as static files (`index.html`).
- [Confirmed] The page resolves `style.css` relative to `index.html` (`index.html`, line 5).
- [Confirmed] No package installation or build step is present.
- [Confirmed] File inputs can load text directly in the browser; the page has no backend.
- [Unknown] The repository does not specify hosting or deployment instructions.

### Configuration
- [Confirmed] C++ filenames and web ignore words are compiled or embedded constants rather than external configuration.
- [Confirmed] C++ output filename is hardcoded as `result.txt` (`main.cpp`, line 187).
- [Confirmed] Web risk thresholds and ignored words are hardcoded in `checkPlagiarism()` (`index.html`, lines 20-66 and 91-104).
- [Unknown] No environment variables or configuration files are used.

## 12. Testing

- [Confirmed] No test source files, test framework configuration, test runner, or CI workflow is present in the repository.
- [Confirmed] No automated assertions cover the C++ similarity formula, web ignore list, file loading, equality rule, or risk levels.
- [Confirmed] No test fixtures such as `sample1.txt` or `sample2.txt` are committed.
- [Confirmed] No browser test or DOM test is present.
- [Confirmed] The C++ source was compiled in C++11 and an execution attempt showed the expected missing-file catch because sample files are absent. This was an external validation check, not a repository test suite.
- [Unknown] The committed `plagiarism.exe` has no reproducible test record.

**Not covered**
- [Unknown] Identical, highly similar, moderately similar, low-similarity, empty, ignore-only, repeated-word, punctuation, capitalization, missing-file, unreadable-file, and file-format cases are not covered by repository tests.
- [Unknown] Browser compatibility, file read errors, and responsiveness are not tested.
- [Unknown] C++ output-file failure is not tested.

## 13. Constraints, Assumptions, Dependencies, and Known Limitations

### Constraints
- [Confirmed] C++ input filenames are fixed.
- [Confirmed] C++ output filename is fixed.
- [Confirmed] Web text comparison is browser-side and limited to the two text areas.
- [Confirmed] C++ needs C++11-compatible `override` and range-based loop support.
- [Confirmed] The web requires JavaScript and browser `FileReader` support.

### Assumptions
- [Inferred] “Similarity” is intended to mean overlap between words, not semantic meaning, sentence structure, or stylistic analysis.
- [Inferred] The C++ and web implementations are separate lab demos rather than synchronized clients of a shared engine.
- [Inferred] Fixed `sample1.txt` and `sample2.txt` files are intended to be added locally in the C++ setup.
- [Unknown] There is no repository statement deciding whether C++ and web results should be identical.
- [Unknown] The intended rounding, threshold policy, and reporting format are not formally specified.

### Dependencies
- [Confirmed] C++ depends on standard C++ headers only.
- [Confirmed] Web depends on a browser DOM and `FileReader`.
- [Confirmed] Web depends on `style.css` being in the same relative location.
- [Confirmed] C++ depends on local readable `sample1.txt` and `sample2.txt`.
- [Confirmed] C++ output depends on ability to create or overwrite `result.txt`.

### Known limitations and bugs
- [Confirmed] No `sample1.txt` or `sample2.txt` files are in the repository, making C++ source execution fail at file loading (`main.cpp`, lines 142-143).
- [Confirmed] C++ empty-document similarity lacks a zero-denominator guard (`main.cpp`, lines 104-107).
- [Confirmed] C++ matching is raw and exact, without case or punctuation normalization (`main.cpp`, lines 66-75 and 168-172).
- [Confirmed] C++ has no ignore-word set (`main.cpp`).
- [Confirmed] C++ repeated matching may count repeated occurrences in document 1, while `commonWords` removes duplicates for output (`main.cpp`, lines 163-172).
- [Confirmed] C++ writes the matched-word set, not repeated matches (`main.cpp`, lines 192-195).
- [Confirmed] C++ `operator==` compares raw text, so trailing spaces or line-break differences can affect equality (`main.cpp`, lines 56-59 and 31-34).
- [Confirmed] C++ `ofstream` opening is not checked (`main.cpp`, lines 187-195).
- [Confirmed] C++ catches only C-style string throws; unexpected standard exceptions are not caught (`main.cpp`, lines 215-218).
- [Confirmed] Web punctuation is not stripped; for example, `word` and `word,` remain distinct tokens (`index.html`, lines 67-74).
- [Confirmed] Web ignore matching is exact after lowercasing and before punctuation stripping, so `the,` is not ignored as `the` (`index.html`, lines 20-74).
- [Confirmed] Web repeated matching does not establish one-to-one word pairing (`index.html`, lines 77-82).
- [Confirmed] Web file selection has no explicit read/cancellation/error handling (`index.html`, lines 156-182).
- [Confirmed] Web paste and file behavior has no maximum length or format validation (`index.html`, lines 138-144).
- [Confirmed] The browser report uses fixed text and does not list matched keywords; it reports only the count (`index.html`, lines 108-125).
- [Confirmed] The repository contains no README or SRS to reconcile intended behavior (`repository file list`).
- [Confirmed] `result.txt` currently contains only “Similarity: 0%” and may be stale or have been overwritten for an unknown pair of documents (`result.txt`).
- [Unknown] It is not possible to determine whether `plagiarism.exe` is built from `main.cpp`, because the binary is not source and no build metadata is committed.

### TODOs and placeholders
- [Confirmed] No TODO or FIXME markers were found in repository text files.
- [Confirmed] The empty destructor and fixed report-generation message are placeholder-style demonstrations (`main.cpp`, lines 27-30 and 116-119).

## 14. Open Questions for the SRS

1. [Unknown] Which implementation is authoritative: C++, web, or are both independent lab deliverables?
2. [Unknown] Which should define the official similarity formula: C++ raw-word occurrence count or web ignore-filtered document 1 denominator?
3. [Unknown] Is document 1 or document 2 intended to be the denominator if results should be asymmetric?
4. [Unknown] Should repeated words be counted once per unique word or repeatedly with one-to-one matching?
5. [Unknown] Should capitalization be ignored in every implementation?
6. [Unknown] Should punctuation be removed before word splitting?
7. [Unknown] Which ignore words should be retained, removed, or expanded?
8. [Unknown] Which similarity thresholds should define high, moderate, and low risk?
9. [Unknown] Should 75% and 40% be inclusive boundaries exactly as the web code uses?
10. [Unknown] Is 100% reserved for identical documents or is any two-document match of 100% acceptable?
11. [Unknown] Should the C++ implementation print matched words, a count, or both?
12. [Unknown] Should C++ and web output be written to files, shown only on screen, or both?
13. [Unknown] Should C++ require interactive filename entry instead of fixed `sample1.txt` and `sample2.txt`?
14. [Unknown] Are `sample1.txt` and `sample2.txt` expected deliverables that are missing from the repository?
15. [Unknown] What file formats and encodings should be accepted: `.txt`, document formats, UTF-8, or unspecified text?
16. [Unknown] What maximum document size or word count is allowed?
17. [Unknown] What happens for empty documents: 0%, an error, or “not applicable”?
18. [Unknown] Is one empty document allowed while the other contains text?
19. [Unknown] Should file read errors, cancellation, and unreadable files be displayed as explicit validation messages?
20. [Unknown] Are student, instructor, administrator, or guest roles required?
21. [Unknown] Does the system need authentication or document retention?
22. [Unknown] Is a database required for storing documents and reports?
23. [Unknown] Should results be saved to a database or local file for later review?
24. [Unknown] What browser versions and C++ compiler versions are supported?
25. [Unknown] Which C++ standard is mandatory?
26. [Unknown] Is `plagiarism.exe` to be maintained or regenerated, and by which build process?
27. [Unknown] Which project/platform should be used for deployment: local console only, static web hosting, or both?
28. [Unknown] Are manual review and legal/accredited plagiarism criteria required in addition to the numeric report?
29. [Unknown] What accessibility and responsive-layout requirements apply to the web page?
30. [Unknown] Are automated unit, integration, and browser tests required for the SRS acceptance criteria?

## Files and folders that could not be analyzed

- [Confirmed] There are no folders or additional source/documentation files in the repository beyond the following tracked files.
- [Confirmed] All repository files were analyzed: `main.cpp`, `index.html`, `style.css`, `result.txt`, and `plagiarism.exe`.
- [Confirmed] Binary contents of `plagiarism.exe` could not and were not used as source evidence. It was identified only as a Windows PE executable by file metadata.
- [Confirmed] No README, build folder, test folder, sample text folder, database folder, documentation folder, or configuration folder exists in the tracked repository.
