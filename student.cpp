#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <map>
#include <math.h>

#define STD_PARA 4

using namespace std;

class Student;

class Group {
private:
    static map<string, vector<string>> numberOfStudentForCourse;
    static map<string, vector<string>> unplaced;
public:
    static void addStudent(string course, string id) {
        numberOfStudentForCourse[course].push_back(id);
    }
    static void splitGroups();
    static void unplacedGroup(vector<Student>& studentsList);
};

class Student {
private:
    short level;
    string id, firstName;
    vector<string> courses;
public:
    string getId() {
        return id;
    }

    string getName() {
        return firstName;
    }

    void setId (string id) {
        this->id = id;
    }

    void setName(string firstName) {
        this->firstName = firstName;
    }

    void setLevel(short level) {
        this->level = level;
    }

    void addCourses(string courses) {
        string s;
        for (auto i : courses) {
            if (i == ',') {
                this->courses.push_back(s);
                Group::addStudent(s, id);
                s = "";
            } else {
                s.push_back(i);
            }
        }
        // add last course
        this->courses.push_back(s);
        Group::addStudent(s, id);
    }

    // for debuging
    void print() {
        cout << "Id: " << id << '\t' <<
                "Name: " << firstName << '\t' <<
                "Level: " << level << '\t' <<
                "courses: ";
        for (int i = 0; i < courses.size(); ++i)
            cout << courses[i] << (i != courses.size() - 1 ? ',' : ' ');
        cout << endl << endl;
    }
};

Student stdDetails(stringstream &ss);

// =============================================== Main ===============================================

int main() {
    ifstream students("Students.txt");
    vector<Student> studentsList;

    string s;
    while (getline(students, s)) {
        // handle line by line
        stringstream ss(s);

        studentsList.push_back(stdDetails(ss));
    }

    Group::splitGroups();
    Group::unplacedGroup(studentsList);

    students.close();
    return 0;
}

// =============================================== end Main ===============================================

Student stdDetails(stringstream &ss) {
    int i(0);
    Student student;
    string s;

    while (ss >> s) {
        if (s == "|") continue;
        switch (i) {
            case 0:
                student.setId(s);
            break;
            case 1:
                student.setName(s);
            break;
            case 2:
                student.setLevel(s.back() - '0');
            break;
            case 3:
                string course = s.substr(s.find('=') + 1);
                student.addCourses(course);
            break;
        }
        i = (i + 1) % STD_PARA;
    }

    return student;
}

void Group::splitGroups() {
    ofstream out("groups.txt");
    int groupId = 1;

    for (auto& [course, ids] : numberOfStudentForCourse) {
        int n = ids.size();
        if (n < 3) {
            for (const string& id : ids) {
                unplaced[id].push_back(course);
            }
            continue;
        }

        int numGroups = ceil( n / 5.0 );
        int baseSize  = n / numGroups;
        int extra     = n % numGroups;
        int idx       = 0;

        for (int group = 0; group < numGroups; ++group) {
            int currentSize = baseSize + (group < extra ? 1 : 0);
            out << "G" << groupId++ << " | " << course << " | ";

            for (int k = 0; k < currentSize; ++k) {
                out << ids[idx++] << (k != currentSize - 1 ? ", " : "");
            }
            out << "\n";
        }
    }

    out.close();
}

void Group::unplacedGroup(vector<Student>& studentsList) {
    ofstream out("unplaced.txt");

    for (auto& [id, courses] : unplaced) {
        string name = "";
        for (auto& st : studentsList) {
            if (st.getId() == id) {
                name = st.getName();
                break;
            }
        }

        out << id << " | " << name << " | ";
        for (int i = 0; i < courses.size(); ++i) {
            out << courses[i] << (i != courses.size() - 1 ? ", " : "");
        }
        out << "\n";
    }
    out.close();
}

map<string, vector<string>> Group::numberOfStudentForCourse;
map<string, vector<string>> Group::unplaced;