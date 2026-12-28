#include <stdio.h>
#include<stdlib.h>
#include<string.h>

typedef struct Record{
    int id;
    char name[30];
    char phone[15];
    char email[50];
    float score;
}rec;
rec* addRecord(rec *db, int *count, int *capacity);
void viewRecords(const rec *db, int count);
void updateRecord(rec *db, int count);
rec* deleteRecord(rec *db, int *count, int *capacity);
void sortRecords(rec *db, int count);
void saveToFile(const rec *db, int count);
rec* loadFromFile(rec *db, int *count, int *capacity);

int main(){
    int count = 0;
    int capacity = 2;
    rec *db = (rec *)malloc(capacity * sizeof(rec));
    if (db==NULL){
        printf("Out of memory.\n");
        return 1;
    }
    int choice=0;
    db = loadFromFile(db, &count, &capacity);
    do{
        printf("Enter 1 to add a record\n2 to view all records\n3 to update an existing record\n4 to delete a record\n5 to sort the records\n6 to exit\nYour choice = ");
        scanf("%d",&choice);
        switch (choice){
            case 1 :
                db = addRecord(db,&count,&capacity);
                break;
            case 2 :
                viewRecords(db,count);
                break;
            case 3 :
                updateRecord(db,count);
                break;
            case 4 :
                db  = deleteRecord(db,&count,&capacity);
                break;
            case 5 :
                sortRecords(db,count);
                break;
            case 6 :
                saveToFile(db, count);
                free(db);
                break;
            default :
                printf("Invalid choice.\n");
                break;
        }
    }while(choice!=6);
    return 0;
}

rec* addRecord(rec *db, int *count, int *capacity){
    if (*count == *capacity) {
        int newCap = (*capacity) * 2;
        rec *temp = realloc(db, newCap * sizeof(rec));
        if (temp == NULL) {
            printf("Memory resize failed!\n");
            return db;
        }
        db = temp;
        *capacity = newCap;
    }
    rec *r = &db[*count];
    printf("Enter roll number :- ");
    scanf("%d",&r->id);
    printf("Enter name :- ");
    scanf(" %29[^\n]",r->name);
    printf("Enter phone no. :- ");
    scanf(" %14s",r->phone);
    printf("Enter e-mail :- ");
    scanf(" %49s",r->email);
    printf("Enter marks :- ");
    scanf("%f",&r->score);
    (*count)++;
    printf("Record added.\n");
    return db;
}

void viewRecords(const rec *db, int count){
    if (count==0){
        printf("No records found.\n");
        return;
    }
    printf("%-5s %-20s %-15s %-25s %s\n","ID", "Name", "Phone", "Email", "Score");
    for(int i=0;i<count;i++){
        const rec *r=&db[i];
        printf("%-5d %-20s %-15s %-25s %.2f\n",r->id, r->name, r->phone, r->email, r->score);
    }
}

void updateRecord(rec *db, int count){
    if (count==0){
        printf("No records to update.\n");
        return;
    }
    int targetId;
    printf("Enter id :- ");
    scanf("%d",&targetId);
    for (int i = 0; i < count; i++){
        if (db[i].id == targetId){
            rec *r = &db[i];
            printf("Old details are id :- %d\nName :- %s\nPhone :- %s\ne-mail :- %s\nmarks :- %.2f\n",r->id, r->name, r->phone, r->email, r->score);
            printf("Enter new details.\nEnter name :- ");
            scanf(" %29[^\n]",r->name);
            printf("Enter phone no. :- ");
            scanf(" %14s",r->phone);
            printf("Enter e-mail :- ");
            scanf(" %49s",r->email);
            printf("Enter marks :- ");
            scanf("%f",&r->score);
            printf("Record updated successfully.\n");
            return;
            }
    }
    printf("Record with ID %d not found.\n",targetId);
    return;
}

rec* deleteRecord(rec *db, int *count, int *capacity){
    if(*count == 0){
        printf("No records to delete.\n");
        return db;
    }
    int targetId,foundIndex = -1;
    printf("Enter id :- ");
    scanf("%d",&targetId);
    for(int i=0;i<*count;i++){
        if(db[i].id==targetId){
            foundIndex = i;
            break;
        }
    }
    if(foundIndex == -1){
        printf("Record not found.\n");
        return db;
    }
    else{
        for (int i = foundIndex; i < *count - 1; i++) {
            db[i] = db[i + 1];
        }
        (*count)--;
    }
    if(*capacity > 2 && *count <= *capacity / 4){
        int newCap = *capacity / 2;
        if (newCap < 2) {
            newCap = 2;
        }
        rec *temp = realloc(db, newCap * sizeof(rec));
        if (temp != NULL) {
            db = temp;
            *capacity = newCap;
        }
    }
    printf("Record deleted!\n");
    return db;
}

void sortRecords(rec *db, int count) {
    if (count < 2) {
        printf("Not enough records to sort.\n");
        return;
    }
    int choice;
    printf("Sort by: 1. ID (Asc)  2. Name (A-Z)  3. Score (Desc): ");
    scanf("%d", &choice);
    switch(choice){
        case 1:
            for (int i = 0; i < count - 1; i++) {
                for (int j = i + 1; j < count; j++) {
                    if (db[i].id > db[j].id){
                        rec temp = db[i];
                        db[i] = db[j];
                        db[j] = temp;
                    }
                }
            }
            break;
        case 2 :
            for (int i = 0; i < count - 1; i++) {
                for (int j = i + 1; j < count; j++) {
                    if (strcmp(db[i].name, db[j].name) > 0) {
                        rec temp = db[i];
                        db[i] = db[j];
                        db[j] = temp;
                    }
                }
            }
            break;
        case 3 :
            for (int i = 0; i < count - 1; i++) {
                for (int j = i + 1; j < count; j++) {
                    if (db[i].score < db[j].score){
                        rec temp = db[i];
                        db[i] = db[j];
                        db[j] = temp;
                    }
                }
            }
            break;
        default:
            printf("Invalid choice.\n");
            return;
    }
    printf("Records sorted successfully.\n");
}

void saveToFile(const rec *db, int count){
    FILE *ptr = fopen("database.bin", "wb");
    if (ptr==NULL){
        printf("Error opening file for saving.\n");
        return;
    }
    fwrite(&count, sizeof(int), 1, ptr);
    if (count > 0) {
        fwrite(db, sizeof(rec), count, ptr);
    }
    printf("Database saved successfully!\n");
    fclose(ptr);
}

rec* loadFromFile(rec *db, int *count, int *capacity){
    FILE *ptr = fopen("database.bin", "rb");
    if(ptr==NULL){
        return db;
    }
    int savedCount;
    if (fread(&savedCount, sizeof(int), 1, ptr) != 1) { 
        fclose(ptr); 
        return db; 
    }
    if (savedCount > *capacity) {
        rec *temp = realloc(db, savedCount * sizeof(rec));
            if (temp == NULL) {
                printf("Memory allocation failed while loading file.\n");
                fclose(ptr);
                return db;
            }
    db = temp;
    *capacity = savedCount;
    }
    fread(db, sizeof(rec), savedCount, ptr);
    *count = savedCount;
    fclose(ptr);
    return db;
}