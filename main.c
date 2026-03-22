#include "config.h"

void print_menu() {
    printf("\n========== Student Manager (v%d) ==========\n", VERSION);
    printf("  1. Read students\n");
    printf("  2. Display students\n");
    printf("  3. Sort students\n");
    printf("  4. Edit student\n");
    printf("  0. Exit\n");
    printf("==========================================\n");
    printf("Choice: ");
}

int main() {
    Student *students = NULL;
    int count = 0, choice;

    while (1) {
        print_menu();
        scanf("%d", &choice);

        switch (choice) {
            case 1: {
                int n;
                printf("How many students to add? ");
                scanf("%d", &n);
                if (n <= 0) { printf("Invalid number.\n"); break; }
                students = realloc(students, (count + n) * sizeof(Student));
                if (!students) { printf("Memory allocation failed.\n"); return 1; }
                read_students(n, students + count);
                count += n;
                printf("%d student(s) added. Total: %d.\n", n, count);
                break;
            }
            case 2:
                display_students(count, students);
                break;
            case 3: {
                char type;
                printf("Sort order — (a) ascending / (d) descending: ");
                while (getchar() != '\n');
                scanf("%c", &type);
                sort_students(type, count, students);
                printf("Sorted.\n");
                break;
            }
            case 4:
                edit_student(count, students);
                break;
            case 0:
                printf("Goodbye!\n");
                free(students);
                return 0;
            default:
                printf("Invalid option, try again.\n");
        }
    }
}
