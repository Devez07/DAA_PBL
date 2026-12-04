
#include <stdio.h>      // Provides printf() and scanf() for input and output
#include <string.h>     // Provides string handling functions

#define MAX_SUBJECTS 20 // Maximum number of subjects allowed
#define MAX_STUDENTS 50 // Maximum number of students allowed per subject


// Structure to store all information about one subject
struct Subject {
    char code[20];                 // Stores the subject code
    char name[60];                 // Stores the subject name
    int studentCount;              // Stores the number of students enrolled
    int studentIDs[MAX_STUDENTS];  // Stores IDs of all enrolled students
    int degree;                    // Stores the number of conflicts of this subject
    int slot;                      // Stores the exam slot assigned to this subject
};


// Global array to store information about all subjects
struct Subject subjects[MAX_SUBJECTS];

// Adjacency matrix to represent conflicts between subjects
int graph[MAX_SUBJECTS][MAX_SUBJECTS];

// Array to store the order in which subjects will be scheduled
int order[MAX_SUBJECTS];


// FUNCTION 1: Check whether two subjects have a common student
int sharesStudent(int a, int b) {

    int i, j; // Loop variables for checking student IDs

    // Traverse all students enrolled in the first subject
    for (i = 0; i < subjects[a].studentCount; i++) {

        // Traverse all students enrolled in the second subject
        for (j = 0; j < subjects[b].studentCount; j++) {

            // Compare student IDs of both subjects
            if (subjects[a].studentIDs[i] ==
                subjects[b].studentIDs[j]) {

                return 1; // Return 1 if a common student is found
            }
        }
    }

    return 0; // Return 0 if no common student is found
}


// FUNCTION 2: Create the conflict graph using an adjacency matrix
void buildConflictGraph(int n) {

    int i, j; // Loop variables

    // Initialize degree, slot and scheduling order for every subject
    for (i = 0; i < n; i++) {

        subjects[i].degree = 0; // Initially, no conflicts are counted

        subjects[i].slot = 0;   // 0 means that no slot is assigned yet

        order[i] = i;           // Store the original subject index
    }

    // Initialize the complete adjacency matrix with zeros
    for (i = 0; i < n; i++) {

        for (j = 0; j < n; j++) {

            graph[i][j] = 0; // Initially, assume no conflict exists
        }
    }

    // Check every possible pair of different subjects
    for (i = 0; i < n; i++) {

        for (j = i + 1; j < n; j++) {

            // Check whether both subjects share at least one student
            if (sharesStudent(i, j)) {

                graph[i][j] = 1; // Mark conflict from subject i to j

                graph[j][i] = 1; // Mark conflict from subject j to i

                subjects[i].degree++; // Increase degree of subject i

                subjects[j].degree++; // Increase degree of subject j
            }
        }
    }
}


// FUNCTION 3: Sort subjects according to their conflict degree
void sortByDegree(int n) {

    int i, j, temp; // Variables for sorting and swapping

    // Outer loop selects the current position
    for (i = 0; i < n - 1; i++) {

        // Inner loop compares subjects with the current subject
        for (j = i + 1; j < n; j++) {

            // Check whether the next subject has more conflicts
            if (subjects[order[j]].degree >
                subjects[order[i]].degree) {

                // Temporarily store the current subject index
                temp = order[i];

                // Move the higher-degree subject to the current position
                order[i] = order[j];

                // Complete the swapping operation
                order[j] = temp;
            }
        }
    }
}


// FUNCTION 4: Assign exam slots using the Greedy Graph Coloring Algorithm
int scheduleExams(int n) {

    int i, j, v, slot; // Variables used for loops and slot assignment

    // Array to track which exam slots are already occupied by conflicts
    int used[MAX_SUBJECTS + 1];

    int maxSlot = 0; // Stores the highest slot number used

    // Schedule subjects in their sorted order
    for (i = 0; i < n; i++) {

        v = order[i]; // Get the actual subject index to be scheduled

        // Reset all slots as unused before checking conflicts
        for (j = 1; j <= n; j++) {

            used[j] = 0; // 0 means the slot is available
        }

        // Check all subjects that conflict with the current subject
        for (j = 0; j < n; j++) {

            // Check whether a conflict exists and the other subject is scheduled
            if (graph[v][j] && subjects[j].slot != 0) {

                // Mark the already assigned slot as unavailable
                used[subjects[j].slot] = 1;
            }
        }

        // Find the earliest available exam slot
        for (slot = 1; slot <= n; slot++) {

            // Check whether the current slot is not occupied
            if (!used[slot]) {

                break; // Stop searching when an available slot is found
            }
        }

        // Assign the available slot to the current subject
        subjects[v].slot = slot;

        // Update the maximum slot number if necessary
        if (slot > maxSlot) {

            maxSlot = slot; // Store the new maximum slot number
        }
    }

    return maxSlot; // Return the total number of slots required
}


// FUNCTION 5: Verify that no conflicting subjects have the same slot
int verifySchedule(int n) {

    int i, j; // Loop variables

    // Check every pair of different subjects
    for (i = 0; i < n; i++) {

        for (j = i + 1; j < n; j++) {

            // Check whether subjects conflict and have the same exam slot
            if (graph[i][j] &&
                subjects[i].slot == subjects[j].slot) {

                return 0; // Return 0 if a scheduling conflict is found
            }
        }
    }

    return 1; // Return 1 if the timetable is valid
}
int main(void) {

    int n, i, j, totalSlots; // Declare required variables
    printf("SMART EXAM TIMETABLE SCHEDULER\n");
    printf("--------------------------------\n");
    printf("Enter number of subjects (1-%d): ", MAX_SUBJECTS);
    if (scanf("%d", &n) != 1 ||
        n < 1 || n > MAX_SUBJECTS) {

        printf("Invalid number of subjects.\n"); 

        return 1; 
    }
    for (i = 0; i < n; i++) {
        printf("\nSubject %d\n", i + 1); 
        printf("Enter subject code: ");
        scanf("%19s", subjects[i].code);
        printf("Enter subject name: ");
        scanf(" %59[^\n]", subjects[i].name);
        printf("Enter number of enrolled students (0-%d): ",
               MAX_STUDENTS);
        if (scanf("%d", &subjects[i].studentCount) != 1 ||
            subjects[i].studentCount < 0 ||
            subjects[i].studentCount > MAX_STUDENTS) {

            printf("Invalid student count.\n"); // Display error message

            return 1;
        }
        for (j = 0; j < subjects[i].studentCount; j++) {
            printf("Enter student ID %d: ", j + 1);
            if (scanf("%d", &subjects[i].studentIDs[j]) != 1) {
                printf("Invalid student ID.\n"); 
                return 1; 
            }
        }
    }
    buildConflictGraph(n);
    printf("\nConflict Graph (Adjacency Matrix):\n");

    printf("1 = conflict, 0 = no conflict\n\n");
    for (i = 0; i < n; i++) {

        for (j = 0; j < n; j++) {

            printf("%d ", graph[i][j]); 
        }
        printf("\n"); 
    }
    sortByDegree(n);
    totalSlots = scheduleExams(n);
    printf("\nGENERATED EXAM TIMETABLE\n");
    printf("------------------------------------------------\n");
    printf("%-12s %-25s %s\n",
           "Code", "Subject", "Exam Slot");
    printf("------------------------------------------------\n");
    for (i = 0; i < n; i++) {
        printf("%-12s %-25s Slot %d\n",
               subjects[i].code,
               subjects[i].name,
               subjects[i].slot);
    }
    printf("\nTotal examination slots required: %d\n",
           totalSlots);
    if (verifySchedule(n)) {
        printf("Verification: No student conflicts found.\n");
    } else {
        printf("Verification failed: A conflict exists.\n");
    }

    return 0;
}
