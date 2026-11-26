
#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <limits>
using namespace std;

// Student Class
class Student
{
private:
    int id;
    string name;
    string course;
    float marks;

public:
    // Constructor
    Student()
    {
        id = 0;
        name = "";
        course = "";
        marks = 0;
    }

    // Parameterized Constructor
    Student(int i, string n, string c, float m)
    {
        id = i;
        name = n;
        course = c;
        marks = m;
    }

    // Getter Functions
    int getID() const
    {
        return id;
    }

    string getName() const
    {
        return name;
    }

    string getCourse() const
    {
        return course;
    }

    float getMarks() const
    {
        return marks;
    }

    // Display Student Details
    void display() const
    {
        cout << "\nStudent ID: " << id;
        cout << "\nName: " << name;
        cout << "\nCourse: " << course;
        cout << "\nMarks: " << marks << endl;
    }

    // Update Student Details
    void update(string n, string c, float m)
    {
        name = n;
        course = c;
        marks = m;
    }
};

// Student Management Class
class StudentManagement
{
private:
    vector<Student> students;

    // Save records in file
    void saveToFile()
    {
        ofstream file("students.txt");

        for (const Student &s : students)
        {
            file << s.getID() << "|"
                 << s.getName() << "|"
                 << s.getCourse() << "|"
                 << s.getMarks() << endl;
        }

        file.close();
    }

    // Load records from file
    void loadFromFile()
    {
        ifstream file("students.txt");

        if (!file)
            return;

        string line;

        while (getline(file, line))
        {
            size_t p1 = line.find('|');
            size_t p2 = line.find('|', p1 + 1);
            size_t p3 = line.find('|', p2 + 1);

            if (p1 == string::npos ||
                p2 == string::npos ||
                p3 == string::npos)
                continue;

            try
            {
                int id = stoi(line.substr(0, p1));

                string name = line.substr(
                    p1 + 1, p2 - p1 - 1);

                string course = line.substr(
                    p2 + 1, p3 - p2 - 1);

                float marks = stof(line.substr(p3 + 1));

                students.push_back(
                    Student(id, name, course, marks));
            }
            catch (...)
            {
                continue;
            }
        }

        file.close();
    }

public:
    // Constructor
    StudentManagement()
    {
        loadFromFile();
    }

    // Add Student
    void addStudent()
    {
        int id;
        string name, course;
        float marks;

        cout << "\nEnter Student ID: ";
        cin >> id;

        if (id <= 0)
        {
            cout << "Invalid Student ID!\n";
            return;
        }

        // Check duplicate ID
        for (const Student &s : students)
        {
            if (s.getID() == id)
            {
                cout << "Student ID already exists!\n";
                return;
            }
        }

        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        cout << "Enter Student Name: ";
        getline(cin, name);

        cout << "Enter Course: ";
        getline(cin, course);

        cout << "Enter Marks (0-100): ";
        cin >> marks;

        if (name.empty() || course.empty() ||
            marks < 0 || marks > 100)
        {
            cout << "Invalid student details!\n";
            return;
        }

        students.push_back(
            Student(id, name, course, marks));

        saveToFile();

        cout << "\nStudent Added Successfully!\n";
    }

    // Display All Students
    void displayStudents()
    {
        if (students.empty())
        {
            cout << "\nNo Student Records Found!\n";
            return;
        }

        cout << "\n===== STUDENT RECORDS =====\n";

        for (const Student &s : students)
        {
            s.display();
            cout << "----------------------\n";
        }
    }

    // Search Student
    void searchStudent()
    {
        int id;

        cout << "\nEnter Student ID to Search: ";
        cin >> id;

        for (const Student &s : students)
        {
            if (s.getID() == id)
            {
                cout << "\nStudent Found!\n";
                s.display();
                return;
            }
        }

        cout << "\nStudent Not Found!\n";
    }

    // Update Student
    void updateStudent()
    {
        int id;
        string name, course;
        float marks;

        cout << "\nEnter Student ID to Update: ";
        cin >> id;

        for (Student &s : students)
        {
            if (s.getID() == id)
            {
                cin.ignore(
                    numeric_limits<streamsize>::max(), '\n');

                cout << "Enter New Name: ";
                getline(cin, name);

                cout << "Enter New Course: ";
                getline(cin, course);

                cout << "Enter New Marks: ";
                cin >> marks;

                if (name.empty() || course.empty() ||
                    marks < 0 || marks > 100)
                {
                    cout << "Invalid Details!\n";
                    return;
                }

                s.update(name, course, marks);

                saveToFile();

                cout << "\nStudent Updated Successfully!\n";
                return;
            }
        }

        cout << "\nStudent Not Found!\n";
    }

    // Delete Student
    void deleteStudent()
    {
        int id;

        cout << "\nEnter Student ID to Delete: ";
        cin >> id;

        for (int i = 0; i < students.size(); i++)
        {
            if (students[i].getID() == id)
            {
                students.erase(students.begin() + i);

                saveToFile();

                cout << "\nStudent Deleted Successfully!\n";
                return;
            }
        }

        cout << "\nStudent Not Found!\n";
    }
};

// Main Function
int main()
{
    StudentManagement sm;
    int choice;

    do
    {
        cout << "\n================================\n";
        cout << "   STUDENT MANAGEMENT SYSTEM\n";
        cout << "================================\n";

        cout << "1. Add Student\n";
        cout << "2. Display All Students\n";
        cout << "3. Search Student\n";
        cout << "4. Update Student\n";
        cout << "5. Delete Student\n";
        cout << "6. Exit\n";

        cout << "================================\n";
        cout << "Enter Your Choice: ";

        if (!(cin >> choice))
        {
            cout << "\nInvalid input! Please enter a number.\n";
            cin.clear();
            cin.ignore(
                numeric_limits<streamsize>::max(), '\n');
            continue;
        }

        switch (choice)
        {
            case 1:
                sm.addStudent();
                break;

            case 2:
                sm.displayStudents();
                break;

            case 3:
                sm.searchStudent();
                break;

            case 4:
                sm.updateStudent();
                break;

            case 5:
                sm.deleteStudent();
                break;

            case 6:
                cout << "\nThank You for Using the System!\n";
                break;

            default:
                cout << "\nInvalid Choice! Try Again.\n";
        }

    } while (choice != 6);

    return 0;
}
