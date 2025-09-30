#include <iostream>
#include <cstring>
#include <cstdlib>
#include <limits>
#include <stdexcept>

void addStudent(char* name, double gpa, char* names[], double gpas[], int& size, int capacity);
void updateGPA(double* gpaPtr, double newGpa);
void printStudent(const char* name, const double& gpa);
double averageGPA(const double gpas[], int size);

int main(int argc, char* argv[]) {
    if (argc < 2) {
        std::cout << "Usage: ./program <capacity>" << std::endl;
        return 1;
    }

    int capacity = std::stoi(argv[1]);
    char* names[capacity];
    double gpas[capacity];
    int size = 0;

    int choice;
    do {
        std::cout << "Menu:\n";
        std::cout << "1. Add student\n";
        std::cout << "2. Update GPA\n";
        std::cout << "3. Print all students\n";
        std::cout << "4. Compute average GPA\n";
        std::cout << "5. Quit\n";
        std::cout << "Enter choice: ";
        std::cin >> choice;

        if (std::cin.fail()) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Invalid input" << std::endl;
            continue;
        }

        switch (choice) {
            case 1: {
                char tempName[100];
                double tempGpa;

                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n'); // flush newline before getline
                std::cout << "Enter student name: ";
                std::cin.getline(tempName, 100);

                std::cout << "Enter GPA: ";
                std::cin >> tempGpa;

                if (std::cin.fail()) {
                    std::cin.clear();
                    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                    std::cout << "Invalid GPA input" << std::endl;
                    break;
                }

                try {
                    addStudent(tempName, tempGpa, names, gpas, size, capacity);
                } catch (const char* msg) {
                    std::cout << msg << std::endl;
                }
                break;
            }
            case 2: {
                if (size == 0) {
                    std::cout << "No students to update" << std::endl;
                    break;
                }

                int index;
                double newGpa;

                std::cout << "Enter student index (0 to " << size - 1 << "): ";
                std::cin >> index;

                if (std::cin.fail()) {
                    std::cin.clear();
                    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                    std::cout << "Invalid index input" << std::endl;
                    break;
                }

                if (index < 0 || index >= size) {
                    std::cout << "Invalid index" << std::endl;
                    break;
                }

                std::cout << "Enter new GPA: ";
                std::cin >> newGpa;

                if (std::cin.fail()) {
                    std::cin.clear();
                    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                    std::cout << "Invalid GPA input" << std::endl;
                    break;
                }

                updateGPA(&gpas[index], newGpa);
                break;
            }
            case 3: {
                if (size == 0) {
                    std::cout << "No students" << std::endl;
                } else {
                    for (int i = 0; i < size; ++i) {
                        printStudent(names[i], gpas[i]);
                    }
                }
                break;
            }
            case 4: {
                try {
                    double avg = averageGPA(gpas, size);
                    std::cout << "Average GPA: " << static_cast<int>(avg + 0.5) << std::endl;
                } catch (const char* msg) {
                    std::cout << msg << std::endl;
                }
                break;
            }
            case 5: {
                std::cout << "Goodbye!" << std::endl;
                break;
            }
            default: {
                std::cout << "Invalid choice" << std::endl;
            }
        }
    } while (choice != 5);

    for (int i = 0; i < size; ++i) {
        delete[] names[i];
    }

    return 0;
}

void addStudent(char* name, double gpa, char* names[], double gpas[], int& size, int capacity) {
    if (size >= capacity) {
        throw "List full";
    }

    size_t len = std::strlen(name);
    names[size] = new char[len + 1];
    std::strcpy(names[size], name);
    gpas[size] = gpa;
    ++size;
}

void updateGPA(double* gpaPtr, double newGpa) {
    if (gpaPtr != nullptr) {
        *gpaPtr = newGpa;
    }
}

void printStudent(const char* name, const double& gpa) {
    std::cout << name << ": " << gpa << std::endl;
}

double averageGPA(const double gpas[], int size) {
    if (size == 0) {
        throw "No students";
    }

    double sum = 0.0;
    for (int i = 0; i < size; ++i) {
        sum += gpas[i];
    }

    return sum / size;
}
