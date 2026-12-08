C++ Quiz Management System

📌 Project Description

The C++ Quiz Management System is a console-based application that allows users to attempt a quiz containing different types of questions. It evaluates answers automatically and generates a final scorecard with marks, percentage, and performance feedback.

🚀 Features

1. Multiple Question Types: Supports Single Choice, Multiple Select, and True/False questions.
2. Automatic Evaluation: Checks answers and calculates scores automatically.
3. Negative Marking: Deducts 0.5 marks for incorrect answers.
4. Partial Marking: Provides partial marks for correctly selected options in multiple-select questions.
5. Final Scorecard: Displays correct, wrong, skipped answers, total marks, obtained marks, percentage, and performance feedback.

🛠️ Technologies Used

- C++
- Object-Oriented Programming (OOP)
- STL (Standard Template Library)

📚 OOP Concepts Used

- Inheritance: Different question classes inherit from the base Question class.
- Polymorphism: Virtual functions are used for displaying and evaluating questions.
- Encapsulation: Data members and member functions are organized within classes.
- Abstraction: The abstract Question class provides a common interface.

🎯 Question & Marking System

- Total Questions: 9
- Single Choice: 2 Marks
- True/False: 2 Marks
- Multiple Select: 4 Marks
- Negative Marking: 0.5 Marks
- Skipped Questions: 0 Marks

▶️ How to Run

1. Save the source code as "main.cpp".

2. Open the terminal in the project folder.

3. Compile the program:
   
   g++ main.cpp -o quiz

4. Run the application:
   
   ./quiz
   
   For Windows:
   
   quiz.exe

📊 Performance Feedback

- 80% and above: Excellent Performance
- 60% and above: Good Performance
- 40% and above: Average Performance
- Below 40%: Keep Practicing

👩‍💻 Project Type

C++ Console-Based Application

📝 Conclusion

This project demonstrates the practical implementation of Object-Oriented Programming concepts in C++. It provides an interactive quiz system with automatic evaluation, negative marking, partial scoring, and result generation.
