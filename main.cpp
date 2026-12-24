// Student Record System: add, list, search, update and delete records.
#include <cstdlib>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <map>
#include <string>

struct Student {
    std::string name;
    double marks;
};

// Keyed by roll number, so records stay sorted and roll numbers stay unique.
using Records = std::map<int, Student>;

const std::string DATA_FILE = "students.txt";

std::string readLine(const std::string& prompt) {
    std::cout << prompt;
    std::string line;
    if (!std::getline(std::cin, line)) std::exit(0);  // input closed
    return line;
}

// Keeps asking until the whole line is a number between low and high.
double readNumber(const std::string& prompt, double low, double high, bool whole) {
    while (true) {
        std::string line = readLine(prompt);
        try {
            std::size_t used = 0;
            double value = std::stod(line, &used);
            if (used == line.size() && value >= low && value <= high &&
                (!whole || value == static_cast<int>(value)))
                return value;
        } catch (const std::exception&) {
        }
        std::cout << "Please enter " << (whole ? "a whole number" : "a number")
                  << " from " << low << " to " << high << ".\n";
    }
}

int readRoll() {
    return static_cast<int>(readNumber("Roll number: ", 1, 999999, true));
}

std::string readName() {
    while (true) {
        std::string name = readLine("Name: ");
        if (name.find_first_not_of(" \t") != std::string::npos) return name;
        std::cout << "Name cannot be empty.\n";
    }
}

// Each line of the file is: roll marks name
Records load() {
    Records records;
    std::ifstream file(DATA_FILE);
    int roll;
    Student s;
    while (file >> roll >> s.marks && std::getline(file >> std::ws, s.name))
        records[roll] = s;
    return records;
}

void save(const Records& records) {
    std::ofstream file(DATA_FILE);
    for (const auto& [roll, s] : records)
        file << roll << ' ' << s.marks << ' ' << s.name << '\n';
    if (!file) std::cout << "Warning: could not save to " << DATA_FILE << ".\n";
}

void print(int roll, const Student& s) {
    std::cout << std::left << std::setw(8) << roll << std::setw(8) << s.marks
              << s.name << '\n';
}

// Prints every student who has the highest marks, so ties are all shown.
void showTopper(const Records& records) {
    if (records.empty()) {
        std::cout << "No records yet.\n";
        return;
    }
    double highest = 0;
    for (const auto& [roll, s] : records)
        if (s.marks > highest) highest = s.marks;
    for (const auto& [roll, s] : records)
        if (s.marks == highest) print(roll, s);
}

int main() {
    Records records = load();

    while (true) {
        std::cout << "\n1. Add  2. List  3. Search  4. Update marks  5. Delete  6. Topper  0. Exit\n";
        int choice = static_cast<int>(readNumber("Choice: ", 0, 6, true));

        if (choice == 0) break;

        if (choice == 2) {
            if (records.empty()) std::cout << "No records yet.\n";
            else std::cout << std::left << std::setw(8) << "Roll" << std::setw(8) << "Marks" << "Name\n";
            for (const auto& [roll, s] : records) print(roll, s);
            continue;
        }

        if (choice == 6) {
            showTopper(records);
            continue;
        }

        int roll = readRoll();
        auto found = records.find(roll);

        if (choice == 1) {
            if (found != records.end()) {
                std::cout << "That roll number already exists.\n";
                continue;
            }
            std::string name = readName();
            records[roll] = {name, readNumber("Marks (0-100): ", 0, 100, false)};
            save(records);
            std::cout << "Added.\n";
        } else if (found == records.end()) {
            std::cout << "No student with that roll number.\n";
        } else if (choice == 3) {
            print(roll, found->second);
        } else if (choice == 4) {
            found->second.marks = readNumber("New marks (0-100): ", 0, 100, false);
            save(records);
            std::cout << "Updated.\n";
        } else {
            records.erase(found);
            save(records);
            std::cout << "Deleted.\n";
        }
    }
}
