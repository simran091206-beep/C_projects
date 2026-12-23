#include<math.h>
#include <stdio.h>

void basic_arithmetic();
void modulus();
void scientific_functions();
void temp_conv();
void curr_conv();
void area_volume_calc();

int main(){
    int choice;
    do {
        printf("Enter 1 for basic arithmetic operations(+,-,*,/)\n 2 for modulus operation(%%)\n 3 for scientific functions(pow,sqrt)\n 4 for temp conversion (C <-> F)\n 5 for currency conversion (INR <-> USD)\n 6 for area/volume calculation (Circle/rectangle area,cube volume)\n 7 for exit\n Your choice = ");
        scanf("%d", &choice);
        switch (choice){
            case 1 :
                basic_arithmetic();
                break;
            case 2 :
                modulus();
                break;
            case 3 :
                scientific_functions();
                break;
            case 4 :
                temp_conv();
                break;
            case 5 :
                curr_conv();
                break;
            case 6 :
                area_volume_calc();
                break;
            case 7 :
                printf("Thank you for your time. Have a wonderful day!\n");
                break;
            default :
                printf("Invalid choice\n");
                break;
        }
    } while (choice!=7);
    return 0;
}

void basic_arithmetic(){
    float a,b;
    char c;
    printf("Enter number 1 :- ");
    scanf("%f", &a);
    printf("Enter number 2 :- ");
    scanf("%f", &b);
    printf("Enter operation you want to perform :- ");
    scanf(" %c", &c);
    switch (c){
        case '+' :
            printf("Result = %.2f\n", a+b);
            break;
        case '-' :
            printf("Result = %.2f\n", a-b);
            break;
        case '*' :
            printf("Result = %.2f\n",a*b);
            break;
        case '/':
            if (b==0){
                printf("cannot divide by 0\n");
                break;
            }
            else {
                printf("Result = %.2f\n",a/b);
                break;
            }
        default :
            printf("Invalid choice\n");
    }
}

void modulus(){
    int a,b;
    printf("Enter first number :- ");
    scanf("%d", &a);
    printf("Enter second number :- ");
    scanf("%d", &b);
    if (b==0){
        printf("Error\n");
    }
    else{
        printf("Result = %d\n",a%b);
    }
}

void scientific_functions(){
    int choice,a,b,c;
    printf("Enter 1 for power\n 2 for square root\n Your choice = ");
    scanf("%d",&choice);
    if (choice ==1){
        printf("Enter base number :- ");
        scanf("%d",&a);
        printf("Enter power :- ");
        scanf("%d",&b);
        printf("Result = %.2f\n",pow(a,b));
    }
    else if (choice == 2){
        printf("Enter number :- ");
        scanf("%d",&c);
        if (c<0){
            printf("Not possible to find square root of negative number.\n");
        }
        else{
            printf("Result = %.2f\n",sqrt(c));
        }
    }
    else {
        printf("Invalid choice\n");
    }
}

void temp_conv(){
    printf("Enter 1 to convert celsius to fahrenheit \n 2 to convert farheneit to celsius\n Your choice = ");
    int choice;
    float cel,far;
    scanf("%d",&choice);
    if (choice == 1){
        printf("Enter temperature in celsius :- ");
        scanf("%f",&cel);
        printf("Result = %.2f F\n", (cel *((float) 9 / 5) + 32));
    }
    else if (choice ==2 ){
        printf("Enter temperature in farheneit :- ");
        scanf("%f", &far);
        printf("Result = %.2f C\n", (far - 32) * 5.0 / 9.0);
    }
    else{
        printf("Invalid choice\n");
    }
}

void curr_conv(){
    int choice;
    float inr,usd;
    printf("Enter 1 for INR -> USD\n 2 for USD -> INR\n Your Choice = ");
    scanf("%d",&choice);
    if (choice ==1){
        printf("Enter money in INR :- ");
        scanf("%f",&inr);
        printf("Result = %.2f USD\n",inr/84.0);
    }
    else if (choice ==2){
        printf("Enter money in USD :- ");
        scanf("%f",&usd);
        printf("Result = %.2f INR\n",84.0*usd);
    }
    else {
        printf("Invalid choice\n");
    }
}

void area_volume_calc(){
    int choice;
    float r,length,width,side;
    printf("Enter 1 to calculate circle area\n 2 to calculate rectangle area\n 3 to calculate cube volume\n Your choice = ");
    scanf("%d",&choice);
    if (choice==1){
        printf("Enter radius :- ");
        scanf("%f",&r);
        printf("Result = %.2f\n",3.14*r*r);
    }
    else if (choice==2){
        printf("Enter length and width :- ");
        scanf("%f %f",&length ,&width);
        printf("Result = %.2f\n",length*width);
    }
    else if (choice == 3){
        printf("Enter side :- ");
        scanf("%f",&side);
        printf("Result = %.2f\n",pow(side,3));
    }
    else{
        printf("Invalid choice\n");
    }
}