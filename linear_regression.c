#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define RESET "\033[0m"
#define RED "\033[0;31m"
#define GREEN "\033[0;32m"
#define YELLOW "\033[0;33m"
#define BLUE "\033[0;34m"

float student_overall[200] = {0};
float student_final[200] = {0};
float c = 0, m = 0;

void input(float *, float *, float *, float *);
float sum(float[], int);
int read_file();
float standard_deviation(float[], int);
float mean(float, int);
void linear_regression_coefficient(int);
float linear_equation(float);
void root_mean_squared_error(int, int);
void display_menu();

int main()
{
    int choice;
    float mid1, mid2, quiz, assignment;
    printf(GREEN "\n\n\n                    -----------Welcome to pf grade predictor-------------\n\n\n" RESET);
    input(&mid1, &mid2, &assignment, &quiz);

    float total_weightage_50 = mid1 + mid2 + assignment + quiz;
    int length = read_file();
    int training = length * 0.8;
    linear_regression_coefficient(training);
    float final_weightage = linear_equation(total_weightage_50);
    float overall_weightage = total_weightage_50 + final_weightage;

    struct boundaries
    {
        int min;
        int max;
        float gpa;
        char grade[10];
    };

    struct boundaries grade[12] = {
        {90, 100, 4.0, "A+"},
        {86, 89, 4, "A"},
        {82, 85, 3.67, "A-"},
        {78, 81, 3.33, "B+"},
        {74, 77, 3.0, "B"},
        {70, 73, 2.77, "B-"},
        {66, 69, 2.33, "C+"},
        {62, 65, 2.0, "C"},
        {58, 61, 1.77, "C-"},
        {54, 57, 1.33, "D+"},
        {50, 53, 1.0, "D"},
        {0, 49, 0.0, "F"},
    };

    do {
        
        display_menu();

        
        printf(BLUE "Enter your choice: " RESET);
        scanf("%d", &choice);

        switch (choice)
        {
        case 1:
            printf("Linear regression coefficients (m and c):\n");
            printf("m = %.2f, c = %.2f\n", m, c);
            break;
        case 2:
            printf(YELLOW "Your final predicted weightage is\033[0m \033[0;32m%.2f\n" RESET, final_weightage);
            break;
        case 3:
            int i ;
            
            for(i = 0; i < 12; i++)
            {
                if ((int)overall_weightage >= grade[i].min && (int)overall_weightage <= grade[i].max)
                {
                    printf(YELLOW "Your predicted GPA is \033[0;32m%.2f\n" RESET, grade[i].gpa);
                    printf(YELLOW "Your predicted GRADE is \033[0;32m%s\n\n\n" RESET, grade[i].grade);
                    break;
                }
            }
            break;
        case 4:
            root_mean_squared_error(training, length);
            break;
        case 5:
            printf("Exiting program...\n");
            break;
        default:
            printf(RED "Invalid choice. Please try again.\n" RESET);
        }
    } while (choice != 5);

    return 0;
}

void display_menu()
{
    printf(GREEN"\n                          ------------ Menu --------------\n"RESET);
    printf("1. Show linear regression coefficients (m and c)\n");
    printf("2. Show predicted final weightage\n");
    printf("3. Show predicted GPA and Grade\n");
    printf("4. Show Root Mean Squared Error (RMSE)\n");
    printf("5. Exit\n");
}

void input(float *mid1, float *mid2, float *quiz, float *assignment)
{
    printf(BLUE "Enter weightage for Mid1\033[0m\033[0;31m(out of 15)\033[0m : ");
    scanf("%f", mid1);
    while (*mid1 < 0 || *mid1 > 15)
    {
        printf(BLUE "please input correct weightage for Mid1\033[0m\033[0;31m(out of 15)\033[0m : ");
        scanf("%f", mid1);
    }

    printf(BLUE "Enter weightage for Mid2\033[0m\033[0;31m(out of 15)\033[0m : ");
    scanf("%f", mid2);
    while (*mid2 < 0 || *mid2 > 15)
    {
        printf(BLUE "please input correct weightage for Mid2\033[0m\033[0;31m(out of 15)\033[0m : ");
        scanf("%f", mid2);
    }

    printf(BLUE "Enter weightage for quizes\033[0m\033[0;31m(out of 10)\033[0m : ");
    scanf("%f", quiz);
    while (*quiz < 0 || *quiz > 10)
    {
        printf(BLUE "please input correct weightage for quizes\033[0m\033[0;31m(out of 10)\033[0m : ");
        scanf("%f", quiz);
    }

    printf(BLUE "Enter weightage for assignments\033[0m \033[0;31m(out of 10)\033[0m : ");
    scanf("%f", assignment);
    while (*assignment < 0 || *assignment > 10)
    {
        printf(BLUE "please input correct weightage for assignments\033[0m\033[0;31m(out of 10)\033[0m : ");
        scanf("%f", assignment);
    }
}



int read_file()
{
    float a, b;
    FILE *fp = fopen("student_scores.txt", "r");
    if (fp == NULL)
    {
        printf("error opening file, exiting\n");
        exit(EXIT_FAILURE);
    }
    int count = 0;
    while (fscanf(fp, "%f %f", &a, &b) == 2)
    {
        student_overall[count] = a;
        student_final[count] = b;
        count++;
    }
    fclose(fp);
    return count;
}

float sum(float array[], int size)
{
    float total = 0;
    int i;
    for (i = 0; i < size; i++)
    {
        total += array[i];
    }
    return total;
}

float mean(float total, int size)
{
    return (total / size);
}

float standard_deviation(float array[], int size)
{
    float variance = 0, sigmasqr_x = 0;
    int i = 0;
    for (i = 0; i < size; i++)
    {
        sigmasqr_x += (array[i] * array[i]);
    }
    variance = (sigmasqr_x / size) - ((sum(array, size) / size) * (sum(array, size) / size));
    float standard_deviation = sqrt(variance);
    return standard_deviation;
}

void linear_regression_coefficient(int size)
{
    // m = r(sd of dependent/sd of independent)
    // c = mean of dependent - m*mean of independent ;
    float r = 0;
    int i;
    // dependent y = final weightage

    float total_sqry = 0;
    float mean_y = mean(sum(student_final, size), size);
    for (i = 0; i < size; i++)
    {

        total_sqry += ((student_final[i] - mean_y) * (student_final[i] - mean_y));
    }

    // independent x= overall weightage

    float total_sqrx = 0;
    float mean_x = mean(sum(student_overall, size), size);
    for (i = 0; i < size; i++)
    {

        total_sqrx += ((student_overall[i] - mean_x) * (student_overall[i] - mean_x));
    }

    float sum_of_productdeviation = 0;
    for (i = 0; i < size; i++)
    {
        sum_of_productdeviation += (student_overall[i] - mean_x) * (student_final[i] - mean_y);
    }

    r = sum_of_productdeviation / sqrt(total_sqrx * total_sqry);

    m = r * (standard_deviation(student_final, size) / standard_deviation(student_overall, size));

    c = mean_y - (mean_x * m);
}

float linear_equation(float total_weightage)
{
    float y = m * total_weightage + c;
    return y;
}

void root_mean_squared_error(int start, int end)
{
    float temp = 0;
    int count = 0;
    for (int i = start; i < end; i++)
    {
        float predicted = linear_equation(student_overall[i]);
        temp += (student_final[i] - predicted) * (student_final[i] - predicted);
        count++;
    }
    float e = temp / count;
    float underroot_mse = sqrt(e);
    printf("\033[0;33mRoot Mean Squared Error is:\033[0m \033[0;32m%.2f\n\n\n\n\033[0m",underroot_mse);
}
