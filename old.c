#include <stdio.h>

struct Item {
    char name[10];
    int price;
};

/* adds the cost of one order to the total */
void addToBill(int *total, int price, int qty) {
    *total = *total + price * qty;
}

int main() {
    struct Item menu[3] = {{"Idli", 30}, {"Dosa", 50}, {"Tea", 15}};
    int i, choice, qty, total = 0, discount = 0;

    /* Step 1: show the menu */
    for (i = 0; i < 3; i++)
        printf("%d. %s - Rs %d\n", i + 1, menu[i].name, menu[i].price);

    /* Step 2: take orders until 0 is entered */
    while (1) {
        printf("Enter item number (0 to stop): ");
        if (scanf("%d", &choice) != 1 || choice == 0)
            break;
        if (choice < 1 || choice > 3) {
            printf("Invalid item\n");
            continue;
        }
        printf("Enter quantity: ");
        if (scanf("%d", &qty) != 1)
            break;
        addToBill(&total, menu[choice - 1].price, qty);
    }

    /* Step 3: 10% discount on Rs 200 or more */
    if (total >= 200)
        discount = total * 10 / 100;

    /* Step 4: print the bill */
    printf("Total = Rs %d\n", total);
    printf("Discount = Rs %d\n", discount);
    printf("To pay = Rs %d\n", total - discount);
    return 0;
}