#include <bits/stdc++.h>
using namespace std;

unordered_map<string, vector<string>>
find_pairs(const vector<pair<string, string>>& enrollments) {

    unordered_map<string, unordered_set<string>> studentCourses;

    // Build student -> courses map
    for (auto &e : enrollments) {
        studentCourses[e.first].insert(e.second);
    }

    vector<string> students;
    for (auto &p : studentCourses) {
        students.push_back(p.first);
    }

    unordered_map<string, vector<string>> result;

    // Compare each pair of students
    for (int i = 0; i < students.size(); i++) {
        for (int j = i + 1; j < students.size(); j++) {

            string s1 = students[i];
            string s2 = students[j];

            vector<string> common;

            // Iterate over smaller set
            if (studentCourses[s1].size() > studentCourses[s2].size())
                swap(s1, s2);

            for (auto &course : studentCourses[s1]) {
                if (studentCourses[s2].count(course)) {
                    common.push_back(course);
                }
            }

            result[s1 + "," + s2] = common;
        }
    }

    return result;
}

int main() {
    vector<pair<string, string>> enrollments = {
        {"58", "Linear Algebra"},
        {"94", "Art History"},
        {"94", "Operating Systems"},
        {"17", "Software Design"},
        {"58", "Mechanics"},
        {"58", "Economics"},
        {"17", "Linear Algebra"},
        {"17", "Political Science"},
        {"94", "Economics"},
        {"25", "Economics"},
        {"58", "Software Design"}
    };

    auto res = find_pairs(enrollments);

    // Print result
    for (auto &p : res) {
        cout << p.first << " -> [";
        for (int i = 0; i < p.second.size(); i++) {
            cout << p.second[i];
            if (i + 1 < p.second.size()) cout << ", ";
        }
        cout << "]\n";
    }

    return 0;
}
