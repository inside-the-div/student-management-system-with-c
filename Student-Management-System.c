#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>
#include <sys/stat.h>  // for mkdir
#include <dirent.h>  // for scanning attendance folder
#include <windows.h>
#define MAX_SUBJECTS 10

char loggedInUser[50]; // stores username after successful login
int isLoggedIn = 0;

// Current class selection
int currentClass = 0;       // e.g., 9, 10, 11

// File names for current class
char studentFile[50];
char resultFile[50];
char attendanceFile[50];


void selectClass();

// ======= Function Declarations =======
// Student Management
void addStudent();
void updateStudent();
void deleteStudent();
int deleteResultByStudentID(int studentID);
void searchStudent();
void listAllStudents();
void filterStudentsByClass();
void filterStudentsBySection();

// Attendance Management
void addAttendance();
void updateAttendance();
void searchAttendanceByDate();

// Result Management
void addResult();
void viewResult();
void updateResult();
void deleteResult();


// Utilities
void pauseAndReturn();
void mainMenu();
void getStringInput(const char* prompt, char* buffer, int size);
void logout();
int loginSystem();


typedef struct
{
    int id;                 // auto-increment
    char name[50];
    char phone[15];
    char parent1[15];
    char parent2[15];
    int classNo;            // currentClass
    char bloodGroup[5];
    char dob[12];           // "YYYY-MM-DD"
    char address[100];
    char email[50];
} Student;



typedef struct Attendance
{
    int studentID;
    char status; // 'P' or 'A'
} Attendance;


struct Result {
    int studentID;
    int marks[MAX_SUBJECTS];
};
typedef struct Result Result;

// ======= Utility Functions =======
void toUpperStr(char* str)
{
    for (int i = 0; str[i] != '\0'; i++)
    {
        str[i] = toupper((unsigned char)str[i]);
    }
}

void pauseAndReturn()
{
    printf("\nPress Enter to return to Main Menu...");
    getchar();
    system("cls"); // clear console
}

void getStringInput(const char* prompt, char* buffer, int size)
{
    if(isLoggedIn && currentClass)
    {
        printf("%s(%d), %s", loggedInUser, currentClass, prompt); // prepend username
    }
    else if(isLoggedIn && currentClass == 0)
    {
        printf("%s, %s", loggedInUser, prompt);
    }
    else
    {
        printf("%s", prompt);
    }

    fgets(buffer, size, stdin);
    buffer[strcspn(buffer, "\n")] = 0; // remove newline
}

void displayStudent(Student s, int showHeader)
{
    if (showHeader)
    {
        printf("\nID   Name                     Phone         Parent1       Parent2       Blood  DOB         Address                      Email\n");
        printf("--------------------------------------------------------------------------------------------------------------------------\n");
    }

    printf("%-4d %-24s %-13s %-13s %-13s %-6s %-11s %-28s %-s\n",
           s.id, s.name, s.phone, s.parent1, s.parent2, s.bloodGroup, s.dob, s.address, s.email);
}


// ======= Main Function =======
int main()
{
    printf("=== Welcome to Student Management System ===\n");

    if (loginSystem())
    {
        selectClass(); // ask user to choose class
        mainMenu(); // Start menu flow after successful login
    }

    return 0;
}

// ======= Simple Login Function =======
int loginSystem()
{
    char username[50], password[50];
    char fileUser[50], filePass[50];
    int attempts = 0; // track attempts

    while (attempts < 5) // allow max 5 attempts
    {
        getStringInput("Enter Username: ", username, 50);
        getStringInput("Enter Password: ", password, 50);

        FILE *file = fopen("login.txt", "r");
        if (!file)
        {
            printf("Login file not found!\n");
            return 0;
        }

        int success = 0;
        while(fscanf(file, "%[^|]|%s\n", fileUser, filePass) != EOF)
        {
            if (strcmp(username, fileUser) == 0 && strcmp(password, filePass) == 0)
            {
                success = 1;
                break;
            }
        }
        fclose(file);

        if (success)
        {
            strcpy(loggedInUser, username); // save username globally
            isLoggedIn = 1;
            printf("Login successful! Welcome, %s.\n", username);
            return 1; // login success
        }
        else
        {
            attempts++;
            printf("Invalid credentials. Try again (%d/5 attempts).\n\n", attempts);
        }
    }

    printf("Maximum login attempts reached. Exiting program.\n");
    return 0; // login failed after 5 attempts
}


void selectClass()
{
    int choice = 0;

    printf("\nAvailable Classes: 9, 10, 11\n");

    while (1)
    {
        char input[10];
        //sprintf(input, "%s, enter your class: ", loggedInUser);
        getStringInput("enter your class:", input, 10); // prompt already contains username

        choice = atoi(input);

        if (choice == 9 || choice == 10 || choice == 11)
        {
            break; // valid class
        }
        else
        {
            printf("Invalid class! Please enter 9, 10, or 11.\n");
        }
    }

    currentClass = choice;

    sprintf(studentFile, "class%d_students.dat", currentClass);
    sprintf(resultFile, "class%d_results.dat", currentClass);

    int allExist = 1; // flag to check if all files exist

    FILE *f;
    // check student file
    f = fopen(studentFile, "r");
    if (!f) allExist = 0;
    else fclose(f);

    // check result file
    f = fopen(resultFile, "r");
    if (!f) allExist = 0;
    else fclose(f);


    // if any file not exist, create all empty files
    if (!allExist)
    {
        f = fopen(studentFile, "w");
        if(f) fclose(f);
        f = fopen(resultFile, "w");
        if(f) fclose(f);
        printf("\n%s, you have selected Class %d.\n", loggedInUser, currentClass);
        printf("Data files initialized (new files created)...\n");
    }
    else
    {
        printf("\n%s, you have selected Class %d.\n", loggedInUser, currentClass);
        printf("Data files initialized (existing files found)...\n");
    }
}


void mainMenu()
{
    char choice[10];

    while (1)
    {
        system("cls"); // Clear console

        printf("\n+----------------------------------------------------+\n");
        printf("|          Student Management System                |\n");
        printf("+----------------------------------------------------+\n");
        printf("| Student Management (SM)                           |\n");
        printf("|   + Add             (AS)                          |\n");
        printf("|   + Update          (US)                          |\n");
        printf("|   + Delete          (DS)                          |\n");
        printf("|   + Search          (SR)                          |\n");
        printf("|   + List            (LS)                          |\n");
        printf("| Attendance Management (AM)                        |\n");
        printf("|   + Add             (AA)                          |\n");
        printf("|   + Update          (UA)                          |\n");
        printf("|   + Search by Date  (SA)                          |\n");
        printf("| Result Management (RM)                            |\n");
        printf("|   + Add             (AR)                          |\n");
        printf("|   + View            (VR)                          |\n");
        printf("|   + Update          (UR)                          |\n");
        printf("|   + Delete          (DR)                          |\n");
        printf("| Logout              (X)                           |\n");
        printf("+----------------------------------------------------+\n");

        getStringInput("Enter your choice: ", choice, 10);
        toUpperStr(choice);

        // Student Management
        if (strcmp(choice, "AS") == 0) addStudent();
        else if (strcmp(choice, "US") == 0) updateStudent();
        else if (strcmp(choice, "DS") == 0) deleteStudent();
        else if (strcmp(choice, "SR") == 0) searchStudent();
        else if (strcmp(choice, "LS") == 0) listAllStudents();

        // Attendance Management
        else if (strcmp(choice, "AA") == 0) addAttendance();
        else if (strcmp(choice, "UA") == 0) updateAttendance();
        else if (strcmp(choice, "SA") == 0) searchAttendanceByDate();

        // Result Management
        else if (strcmp(choice, "AR") == 0) addResult();
        else if (strcmp(choice, "VR") == 0) viewResult();
        else if (strcmp(choice, "UR") == 0) updateResult();
        else if (strcmp(choice, "DR") == 0) deleteResult();

        // Logout
        else if (strcmp(choice, "X") == 0)
        {
            logout();
            break;
        }
        else
        {
            printf("Invalid choice! Try again.\n");
        }
    }
}


void addStudent()
{
    system("cls"); // Clear the console screen (use "clear" instead when running on Linux/macOS)

    Student s;
    FILE *file;
    int lastId = 0;

    // Try to open the student file in read+write mode.
    // If it doesn't exist, create a new one.
    file = fopen(studentFile, "rb+");
    if (!file)
    {
        file = fopen(studentFile, "wb+"); // Create new file
        if (!file)
        {
            printf("Unable to open student file.\n");
            return; // Stop function if file couldn't be created
        }
    }

    // Read through the entire file to find the last student ID.
    // This ensures auto-increment works even after restarting the program.
    Student temp;
    while (fread(&temp, sizeof(Student), 1, file) == 1)
    {
        lastId = temp.id; // Update lastId with the latest read ID
    }

    s.id = lastId + 1;        // Auto-increment student ID
    s.classNo = currentClass; // Assign currently selected class

    printf("\n--- Add New Student ---\n");

    // Collect user inputs for all student fields
    getStringInput("Enter student name: ", s.name, 50);
    getStringInput("Enter phone: ", s.phone, 15);
    getStringInput("Enter parent 1 phone: ", s.parent1, 15);
    getStringInput("Enter parent 2 phone: ", s.parent2, 15);
    getStringInput("Enter blood group: ", s.bloodGroup, 5);
    getStringInput("Enter date of birth (YYYY-MM-DD): ", s.dob, 12);
    getStringInput("Enter address: ", s.address, 100);
    getStringInput("Enter email: ", s.email, 50);

    // Move file pointer to the end so new student record can be added
    fseek(file, 0, SEEK_END);

    // Write the new student record to the file
    fwrite(&s, sizeof(Student), 1, file);

    fclose(file); // Close the file

    printf("\nStudent registered successfully with ID: %d\n", s.id);

    pauseAndReturn(); // Pause screen and return to menu
}

void updateStudent()
{
    system("cls"); // Clear console screen

    int id;
    char input[100];
    char choice[5];

    FILE *file;
    Student s;
    long pos;     // File position of the record to update
    int found;    // Flag to check if student exists

    while (1) // Loop allows retry if ID not found
    {
        printf("\n--- Update Student ---\n");

        // Get student ID from user
        getStringInput("Enter Student ID to update: ", input, 10);
        id = atoi(input); // Convert to integer

        file = fopen(studentFile, "rb+"); // Open file for reading & writing
        if (!file)
        {
            printf("No student records found.\n");
            pauseAndReturn();
            return;
        }

        // Search the student record by ID
        found = 0;
        while (fread(&s, sizeof(Student), 1, file) == 1)
        {
            if (s.id == id)
            {
                found = 1;
                pos = ftell(file) - sizeof(Student); // Save position to overwrite
                break;
            }
        }

        // If student not found, allow retry
        if (!found)
        {
            fclose(file);

            // Ask user if they want to retry
            while (1)
            {
                getStringInput("Student not found. Retry? (Y/N): ", choice, 5);
                toUpperStr(choice);

                if (strcmp(choice, "Y") == 0)
                {
                    break; // Retry outer loop
                }
                else if (strcmp(choice, "N") == 0)
                {
                    return; // Exit to menu
                }
                else
                {
                    printf("Invalid choice! Enter Y or N.\n");
                }
            }

            continue; // Retry ID entry
        }

        // Student found — show current details
        system("cls");
        printf("\nCurrent Student Info:\n");
        displayStudent(s, 1);

        printf("\nEnter new values (leave blank to keep current):\n");

        // Update each field only if user enters a new value
        getStringInput("New Name: ", input, 50);
        if (strlen(input) > 0) strcpy(s.name, input);

        getStringInput("New Phone: ", input, 15);
        if (strlen(input) > 0) strcpy(s.phone, input);

        getStringInput("New Parent1 Phone: ", input, 15);
        if (strlen(input) > 0) strcpy(s.parent1, input);

        getStringInput("New Parent2 Phone: ", input, 15);
        if (strlen(input) > 0) strcpy(s.parent2, input);

        getStringInput("New Blood Group: ", input, 5);
        if (strlen(input) > 0) strcpy(s.bloodGroup, input);

        getStringInput("New DOB (YYYY-MM-DD): ", input, 12);
        if (strlen(input) > 0) strcpy(s.dob, input);

        getStringInput("New Address: ", input, 100);
        if (strlen(input) > 0) strcpy(s.address, input);

        getStringInput("New Email: ", input, 50);
        if (strlen(input) > 0) strcpy(s.email, input);

        // Move file pointer to the exact record position and write updated data
        fseek(file, pos, SEEK_SET);
        fwrite(&s, sizeof(Student), 1, file);

        fclose(file);

        printf("\nStudent updated successfully!\n");
        displayStudent(s, 1); // Show updated details
        pauseAndReturn();
        return; // Return to menu after successful update
    }
}


void deleteStudent()
{
    system("cls"); // Clear console

    char input[10];
    char choice[5];
    int studentID;

    while (1) // Loop to allow retry if ID not found
    {
        // Get student ID to delete
        getStringInput("Enter Student ID to delete: ", input, 10);
        studentID = atoi(input);

        // First check if the student exists
        FILE *studentF = fopen(studentFile, "rb");
        if (!studentF)
        {
            printf("Student file not found!\n");
            pauseAndReturn();
            return;
        }

        Student s;
        int found = 0;

        // Search for student by ID
        while (fread(&s, sizeof(Student), 1, studentF) == 1)
        {
            if (s.id == studentID)
            {
                found = 1;
                break;
            }
        }
        fclose(studentF);

        // Handle "student not found" case
        if (!found)
        {
            printf("Student ID %d not found.\n", studentID);
            getStringInput("Retry? (Y = Retry, N = Back to Menu): ", choice, 5);

            // If user chooses N → exit to menu
            if (toupper(choice[0]) == 'N')
                return;
            else
                continue; // Retry entering ID
        }

        /*
            ------------------------------
            DELETE STUDENT RECORD
            ------------------------------
            Process:
            1. Read from original student file
            2. Write all students *except* the target student to a temporary file
            3. Replace the original file with the temp file
        */

        FILE *orginalFile = fopen(studentFile, "rb");
        FILE *tempFile = fopen("temp_students.dat", "wb");

        while (fread(&s, sizeof(Student), 1, orginalFile) == 1)
        {
            if (s.id != studentID)
                fwrite(&s, sizeof(Student), 1, tempFile);
        }

        fclose(orginalFile);
        fclose(tempFile);

        // Replace original file with new file
        remove(studentFile);
        rename("temp_students.dat", studentFile);

        // Delete student result records
        deleteResultByStudentID(studentID);

        /*
            ----------------------------------------------
            DELETE ATTENDANCE RECORDS FOR THIS STUDENT
            ----------------------------------------------
            Steps:
            - Loop through all attendance files inside:
                  attendances/class_X/
            - For each attendance file, copy all entries except this student's
            - Replace original attendance file
        */

        char folderPath[100];
        sprintf(folderPath, "attendances\\class_%d\\*", currentClass);

        WIN32_FIND_DATA findFileData;
        HANDLE hFind = FindFirstFile(folderPath, &findFileData);

        if (hFind != INVALID_HANDLE_VALUE)
        {
            do
            {
                // Skip folders and focus only on attendance files
                if (!(findFileData.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY))
                {
                    char filePath[150];
                    sprintf(filePath, "attendances\\class_%d\\%s", currentClass, findFileData.cFileName);

                    FILE *attF = fopen(filePath, "rb");
                    if (!attF) continue;

                    FILE *tempAtt = fopen("temp_att.dat", "wb");
                    Attendance a;

                    // Copy all attendance except this student's
                    while (fread(&a, sizeof(Attendance), 1, attF) == 1)
                    {
                        if (a.studentID != studentID)
                            fwrite(&a, sizeof(Attendance), 1, tempAtt);
                    }

                    fclose(attF);
                    fclose(tempAtt);

                    // Replace original attendance file
                    remove(filePath);
                    rename("temp_att.dat", filePath);
                }

            } while (FindNextFile(hFind, &findFileData) != 0);

            FindClose(hFind);
        }

        printf("\nStudent ID %d deleted successfully!\n", studentID);
        pauseAndReturn();
        return; // Return to main menu after successful delete
    }
}


int deleteResultByStudentID(int studentID)
{
    // Open the result file for reading
    FILE *resF = fopen(resultFile, "rb");
    if (!resF)
        return 0; // If results file doesn't exist, nothing to delete

    // Create a temporary file to store all results except the one to delete
    FILE *tempFile = fopen("temp_results.dat", "wb");
    if (!tempFile)
    {
        fclose(resF);
        return 0; // Failed to create temp file
    }

    Result res;
    int deleted = 0; // Will be set to 1 if a matching record is found

    // Read through each result record
    while (fread(&res, sizeof(Result), 1, resF) == 1)
    {
        // Skip (do not write) result records belonging to the target student
        if (res.studentID == studentID)
        {
            deleted = 1;  // Found and removed the record
            continue;     // Skip writing to temp file
        }

        // Write all other records to temporary file
        fwrite(&res, sizeof(Result), 1, tempFile);
    }

    fclose(resF);
    fclose(tempFile);

    // Replace original results file with updated file
    remove(resultFile);
    rename("temp_results.dat", resultFile);

    return deleted; // Returns 1 if deleted, 0 if no matching record existed
}


void searchStudent()
{
    system("cls"); // Clear screen

    char userInput[100];
    char retryChoice[5];
    FILE *filePointer;
    Student studentRecord;
    int isFound;

    while (1) // Loop to allow retry if student is not found
    {
        printf("\n--- Search Student ---\n");

        // Ask user whether they want to search by ID or Name
        getStringInput("Search by ID or Name? (ID/NAME): ", userInput, 10);
        toUpperStr(userInput);

        // Open student file
        filePointer = fopen(studentFile, "rb");
        if (!filePointer)
        {
            printf("No student records found.\n");
            pauseAndReturn();
            return;
        }

        isFound = 0; // Reset for each search

        // ---------------------------------------------------------
        // SEARCH BY STUDENT ID
        // ---------------------------------------------------------
        if (strcmp(userInput, "ID") == 0)
        {
            getStringInput("Enter Student ID: ", userInput, 10);
            int searchID = atoi(userInput);

            // Scan each student from file
            while (fread(&studentRecord, sizeof(Student), 1, filePointer) == 1)
            {
                if (studentRecord.id == searchID)
                {
                    isFound = 1;
                    displayStudent(studentRecord, 1); // Display with header
                    break;
                }
            }
        }
        // ---------------------------------------------------------
        // SEARCH BY STUDENT NAME
        // ---------------------------------------------------------
        else if (strcmp(userInput, "NAME") == 0)
        {
            getStringInput("Enter full Student Name: ", userInput, 50);

            // Read all students and match exact name
            while (fread(&studentRecord, sizeof(Student), 1, filePointer) == 1)
            {
                if (strcmp(studentRecord.name, userInput) == 0)
                {
                    isFound = 1;
                    displayStudent(studentRecord, 1);
                    break;
                }
            }
        }
        // ---------------------------------------------------------
        // INVALID OPTION
        // ---------------------------------------------------------
        else
        {
            printf("Invalid option! Please enter ID or NAME.\n");
            fclose(filePointer);
            continue; // Try again
        }

        fclose(filePointer);

        // ---------------------------------------------------------
        // IF STUDENT NOT FOUND → ASK TO RETRY
        // ---------------------------------------------------------
        if (!isFound)
        {
            while (1) // Loop until valid Y/N input
            {
                getStringInput("Student not found. Retry? (Y/N): ", retryChoice, 5);
                toUpperStr(retryChoice);

                if (strcmp(retryChoice, "Y") == 0)
                    break; // Retry full search
                else if (strcmp(retryChoice, "N") == 0)
                    return; // Exit to menu
                else
                    printf("Invalid choice! Enter Y or N.\n");
            }
        }
        // ---------------------------------------------------------
        // SUCCESS → RETURN TO MENU
        // ---------------------------------------------------------
        else
        {
            pauseAndReturn();
            return;
        }
    }
}



void listAllStudents()
{
    system("cls"); // Clear console

    // Open student file for reading
    FILE *filePointer = fopen(studentFile, "rb");
    if (!filePointer)
    {
        printf("\nNo student records found for Class %d.\n", currentClass);
        pauseAndReturn();
        return;
    }

    Student studentRecord;
    int studentCount = 0;

    /*
        Read all students from the file.
        displayStudent() prints header only for the first record.
    */
    while (fread(&studentRecord, sizeof(Student), 1, filePointer) == 1)
    {
        displayStudent(studentRecord, studentCount == 0);
        studentCount++;
    }

    // If no student found in file, show message
    if (studentCount == 0)
        printf("No students registered yet.\n");

    fclose(filePointer);

    pauseAndReturn(); // Wait for user before going back to menu
}


void addAttendance()
{
    system("cls");

    // Ensure parent folder exists
    #ifdef _WIN32
        mkdir("attendances");
    #else
        mkdir("attendances", 0777);
    #endif

    // Now create class folder
    char classFolder[50];
    sprintf(classFolder, "attendances/%d", currentClass);

    #ifdef _WIN32
        mkdir(classFolder);
    #else
        mkdir(classFolder, 0777);
    #endif


    char date[12];
    getStringInput("Enter date (YYYY-MM-DD): ", date, 12);

    // Build file name for this date
    char attendanceFile[100];
    sprintf(attendanceFile, "%s/%s.dat", classFolder, date);

    // Open file for writing attendance (overwrite if exists)
    FILE *dateFile = fopen(attendanceFile, "wb");
    if (!dateFile)
    {
        printf("Failed to create attendance file.\n");
        pauseAndReturn();
        return;
    }

    // Open student file to list all students
    FILE *studentF = fopen(studentFile, "rb");
    if (!studentF)
    {
        printf("No students found for Class %d.\n", currentClass);
        fclose(dateFile);
        pauseAndReturn();
        return;
    }

    Student s;
    Attendance a;

    printf("\nMark attendance: P = Present, A = Absent\n");

    while (fread(&s, sizeof(Student), 1, studentF) == 1)
    {
        char status;
        char input[5];
        while (1)
        {
            char prompt[100];
            sprintf(prompt, "Enter attendance for %s (ID: %d): ",s.name, s.id);

            getStringInput(prompt, input, 5);
            status = toupper(input[0]);

            if (status == 'P' || status == 'A')
            {
                a.studentID = s.id;
                a.status = status;
                fwrite(&a, sizeof(Attendance), 1, dateFile);
                break;
            }
            else
            {
                printf("Invalid input! Enter P or A.\n");
            }
        }
    }

    fclose(studentF);
    fclose(dateFile);

    printf("\nAttendance for %s saved successfully!\n", date);
    pauseAndReturn();
}


void updateAttendance()
{
    system("cls");

    char dateInput[12];
    char attendanceFilePath[100];
    char retryChoice[5];
    FILE *attendanceFile = NULL;

    // ============================
    // Step 1 & 2: Ask for date and check if attendance file exists
    // ============================
    while (1)
    {
        getStringInput("Enter date to update (YYYY-MM-DD): ", dateInput, 12);

        // Build file path for the selected date
        sprintf(attendanceFilePath, "attendances/%d/%s.dat", currentClass, dateInput);

        // Try opening the attendance file
        attendanceFile = fopen(attendanceFilePath, "rb+");
        if (attendanceFile)
            break; // file exists → proceed

        // File not found → ask user to retry
        printf("No attendance found for %s.\n", dateInput);
        getStringInput("Retry? (Y = Retry, N = Back to Menu): ", retryChoice, 5);
        if (toupper(retryChoice[0]) == 'N')
            return;
    }

    int enteredStudentID;
    Attendance attendanceRecord;
    int recordFound = 0;

    // ============================
    // Step 3 & 4: Search for specific student ID inside the attendance file
    // ============================
    while (1)
    {
        char studentInput[10];
        getStringInput("Enter Student ID to update: ", studentInput, 10);
        enteredStudentID = atoi(studentInput);

        rewind(attendanceFile); // Start reading from beginning
        recordFound = 0;

        while (fread(&attendanceRecord, sizeof(Attendance), 1, attendanceFile) == 1)
        {
            if (attendanceRecord.studentID == enteredStudentID)
            {
                recordFound = 1; // record found!
                break;
            }
        }

        if (recordFound)
            break; // proceed to update

        // Student not found → ask user
        printf("Student ID %d not found in attendance file.\n", enteredStudentID);
        getStringInput("Retry? (Y = Retry, N = Back to Menu): ", retryChoice, 5);

        if (toupper(retryChoice[0]) == 'N')
        {
            fclose(attendanceFile);
            return;
        }
    }

    // ============================
    // Step 5: Show current attendance
    // ============================
    printf("Current attendance status: %c\n", attendanceRecord.status);

    // ============================
    // Step 6: Get updated status
    // ============================
    while (1)
    {
        char statusInput[5];
        getStringInput("Enter new status (P/A): ", statusInput, 5);
        char newStatus = toupper(statusInput[0]);

        if (newStatus == 'P' || newStatus == 'A')
        {
            attendanceRecord.status = newStatus;
            break;
        }
        else
        {
            printf("Invalid input! Enter P or A.\n");
        }
    }

    // ============================
    // Step 7: Rewrite the updated record back into the file
    // ============================
    rewind(attendanceFile);
    Attendance tempRecord;
    long recordPosition;

    while (fread(&tempRecord, sizeof(Attendance), 1, attendanceFile) == 1)
    {
        if (tempRecord.studentID == enteredStudentID)
        {
            // Move file pointer back to overwrite specific record
            recordPosition = ftell(attendanceFile) - sizeof(Attendance);
            fseek(attendanceFile, recordPosition, SEEK_SET);

            fwrite(&attendanceRecord, sizeof(Attendance), 1, attendanceFile);
            fflush(attendanceFile); // ensure data saved
            break;
        }
    }

    fclose(attendanceFile);

    // ============================
    // Step 8: Show confirmation
    // ============================
    printf("\nUpdated attendance for Student ID %d: %c\n",
           enteredStudentID, attendanceRecord.status);

    pauseAndReturn();
}



void searchAttendanceByDate()
{
    system("cls");

    // Date user wants to search
    char enteredDate[12];

    // Full file path: attendances/<class>/<date>.dat
    char attendanceFilePath[100];

    FILE *attendanceFile = NULL;
    char retryChoice[5];

    // ======================================================
    // 1. Ask user for date and check attendance file exists
    // ======================================================
    while (1)
    {
        getStringInput("Enter date to search (YYYY-MM-DD): ", enteredDate, 12);

        // Build the full file path
        sprintf(attendanceFilePath, "attendances/%d/%s.dat", currentClass, enteredDate);

        attendanceFile = fopen(attendanceFilePath, "rb");
        if (attendanceFile)
            break;  // File exists → Proceed

        // File not found
        printf("No attendance found for %s.\n", enteredDate);
        getStringInput("Do you want to retry? (Y = Retry, N = Back to Menu): ", retryChoice, 5);

        if (toupper(retryChoice[0]) == 'N')
            return;  // return to previous menu
    }

    // Structures to read attendance and match with student
    Attendance attendanceRecord;
    Student studentRecord;

    printf("\nAttendance for %s (Class %d):\n", enteredDate, currentClass);
    printf("ID   Name                     Status\n");
    printf("-----------------------------------\n");

    // Open student file to match studentID with student name
    FILE *studentFilePtr = fopen(studentFile, "rb");
    if (!studentFilePtr)
    {
        printf("Student file not found!\n");
        fclose(attendanceFile);
        pauseAndReturn();
        return;
    }

    // ======================================================
    // 2. Read each attendance entry and print student details
    // ======================================================
    while (fread(&attendanceRecord, sizeof(Attendance), 1, attendanceFile) == 1)
    {
        rewind(studentFilePtr);   // restart student list scan for each attendance record

        int studentFound = 0;

        // Find matching student record by ID
        while (fread(&studentRecord, sizeof(Student), 1, studentFilePtr) == 1)
        {
            if (studentRecord.id == attendanceRecord.studentID)
            {
                printf("%-4d %-24s %-6c\n",
                       studentRecord.id,
                       studentRecord.name,
                       attendanceRecord.status);

                studentFound = 1;
                break;
            }
        }
    }

    fclose(attendanceFile);
    fclose(studentFilePtr);

    pauseAndReturn();
}

void addResult()
{
    system("cls");

    int enteredStudentID;
    char retryChoice[5];
    char inputBuffer[10];

    // ====================================================
    // 1. Ask for Student ID and verify if student exists
    // ====================================================
    while (1)
    {
        getStringInput("Enter Student ID to add result: ", inputBuffer, 10);
        enteredStudentID = atoi(inputBuffer);

        FILE *studentFilePtr = fopen(studentFile, "rb");
        if (!studentFilePtr)
        {
            printf("Student file not found!\n");
            pauseAndReturn();
            return;
        }

        Student studentRecord;
        int studentFound = 0;

        // Search for the student inside student file
        while (fread(&studentRecord, sizeof(Student), 1, studentFilePtr) == 1)
        {
            if (studentRecord.id == enteredStudentID)
            {
                studentFound = 1;
                break;
            }
        }
        fclose(studentFilePtr);

        if (studentFound)
            break;  // Student exists → proceed

        // Student not found → ask for retry
        printf("Student ID %d not found.\n", enteredStudentID);
        getStringInput("Retry? (Y = Retry, N = Back to Menu): ", retryChoice, 5);

        if (toupper(retryChoice[0]) == 'N')
            return;  // Exit to main menu
    }

    // ====================================================
    // 2. Load subjects from class_X_subjects.txt
    // ====================================================
    char subjectFileName[50];
    sprintf(subjectFileName, "class_%d_subjects.txt", currentClass);

    FILE *subjectFilePtr = fopen(subjectFileName, "r");
    if (!subjectFilePtr)
    {
        printf("Subjects file not found for Class %d.\n", currentClass);
        pauseAndReturn();
        return;
    }

    char subjects[MAX_SUBJECTS][30];
    int subjectCount = 0;

    // Read each subject line → store in subjects array
    while (fgets(subjects[subjectCount], 30, subjectFilePtr) && subjectCount < MAX_SUBJECTS)
    {
        // Remove newline
        subjects[subjectCount][strcspn(subjects[subjectCount], "\n")] = 0;
        subjectCount++;
    }
    fclose(subjectFilePtr);

    // ====================================================
    // 3. Enter marks for each subject
    // ====================================================
    Result newResult;
    newResult.studentID = enteredStudentID;

    for (int i = 0; i < subjectCount; i++)
    {
        while (1)
        {
            char prompt[50];
            sprintf(prompt, "Enter marks for %s: ", subjects[i]);

            getStringInput(prompt, inputBuffer, 10);
            int enteredMarks = atoi(inputBuffer);

            if (enteredMarks >= 0 && enteredMarks <= 100)
            {
                newResult.marks[i] = enteredMarks;
                break;
            }
            else
            {
                printf("Invalid marks! Enter a value between 0-100.\n");
            }
        }
    }

    // ====================================================
    // 4. Save result into result file
    // ====================================================
    FILE *resultFilePtr = fopen(resultFile, "ab");
    if (!resultFilePtr)
    {
        printf("Failed to open results file.\n");
        pauseAndReturn();
        return;
    }

    fwrite(&newResult, sizeof(Result), 1, resultFilePtr);
    fclose(resultFilePtr);

    printf("\nResult added successfully for Student ID %d!\n", enteredStudentID);
    pauseAndReturn();
}


void viewResult()
{
    system("cls"); // Clear console

    char inputBuffer[10];
    char retryChoice[5];
    int enteredStudentID;

    Student studentRecord;
    Result studentResult;

    // =====================================================
    // 1. Retry loop for student ID input
    // =====================================================
    while (1)
    {
        getStringInput("Enter Student ID to view result: ", inputBuffer, 10);
        enteredStudentID = atoi(inputBuffer);

        // -------------------------------------
        // Check if student exists
        // -------------------------------------
        FILE *studentFilePtr = fopen(studentFile, "rb");
        if (!studentFilePtr)
        {
            printf("Student file not found!\n");
            pauseAndReturn();
            return;
        }

        int studentFound = 0;
        while (fread(&studentRecord, sizeof(Student), 1, studentFilePtr) == 1)
        {
            if (studentRecord.id == enteredStudentID)
            {
                studentFound = 1;
                break;
            }
        }
        fclose(studentFilePtr);

        if (!studentFound)
        {
            printf("Student ID %d not found.\n", enteredStudentID);
            getStringInput("Retry? (Y = Retry, N = Back to Menu): ", retryChoice, 5);
            if (toupper(retryChoice[0]) == 'N')
                return;
            else
                continue;
        }

        // -------------------------------------
        // Check if result exists for the student
        // -------------------------------------
        FILE *resultFilePtr = fopen(resultFile, "rb");
        if (!resultFilePtr)
        {
            printf("Results file not found!\n");
            pauseAndReturn();
            return;
        }

        int resultFound = 0;
        while (fread(&studentResult, sizeof(Result), 1, resultFilePtr) == 1)
        {
            if (studentResult.studentID == enteredStudentID)
            {
                resultFound = 1;
                break;
            }
        }
        fclose(resultFilePtr);

        if (!resultFound)
        {
            printf("No result found for Student ID %d.\n", enteredStudentID);
            getStringInput("Retry? (Y = Retry, N = Back to Menu): ", retryChoice, 5);
            if (toupper(retryChoice[0]) == 'N')
                return;
            else
                continue;
        }

        // =====================================================
        // 2. Load subjects from class file
        // =====================================================
        char subjectFileName[50];
        sprintf(subjectFileName, "class_%d_subjects.txt", currentClass);

        FILE *subjectFilePtr = fopen(subjectFileName, "r");
        if (!subjectFilePtr)
        {
            printf("Subjects file not found for Class %d.\n", currentClass);
            pauseAndReturn();
            return;
        }

        char subjects[MAX_SUBJECTS][30];
        int subjectCount = 0;
        while (fgets(subjects[subjectCount], 30, subjectFilePtr) && subjectCount < MAX_SUBJECTS)
        {
            subjects[subjectCount][strcspn(subjects[subjectCount], "\n")] = 0; // remove newline
            subjectCount++;
        }
        fclose(subjectFilePtr);

        // =====================================================
        // 3. Display result
        // =====================================================
        printf("\nResult for %s (ID: %d):\n", studentRecord.name, studentRecord.id);
        printf("-------------------------------\n");
        for (int i = 0; i < subjectCount; i++)
        {
            printf("%-15s : %d\n", subjects[i], studentResult.marks[i]);
        }

        pauseAndReturn();
        return; // Exit after successful display
    }
}

// ============================================================
// Function: updateResult
// Purpose: Update marks for a specific student
// ============================================================
void updateResult()
{
    system("cls"); // Clear console

    char inputBuffer[10];
    char retryChoice[5];
    int enteredStudentID;

    Student studentRecord;
    Result studentResult;

    // ============================================================
    // 1. Retry loop for entering valid student ID
    // ============================================================
    while (1)
    {
        getStringInput("Enter Student ID to update result: ", inputBuffer, 10);
        enteredStudentID = atoi(inputBuffer);

        // -------------------------------
        // Check if student exists
        // -------------------------------
        FILE *studentFilePtr = fopen(studentFile, "rb");
        if (!studentFilePtr)
        {
            printf("Student file not found!\n");
            pauseAndReturn();
            return;
        }

        int studentFound = 0;
        while (fread(&studentRecord, sizeof(Student), 1, studentFilePtr) == 1)
        {
            if (studentRecord.id == enteredStudentID)
            {
                studentFound = 1;
                break;
            }
        }
        fclose(studentFilePtr);

        if (!studentFound)
        {
            printf("Student ID %d not found.\n", enteredStudentID);
            getStringInput("Retry? (Y = Retry, N = Back to Menu): ", retryChoice, 5);
            if (toupper(retryChoice[0]) == 'N') return;
            else continue;
        }

        // -------------------------------
        // Check if result exists for student
        // -------------------------------
        FILE *resultFilePtr = fopen(resultFile, "rb+");
        if (!resultFilePtr)
        {
            printf("Results file not found!\n");
            pauseAndReturn();
            return;
        }

        int resultFound = 0;
        long recordPos;
        while (fread(&studentResult, sizeof(Result), 1, resultFilePtr) == 1)
        {
            if (studentResult.studentID == enteredStudentID)
            {
                resultFound = 1;
                recordPos = ftell(resultFilePtr) - sizeof(Result); // store position to update
                break;
            }
        }

        if (!resultFound)
        {
            fclose(resultFilePtr);
            printf("No result found for Student ID %d.\n", enteredStudentID);
            getStringInput("Retry? (Y = Retry, N = Back to Menu): ", retryChoice, 5);
            if (toupper(retryChoice[0]) == 'N') return;
            else continue;
        }

        // ============================================================
        // 2. Load subjects for current class
        // ============================================================
        char subjectFileName[50];
        sprintf(subjectFileName, "class_%d_subjects.txt", currentClass);

        FILE *subjectFilePtr = fopen(subjectFileName, "r");
        if (!subjectFilePtr)
        {
            printf("Subjects file not found for Class %d.\n", currentClass);
            fclose(resultFilePtr);
            pauseAndReturn();
            return;
        }

        char subjects[MAX_SUBJECTS][30];
        int subjectCount = 0;
        while (fgets(subjects[subjectCount], 30, subjectFilePtr) && subjectCount < MAX_SUBJECTS)
        {
            subjects[subjectCount][strcspn(subjects[subjectCount], "\n")] = 0; // remove newline
            subjectCount++;
        }
        fclose(subjectFilePtr);

        // ============================================================
        // 3. Display current marks
        // ============================================================
        printf("\nCurrent marks for %s (ID: %d):\n", studentRecord.name, studentRecord.id);
        for (int i = 0; i < subjectCount; i++)
        {
            printf("%-15s : %d\n", subjects[i], studentResult.marks[i]);
        }

        // ============================================================
        // 4. Input new marks
        // ============================================================
        for (int i = 0; i < subjectCount; i++)
        {
            while (1)
            {
                char prompt[50];
                sprintf(prompt, "Enter new marks for %s: ", subjects[i]);
                getStringInput(prompt, inputBuffer, 10);

                int marks = atoi(inputBuffer);
                if (marks >= 0 && marks <= 100)
                {
                    studentResult.marks[i] = marks;
                    break;
                }
                else
                {
                    printf("Invalid marks! Enter 0-100.\n");
                }
            }
        }

        // ============================================================
        // 5. Update record in file
        // ============================================================
        fseek(resultFilePtr, recordPos, SEEK_SET);
        fwrite(&studentResult, sizeof(Result), 1, resultFilePtr);
        fflush(resultFilePtr);
        fclose(resultFilePtr);

        printf("\nResult updated successfully for %s (ID: %d)!\n", studentRecord.name, studentRecord.id);
        pauseAndReturn();
        return;
    }
}

// ============================================================
// Function: deleteResult
// Purpose: Delete result of a specific student
// ============================================================
void deleteResult()
{
    system("cls");

    char inputBuffer[10];
    char retryChoice[5];
    int enteredStudentID;

    while (1)
    {
        getStringInput("Enter Student ID to delete result: ", inputBuffer, 10);
        enteredStudentID = atoi(inputBuffer);

        // Use helper function to delete by student ID
        if (deleteResultByStudentID(enteredStudentID))
        {
            printf("\nResult deleted successfully for Student ID %d!\n", enteredStudentID);
            pauseAndReturn();
            return;
        }
        else
        {
            printf("No result found for Student ID %d.\n", enteredStudentID);
            getStringInput("Retry? (Y = Retry, N = Back to Menu): ", retryChoice, 5);
            if (toupper(retryChoice[0]) == 'N') return;
        }
    }
}

void logout()
{
    isLoggedIn = 0;
    printf("\nLogging out... Goodbye!\n");
}
