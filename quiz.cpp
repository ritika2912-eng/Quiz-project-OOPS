#include <iostream>
#include <string>
#include <sstream>
#include <set>
#include <algorithm>
#include <iomanip>
using namespace std;

// ================= BASE CLASS =================

class Question {
protected:
    string questionText;
    const double negativeMark;
    double marks;

public:
    Question(string q, double m, double n)
        : questionText(q), marks(m), negativeMark(n) {}

    virtual void display() const = 0;

    virtual double evaluate(string answer) const = 0;

    virtual bool isCorrect(string answer) const = 0;

    virtual ~Question() {}

    double getMarks() const {
        return marks;
    }
};

// ================= SINGLE CHOICE =================

class SingleChoice : public Question {
    string options[4];
    string correctAnswer;

public:
    SingleChoice(string q, string opt[], string ans)
        : Question(q, 2, 0.5), correctAnswer(ans) {

        for (int i = 0; i < 4; i++)
            options[i] = opt[i];
    }

    void display() const override {
        cout << questionText << endl;

        for (int i = 0; i < 4; i++)
            cout << options[i] << endl;
    }

    bool isCorrect(string answer) const override {
        return answer == correctAnswer;
    }

    double evaluate(string answer) const override {
        if (answer.empty())
            return 0;

        if (isCorrect(answer))
            return marks;

        return -negativeMark;
    }
};

// ================= MULTIPLE SELECT =================

class MultiSelect : public Question {
    string options[4];
    set<string> correctAnswers;

    set<string> convertToSet(string answer) const {
        set<string> result;
        stringstream ss(answer);
        string item;

        while (getline(ss, item, ',')) {
            item.erase(remove_if(item.begin(), item.end(),
                ::isspace), item.end());

            transform(item.begin(), item.end(),
                item.begin(), ::toupper);

            if (!item.empty())
                result.insert(item);
        }

        return result;
    }

public:
    MultiSelect(string q, string opt[], set<string> ans)
        : Question(q, 4, 0.5), correctAnswers(ans) {

        for (int i = 0; i < 4; i++)
            options[i] = opt[i];
    }

    void display() const override {
        cout << questionText
             << "\n(Select multiple options, e.g. A,C)" << endl;

        for (int i = 0; i < 4; i++)
            cout << options[i] << endl;
    }

    bool isCorrect(string answer) const override {
        return convertToSet(answer) == correctAnswers;
    }

    double evaluate(string answer) const override {
        if (answer.empty())
            return 0;

        set<string> selected = convertToSet(answer);

        int correct = 0, wrong = 0;

        for (string s : selected) {
            if (correctAnswers.count(s))
                correct++;
            else
                wrong++;
        }

        // Partial credit for correct selections
        double score = (double)correct / correctAnswers.size() * marks;

        // Negative marking for wrong selections
        score -= wrong * negativeMark;

        return max(-negativeMark, score);
    }
};

// ================= TRUE / FALSE =================

class TrueFalse : public Question {
    string correctAnswer;

public:
    TrueFalse(string q, string ans)
        : Question(q, 2, 0.5), correctAnswer(ans) {}

    void display() const override {
        cout << questionText << endl;
        cout << "A. True\nB. False" << endl;
    }

    bool isCorrect(string answer) const override {
        return answer == correctAnswer;
    }

    double evaluate(string answer) const override {
        if (answer.empty())
            return 0;

        if (isCorrect(answer))
            return marks;

        return -negativeMark;
    }
};

// ================= SCORECARD =================

class ScoreCard {
public:
    int correct = 0;
    int wrong = 0;
    int skipped = 0;

    double obtainedMarks = 0;
    double totalMarks = 0;

    void print() const {
        cout << "\n====================================\n";
        cout << "          FINAL SCORECARD\n";
        cout << "====================================\n";

        cout << "Correct Answers : " << correct << endl;
        cout << "Wrong Answers   : " << wrong << endl;
        cout << "Skipped         : " << skipped << endl;

        cout << fixed << setprecision(2);

        cout << "Total Marks     : " << totalMarks << endl;
        cout << "Obtained Marks  : " << obtainedMarks << endl;

        double percentage = totalMarks > 0
            ? (obtainedMarks / totalMarks) * 100 : 0;

        cout << "Percentage      : "
             << percentage << "%" << endl;

        cout << "====================================\n";

        if (percentage >= 80)
            cout << "Excellent Performance!\n";
        else if (percentage >= 60)
            cout << "Good Performance!\n";
        else if (percentage >= 40)
            cout << "Average Performance!\n";
        else
            cout << "Keep Practicing!\n";
    }
};

// ================= QUIZ CLASS =================

class Quiz {
    Question* questions[9];
    string answers[9];

    ScoreCard score;

public:
    Quiz(Question* q[]) {
        for (int i = 0; i < 9; i++)
            questions[i] = q[i];
    }

    void start() {
        cout << "\n====================================\n";
        cout << "          WELCOME TO QUIZ\n";
        cout << "====================================\n";

        cout << "Total Questions: 9\n";
        cout << "Single Choice / True-False: 2 marks\n";
        cout << "Multiple Select: 4 marks\n";
        cout << "Negative Marking: 0.5\n";
        cout << "Enter your answer or press ENTER to skip.\n";

        for (int i = 0; i < 9; i++) {
            cout << "\n------------------------------------\n";
            cout << "Question " << i + 1 << ":\n";

            questions[i]->display();

            cout << "Your Answer: ";
            getline(cin, answers[i]);

            transform(answers[i].begin(), answers[i].end(),
                answers[i].begin(), ::toupper);
        }

        calculateResult();
    }

    void calculateResult() {
        for (int i = 0; i < 9; i++) {
            score.totalMarks += questions[i]->getMarks();

            if (answers[i].empty()) {
                score.skipped++;
            }
            else if (questions[i]->isCorrect(answers[i])) {
                score.correct++;
            }
            else {
                score.wrong++;
            }

            score.obtainedMarks +=
                questions[i]->evaluate(answers[i]);
        }

        score.print();
    }
};

// ================= MAIN FUNCTION =================

int main() {

    string o1[] = {
        "A. CPU", "B. RAM", "C. ROM", "D. Hard Disk"
    };

    string o2[] = {
        "A. C++", "B. HTML", "C. Python", "D. CSS"
    };

    string o3[] = {
        "A. Stack", "B. Queue", "C. Tree", "D. Graph"
    };

    string o4[] = {
        "A. Encapsulation", "B. Inheritance",
        "C. Polymorphism", "D. Abstraction"
    };

    string o5[] = {
        "A. Compiler", "B. Browser",
        "C. Database", "D. Operating System"
    };

    string o6[] = {
        "A. int", "B. float", "C. char", "D. string"
    };

    // Creating question objects

    SingleChoice q1(
        "Which is the brain of a computer?", o1, "A");

    SingleChoice q2(
        "Which of these is a programming language?", o2, "A");

    MultiSelect q3(
        "Which are linear data structures?", o3,
        {"A", "B"});

    MultiSelect q4(
        "Which are OOP concepts?", o4,
        {"A", "B", "C", "D"});

    SingleChoice q5(
        "Which software manages computer hardware?", o5, "D");

    TrueFalse q6(
        "C++ supports inheritance.", "A");

    TrueFalse q7(
        "A stack follows FIFO principle.", "B");

    MultiSelect q8(
        "Which are C++ data types?", o6,
        {"A", "B", "C"});

    SingleChoice q9(
        "Which data structure follows FIFO?", o3, "B");

    // Array of base-class pointers

    Question* questionBank[9] = {
        &q1, &q2, &q3, &q4, &q5,
        &q6, &q7, &q8, &q9
    };

    // Creating and starting quiz

    Quiz quiz(questionBank);

    quiz.start();

    return 0;
}