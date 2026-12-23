#include<stdio.h>
#include<string.h>
#include<stdlib.h>

typedef struct Expense{
    char date[12];
    char category[20];
    float amount;
    char note[50];
}exp;
#define MAX_EXPENSES 100
#define FILE_NAME "expenses.csv"
void addExpense(exp e1[], int *count);
void saveExpenses(exp e1[], int count);
void loadExpenses(exp e1[], int *count);
void viewExpenses(exp e1[], int count);
void categorySummary(exp e1[], int count);
void searchByDate(exp e1[], int count);

int main(){
    int count=0;
    exp e1[MAX_EXPENSES];
    loadExpenses(e1, &count);
    int choice;
    do{
        printf("Enter 1 to add an expense\n 2 to view all expenses\n 3 for category summary\n 4 to search by date\n 5 to exit\n Your choice = ");
        scanf("%d",&choice);
        getchar();
        switch(choice){
            case 1:
                addExpense(e1, &count);
                break;
            case 2:
                viewExpenses(e1, count);
                break;
            case 3:
                categorySummary(e1, count);
                break;
            case 4:
                searchByDate(e1, count);
                break;
            case 5:
                saveExpenses(e1, count);
                printf("Thank you for your time. Have a great day!\n");
                break;
            default:
                printf("Invalid choice.\n");
                break;
        }
    }while(choice!=5);
    return 0;
}

void addExpense(exp e1[], int *count){
    if (*count>=MAX_EXPENSES){
        printf("Storage is full.\n");
        return;
    }
    else{
        int i = *count;
        printf("Enter Date (DD-MM-YYYY) :- ");
        fgets(e1[i].date,sizeof(e1[i].date),stdin);
        e1[i].date[strcspn(e1[i].date,"\n")]='\0';

        printf("Enter category :- ");
        fgets(e1[i].category,sizeof(e1[i].category),stdin);
        e1[i].category[strcspn(e1[i].category,"\n")]='\0';

        printf("Enter amount :- ");
        scanf("%f",&e1[i].amount);
        getchar();

        printf("Enter note :- ");
        fgets(e1[i].note,sizeof(e1[i].note),stdin);
        e1[i].note[strcspn(e1[i].note,"\n")]='\0';

        (*count)++;
        printf("Data added successfully.\n");
    }
}

void saveExpenses(exp e1[], int count){
    FILE *ptr = fopen(FILE_NAME,"w");
    if (ptr==NULL){
        printf("Error opening file");
        return;
    }
    else if (count==0){
        printf("No data to save in file.\n");
        fclose(ptr);
        return;
    }
    else {
        for (int i =0;i<count;i++){
            fprintf(ptr,"%s,%s,%.2f,%s\n", e1[i].date,e1[i].category,e1[i].amount,e1[i].note);
        }
        fclose(ptr);
    }
}

void loadExpenses(exp e1[], int *count){
    FILE *ptr = fopen(FILE_NAME,"r");
    if (ptr==NULL){
        return;
    }
    else{
        while (*count<MAX_EXPENSES){
            int line = fscanf(ptr,"%11[^,],%19[^,],%f,%49[^\n]\n",e1[*count].date,e1[*count].category,&e1[*count].amount,e1[*count].note);
            if (line!=4){
                break;
            }
            (*count)++;
        }
        fclose(ptr);
    }
}

void viewExpenses(exp e1[], int count){
    if (count==0){
        printf("No data to view");
    }
    else{
        for(int i=0;i<count;i++){
            printf("%s %s %.2f %s\n",e1[i].date,e1[i].category,e1[i].amount,e1[i].note);
        }
    }
}

void categorySummary(exp e1[], int count){
    if (count==0){
        printf("No expenses found\n");
        return;
    }
    char target[20];
    printf("Enter category to view summary :- ");
    fgets(target,sizeof(target),stdin);
    target[strcspn(target,"\n")]='\0';
    float total=0;
    int found=0;
    for (int i=0;i<count;i++){
        if(strcmp(e1[i].category,target)==0){
            total+=e1[i].amount;
            found=1;
            printf("Record = %s %s %.2f %s\n",e1[i].date,e1[i].category,e1[i].amount,e1[i].note);
        }
    }
    if (found==1){
        printf("Total amount = %.2f\n",total);
    }
    else{
        printf("No data found!\n");
    }
}

void searchByDate(exp e1[], int count){
    if (count==0){
        printf("No expenses found\n");
        return;
    }
    char target[12];
    printf("Enter date you need the data of :- ");
    fgets(target,sizeof(target),stdin);
    target[strcspn(target,"\n")]='\0';
    int found=0;
    for (int i=0;i<count;i++){
        if(strcmp(e1[i].date,target)==0){
            found=1;
            printf("Record = %s %s %.2f %s\n",e1[i].date,e1[i].category,e1[i].amount,e1[i].note);
        }
    }
    if (found==0){
        printf("No expenses found on this date\n");
    }
}