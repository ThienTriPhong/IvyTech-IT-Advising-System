#include <iostream>
#include <map>
#include <sstream>
#include <string>
#include <vector>
using namespace std;

struct ProgramInfo {
    string name;
    string description;
    string certificatePath;
    string associatePath;
    vector<string> startingCourses;
    vector<string> additionalCourses;
    vector<string> outcomes;
    string website;
};

struct Question {
    string prompt;
    vector<string> options;
};

struct DecisionNode {
    int left;
    int right;
    string programCode;
};

class AdvisingSystem {
private:
    map<string, ProgramInfo> programs;
    vector<Question> questions;
    vector<DecisionNode> tree;

    int getChoice(int minimum, int maximum) const {
        while (true) {
            cout << "Your choice: ";
            string line;
            if (!getline(cin, line)) return -1;
            istringstream input(line);
            int number;
            string extra;
            if ((input >> number) && !(input >> extra) &&
                number >= minimum && number <= maximum) {
                return number;
            }
            cout << "Please enter a number from " << minimum
                 << " to " << maximum << ".\n";
        }
    }

    void loadPrograms() {
        programs["AAIT"] = {
            "Applied Artificial Intelligence Technology",
            "Work with artificial intelligence, machine learning, and data.",
            "Applied Artificial Intelligence Technical Certificate (TC)",
            "Applied Artificial Intelligence AAS",
            {"AAIT 110 - Artificial Intelligence Essentials",
             "SDEV 120 - Computing Logic"},
            {"AAIT 212 - Machine Learning"},
            {"Prepare data for AI applications", "Apply machine learning methods",
             "Build and evaluate AI solutions"},
            "https://www.ivytech.edu/programs/all-academic-programs/school-of-information-technology/applied-artificial-intelligence/"
        };
        programs["CLDT"] = {
            "Cloud Technologies",
            "Work with cloud services, servers, and computing infrastructure.",
            "IT Infrastructure and Operations Certificate (CT) or TC",
            "Cloud Technologies AAS",
            {"ITSP 132 - IT Support Essentials I", "SVAD 150 - Cloud Foundations"},
            {"SVAD 121 - Enterprise Computing", "ITSP 134 - IT Support Essentials II"},
            {"Understand cloud platforms", "Manage computing infrastructure",
             "Help secure cloud systems"},
            "https://www.ivytech.edu/programs/all-academic-programs/school-of-information-technology/cloud-technologies/"
        };
        programs["CSCI"] = {
            "Computer Science",
            "Study programming, problem solving, and algorithms.",
            "Computer Science Fundamentals Certificate (CT)",
            "Computer Science AS",
            {"SDEV 120 - Computing Logic", "SDEV 140 - Introduction to Software Development"},
            {"CSCI 101 - Computer Science I"},
            {"Design algorithms", "Work with data structures", "Solve computing problems"},
            "https://www.ivytech.edu/programs/all-academic-programs/school-of-information-technology/computer-science/"
        };
        programs["CSIA"] = {
            "Cyber Security / Information Assurance",
            "Help protect networks, systems, and sensitive information.",
            "IT Infrastructure and Operations Certificate (CT) or TC",
            "Cyber Security / Information Assurance AAS or AS",
            {"CSIA 105 - Introduction to Cyber Security", "NETI 109 - Networking I"},
            {"CSIA 210 - Network Protocol Analysis"},
            {"Understand cyber defense", "Analyze security weaknesses",
             "Investigate possible attacks"},
            "https://www.ivytech.edu/programs/all-academic-programs/school-of-information-technology/cybersecurity-information-assurance/"
        };
        programs["DATA"] = {
            "Data Analytics",
            "Study data, databases, statistics, and useful patterns.",
            "Data Analytics Certificate (CT) or Technical Certificate (TC)",
            "Data Analytics AAS or AS",
            {"DBMS 110 - Introduction to Data Analytics", "INFM 109 - Informatics Fundamentals"},
            {"DBMS 130 - Data Management using SQL", "AAIT 110 - Artificial Intelligence Essentials"},
            {"Analyze data", "Visualize trends", "Use databases to answer questions"},
            "https://www.ivytech.edu/programs/all-academic-programs/school-of-information-technology/data-analytics/"
        };
        programs["INFM"] = {
            "Informatics",
            "Connect information, technology, and business needs.",
            "Information Systems and Analytics Certificate (CT) or Informatics TC",
            "Informatics AAS or Information Technology and Informatics AS",
            {"INFM 109 - Informatics Fundamentals", "DBMS 110 - Introduction to Data Analytics"},
            {"AAIT 110 - Artificial Intelligence Essentials", "SVAD 150 - Cloud Foundations"},
            {"Understand information systems", "Analyze organizational needs",
             "Support decisions using technology"},
            "https://www.ivytech.edu/programs/all-academic-programs/school-of-information-technology/informatics/"
        };
        programs["ITSP"] = {
            "Information Technology Support",
            "Help people troubleshoot computers, software, and networks.",
            "IT Infrastructure and Operations Certificate (CT) or TC",
            "Information Technology Support AAS",
            {"ITSP 132 - IT Support Essentials I", "INFM 109 - Informatics Fundamentals"},
            {"ITSP 134 - IT Support Essentials II", "SVAD 121 - Enterprise Computing"},
            {"Troubleshoot systems", "Support computer users",
             "Practice safe IT operations"},
            "https://www.ivytech.edu/programs/all-academic-programs/school-of-information-technology/information-technology-support/"
        };
        programs["NETI"] = {
            "Network Infrastructure",
            "Build and maintain computer networks.",
            "IT Infrastructure and Operations CT or TC; Routing and Switching CT",
            "Network Infrastructure AAS",
            {"NETI 105 - Network Fundamentals", "NETI 109 - Networking I"},
            {"NETI 119 - Networking II", "SVAD 150 - Cloud Foundations"},
            {"Understand network connections", "Configure network systems",
             "Troubleshoot network problems"},
            "https://www.ivytech.edu/programs/all-academic-programs/school-of-information-technology/network-infrastructure/"
        };
        programs["SDEV"] = {
            "Software Development",
            "Design, build, and test computer applications.",
            "Software Application Developer Certificate (CT) or Software Development TC",
            "Software Development AAS or AS",
            {"SDEV 120 - Computing Logic", "SDEV 140 - Introduction to Software Development"},
            {"SDEV 153 - Website Development", "SDEV 146 - Coding with AI"},
            {"Write programs", "Develop software applications", "Test and debug code"},
            "https://www.ivytech.edu/programs/all-academic-programs/school-of-information-technology/software-development/"
        };
    }

    void loadQuestions() {
        questions = {
            {"What is your educational goal?", {
                "Certificate or technical certificate", "Associate degree", "Still exploring"}},
            {"Which IT activity interests you most?", {
                "Programming and creating applications", "Computers and networks",
                "Analyzing data", "Helping people with technology"}},
            {"What kind of work do you enjoy?", {
                "Solving logical problems", "Building and configuring systems",
                "Finding patterns and trends", "Troubleshooting technical problems"}},
            {"What is your programming experience?", {
                "Beginner", "Some experience", "Experienced"}},
            {"Which area would you like to learn about?", {
                "Artificial Intelligence", "Cybersecurity", "Software Development",
                "Cloud and Networking", "Other IT areas"}},
            {"What is your main career interest?", {
                "Software or app development", "Network or cloud administration",
                "Data analysis or AI", "IT support or cybersecurity", "Not sure yet"}},
            {"Have you completed any introductory IT courses?", {
                "Not yet", "Yes, some courses", "Yes, several courses"}}
        };
    }

    void buildTree() {
        tree = {
            {1, 2, ""}, {3, 4, ""}, {5, 6, ""}, {7, 8, ""},
            {9, 10, ""}, {11, 12, ""}, {13, 14, ""}, {15, 16, ""},
            {-1, -1, "AAIT"}, {-1, -1, "CLDT"}, {-1, -1, "CSCI"},
            {-1, -1, "CSIA"}, {-1, -1, "DATA"}, {-1, -1, "INFM"},
            {-1, -1, "ITSP"}, {-1, -1, "NETI"}, {-1, -1, "SDEV"}
        };
    }

    void add(map<string, int>& points, const string& code, int value) const {
        points[code] += value;
    }

    map<string, int> scorePrograms(const vector<int>& answers) const {
        map<string, int> points;
        for (const auto& program : programs) points[program.first] = 0;

        if (answers[1] == 1) {
            add(points, "SDEV", 4); add(points, "CSCI", 3); add(points, "AAIT", 2);
        } else if (answers[1] == 2) {
            add(points, "NETI", 4); add(points, "CLDT", 3);
            add(points, "ITSP", 2); add(points, "CSIA", 2);
        } else if (answers[1] == 3) {
            add(points, "DATA", 4); add(points, "INFM", 3); add(points, "AAIT", 2);
        } else {
            add(points, "ITSP", 4); add(points, "INFM", 2); add(points, "NETI", 1);
        }

        if (answers[2] == 1) {
            add(points, "CSCI", 3); add(points, "SDEV", 2);
            add(points, "DATA", 2); add(points, "CSIA", 2); add(points, "AAIT", 1);
        } else if (answers[2] == 2) {
            add(points, "NETI", 3); add(points, "CLDT", 3); add(points, "ITSP", 2);
        } else if (answers[2] == 3) {
            add(points, "DATA", 3); add(points, "AAIT", 2); add(points, "INFM", 2);
        } else {
            add(points, "ITSP", 3); add(points, "CSIA", 3); add(points, "NETI", 2);
        }

        if (answers[4] == 1) {
            add(points, "AAIT", 5); add(points, "DATA", 2);
        } else if (answers[4] == 2) {
            add(points, "CSIA", 5); add(points, "NETI", 1); add(points, "ITSP", 1);
        } else if (answers[4] == 3) {
            add(points, "SDEV", 5); add(points, "CSCI", 2);
        } else if (answers[4] == 4) {
            add(points, "NETI", 3); add(points, "CLDT", 3);
        } else {
            add(points, "INFM", 2); add(points, "ITSP", 1);
        }

        if (answers[5] == 1) {
            add(points, "SDEV", 4); add(points, "CSCI", 2);
        } else if (answers[5] == 2) {
            add(points, "NETI", 4); add(points, "CLDT", 4);
        } else if (answers[5] == 3) {
            add(points, "DATA", 4); add(points, "AAIT", 3); add(points, "INFM", 1);
        } else if (answers[5] == 4) {
            add(points, "ITSP", 3); add(points, "CSIA", 3);
        } else {
            add(points, "INFM", 2); add(points, "CSCI", 1);
        }
        return points;
    }

    string bestMatch(int index, const map<string, int>& points,
                     const string& ignore) const {
        const DecisionNode& node = tree[index];
        if (!node.programCode.empty()) {
            return node.programCode == ignore ? "" : node.programCode;
        }
        string left = bestMatch(node.left, points, ignore);
        string right = bestMatch(node.right, points, ignore);
        if (left.empty()) return right;
        if (right.empty()) return left;
        if (points.at(left) > points.at(right)) return left;
        if (points.at(right) > points.at(left)) return right;
        return left < right ? left : right;  // Consistent tie-breaking.
    }

    void showProgram(const string& code, int goal, int experience,
                     int completed, bool isPrimary) const {
        const ProgramInfo& p = programs.at(code);
        cout << "\n" << (isPrimary ? "PRIMARY RECOMMENDATION" : "ALTERNATIVE RECOMMENDATION")
             << "\n----------------------------------------------\n";
        cout << p.name << " (" << code << ")\n";
        cout << p.description << "\n";

        cout << "\nRecommended academic pathway:\n";
        if (goal == 1) cout << " - " << p.certificatePath << "\n";
        else if (goal == 2) cout << " - " << p.associatePath << "\n";
        else {
            cout << " - " << p.certificatePath << "\n";
            cout << " - " << p.associatePath << "\n";
        }

        cout << "\nCourse starting point: ";
        if (experience == 1) cout << "Beginner";
        else if (experience == 2) cout << "Some programming experience";
        else cout << "Experienced with programming";
        cout << "\n";

        cout << "Suggested introductory courses:\n";
        for (const string& course : p.startingCourses)
            cout << " - " << course << "\n";

        if (completed >= 2) {
            cout << "Additional courses to explore:\n";
            for (const string& course : p.additionalCourses)
                cout << " - " << course << "\n";
        }

        cout << "\nWhat you can learn:\n";
        for (const string& outcome : p.outcomes)
            cout << " - " << outcome << "\n";
        cout << "Program website: " << p.website << "\n";
    }

    void startQuestionnaire() const {
        cout << "\n========== STUDENT ADVISING QUESTIONNAIRE ==========\n";
        vector<int> answers;
        for (size_t i = 0; i < questions.size(); ++i) {
            cout << "\nQuestion " << i + 1 << " of " << questions.size() << "\n";
            cout << questions[i].prompt << "\n";
            for (size_t j = 0; j < questions[i].options.size(); ++j)
                cout << j + 1 << ". " << questions[i].options[j] << "\n";
            int answer = getChoice(1, static_cast<int>(questions[i].options.size()));
            if (answer == -1) return;
            answers.push_back(answer);
        }

        map<string, int> points = scorePrograms(answers);
        string first = bestMatch(0, points, "");
        string second = bestMatch(0, points, first);
        cout << "\n========== YOUR ADVISING RESULTS ==========\n";
        cout << "Main interest: " << questions[1].options[answers[1] - 1] << "\n";
        cout << "Career interest: " << questions[5].options[answers[5] - 1] << "\n";
        cout << "Match score: " << points[first] << "\n";
        showProgram(first, answers[0], answers[3], answers[6], true);
        cout << "\nAlternative match score: " << points[second] << "\n";
        showProgram(second, answers[0], answers[3], answers[6], false);
    }

    void showAllPrograms() const {
        cout << "\nAVAILABLE IT PROGRAMS\n";
        for (const auto& entry : programs)
            cout << entry.first << " - " << entry.second.name << "\n";
    }

    void searchProgram() const {
        showAllPrograms();
        cout << "\nEnter a program code (example: SDEV): ";
        string code;
        if (!getline(cin, code)) return;
        for (char& c : code)
            if (c >= 'a' && c <= 'z') c = static_cast<char>(c - 'a' + 'A');
        auto match = programs.find(code);
        if (match == programs.end()) {
            cout << "Program not found.\n";
            return;
        }
        showProgram(code, 3, 2, 2, true);
    }

public:
    AdvisingSystem() {
        loadPrograms();
        loadQuestions();
        buildTree();
    }

    void run() const {
        cout << "==============================================\n";
        cout << "IVY TECH IT ACADEMIC ADVISING SYSTEM\n";
        cout << "==============================================\n";
        while (true) {
            cout << "\nMAIN MENU\n";
            cout << "1. Start advising questionnaire\n";
            cout << "2. View all IT programs\n";
            cout << "3. Search program by code\n";
            cout << "4. Exit\n";
            int choice = getChoice(1, 4);
            if (choice == 4 || choice == -1) {
                cout << "Thank you for using the advising system!\n";
                return;
            }
            if (choice == 1) startQuestionnaire();
            else if (choice == 2) showAllPrograms();
            else searchProgram();
        }
    }
};

int main() {
    AdvisingSystem system;
    system.run();
    return 0;
}
