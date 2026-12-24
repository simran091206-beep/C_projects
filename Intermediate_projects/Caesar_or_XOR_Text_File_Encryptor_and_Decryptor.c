#include <stdio.h>
#include <ctype.h>

void copyFile(const char *inputFile, const char *outputFile);
void caesarCipher(const char *inputFile, const char *outputFile, int key, int decrypt);
void xorCipher(const char *inputFile, const char *outputFile, char key);
void analyzeFile(const char *filename);

int main(){
    int choice=0;
    do{
        printf("Enter 1 for Caesar Encryption\n2 for Caesar Decryption\n3 for XOR Encrypt / Decrypt\n4 for Analyze File (Stats & Frequency)\n5 for Copy file(backup)\n6 for exit\n Your choice = ");
        scanf("%d",&choice);
        char inputFile[100], outputFile[100],xorkey;
        int key,decrypt;
        switch(choice){
            case 1:
                printf("Enter input file name :- ");
                scanf(" %99[^\n]", inputFile);
                printf("Enter output file name :- ");
                scanf(" %99[^\n]", outputFile);
                printf("Enter key :- ");
                scanf("%d",&key);
                decrypt=0;
                caesarCipher(inputFile, outputFile, key, decrypt);
                break;
            case 2 :
                printf("Enter input file name :- ");
                scanf(" %99[^\n]", inputFile);
                printf("Enter output file name :- ");
                scanf(" %99[^\n]", outputFile);
                printf("Enter key :- ");
                scanf("%d",&key);
                decrypt=1;
                caesarCipher(inputFile, outputFile, key, decrypt);
                break;
            case 3:
                printf("Enter input file name :- ");
                scanf(" %99[^\n]", inputFile);
                printf("Enter output file name :- ");
                scanf(" %99[^\n]", outputFile);
                printf("Enter key :- ");
                scanf(" %c",&xorkey);
                xorCipher(inputFile, outputFile, xorkey);
                break;
            case 4 :
                printf("Enter file name :- ");
                scanf(" %99[^\n]", inputFile);
                analyzeFile(inputFile);
                break;
            case 5:
                printf("Enter input file name :- ");
                scanf(" %99[^\n]", inputFile);
                printf("Enter output file name :- ");
                scanf(" %99[^\n]", outputFile);
                copyFile(inputFile, outputFile);
                break;
            case 6 :
                printf("Thank you for your time. Have a wonderful day.\n");
                break;
            default :
                printf("Invalid choice.\n");
                break;
            }
        }while(choice!=6);
    return 0;
}

void copyFile(const char *inputFile, const char *outputFile){
    FILE *ptr1 = fopen(inputFile, "r");
    if (ptr1 == NULL) {
        printf("Error opening input file.\n");
        return;
    }

    FILE *ptr2 = fopen(outputFile, "w");
    if (ptr2 == NULL) {
        printf("Error opening output file.\n");
        fclose(ptr1);
        return;
    }
    int ch;
    while (( ch = fgetc(ptr1)) != EOF){
        fputc(ch, ptr2);
    }
    fclose(ptr1);
    fclose(ptr2);
}

void caesarCipher(const char *inputFile, const char *outputFile, int key, int decrypt) {
    if (decrypt != 0 && decrypt != 1) {
        printf("Invalid choice.\n");
        return;
    }

    FILE *ptr1 = fopen(inputFile, "r");
    if (ptr1 == NULL) {
        printf("Error opening input file.\n");
        return;
    }

    FILE *ptr2 = fopen(outputFile, "w");
    if (ptr2 == NULL) {
        printf("Error opening output file.\n");
        fclose(ptr1);
        return;
    }
    key = ((key % 26) + 26) % 26;
    int shift = (decrypt == 1) ? (26 - key) : key;
    int ch;
    while ((ch = fgetc(ptr1)) != EOF) {
        if (ch >= 'A' && ch <= 'Z') {
            fputc(((ch - 'A' + shift) % 26) + 'A', ptr2);
        } 
        else if (ch >= 'a' && ch <= 'z') {
            fputc(((ch - 'a' + shift) % 26) + 'a', ptr2);
        } 
        else {
            fputc(ch, ptr2);
        }
    }
    fclose(ptr1);
    fclose(ptr2);
}

void xorCipher(const char *inputFile, const char *outputFile, char key){
    FILE *ptr1 = fopen(inputFile, "rb");
    if (ptr1 == NULL) {
        printf("Error opening input file.\n");
        return;
    }

    FILE *ptr2 = fopen(outputFile, "wb");
    if (ptr2 == NULL) {
        printf("Error opening output file.\n");
        fclose(ptr1);
        return;
    }
    int ch;
    while((ch=fgetc(ptr1))!=EOF){
        fputc(ch^key,ptr2);
    }
    fclose(ptr1);
    fclose(ptr2);
}

void analyzeFile(const char *filename){
    FILE *ptr = fopen(filename,"r");
    if (ptr==NULL){
        printf("Error opening file.\n");
        return;
    }
    int chars,lines,inWord,words,freq[256]={0},ch;
    chars=lines=inWord=words=0;
    while((ch=fgetc(ptr))!=EOF){
        chars++;
        if (ch=='\n'){
            lines++;
        }
        if (isspace(ch)){
            inWord=0;
        }
        else if(inWord==0){
            inWord=1;
            words++;
        }
        freq[(unsigned char)ch]++;
    }
    for(int i=0;i<256;i++){
        if(freq[i]>0){
            if(isprint(i)){
                printf("Frequency of %c is %d\n", i, freq[i]);
            }
        }
    }
    printf("Total characters = %d\nTotal lines = %d\n Total words = %d\n", chars, lines, words);
    fclose(ptr);
}