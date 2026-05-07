#include <stdio.h>
#include <string.h>

#define MAX_ORDERS 100

typedef struct {
    int id;
    char product[30];
    char category[30];
    float price;
    int quantity;
    char day[15];
} Order;

int main(void) {
    Order orders[MAX_ORDERS];
    int count = 0;

    FILE *f = fopen("../data/orders.csv", "r");
    if (f == NULL) {
        printf("Error: cannot open data/orders.csv\n");
        return 1;
    }

    // Skip header
    char line[200];
    if (fgets(line, sizeof(line), f) == NULL) {
        printf("Error: empty file\n");
        fclose(f);
        return 1;
    }

    // Read rows
    while (count < MAX_ORDERS &&
           fscanf(f, " %d,%29[^,],%29[^,],%f,%d,%14s",
                  &orders[count].id,
                  orders[count].product,
                  orders[count].category,
                  &orders[count].price,
                  &orders[count].quantity,
                  orders[count].day) == 6) {
        count++;
    }

    fclose(f);

    // Basic cleaning
    for (int i = 0; i < count; i++) {
        if (orders[i].price < 0) orders[i].price = 0;
        if (orders[i].quantity < 0) orders[i].quantity = 0;
    }

    // Total revenue
    float total = 0.0f;
    for (int i = 0; i < count; i++) {
        total += orders[i].price * orders[i].quantity;
    }

    // Best product (double loop - beginner friendly)
    char bestProduct[30] = "";
    float maxRevenue = -1.0f;

    for (int i = 0; i < count; i++) {
        float sum = 0.0f;
        for (int j = 0; j < count; j++) {
            if (strcmp(orders[i].product, orders[j].product) == 0) {
                sum += orders[j].price * orders[j].quantity;
            }
        }
        if (sum > maxRevenue) {
            maxRevenue = sum;
            strcpy(bestProduct, orders[i].product);
        }
    }

    // Bonus: Best day
    char bestDay[15] = "";
    float maxDayRevenue = -1.0f;

    for (int i = 0; i < count; i++) {
        float sum = 0.0f;
        for (int j = 0; j < count; j++) {
            if (strcmp(orders[i].day, orders[j].day) == 0) {
                sum += orders[j].price * orders[j].quantity;
            }
        }
        if (sum > maxDayRevenue) {
            maxDayRevenue = sum;
            strcpy(bestDay, orders[i].day);
        }
    }

    // Write report
    FILE *r = fopen("../report/report.txt", "w");
    if (r == NULL) {
        printf("Error: cannot open report/report.txt\n");
        return 1;
    }

    fprintf(r, "=== Canteen Sales Report ===\n");
    fprintf(r, "Orders loaded: %d\n\n", count);

    fprintf(r, "Total revenue: %.2f\n", total);
    fprintf(r, "Best product: %s (%.2f revenue)\n", bestProduct, maxRevenue);
    fprintf(r, "Best day: %s (%.2f revenue)\n", bestDay, maxDayRevenue);

    fclose(r);

    printf("Done ✅ Report generated in report/report.txt\n");
    return 0;
}

