#include <stdio.h>
#include <stdlib.h>

#define MONTHS 12
#define WINDOW 6

// Function prototypes
void monthly_report(const char *months[], double sales[]);
void summary_report(const char *months[], double sales[]);
void moving_average_report(const char *months[], double sales[]);
void sorted_report(const char *months[], double sales[]);

int main() {
    FILE *file = fopen("sales.txt", "r");

    if (file == NULL) {
        printf("Error: Could not open sales.txt\n");
        return 1;
    }

    double sales[MONTHS];

    const char *months[MONTHS] = {
        "January","February","March","April","May","June",
        "July","August","September","October","November","December"
    };

    for (int i = 0; i < MONTHS; i++) {
        if (fscanf(file, "%lf", &sales[i]) != 1) {
            printf("Error reading sales data.\n");
            fclose(file);
            return 1;
        }
    }

    fclose(file);

    monthly_report(months, sales);
    summary_report(months, sales);
    moving_average_report(months, sales);
    sorted_report(months, sales);

    return 0;
}

// Monthly Sales Report
void monthly_report(const char *months[], double sales[]) {
    printf("Monthly Sales Report for 2024\n\n");
    printf("%-12s %s\n", "Month", "Sales");

    for (int i = 0; i < MONTHS; i++) {
        printf("%-12s $%.2f\n", months[i], sales[i]);
    }

    printf("\n");
}

// Sales Summary Report
void summary_report(const char *months[], double sales[]) {

    double min = sales[0];
    double max = sales[0];
    double sum = 0;

    int min_index = 0;
    int max_index = 0;

    for (int i = 0; i < MONTHS; i++) {

        if (sales[i] < min) {
            min = sales[i];
            min_index = i;
        }

        if (sales[i] > max) {
            max = sales[i];
            max_index = i;
        }

        sum += sales[i];
    }

    double average = sum / MONTHS;

    printf("Sales Summary Report:\n\n");

    printf("Minimum sales: $%.2f (%s)\n", min, months[min_index]);
    printf("Maximum sales: $%.2f (%s)\n", max, months[max_index]);
    printf("Average sales: $%.2f\n\n", average);
}

// Six-Month Moving Average Report
void moving_average_report(const char *months[], double sales[]) {

    printf("Six-Month Moving Average Report:\n\n");

    for (int i = 0; i <= MONTHS - WINDOW; i++) {

        double sum = 0;

        for (int j = i; j < i + WINDOW; j++) {
            sum += sales[j];
        }

        printf("%s-%s      %.2f\n", months[i], months[i + WINDOW - 1], sum / WINDOW);
    }

    printf("\n");
}

// Sales Report (Highest to Lowest)
void sorted_report(const char *months[], double sales[]) {

    double sorted_sales[MONTHS];
    int indices[MONTHS];

    for (int i = 0; i < MONTHS; i++) {
        sorted_sales[i] = sales[i];
        indices[i] = i;
    }

    // Bubble sort
    for (int i = 0; i < MONTHS - 1; i++) {

        for (int j = 0; j < MONTHS - i - 1; j++) {

            if (sorted_sales[j] < sorted_sales[j + 1]) {

                double temp_sales = sorted_sales[j];
                sorted_sales[j] = sorted_sales[j + 1];
                sorted_sales[j + 1] = temp_sales;

                int temp_index = indices[j];
                indices[j] = indices[j + 1];
                indices[j + 1] = temp_index;
            }
        }
    }

    printf("Sales Report (Highest to Lowest):\n\n");
    printf("%-12s %s\n", "Month", "Sales");

    for (int i = 0; i < MONTHS; i++) {
        printf("%-12s $%.2f\n", months[indices[i]], sorted_sales[i]);
    }
}