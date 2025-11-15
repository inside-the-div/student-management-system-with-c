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


// ======= Dummy Functions =======
void addStudent()
{
    system("cls"); // Clear console (use "clear" for Linux/macOS)

    Student s;
    FILE *file;
    int lastId = 0;

    // Open file in read+append mode to get last ID
    file = fopen(studentFile, "rb+");
    if (!file)
    {
        // File does not exist, create it
        file = fopen(studentFile, "wb+");
        if (!file)
        {
            printf("Unable to open student file.\n");
            return;
        }
    }

    // Get last ID
    Student temp;
    while (fread(&temp, sizeof(Student), 1, file) == 1)
    {
        lastId = temp.id;
    }

    s.id = lastId + 1;         // auto-increment
    s.classNo = currentClass;  // assign current class

    printf("\n--- Add New Student ---\n");

    getStringInput("Enter student name: ", s.name, 50);
    getStringInput("Enter phone: ", s.phone, 15);
    getStringInput("Enter parent 1 phone: ", s.parent1, 15);
    getStringInput("Enter parent 2 phone: ", s.parent2, 15);
    getStringInput("Enter blood group: ", s.bloodGroup, 5);
    getStringInput("Enter date of birth (YYYY-MM-DD): ", s.dob, 12);
    getStringInput("Enter address: ", s.address, 100);
    getStringInput("Enter email: ", s.email, 50);

    // Append to file
    fseek(file, 0, SEEK_END);
    fwrite(&s, sizeof(Student), 1, file);

    fclose(file);

    printf("\nStudent registered successfully with ID: %d\n", s.id);
    pauseAndReturn();
}

void updateStudent()
{
    system("cls"); // Clear console

    int id;
    char input[100];
    char choice[5];

    FILE *file;
    Student s;
    long pos;
    int found;

    while (1) // loop to allow retry
    {
        printf("\n--- Update Student ---\n");
        getStringInput("Enter Student ID to update: ", input, 10);
        id = atoi(input);

        file = fopen(studentFile, "rb+");
        if (!file)
        {
            printf("No student records found.\n");
            pauseAndReturn();
            return;
        }

        // Search student by ID
        found = 0;
        while (fread(&s, sizeof(Student), 1, file) == 1)
        {
            if (s.id == id)
            {
                found = 1;
                pos = ftell(file) - sizeof(Student); // position to update
                break;
            }
        }

        if (!found)
        {
            fclose(file);
            // Ask user to retry or go back
            while (1)
            {
                getStringInput("Student not found. Retry? (Y/N): ", choice, 5);
                toUpperStr(choice);

                if (strcmp(choice, "Y") == 0)
                {
                    break; // break inner loop to retry
                }
                else if (strcmp(choice, "N") == 0)
                {
                    return; // go back to menu
                }
                else
                {
                    printf("Invalid choice! Enter Y or N.\n");
                }
            }
            continue; // retry outer loop
        }

        // Student found
        system("cls");
        printf("\nCurrent Student Info:\n");
        displayStudent(s, 1);

        printf("\nEnter new values (leave blank to keep current):\n");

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

        // Write updated record back
        fseek(file, pos, SEEK_SET);
        fwrite(&s, sizeof(Student), 1, file);
        fclose(file);

        printf("\nStudent updated successfully!\n");
        displayStudent(s,1);
        pauseAndReturn();
        return; // return to main menu after successful update
    }
}



void deleteStudent()
{
    system("cls");

    char input[10];
    char choice[5];
    int studentID;

    while (1)
    {
        getStringInput("Enter Student ID to delete: ", input, 10);
        studentID = atoi(input);

        // Check if student exists
        FILE *studentF = fopen(studentFile, "rb");
        if (!studentF)
        {
            printf("Student file not found!\n");
            pauseAndReturn();
            return;
        }

        Student s;
        int found = 0;
        while (fread(&s, sizeof(Student), 1, studentF) == 1)
        {
            if (s.id == studentID)
            {
                found = 1;
                break;
            }
        }
        fclose(studentF);

        if (!found)
        {
            printf("Student ID %d not found.\n", studentID);
            getStringInput("Retry? (Y = Retry, N = Back to Menu): ", choice, 5);
            if (toupper(choice[0]) == 'N')
                return;
            else
                continue;
        }

        // Delete student record
        FILE *orginalFile = fopen(studentFile, "rb");
        FILE *tempFile = fopen("temp_students.dat", "wb");
        while (fread(&s, sizeof(Student), 1, orginalFile) == 1)
        {
            if (s.id != studentID)
                fwrite(&s, sizeof(Student), 1, tempFile);
        }
        fclose(orginalFile);
        fclose(tempFile);
        remove(studentFile);
        rename("temp_students.dat", studentFile);

        // Delete result
        deleteResultByStudentID(studentID);

        // Delete attendance from all files in attendance folder
        char folderPath[100];
        sprintf(folderPath, "attendances\\class_%d\\*", currentClass);

        WIN32_FIND_DATA findFileData;
        HANDLE hFind = FindFirstFile(folderPath, &findFileData);

        if (hFind != INVALID_HANDLE_VALUE)
        {
            do
            {
                if (!(findFileData.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY))
                {
                    char filePath[150];
                    sprintf(filePath, "attendances\\class_%d\\%s", currentClass, findFileData.cFileName);

                    FILE *attF = fopen(filePath, "rb");
                    if (!attF) continue;

                    FILE *tempAtt = fopen("temp_att.dat", "wb");
                    Attendance a;
                    while (fread(&a, sizeof(Attendance), 1, attF) == 1)
                    {
                        if (a.studentID != studentID)
                            fwrite(&a, sizeof(Attendance), 1, tempAtt);
                    }
                    fclose(attF);
                    fclose(tempAtt);

                    remove(filePath);
                    rename("temp_att.dat", filePath);
                }
            } while (FindNextFile(hFind, &findFileData) != 0);
            FindClose(hFind);
        }

        printf("\nStudent ID %d deleted successfully!\n", studentID);
        pauseAndReturn();
        return;
    }
}


int deleteResultByStudentID(int studentID)
{
    FILE *resF = fopen(resultFile, "rb");
    if (!resF)
        return 0; // results file not found

    FILE *tempFile = fopen("temp_results.dat", "wb");
    if (!tempFile)
    {
        fclose(resF);
        return 0;
    }

    Result res;
    int deleted = 0;

    while (fread(&res, sizeof(Result), 1, resF) == 1)
    {
        if (res.studentID == studentID)
        {
            deleted = 1; // skip this record
            continue;
        }
        fwrite(&res, sizeof(Result), 1, tempFile);
    }

    fclose(resF);
    fclose(tempFile);

    // Replace original file
    remove(resultFile);
    rename("temp_results.dat", resultFile);

    return deleted; // 1 if deleted, 0 if not found
}


void searchStudent()
{
    system("cls"); // clear window
    char input[100];
    char choice[5];
    FILE *file;
    Student s;
    int found;

    while (1) // retry loop
    {
        printf("\n--- Search Student ---\n");
        getStringInput("Search by ID or Name? (ID/NAME): ", input, 10);
        toUpperStr(input);

        file = fopen(studentFile, "rb");
        if (!file)
        {
            printf("No student records found.\n");
            pauseAndReturn();
            return;
        }

        found = 0;

        if (strcmp(input, "ID") == 0)
        {
            getStringInput("Enter Student ID: ", input, 10);
            int id = atoi(input);

            while (fread(&s, sizeof(Student), 1, file) == 1)
            {
                if (s.id == id)
                {
                    found = 1;
                    displayStudent(s, 1); // show header
                    break;
                }
            }
        }
        else if (strcmp(input, "NAME") == 0)
        {
            getStringInput("Enter full Student Name: ", input, 50);

            while (fread(&s, sizeof(Student), 1, file) == 1)
            {
                if (strcmp(s.name, input) == 0)
                {
                    found = 1;
                    displayStudent(s, 1); // show header
                    break;
                }
            }
        }
        else
        {
            printf("Invalid option! Please enter ID or NAME.\n");
            fclose(file);
            continue;
        }

        fclose(file);

        if (!found)
        {
            while (1)
            {
                getStringInput("Student not found. Retry? (Y/N): ", choice, 5);
                toUpperStr(choice);

                if (strcmp(choice, "Y") == 0)
                    break; // retry outer loop
                else if (strcmp(choice, "N") == 0)
                    return; // go back to menu
                else
                    printf("Invalid choice! Enter Y or N.\n");
            }
        }
        else
        {
            pauseAndReturn();
            return; // found, return to menu
        }
    }
}

void listAllStudents()
{
    system("cls"); // Clear console (use "clear" for Linux/macOS)

    FILE *file = fopen(studentFile, "rb");
    if (!file)
    {
        printf("\nNo student records found for Class %d.\n", currentClass);
        pauseAndReturn();
        return;
    }

    Student s;

    int count = 0;
    while (fread(&s, sizeof(Student), 1, file) == 1)
    {
        displayStudent(s, count == 0);
        count++;
    }

    if (count == 0)
        printf("No students registered yet.\n");

    fclose(file);

    pauseAndReturn();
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

    char date[12];
    char attendanceFile[100];
    char choice[5];
    FILE *dateFile = NULL;

    // Step 1 & 2: Get date and check file
    while (1)
    {
        getStringInput("Enter date to update (YYYY-MM-DD): ", date, 12);
        sprintf(attendanceFile, "attendances/%d/%s.dat", currentClass, date);
        dateFile = fopen(attendanceFile, "rb+"); // open for reading and writing
        if (dateFile)
            break;
        else
        {
            printf("No attendance found for %s.\n", date);
            getStringInput("Retry? (Y = Retry, N = Back to Menu): ", choice, 5);
            if (toupper(choice[0]) == 'N')
                return;
        }
    }

    int studentID;
    Attendance a;
    int found = 0;

    // Step 3 & 4: Get student ID
    while (1)
    {
        char input[10];
        getStringInput("Enter Student ID to update: ", input, 10);
        studentID = atoi(input);

        rewind(dateFile); // go to start of file
        found = 0;

        while (fread(&a, sizeof(Attendance), 1, dateFile) == 1)
        {
            if (a.studentID == studentID)
            {
                found = 1;
                break;
            }
        }

        if (found){
            break;
        }
        else
        {
            printf("Student ID %d not found in attendance file.\n", studentID);
            getStringInput("Retry? (Y = Retry, N = Back to Menu): ", choice, 5);
            if (toupper(choice[0]) == 'N')
            {
                fclose(dateFile);
                return;
            }
        }
    }

    // Step 5: Show current status
    printf("Current attendance status: %c\n", a.status);

    // Step 6: Get new status
    while (1)
    {
        char input[5];
        getStringInput("Enter new status (P/A): ", input, 5);
        char status = toupper(input[0]);
        if (status == 'P' || status == 'A')
        {
            a.status = status;
            break;
        }
        else
        {
            printf("Invalid input! Enter P or A.\n");
        }
    }

    // Step 7: Update the record in file
    rewind(dateFile);
    Attendance temp;
    long pos;
    while (fread(&temp, sizeof(Attendance), 1, dateFile) == 1)
    {
        if (temp.studentID == studentID)
        {
            pos = ftell(dateFile) - sizeof(Attendance);
            fseek(dateFile, pos, SEEK_SET);
            fwrite(&a, sizeof(Attendance), 1, dateFile);
            fflush(dateFile);
            break;
        }
    }

    fclose(dateFile);

    // Step 8: Show updated record
    printf("\nUpdated attendance for Student ID %d: %c\n", studentID, a.status);

    pauseAndReturn();
}



void searchAttendanceByDate()
{
    system("cls");

    char date[12];
    char attendanceFile[100];
    FILE *dateFile = NULL;
    char choice[5];

    while (1)
    {
        getStringInput("Enter date to search (YYYY-MM-DD): ", date, 12);

        // Build file name
        sprintf(attendanceFile, "attendances/%d/%s.dat", currentClass, date);

        dateFile = fopen(attendanceFile, "rb");
        if (dateFile)
            break; // file found, proceed
        else
        {
            printf("No attendance found for %s.\n", date);
            getStringInput("Do you want to retry? (Y = Retry, N = Back to Menu): ", choice, 5);
            if (toupper(choice[0]) == 'N')
                return; // go back to main menu
            else
                continue; // retry
        }
    }

    // Read attendance records
    struct Attendance a;
    Student s;

    printf("\nAttendance for %s (Class %d):\n", date, currentClass);
    printf("ID   Name                     Status\n");
    printf("-----------------------------------\n");

    FILE *studentF = fopen(studentFile, "rb");
    if (!studentF)
    {
        printf("Student file not found!\n");
        fclose(dateFile);
        pauseAndReturn();
        return;
    }

    while (fread(&a, sizeof(Attendance), 1, dateFile) == 1)
    {
        // Lookup student name by ID
        rewind(studentF);
        int found = 0;
        while (fread(&s, sizeof(Student), 1, studentF) == 1)
        {
            if (s.id == a.studentID)
            {
                printf("%-4d %-24s %-6c\n", s.id, s.name, a.status);
                found = 1;
                break;
            }
        }

    }

    fclose(dateFile);
    fclose(studentF);

    pauseAndReturn();
}


void addResult()
{
    system("cls");

    int studentID;
    char choice[5];
    char input[10];

    // Step 1 & 2: Get student ID and check if exists
    while (1)
    {
        getStringInput("Enter Student ID to add result: ", input, 10);
        studentID = atoi(input);

        Student s;
        FILE *studentF = fopen(studentFile, "rb");
        if (!studentF)
        {
            printf("Student file not found!\n");
            pauseAndReturn();
            return;
        }

        int found = 0;
        while (fread(&s, sizeof(Student), 1, studentF) == 1)
        {
            if (s.id == studentID)
            {
                found = 1;
                break;
            }
        }
        fclose(studentF);

        if (found)
            break; // student found
        else
        {
            printf("Student ID %d not found.\n", studentID);
            getStringInput("Retry? (Y = Retry, N = Back to Menu): ", choice, 5);
            if (toupper(choice[0]) == 'N')
                return;
        }
    }

    // Step 3: Check subjects file
    char subjectFile[50];
    sprintf(subjectFile, "class_%d_subjects.txt", currentClass);
    FILE *subF = fopen(subjectFile, "r");
    if (!subF)
    {
        printf("Subjects file not found for Class %d.\n", currentClass);
        pauseAndReturn();
        return;
    }

    // Read subjects into array
    char subjects[MAX_SUBJECTS][30];
    int subjectCount = 0;
    while (fgets(subjects[subjectCount], 30, subF) && subjectCount < MAX_SUBJECTS)
    {
        subjects[subjectCount][strcspn(subjects[subjectCount], "\n")] = 0; // remove newline
        subjectCount++;
    }
    fclose(subF);

    // Step 4 & 5: Get marks for each subject
    Result res;
    res.studentID = studentID;
    for (int i = 0; i < subjectCount; i++)
    {
        while (1)
        {
            char prompt[50];
            sprintf(prompt, "Enter marks for %s: ", subjects[i]);
            getStringInput(prompt, input, 10);
            int marks = atoi(input);
            if (marks >= 0 && marks <= 100) // validate marks
            {
                res.marks[i] = marks;
                break;
            }
            else
            {
                printf("Invalid marks! Enter 0-100.\n");
            }
        }
    }

    // Step 6: Store in results file
    FILE *resF = fopen(resultFile, "ab");
    if (!resF)
    {
        printf("Failed to open results file.\n");
        pauseAndReturn();
        return;
    }

    fwrite(&res, sizeof(Result), 1, resF);
    fclose(resF);

    printf("\nResult added successfully for Student ID %d!\n", studentID);
    pauseAndReturn();
}


void viewResult()
{
    system("cls");

    char input[10];
    char choice[5];
    int studentID;

    Student s;
    Result res;

    // Retry loop for student ID
    while (1)
    {
        getStringInput("Enter Student ID to view result: ", input, 10);
        studentID = atoi(input);

        // Check if student exists
        FILE *studentF = fopen(studentFile, "rb");
        if (!studentF)
        {
            printf("Student file not found!\n");
            pauseAndReturn();
            return;
        }

        int foundStudent = 0;
        while (fread(&s, sizeof(Student), 1, studentF) == 1)
        {
            if (s.id == studentID)
            {
                foundStudent = 1;
                break;
            }
        }
        fclose(studentF);

        if (!foundStudent)
        {
            printf("Student ID %d not found.\n", studentID);
            getStringInput("Retry? (Y = Retry, N = Back to Menu): ", choice, 5);
            if (toupper(choice[0]) == 'N')
                return;
            else
                continue;
        }

        // Student exists, now check results
        FILE *resF = fopen(resultFile, "rb");
        if (!resF)
        {
            printf("Results file not found!\n");
            pauseAndReturn();
            return;
        }

        int foundResult = 0;
        while (fread(&res, sizeof(Result), 1, resF) == 1)
        {
            if (res.studentID == studentID)
            {
                foundResult = 1;
                break;
            }
        }
        fclose(resF);

        if (!foundResult)
        {
            printf("No result found for Student ID %d.\n", studentID);
            getStringInput("Retry? (Y = Retry, N = Back to Menu): ", choice, 5);
            if (toupper(choice[0]) == 'N')
                return;
            else
                continue;
        }

        // Load subjects
        char subjectFile[50];
        sprintf(subjectFile, "class_%d_subjects.txt", currentClass);
        FILE *subF = fopen(subjectFile, "r");
        if (!subF)
        {
            printf("Subjects file not found for Class %d.\n", currentClass);
            pauseAndReturn();
            return;
        }

        char subjects[MAX_SUBJECTS][30];
        int subjectCount = 0;
        while (fgets(subjects[subjectCount], 30, subF) && subjectCount < MAX_SUBJECTS)
        {
            subjects[subjectCount][strcspn(subjects[subjectCount], "\n")] = 0; // remove newline
            subjectCount++;
        }
        fclose(subF);

        // Display result
        printf("\nResult for %s (ID: %d):\n", s.name, s.id);
        printf("-------------------------------\n");
        for (int i = 0; i < subjectCount; i++)
        {
            printf("%-15s : %d\n", subjects[i], res.marks[i]);
        }

        pauseAndReturn();
        return; // exit after successful display
    }
}

void updateResult()
{
    system("cls");

    char input[10];
    char choice[5];
    int studentID;

    Student s;
    Result res;

    // Retry loop for student ID
    while (1)
    {
        getStringInput("Enter Student ID to update result: ", input, 10);
        studentID = atoi(input);

        // Check if student exists
        FILE *studentF = fopen(studentFile, "rb");
        if (!studentF)
        {
            printf("Student file not found!\n");
            pauseAndReturn();
            return;
        }

        int foundStudent = 0;
        while (fread(&s, sizeof(Student), 1, studentF) == 1)
        {
            if (s.id == studentID)
            {
                foundStudent = 1;
                break;
            }
        }
        fclose(studentF);

        if (!foundStudent)
        {
            printf("Student ID %d not found.\n", studentID);
            getStringInput("Retry? (Y = Retry, N = Back to Menu): ", choice, 5);
            if (toupper(choice[0]) == 'N')
                return;
            else
                continue;
        }

        // Student exists, now check results
        FILE *resF = fopen(resultFile, "rb+");
        if (!resF)
        {
            printf("Results file not found!\n");
            pauseAndReturn();
            return;
        }

        int foundResult = 0;
        long pos;
        while (fread(&res, sizeof(Result), 1, resF) == 1)
        {
            if (res.studentID == studentID)
            {
                foundResult = 1;
                pos = ftell(resF) - sizeof(Result);
                break;
            }
        }

        if (!foundResult)
        {
            fclose(resF);
            printf("No result found for Student ID %d.\n", studentID);
            getStringInput("Retry? (Y = Retry, N = Back to Menu): ", choice, 5);
            if (toupper(choice[0]) == 'N')
                return;
            else
                continue;
        }

        // Load subjects
        char subjectFile[50];
        sprintf(subjectFile, "class_%d_subjects.txt", currentClass);
        FILE *subF = fopen(subjectFile, "r");
        if (!subF)
        {
            printf("Subjects file not found for Class %d.\n", currentClass);
            fclose(resF);
            pauseAndReturn();
            return;
        }

        char subjects[MAX_SUBJECTS][30];
        int subjectCount = 0;
        while (fgets(subjects[subjectCount], 30, subF) && subjectCount < MAX_SUBJECTS)
        {
            subjects[subjectCount][strcspn(subjects[subjectCount], "\n")] = 0;
            subjectCount++;
        }
        fclose(subF);

        // Display current marks
        printf("\nCurrent marks for %s (ID: %d):\n", s.name, s.id);
        for (int i = 0; i < subjectCount; i++)
        {
            printf("%-15s : %d\n", subjects[i], res.marks[i]);
        }

        // Input new marks
        for (int i = 0; i < subjectCount; i++)
        {
            while (1)
            {
                char prompt[50];
                sprintf(prompt, "Enter new marks for %s: ", subjects[i]);
                getStringInput(prompt, input, 10);
                int marks = atoi(input);
                if (marks >= 0 && marks <= 100)
                {
                    res.marks[i] = marks;
                    break;
                }
                else
                {
                    printf("Invalid marks! Enter 0-100.\n");
                }
            }
        }

        // Update in file
        fseek(resF, pos, SEEK_SET);
        fwrite(&res, sizeof(Result), 1, resF);
        fflush(resF);
        fclose(resF);

        printf("\nResult updated successfully for %s (ID: %d)!\n", s.name, s.id);
        pauseAndReturn();
        return;
    }
}

void deleteResult()
{
    system("cls");

    char input[10];
    char choice[5];
    int studentID;

    while (1)
    {
        getStringInput("Enter Student ID to delete result: ", input, 10);
        studentID = atoi(input);

        if (deleteResultByStudentID(studentID))
        {
            printf("\nResult deleted successfully for Student ID %d!\n", studentID);
            pauseAndReturn();
            return;
        }
        else
        {
            printf("No result found for Student ID %d.\n", studentID);
            getStringInput("Retry? (Y = Retry, N = Back to Menu): ", choice, 5);
            if (toupper(choice[0]) == 'N')
                return;
        }
    }
}


void logout()
{
    isLoggedIn = 0;
    printf("\nLogging out... Goodbye!\n");
}
