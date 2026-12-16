#include <iostream>
#include <string>
#include <fstream>
#include <sstream>
#include <vector>
#include <set>
using namespace std;
template <typename T>
T maximum(T a, T b)
{
    if(a > b)
    {
        return a;
    }
    return b;
}
class Document
{
private:
    string text;
public:
    Document()
    {
        text = "";
        totalDocuments++;
    }
   ~Document()
{
    // Destructor
}
    bool operator==(Document& other)
{
    return text == other.text;
}
    void setText(string t)
{
    text = t;
}
virtual void displayText()
{
    cout << text << endl;
    cout << "Total Documents: "
     << Document::totalDocuments
     << endl;
}
void loadFile(string filename)
{
    ifstream file(filename);

    if(!file)
    {
        throw "File not found!";
    }
string line;
text = "";
while(getline(file, line))
{
    text += line + " ";
}
 file.close();
}
string getText()
{
    return text;
}
vector<string> getWords()
{
    vector<string> words;
    stringstream ss(text);
    string word;
    while(ss >> word)
    {
        words.push_back(word);
    }
    return words;
}
int wordCount()
{
    stringstream ss(text);
    string word;
    int count = 0;
    while (ss >> word)
    {
        count++;
    }
    return count;
}
static int totalDocuments;
friend void showText(Document d);
friend void showDocument(Document& d);
};
void showText(Document d)
{
    cout << d.text << endl;
}
void showDocument(Document& d)
{
    cout << d.text << endl;
}
int Document::totalDocuments = 0;
class PlagiarismChecker
{
public:
    double checkSimilarity(int common, int totalWords)
    {
        return (double)common / totalWords * 100;
    }
    double checkSimilarity(double common, double totalWords)
    {
        return common / totalWords * 100;
    }
};
class ReportGenerator
{
public:
    void generateReport()
    {
        cout << "Generating Plagiarism Report..." << endl;
    }
};
class StudentDocument : public Document, public ReportGenerator
{
public:
    void displayText() override
    {
        cout << "Student Document: ";
        Document::displayText();
    }
};
int main()
{
    try
{
    PlagiarismChecker checker;
    StudentDocument doc1;
    StudentDocument doc2;
   showText(doc1);
    Document* ptr;
ptr = &doc1;
cout << endl;
cout << "Polymorphism Test:" << endl;
    doc1.loadFile("sample1.txt");
    doc2.loadFile("sample2.txt");
    ptr->displayText();
if(doc1 == doc2)
{
    cout << "Documents are same" << endl;
}
else
{
    cout << "Documents are different" << endl;
}
    cout << "Document 1:" << endl;
    doc1.displayText();
    cout << "Document 2:" << endl;
    doc2.displayText();
cout << endl;
cout << "Words in Document 1: "<< doc1.wordCount() << endl;
cout << "Words in Document 2: "<< doc2.wordCount() << endl;
  vector<string> words1 = doc1.getWords();
vector<string> words2 = doc2.getWords();
int common = 0;
set<string> commonWords;
for(int i = 0; i < words1.size(); i++)
{
    for(int j = 0; j < words2.size(); j++)
    {
        if(words1[i] == words2[j])
        {
            common++;
            commonWords.insert(words1[i]);
            break;
        }
    }
}
cout << endl;
cout << "Common Words: " << common << endl;
double similarity;
similarity =
checker.checkSimilarity(
common,
doc1.wordCount()
);
cout << "Similarity: "
     << similarity
     << "%" << endl;
     ofstream resultFile("result.txt");
resultFile << "Similarity: "
           << similarity
           << "%" << endl << endl;
resultFile << "Matched Words:" << endl;
for(auto word : commonWords)
{
    resultFile << word << endl;
}
         cout << "\nMatched Words:\n";

for(auto word : commonWords)
{
    cout << word << endl;
}
resultFile.close();
     cout << "Maximum Word Count: "
     << maximum(
        doc1.wordCount(),
        doc2.wordCount()
     )
     << endl;
     cout << endl;
cout << "Friend Function Output:" << endl;
showDocument(doc1);
doc1.generateReport();
}

catch(const char* msg)
{
    cout << msg << endl;
}
 return 0;
}