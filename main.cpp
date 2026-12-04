#include <iostream>
#include <string>
#include <stdexcept>
#include <limits>

using namespace std;

class Volunteer {
public:
    string name;
    string skill;
    string availability;
    string preferredShift;

    Volunteer& setAvailability(string time) {
        availability = time;
        return *this;
    }

    Volunteer& setSkill(string volunteerSkill) {
        skill = volunteerSkill;
        return *this;
    }

    Volunteer& setPreferredShift(string shiftName) {
        preferredShift = shiftName;
        return *this;
    }
};

class Shift {
public:
    string name;
    string requiredSkill;
    string time;
    Volunteer* assignedVolunteer = nullptr;
};

void displayAllocations(Shift shifts[], int shiftCount) {
    cout << "\n--- Shift Allocations ---\n";

    if (shiftCount == 0) {
        cout << "There are no shifts yet.\n";
        return;
    }

    for (int i = 0; i < shiftCount; i++) {
        cout << shifts[i].name << ": ";

        if (shifts[i].assignedVolunteer != nullptr) {
            cout << shifts[i].assignedVolunteer->name << "\n";
        } else {
            cout << "UNFILLED\n";
        }
    }
}

void allocateShifts(
    Volunteer volunteers[], int volunteerCount,
    Shift shifts[], int shiftCount
) {
    // Clear previous results, so allocation can be run again.
    for (int i = 0; i < shiftCount; i++) {
        shifts[i].assignedVolunteer = nullptr;
    }

    for (int s = 0; s < shiftCount; s++) {
        for (int v = 0; v < volunteerCount; v++) {
            bool skillMatches =
                volunteers[v].skill == shifts[s].requiredSkill;

            bool timeMatches =
                volunteers[v].availability == shifts[s].time;

            if (skillMatches && timeMatches) {
                try {
                    // A volunteer cannot take two shifts with the same time.
                    for (int previous = 0; previous < s; previous++) {
                        if (shifts[previous].assignedVolunteer == &volunteers[v] &&
                            shifts[previous].time == shifts[s].time) {
                            throw runtime_error(
                                volunteers[v].name +
                                " already has a shift at that time."
                            );
                        }
                    }

                    shifts[s].assignedVolunteer = &volunteers[v];
                    break;
                } catch (const exception& error) {
                    cout << "Conflict: " << error.what() << "\n";
                }
            }
        }
    }

    cout << "Allocation finished.\n";
}

int main() {
    const int MAX_VOLUNTEERS = 10;
    const int MAX_SHIFTS = 10;

    Volunteer volunteers[MAX_VOLUNTEERS];
    Shift shifts[MAX_SHIFTS];

    int volunteerCount = 0;
    int shiftCount = 0;
    int choice;

    do {
        cout << "\n=== Volunteer Shift Allocation Board ===\n";
        cout << "1. Add volunteer\n";
        cout << "2. Add shift\n";
        cout << "3. Allocate volunteers to shifts\n";
        cout << "4. Display shift allocations\n";
        cout << "5. Exit\n";
        cout << "Choose an option: ";
        cin >> choice;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        if (choice == 1) {
            if (volunteerCount == MAX_VOLUNTEERS) {
                cout << "Volunteer list is full.\n";
                continue;
            }

            cout << "\nVolunteer name: ";
            getline(cin, volunteers[volunteerCount].name);

            string time;
            string skill;
            string preference;

            cout << "Available time (example: morning): ";
            getline(cin, time);

            cout << "Skill (example: first aid): ";
            getline(cin, skill);

            cout << "Preferred shift name: ";
            getline(cin, preference);

            volunteers[volunteerCount]
                .setAvailability(time)
                .setSkill(skill)
                .setPreferredShift(preference);

            volunteerCount++;
            cout << "Volunteer added.\n";
        }
        else if (choice == 2) {
            if (shiftCount == MAX_SHIFTS) {
                cout << "Shift list is full.\n";
                continue;
            }

            cout << "\nShift name: ";
            getline(cin, shifts[shiftCount].name);

            cout << "Required skill: ";
            getline(cin, shifts[shiftCount].requiredSkill);

            cout << "Shift time: ";
            getline(cin, shifts[shiftCount].time);

            shifts[shiftCount].assignedVolunteer = nullptr;
            shiftCount++;
            cout << "Shift added.\n";
        }
        else if (choice == 3) {
            allocateShifts(
                volunteers, volunteerCount,
                shifts, shiftCount
            );
        }
        else if (choice == 4) {
            displayAllocations(shifts, shiftCount);
        }
        else if (choice == 5) {
            cout << "Goodbye!\n";
        }
        else {
            cout << "Please choose a number from 1 to 5.\n";
        }

    } while (choice != 5);

    return 0;
}
