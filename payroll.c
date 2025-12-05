#include<stdio.h>

typedef struct {
    int bs;     
    int hra;    
    int ta;     
    int bonus;
    int deduct; 
} ss;
 
typedef struct {
    char name[30];
    int ID;
    char desig[20];
    ss salary;
} emp;

void addEmployee(emp e[], int *count, int n) {
    if (*count >= n) {
        printf("Cannot add more employees! Limit reached.\n");
        return;
    }
    printf("\n--- Add Employee ---\n");
    printf("Enter Name: ");
    scanf("%s", e[*count].name);
    printf("Enter ID: ");
    scanf("%d", &e[*count].ID);
    printf("Enter Designation: ");
    scanf("%s", e[*count].desig);
    printf("Enter Basic Salary: ");
    scanf("%d", &e[*count].salary.bs);
    printf("Enter HRA: ");
    scanf("%d", &e[*count].salary.hra);
    printf("Enter TA: ");
    scanf("%d", &e[*count].salary.ta);
    printf("Enter Bonus: ");
    scanf("%d", &e[*count].salary.bonus);
    printf("Enter Deduction: ");
    scanf("%d", &e[*count].salary.deduct);
    (*count)++;   
    printf("Employee added successfully!\n");
}

void displayPayroll(emp e[], int count) {
    if (count == 0) {
        printf("No employee data available!\n");
        return;
    }
    int searchID, found = 0;
    printf("\nEnter Employee ID to Display: ");
    scanf("%d", &searchID);
    for (int i = 0; i < count; i++) {
        if (e[i].ID == searchID) {
            found = 1;
            printf("\n--- Payroll Details ---\n");
            int gross = e[i].salary.bs + e[i].salary.hra + e[i].salary.ta + e[i].salary.bonus;
            int net = gross - e[i].salary.deduct;
            printf("Name: %s\n", e[i].name);
            printf("ID: %d\n", e[i].ID);
            printf("Designation: %s\n", e[i].desig);
            printf("Basic Salary: %d\n", e[i].salary.bs);
            printf("HRA: %d\n", e[i].salary.hra);
            printf("TA: %d\n", e[i].salary.ta);
            printf("Bonus: %d\n", e[i].salary.bonus);
            printf("Deduction: %d\n", e[i].salary.deduct);
            printf("Gross Salary: %d\n", gross);
            printf("Net Salary: %d\n", net);
            break;
        }
    }
    if (!found)
        printf("No employee found with that ID!\n");
}
void exportAll(emp e[], int count) {
    FILE *fp = fopen("payroll_all.txt", "w");
    if (!fp) {
        printf("Error opening file!\n");
        return;
    }

    fprintf(fp, "---- ALL EMPLOYEE PAYROLL DATA ----\n\n");
    for (int i = 0; i < count; i++) {
        int gross = e[i].salary.bs + e[i].salary.hra + e[i].salary.ta + e[i].salary.bonus;
        int net = gross - e[i].salary.deduct;
        fprintf(fp, "Name: %s\n", e[i].name);
        fprintf(fp, "ID: %d\n", e[i].ID);
        fprintf(fp, "Designation: %s\n", e[i].desig);
        fprintf(fp, "Basic Salary: %d\n", e[i].salary.bs);
        fprintf(fp, "HRA: %d\n", e[i].salary.hra);
        fprintf(fp, "TA: %d\n", e[i].salary.ta);
        fprintf(fp, "Bonus: %d\n", e[i].salary.bonus);
        fprintf(fp, "Deduction: %d\n", e[i].salary.deduct);
        fprintf(fp, "Gross Salary: %d\n", gross);
        fprintf(fp, "Net Salary: %d\n\n", net);
    }
    fclose(fp);
    printf("All employee data exported to payroll_all.txt successfully!\n");
}

void exportByID(emp e[], int count) {
    int searchID, found = 0;
    printf("Enter Employee ID to export: ");
    scanf("%d", &searchID);
    for (int i = 0; i < count; i++) {
        if (e[i].ID == searchID) {
            found = 1;
            FILE *fp;
            char filename[50];
            sprintf(filename, "payroll_%d.txt", searchID); //used to write formatted text into a character array
            fp = fopen(filename, "w");
            if (!fp) {
                printf("Error opening file!\n");
                return;
            }

            int gross = e[i].salary.bs + e[i].salary.hra + e[i].salary.ta + e[i].salary.bonus;
            int net = gross - e[i].salary.deduct;
            fprintf(fp, "---- PAYROLL DETAILS ----\n");
            fprintf(fp, "Name: %s\n", e[i].name);
            fprintf(fp, "ID: %d\n", e[i].ID);
            fprintf(fp, "Designation: %s\n", e[i].desig);
            fprintf(fp, "Basic Salary: %d\n", e[i].salary.bs);
            fprintf(fp, "HRA: %d\n", e[i].salary.hra);
            fprintf(fp, "TA: %d\n", e[i].salary.ta);
            fprintf(fp, "Bonus: %d\n", e[i].salary.bonus);
            fprintf(fp, "Deduction: %d\n", e[i].salary.deduct);
            fprintf(fp, "Gross Salary: %d\n", gross);
            fprintf(fp, "Net Salary: %d\n", net);
            fclose(fp);
            printf("Employee payroll exported to %s successfully!\n", filename);
            return;
        }
    }
    if (!found)
        printf("No employee found with that ID!\n");
}

void exportMenu(emp e[], int count) {
    if (count == 0) {
        printf("No employee data available to export!\n");
        return;
    }
    int ch;
    printf("\n--- Export Menu ---\n");
    printf("1. Export ALL Employee Payrolls\n");
    printf("2. Export Payroll by Employee ID\n");
    printf("Enter choice: ");
    scanf("%d", &ch);

    if (ch == 1)
        exportAll(e, count);
    else if (ch == 2)
        exportByID(e, count);
    else
        printf("Invalid choice!\n");
}

int main() {
    int n;
    int choice;
    printf("PSP Mini-Project By CRUSADERS");
    printf("\n");
    printf("Enter number of employees: ");
    scanf("%d", &n);
    emp e[n];    
    int count = 0;
    while (1) {
        printf("\n--------- PAYROLL SYSTEM ---------\n");
        printf("1. Add Employee\n");
        printf("2. Display Payroll\n");
        printf("3. Exit\n");
        printf("4. Export as File\n");
        printf("Enter Your Choice: ");
        scanf("%d", &choice);
        switch (choice) {
            case 1:
                addEmployee(e, &count, n);
                break;
            case 2:
                displayPayroll(e, count);
                break;
            case 3:
                printf("Exiting...\n");
                return 0;
            case 4:
                exportMenu(e, count);
                break;
            default:
                printf("Invalid Choice!\n");
        }
    }
}

