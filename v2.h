#ifndef V2_H
#define V2_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* ─────────────────────────────────────────────
   Type definitions using union + typedef + bit fields
───────────────────────────────────────────── */

// Bit fields: pack birthday into minimal bits
typedef struct {
    unsigned int day   : 5;  // 1–31  (5 bits)
    unsigned int month : 4;  // 1–12  (4 bits)
    unsigned int year  : 12; // 0–4095 (12 bits)
} Birthday;

// Union: grades accessible individually (bit fields) OR as one packed int
typedef union {
    struct {
        unsigned int pc         : 7;  // 0–100 (7 bits each)
        unsigned int philosophy : 7;
        unsigned int english    : 7;
    };
    unsigned int packed;  // access all three grades as a single integer
} Grades;

typedef struct {
    char     name[50];
    char     surname[50];
    Birthday birthday;
    char     gender;
    char     address[50];
    char     specialty[10];
    Grades   grades;
} Student;

/* ─────────────────────────────────────────────
   I/O — arrow notation (ptr->prop)
───────────────────────────────────────────── */

void read_students(int n, Student *students) {
    for (int i = 0; i < n; ++i) {
        Student *s = students + i;  // pointer — use -> throughout

        printf("Student %d name: ", i + 1);
        scanf("%s", s->name);
        printf("Student %d surname: ", i + 1);
        scanf("%s", s->surname);
        printf("Student %d birthday (d-m-y): ", i + 1);

        // bit fields: read into temps first (scanf needs plain int *)
        int d, m, y;
        scanf("%d %d %d", &d, &m, &y);
        s->birthday.day   = d;
        s->birthday.month = m;
        s->birthday.year  = y;

        printf("Student %d gender: ", i + 1);
        while (getchar() != '\n');
        scanf("%c", &s->gender);
        printf("Student %d home address: ", i + 1);
        while (getchar() != '\n');
        fgets(s->address, 50, stdin);
        s->address[strcspn(s->address, "\n")] = 0;
        printf("Student %d specialty: ", i + 1);
        scanf("%9s", s->specialty);
        printf("Student %d grades {\n", i + 1);

        // bit fields: same temp trick for grades
        int pc, phil, eng;
        printf("\tPC programming: ");  scanf("%d", &pc);
        printf("\tPhilosophy: ");      scanf("%d", &phil);
        printf("\tEnglish: ");         scanf("%d", &eng);
        printf("}\n");
        s->grades.pc         = pc;
        s->grades.philosophy = phil;
        s->grades.english    = eng;
    }
}

void display_students(int n, Student *students) {
    if (n == 0) { printf("No students loaded yet.\n"); return; }
    for (int i = 0; i < n; ++i) {
        Student *s = students + i;  // pointer — use -> throughout
        printf("Student %d {\n", i + 1);
        printf("\tname: %s\n",           s->name);
        printf("\tsurname: %s\n",        s->surname);
        printf("\tbirthday: %d-%d-%d\n", s->birthday.day, s->birthday.month, s->birthday.year);
        printf("\tgender: %c\n",         s->gender);
        printf("\thome address: %s\n",   s->address);
        printf("\tspecialty: %s\n",      s->specialty);
        printf("\tGrades : {\n");
        printf("\t\tPC programming: %d\n", s->grades.pc);
        printf("\t\tPhilosophy: %d\n",     s->grades.philosophy);
        printf("\t\tEnglish: %d\n",        s->grades.english);
        printf("\t}\n}\n");
    }
}

/* ─────────────────────────────────────────────
   Sorting — arrow notation
───────────────────────────────────────────── */

void swap(int i, int j, Student *students) {
    Student temp  = students[i];
    students[i]   = students[j];
    students[j]   = temp;
}

int partition(int l, int r, Student *students) {
    int pi    = l + rand() % (r - l + 1);
    int pivot = (students + pi)->grades.pc;  // -> notation
    swap(pi, r, students);
    int i = l - 1;
    for (int j = l; j <= r - 1; j++) {
        if ((students + j)->grades.pc < pivot) {
            i++;
            swap(i, j, students);
        }
    }
    swap(i + 1, r, students);
    return i + 1;
}

void quicksort(Student *students, int l, int r) {
    if (l < r) {
        int pi = partition(l, r, students);
        quicksort(students, l, pi - 1);
        quicksort(students, pi + 1, r);
    }
}

int new_gap(int gap) {
    int g = (gap * 10) / 13;
    return g < 1 ? 1 : g;
}

void combsort(int n, Student *students) {
    int gap = n, swapped = 1;
    while (gap != 1 || swapped) {
        gap = new_gap(gap);
        swapped = 0;
        for (int i = 0; i < n - gap; ++i) {
            Student *a = students + i;        // -> notation
            Student *b = students + i + gap;
            if (a->grades.pc > b->grades.pc) {
                swap(i, i + gap, students);
                swapped = 1;
            }
        }
    }
}

void sort_students(char type, int n, Student *students) {
    if (n == 0) { printf("No students loaded yet.\n"); return; }
    if      (type == 'a') quicksort(students, 0, n - 1);
    else if (type == 'd') combsort(n, students);
    else                  printf("Type not recognized.\n");
}

/* ─────────────────────────────────────────────
   Edit — arrow notation
───────────────────────────────────────────── */

void edit_student(int n, Student *students) {
    if (n == 0) { printf("No students loaded yet.\n"); return; }

    int id;
    printf("Enter student number (1-%d): ", n);
    scanf("%d", &id);
    if (id < 1 || id > n) { printf("Invalid student number.\n"); return; }

    Student *s = students + (id - 1);  // pointer — use -> throughout

    printf("What do you want to edit?\n"
           "  1. Name\n  2. Surname\n  3. Birthday\n  4. Gender\n"
           "  5. Home address\n  6. Specialty\n"
           "  7. PC grade\n  8. Philosophy grade\n  9. English grade\n"
           "Enter choice: ");
    int choice;
    scanf("%d", &choice);

    switch (choice) {
        case 1: printf("New name: ");    scanf("%s",  s->name);    break;
        case 2: printf("New surname: "); scanf("%s",  s->surname); break;
        case 3: {
            int d, m, y;
            printf("New birthday (d-m-y): ");
            scanf("%d %d %d", &d, &m, &y);
            s->birthday.day   = d;
            s->birthday.month = m;
            s->birthday.year  = y;
            break;
        }
        case 4:
            printf("New gender: ");
            while (getchar() != '\n');
            scanf("%c", &s->gender);
            break;
        case 5:
            printf("New home address: ");
            while (getchar() != '\n');
            fgets(s->address, 50, stdin);
            s->address[strcspn(s->address, "\n")] = 0;
            break;
        case 6: printf("New specialty: "); scanf("%9s", s->specialty); break;
        case 7: { int v; printf("New PC grade: ");    scanf("%d", &v); s->grades.pc         = v; break; }
        case 8: { int v; printf("New Philosophy: ");  scanf("%d", &v); s->grades.philosophy = v; break; }
        case 9: { int v; printf("New English: ");     scanf("%d", &v); s->grades.english    = v; break; }
        default: printf("Invalid choice.\n"); return;
    }
    printf("Student %d updated successfully.\n", id);
}

#endif // V2_H
