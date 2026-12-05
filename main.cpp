#include <iostream>
#include <string>
#include <stdexcept>
#include <limits>

using namespace std;

const string SHIFT_NAMES[] = {
    "Welcome Desk",
    "Food Table",
    "Supply Van",
    "Kids Workshop",
    "First Aid Tent",
    "Registration Desk"
};

const string SKILLS[] = {
    "communication",
    "food service",
    "driving",
    "teaching",
    "first aid",
    "organizing"
};

const string TIMES[] = {
    "morning",
    "afternoon",
    "evening"
};

const int SHIFT_NAME_COUNT = 6;
const int SKILL_COUNT = 6;
const int TIME_COUNT = 3;

string chooseOption(string title, const string options[], int count) {
    int choice;

    cout << "\n" << title << "\n";

    for (int i = 0; i < count; i++) {
        cout << i + 1 << ". " << options[i] << "\n";
    }

    while (true) {
        cout << "Choose a number: ";

        if (cin >> choice && choice >= 1 && choice <= count) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return options[choice - 1];
        }

        cout << "Please enter a number from 1 to " << count << ".\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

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
        cout << shifts[i].name << " (" << shifts[i].time << "): ";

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
    // Clear earlier allocations so the program can allocate again.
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
                    // Check whether this volunteer already has
                    // another shift at the same time.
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

        if (!(cin >> choice)) {
            cout << "Please enter a number from 1 to 5.\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            continue;
        }

        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        if (choice == 1) {
            if (volunteerCount == MAX_VOLUNTEERS) {
                cout << "Volunteer list is full.\n";
                continue;
            }

            cout << "\nVolunteer name: ";
            getline(cin, volunteers[volunteerCount].name);

            string time = chooseOption("Available time:", TIMES, TIME_COUNT);
            string skill = chooseOption("Volunteer skill:", SKILLS, SKILL_COUNT);
            string preference = chooseOption(
                "Preferred shift:",
                SHIFT_NAMES,
                SHIFT_NAME_COUNT
            );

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

            shifts[shiftCount].name = chooseOption(
                "Shift name:",
                SHIFT_NAMES,
                SHIFT_NAME_COUNT
            );

            shifts[shiftCount].requiredSkill = chooseOption(
                "Required skill:",
                SKILLS,
                SKILL_COUNT
            );

            shifts[shiftCount].time = chooseOption(
                "Shift time:",
                TIMES,
                TIME_COUNT
            );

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
