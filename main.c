#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_STUDENTS   50
#define NAME_LEN       40
#define SECTION_LEN    15
#define INPUT_LEN      100
#define PASSING_SCORE  70.0f
#define MIN_SCORE      0.0f
#define MAX_SCORE      100.0f
#define SAMPLE_COUNT   8
#define LINE_WIDTH     (NAME_LEN + SECTION_LEN + 22)

struct Student {
    char  name[NAME_LEN];
    char  section[SECTION_LEN];
    float score;
};

void  readLine(const char *prompt, char *buf, int size);
int   readInt(const char *prompt, int min, int max);
float readFloat(const char *prompt, float min, float max);
void  trimSpaces(char *s);
void  toProperCase(char *s);
void  toUpperStr(char *s);
void  toLowerStr(char *s);
int   hasLetter(const char *s);
int   containsIgnoreCase(const char *text, const char *key);

void  printLine(void);
void  printHeader(void);
void  printStudent(int no, const struct Student *p);
void  showMenu(void);

int   loadSampleData(struct Student list[]);
void  swapStudents(struct Student *a, struct Student *b);
void  inputName(struct Student *p);
void  inputSection(struct Student *p);
void  inputScore(struct Student *p);

void  addStudent(struct Student list[], int *n);
void  displayAll(const struct Student list[], int n);
void  updateStudent(struct Student *p);
void  updateRecord(struct Student list[], int n);
void  deleteStudent(struct Student list[], int *n);
void  searchStudents(const struct Student list[], int n);
void  sortByName(struct Student list[], int n);
void  sortByScore(struct Student list[], int n);
const struct Student *findHighest(const struct Student list[], int n);
const struct Student *findLowest(const struct Student list[], int n);
void  showStatistics(const struct Student list[], int n);
int main(void)
{
    struct Student students[MAX_STUDENTS];
    int  n = 0;
    int  choice;
    char line[INPUT_LEN];
    char *end;

    n = loadSampleData(students);

    do {
        showMenu();
        readLine("Enter your choice: ", line, sizeof line);
        choice = (int)strtol(line, &end, 10);
        if (end == line || *end != '\0')
            choice = 0;

        switch (choice) {
            case 1: addStudent(students, &n);      break;
            case 2: displayAll(students, n);       break;
            case 3: updateRecord(students, n);     break;
            case 4: deleteStudent(students, &n);   break;
            case 5: searchStudents(students, n);   break;
            case 6: sortByName(students, n);       break;
            case 7: sortByScore(students, n);      break;
            case 8: showStatistics(students, n);   break;
            case 9: printf("\nThank you for using Exam Score Analyzer. Goodbye!\n"); break;
            default: printf("\n  Invalid choice. Please enter a number from 1 to 9.\n");
        }
    } while (choice != 9);

    return 0;
}

void readLine(const char *prompt, char *buf, int size)
{
    char *nl;
    int ch;

    printf("%s", prompt);
    if (fgets(buf, size, stdin) == NULL) {
        printf("\nInput closed. Exiting.\n");
        exit(0);
    }
    nl = strchr(buf, '\n');
    if (nl != NULL)
        *nl = '\0';
    else
        while ((ch = getchar()) != '\n' && ch != EOF)
            ;
}

int readInt(const char *prompt, int min, int max)
{
    char line[INPUT_LEN];
    char *end;
    long value;

    while (1) {
        readLine(prompt, line, sizeof line);
        value = strtol(line, &end, 10);
        if (end == line || *end != '\0') {
            printf("  Invalid input. Please enter a whole number.\n");
            continue;
        }
        if (value < min || value > max) {
            printf("  Number must be between %d and %d.\n", min, max);
            continue;
        }
        return (int)value;
    }
}

float readFloat(const char *prompt, float min, float max)
{
    char line[INPUT_LEN];
    char *end;
    double value;

    while (1) {
        readLine(prompt, line, sizeof line);
        value = strtod(line, &end);
        if (end == line || *end != '\0') {
            printf("  Invalid input. Please enter a number.\n");
            continue;
        }
        if (!(value >= min && value <= max)) {
            printf("  Value must be between %.2f and %.2f.\n", min, max);
            continue;
        }
        return (float)value;
    }
}

void trimSpaces(char *s)
{
    int start = 0;
    int len;

    while (s[start] != '\0' && isspace((unsigned char)s[start]))
        start++;
    if (start > 0)
        memmove(s, s + start, strlen(s + start) + 1);

    len = (int)strlen(s);
    while (len > 0 && isspace((unsigned char)s[len - 1])) {
        s[len - 1] = '\0';
        len--;
    }
}

void toProperCase(char *s)
{
    int i;
    int newWord = 1;

    for (i = 0; s[i] != '\0'; i++) {
        if (isalpha((unsigned char)s[i])) {
            s[i] = newWord ? (char)toupper((unsigned char)s[i])
                           : (char)tolower((unsigned char)s[i]);
            newWord = 0;
        } else {
            newWord = (isspace((unsigned char)s[i]) || s[i] == '-' || s[i] == '.');
        }
    }
}

void toUpperStr(char *s)
{
    int i;
    for (i = 0; s[i] != '\0'; i++)
        s[i] = (char)toupper((unsigned char)s[i]);
}

void toLowerStr(char *s)
{
    int i;
    for (i = 0; s[i] != '\0'; i++)
        s[i] = (char)tolower((unsigned char)s[i]);
}

int hasLetter(const char *s)
{
    int i;
    for (i = 0; s[i] != '\0'; i++)
        if (isalpha((unsigned char)s[i]))
            return 1;
    return 0;
}

int containsIgnoreCase(const char *text, const char *key)
{
    char t[NAME_LEN];
    char k[NAME_LEN];

    strcpy(t, text);
    strcpy(k, key);
    toLowerStr(t);
    toLowerStr(k);
    return strstr(t, k) != NULL;
}

void printLine(void)
{
    int i;
    for (i = 0; i < LINE_WIDTH; i++)
        putchar('-');
    putchar('\n');
}

void printHeader(void)
{
    printf("\n");
    printLine();
    printf("%-4s %-*s %-*s %7s  %s\n", "No.", NAME_LEN, "Student Name",
           SECTION_LEN, "Section", "Score", "Remark");
    printLine();
}

void printStudent(int no, const struct Student *p)
{
    printf("%-4d %-*s %-*s %7.2f  %s\n", no, NAME_LEN, p->name, SECTION_LEN,
           p->section, p->score,
           p->score >= PASSING_SCORE ? "PASSED" : "FAILED");
}

void showMenu(void)
{
    printf("\n========== EXAM SCORE ANALYZER ==========\n");
    printf(" 1. Add a student record\n");
    printf(" 2. Display all records\n");
    printf(" 3. Update a record\n");
    printf(" 4. Delete a record\n");
    printf(" 5. Search (by name or section)\n");
    printf(" 6. Sort by name (A-Z)\n");
    printf(" 7. Sort by score (highest first)\n");
    printf(" 8. Statistics (highest, lowest, mean, passing)\n");
    printf(" 9. Exit\n");
    printf("=========================================\n");
}

int loadSampleData(struct Student list[])
{
    const struct Student samples[SAMPLE_COUNT] = {
        { "Juan Dela Cruz", "BSIT-1A", 88.5f },
        { "Maria Santos",   "BSIT-1A", 92.0f },
        { "Jose Rizal",     "BSIT-1B", 65.0f },
        { "Ana Reyes",      "BSIT-1B", 70.0f },
        { "Pedro Penduko",  "BSCS-1A", 54.5f },
        { "Liza Soberano",  "BSCS-1A", 79.0f },
        { "Carlo Mendoza",  "BSIT-1A", 95.5f },
        { "Bea Alonzo",     "BSCS-1A", 68.0f }
    };
    int i;

    for (i = 0; i < SAMPLE_COUNT; i++)
        list[i] = samples[i];
    return SAMPLE_COUNT;
}

void swapStudents(struct Student *a, struct Student *b)
{
    struct Student temp = *a;
    *a = *b;
    *b = temp;
}

void inputName(struct Student *p)
{
    char buf[NAME_LEN];

    while (1) {
        readLine("  Student name : ", buf, NAME_LEN);
        trimSpaces(buf);
        if (strlen(buf) == 0 || !hasLetter(buf)) {
            printf("  Name cannot be empty and must contain letters.\n");
            continue;
        }
        toProperCase(buf);
        strcpy(p->name, buf);
        return;
    }
}

void inputSection(struct Student *p)
{
    char buf[SECTION_LEN];

    while (1) {
        readLine("  Section      : ", buf, SECTION_LEN);
        trimSpaces(buf);
        if (strlen(buf) == 0) {
            printf("  Section cannot be empty.\n");
            continue;
        }
        toUpperStr(buf);
        strcpy(p->section, buf);
        return;
    }
}

void inputScore(struct Student *p)
{
    p->score = readFloat("  Score (0-100): ", MIN_SCORE, MAX_SCORE);
}

void addStudent(struct Student list[], int *n)
{
    struct Student temp;
    char prompt[INPUT_LEN];
    int  pos, i;

    if (*n >= MAX_STUDENTS) {
        printf("\n  The list is full (%d records). Cannot add more.\n", MAX_STUDENTS);
        return;
    }

    printf("\n--- Add Student ---\n");
    inputName(&temp);
    inputSection(&temp);
    inputScore(&temp);

    snprintf(prompt, sizeof prompt, "  Insert at position (1-%d, or 0 for the end): ", *n + 1);
    pos = readInt(prompt, 0, *n + 1);
    if (pos == 0)
        pos = *n + 1;

    for (i = *n; i > pos - 1; i--)
        list[i] = list[i - 1];

    list[pos - 1] = temp;
    (*n)++;

    printf("\n  Record added at position %d.\n", pos);
}

void displayAll(const struct Student list[], int n)
{
    int i;

    if (n == 0) {
        printf("\n  No records to display.\n");
        return;
    }
    printHeader();
    for (i = 0; i < n; i++)
        printStudent(i + 1, &list[i]);
    printLine();
    printf("Total records: %d\n", n);
}

void updateStudent(struct Student *p)
{
    int field;

    printf("\n  Updating: %s (%s, %.2f)\n", p->name, p->section, p->score);
    printf("  1. Name\n  2. Section\n  3. Score\n");
    field = readInt("  Field to update (1-3): ", 1, 3);

    if (field == 1)
        inputName(p);
    else if (field == 2)
        inputSection(p);
    else
        inputScore(p);
}

void updateRecord(struct Student list[], int n)
{
    char prompt[INPUT_LEN];
    int  pos;

    if (n == 0) {
        printf("\n  The list is empty. Nothing to update.\n");
        return;
    }

    displayAll(list, n);
    snprintf(prompt, sizeof prompt, "\nRecord number to update (1-%d): ", n);
    pos = readInt(prompt, 1, n);

    updateStudent(&list[pos - 1]);
    printf("\n  Record %d updated.\n", pos);
}

void deleteStudent(struct Student list[], int *n)
{
    char prompt[INPUT_LEN];
    char answer[INPUT_LEN];
    int  pos, i;

    if (*n == 0) {
        printf("\n  The list is empty. Nothing to delete.\n");
        return;
    }

    displayAll(list, *n);
    snprintf(prompt, sizeof prompt, "\nRecord number to delete (1-%d): ", *n);
    pos = readInt(prompt, 1, *n);

    snprintf(prompt, sizeof prompt, "  Delete \"%s\"? (y/n): ", list[pos - 1].name);
    readLine(prompt, answer, sizeof answer);
    if (tolower((unsigned char)answer[0]) != 'y') {
        printf("\n  Deletion cancelled.\n");
        return;
    }

    for (i = pos - 1; i < *n - 1; i++)
        list[i] = list[i + 1];
    (*n)--;

    printf("\n  Record deleted.\n");
}

void searchStudents(const struct Student list[], int n)
{
    char key[NAME_LEN];
    int  field, i, found = 0;

    if (n == 0) {
        printf("\n  The list is empty. Nothing to search.\n");
        return;
    }

    printf("\n  1. Search by name\n  2. Search by section\n");
    field = readInt("  Choose (1-2): ", 1, 2);
    readLine("  Search text: ", key, NAME_LEN);
    trimSpaces(key);
    if (strlen(key) == 0) {
        printf("\n  Search text cannot be empty.\n");
        return;
    }

    for (i = 0; i < n; i++) {
        const struct Student *p = &list[i];
        const char *target = (field == 1) ? p->name : p->section;
        if (containsIgnoreCase(target, key)) {
            if (!found)
                printHeader();
            printStudent(i + 1, p);
            found++;
        }
    }

    if (found) {
        printLine();
        printf("%d match(es) found.\n", found);
    } else {
        printf("\n  No records match \"%s\".\n", key);
    }
}

void sortByName(struct Student list[], int n)
{
    int i, j, smallest;

    if (n == 0) {
        printf("\n  The list is empty. Nothing to sort.\n");
        return;
    }
    for (i = 0; i < n - 1; i++) {
        smallest = i;
        for (j = i + 1; j < n; j++)
            if (strcmp(list[j].name, list[smallest].name) < 0)
                smallest = j;
        if (smallest != i)
            swapStudents(&list[i], &list[smallest]);
    }
    printf("\n  Records sorted by name (A-Z).\n");
    displayAll(list, n);
}

void sortByScore(struct Student list[], int n)
{
    int i, j, largest;

    if (n == 0) {
        printf("\n  The list is empty. Nothing to sort.\n");
        return;
    }
    for (i = 0; i < n - 1; i++) {
        largest = i;
        for (j = i + 1; j < n; j++)
            if (list[j].score > list[largest].score)
                largest = j;
        if (largest != i)
            swapStudents(&list[i], &list[largest]);
    }
    printf("\n  Records sorted by score (highest first).\n");
    displayAll(list, n);
}

const struct Student *findHighest(const struct Student list[], int n)
{
    const struct Student *best = &list[0];
    int i;

    for (i = 1; i < n; i++)
        if (list[i].score > best->score)
            best = &list[i];
    return best;
}

const struct Student *findLowest(const struct Student list[], int n)
{
    const struct Student *worst = &list[0];
    int i;

    for (i = 1; i < n; i++)
        if (list[i].score < worst->score)
            worst = &list[i];
    return worst;
}

void showStatistics(const struct Student list[], int n)
{
    const struct Student *high;
    const struct Student *low;
    float sum = 0.0f;
    int   i, passing = 0;

    if (n == 0) {
        printf("\n  The list is empty. No statistics available.\n");
        return;
    }

    for (i = 0; i < n; i++) {
        sum += list[i].score;
        if (list[i].score >= PASSING_SCORE)
            passing++;
    }
    high = findHighest(list, n);
    low  = findLowest(list, n);

    printf("\n========== EXAM STATISTICS ==========\n");
    printf("Total students : %d\n", n);
    printf("Highest score  : %.2f  (%s, %s)\n", high->score, high->name, high->section);
    printf("Lowest score   : %.2f  (%s, %s)\n", low->score, low->name, low->section);
    printf("Mean score     : %.2f\n", sum / n);
    printf("Passing (>= %.0f%%) : %d\n", PASSING_SCORE, passing);
    printf("Failing        : %d\n", n - passing);
    printf("Passing rate   : %.2f%%\n", 100.0f * passing / n);
    printf("=====================================\n");
}
