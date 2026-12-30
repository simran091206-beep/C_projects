#include <stdio.h>
#include <stdlib.h>
int **createMatrix(int rows, int cols);
void freeMatrix(int **mat, int rows);
void printMatrix(int **mat, int rows, int cols);
void inputMatrix(int **mat, int rows, int cols);
int **addMatrices(int **A, int **B, int rows, int cols);
int **subtractMatrices(int **A, int **B, int rows, int cols);
int **transposeMatrix(int **mat, int rows, int cols);
int **multiplyMatrices(int **A, int r1, int c1, int **B, int r2, int c2);
int determinant(int **mat, int n);
void getCofactor(int **mat, int **sub, int p, int q, int n);
void saveMatrixToFile(int **mat, int rows, int cols, const char *filename);
int **loadMatrixFromFile(const char *filename, int *rows, int *cols);

int main(){
    int i=1,r1,c1,r2,c2,**A = NULL,**B = NULL,**result = NULL;
    char filename[100];
    while(i){
        int choice;
        printf("Enter 1 for matrix addition\n2 for matrix subtraction\n3 for matrix multiplication\n4 for matrix transpose\n5 for determinant\n6 to save matrix to file\n7 to load matrix from file\n8 to exit.\nYour choice = ");
        scanf("%d",&choice);
        switch(choice){
            case 1:
                printf("Enter number of rows and cols for A & B: ");
                scanf("%d %d", &r1, &c1);
                A = createMatrix(r1, c1);
                B = createMatrix(r1, c1);
                printf("Enter Matrix A:\n");
                inputMatrix(A, r1, c1);
                printf("Enter Matrix B:\n");
                inputMatrix(B, r1, c1);
                result = addMatrices(A, B, r1, c1);
                if (result != NULL) {
                    printf("Result:\n");
                    printMatrix(result, r1, c1);
                    freeMatrix(result, r1);
                }
                freeMatrix(A, r1);
                freeMatrix(B, r1);
                break;
            case 2:
                printf("Enter number of rows and cols for A & B: ");
                scanf("%d %d", &r1, &c1);
                A = createMatrix(r1, c1);
                B = createMatrix(r1, c1);
                printf("Enter Matrix A:\n");
                inputMatrix(A, r1, c1);
                printf("Enter Matrix B:\n");
                inputMatrix(B, r1, c1);
                result = subtractMatrices(A, B, r1, c1);
                if (result != NULL) {
                    printf("Result:\n");
                    printMatrix(result, r1, c1);
                    freeMatrix(result, r1);
                }
                freeMatrix(A, r1);
                freeMatrix(B, r1);
                break;
            case 3:
                printf("Enter number of rows and cols for A: ");
                scanf("%d %d", &r1, &c1);
                printf("Enter number of rows and cols for B: ");
                scanf("%d %d", &r2, &c2);
                if (c1 != r2) {
                    printf("Multiplication is not possible.\n");
                    break;
                }
                A = createMatrix(r1, c1);
                B = createMatrix(r2, c2);
                printf("Enter Matrix A:\n");
                inputMatrix(A, r1, c1);
                printf("Enter Matrix B:\n");
                inputMatrix(B, r2, c2);
                result = multiplyMatrices(A, r1, c1, B, r2, c2);
                if (result != NULL) {
                    printf("Result:\n");
                    printMatrix(result, r1, c2);
                    freeMatrix(result, r1);
                }
                freeMatrix(A, r1);
                freeMatrix(B, r2);
                break;
            case 4 :
                printf("Enter number of rows and cols: ");
                scanf("%d %d", &r1, &c1);
                A = createMatrix(r1, c1);
                printf("Enter Matrix:\n");
                inputMatrix(A, r1, c1);
                result = transposeMatrix(A, r1, c1);
                if (result != NULL) {
                    printf("Transpose:\n");
                    printMatrix(result, c1, r1);
                    freeMatrix(result, c1);
                }
                freeMatrix(A, r1);
                break;
            case 5 :
                printf("Enter size n for square matrix (n x n): ");
                scanf("%d", &r1);
                A = createMatrix(r1, r1);
                printf("Enter Matrix:\n");
                inputMatrix(A, r1, r1);
                printf("Determinant = %d\n", determinant(A, r1));
                freeMatrix(A, r1);
                break;
            case 6 :
                printf("Enter number of rows and cols: ");
                scanf("%d %d", &r1, &c1);
                A = createMatrix(r1, c1);
                printf("Enter Matrix:\n");
                inputMatrix(A, r1, c1);
                printf("Enter filename (e.g., matrix.txt): ");
                scanf("%s", filename);
                saveMatrixToFile(A, r1, c1, filename);
                freeMatrix(A, r1);
                break;
            case 7 :
                printf("Enter filename to load: ");
                scanf("%s", filename);
                A = loadMatrixFromFile(filename, &r1, &c1);
                printMatrix(A, r1, c1);
                freeMatrix(A, r1);
                break;
            case 8:
                printf("Thank you for your time. Have a nice day!\n");
                i=0;
                break;

            default:
                printf("Invalid choice! Try again.\n");
        }
    }
    return 0;
}

int **createMatrix(int rows, int cols){
    int** mat=(int**)malloc(rows * sizeof(int *));
    if (mat==NULL){
        printf("Memory error for rows!\n");
        return NULL;
    }
    for (int i=0;i<rows;i++){
        mat[i]=(int*)calloc(cols, sizeof(int));
        if(mat[i]==NULL){
            printf("Memory allocation failed for row %d",i);
            for(int j=0;j<i;j++){
                free(mat[j]);
            }
            free(mat);
            return NULL;
        }
    }
    return mat;
}

void freeMatrix(int **mat, int rows){
    if(mat==NULL){
        return;
    }
    for(int i=0;i<rows;i++){
        free(mat[i]);
    }
    free(mat);
}

void printMatrix(int **mat, int rows, int cols){
    if (mat == NULL) {
        printf("Matrix is empty.\n");
        return;
    }
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            printf("%d\t", *(*(mat + i) + j));
        }
        printf("\n");
    }
}

void inputMatrix(int **mat, int rows, int cols){
    if(mat==NULL){
        return;
    }
    for(int i=0;i<rows;i++){
        for(int j=0;j<cols;j++){
            printf("Enter matrix[%d][%d] element : ",i,j);
            scanf("%d",*(mat+i)+j);
        }
    }
}

int **addMatrices(int **A, int **B, int rows, int cols){
    if (A==NULL){
        printf("Matrix A is empty.\n");
        return NULL;
    }
    else if(B==NULL){
        printf("Matrix B is empty.\n");
        return NULL;
    }
    int **result = createMatrix(rows, cols);
    if (result == NULL) {
        printf("Memory error to create resultant matrix for addition.\n");
        return NULL;
    }
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            *(*(result + i) + j) = *(*(A + i) + j) + *(*(B + i) + j);
        }
    }
    return result;
}

int **subtractMatrices(int **A, int **B, int rows, int cols){
    if (A==NULL){
        printf("Matrix A is empty.\n");
        return NULL;
    }
    else if(B==NULL){
        printf("Matrix B is empty.\n");
        return NULL;
    }
    int **result = createMatrix(rows, cols);
    if (result == NULL) {
        printf("Memory error to create resultant matrix for subtraction.\n");
        return NULL;
    }
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            *(*(result + i) + j) = *(*(A + i) + j) - *(*(B + i) + j);
        }
    }
    return result;
}

int **transposeMatrix(int **mat, int rows, int cols){
    if (mat==NULL){
        printf("Matrix is empty.\n");
        return NULL;
    }
    int **result = createMatrix(cols, rows);
    if (result == NULL) return NULL;
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            *(*(result + j) + i) = *(*(mat + i) + j);
        }
    }
    return result;
}

int **multiplyMatrices(int **A, int r1, int c1, int **B, int r2, int c2){
    int **result = createMatrix(r1, c2);
    if (result == NULL) return NULL;
    for(int i=0;i<r1;i++){
        for(int j=0;j<c2;j++){
            for(int k=0;k<c1;k++){
                *(*(result + i) + j) += (*(*(A + i) + k)) * (*(*(B + k) + j));
            }
        }
    }
    return result;
}

int determinant(int **mat, int n){
    if(mat==NULL){
        return 0;
    }
    if (n==1) {
        return *(*(mat + 0) + 0);
    }
    else if (n==2) {
        return (mat[0][0] * mat[1][1]) - (mat[0][1] * mat[1][0]);
    }
    else {
        if (mat == NULL) return 0;
        int det = 0,sign = 1;
        for (int f = 0; f < n; f++) {
            int **sub = createMatrix(n - 1, n - 1);
            if (sub == NULL){
                printf("Memory error.\n");
                return 0;
            }
            getCofactor(mat, sub, 0, f, n);
            det += sign * (*(*(mat + 0) + f)) * determinant(sub, n - 1);
            sign = -sign;
            freeMatrix(sub, n - 1);
        }
        return det;
    }
}

void getCofactor(int **mat, int **sub, int p, int q, int n) {
    int i = 0, j = 0;
    for (int row = 0; row < n; row++) {
        for (int col = 0; col < n; col++) {
            if (row != p && col != q) {
                *(*(sub + i) + j++) = *(*(mat + row) + col);
                if (j == n - 1) {
                    j = 0;
                    i++;
                }
            }
        }
    }
}

void saveMatrixToFile(int **mat, int rows, int cols, const char *filename){
    FILE *ptr = fopen(filename, "w");
    if (ptr==NULL){
        printf("Error opening file.\n");
        return;
    }
    fprintf(ptr,"%d %d\n", rows, cols);
    for(int i=0;i<rows;i++){
        for(int j=0;j<cols;j++){
            fprintf(ptr,"%d   ", *(*(mat + i) + j));
        }
        fprintf(ptr, "\n");
    }
    printf("Matrix saved to %s\n", filename);
    fclose(ptr);
}

int **loadMatrixFromFile(const char *filename, int *rows, int *cols){
    FILE *ptr = fopen(filename, "r");
    if (ptr==NULL){
        printf("Error opening file.\n");
        return NULL;
    }
    fscanf(ptr,"%d %d", rows, cols);
    int **mat = createMatrix(*rows, *cols);
    if (mat == NULL) { 
        fclose(ptr); 
        return NULL; 
    }
    for(int i=0;i<*rows;i++){
        for(int j=0;j<*cols;j++){
            fscanf(ptr,"%d", (*(mat + i) + j));
        }
    }
    fclose(ptr);
    return mat;
}
