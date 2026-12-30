#include <stdio.h>
#include <string.h>

#define MENU_SIZE 8
#define MAX_CART 20

struct MenuItem {
    int id;
    char name[25];
    float price;
};

struct OrderItem {
    char name[25];
    float price;
    int qty;
    float amount;
};

/* Displays the canteen menu */
void displayMenu(struct MenuItem menu[], int size) {
    printf("\n========== COLLEGE CANTEEN MENU ==========\n");
    printf("%-5s %-22s %s\n", "ID", "Item Name", "Price (Rs)");
    printf("------------------------------------------\n");
    for (int i = 0; i < size; i++) {
        printf("%-5d %-22s %.2f\n", menu[i].id, menu[i].name, menu[i].price);
    }
    printf("==========================================\n");
}

/* Adds an item to the cart or updates quantity if already ordered */
void addToCart(struct OrderItem cart[], int *cartCount, struct MenuItem item, int qty) {
    for (int i = 0; i < *cartCount; i++) {
        if (strcmp(cart[i].name, item.name) == 0) {
            cart[i].qty += qty;
            cart[i].amount = cart[i].qty * cart[i].price;
            return;
        }
    }
    strcpy(cart[*cartCount].name, item.name);
    cart[*cartCount].price = item.price;
    cart[*cartCount].qty = qty;
    cart[*cartCount].amount = item.price * qty;
    (*cartCount)++;
}

/* Calculates subtotal, 10% discount (>= Rs 200), 5% GST, and grand total */
void calculateBill(struct OrderItem cart[], int cartCount, float *subtotal,
                   float *discount, float *gst, float *grandTotal) {
    *subtotal = 0.0;
    for (int i = 0; i < cartCount; i++) {
        *subtotal += cart[i].amount;
    }

    *discount = (*subtotal >= 200.0) ? (*subtotal * 0.10) : 0.0;
    float afterDiscount = *subtotal - *discount;
    *gst = afterDiscount * 0.05;
    *grandTotal = afterDiscount + *gst;
}

/* Prints the final itemized receipt */
void printBill(char customer[], int token, struct OrderItem cart[], int cartCount,
               float subtotal, float discount, float gst, float grandTotal) {
    printf("\n================ CANTEEN RECEIPT ================\n");
    printf("Customer: %-20s Token No: #%d\n", customer, token);
    printf("-------------------------------------------------\n");
    printf("%-20s %-6s %-10s %s\n", "Item", "Qty", "Rate", "Amount");
    printf("-------------------------------------------------\n");

    for (int i = 0; i < cartCount; i++) {
        printf("%-20s %-6d %-10.2f %.2f\n",
               cart[i].name, cart[i].qty, cart[i].price, cart[i].amount);
    }

    printf("-------------------------------------------------\n");
    printf("Subtotal                 : Rs %.2f\n", subtotal);
    printf("Discount (10%% on >=200)  : -Rs %.2f\n", discount);
    printf("GST (5%%)                 : +Rs %.2f\n", gst);
    printf("=================================================\n");
    printf("GRAND TOTAL              : Rs %.2f\n", grandTotal);
    printf("=================================================\n");
}

int main() {
    struct MenuItem menu[MENU_SIZE] = {
        {1, "Idli Vada", 35.0},
        {2, "Masala Dosa", 55.0},
        {3, "Poori Saagu", 45.0},
        {4, "Veg Fried Rice", 70.0},
        {5, "Paneer Roll", 65.0},
        {6, "Samosa (2 pcs)", 30.0},
        {7, "Filter Coffee", 20.0},
        {8, "Masala Tea", 15.0}
    };

    struct OrderItem cart[MAX_CART];
    int cartCount = 0, choice, qty, token = 101;
    char customer[30];
    float subtotal, discount, gst, grandTotal;

    printf("Enter Student/Customer Name: ");
    scanf(" %29[^\n]", customer);

    displayMenu(menu, MENU_SIZE);

    while (1) {
        printf("\nEnter Item ID (1-%d) or 0 to finish: ", MENU_SIZE);
        if (scanf("%d", &choice) != 1 || choice == 0)
            break;

        if (choice < 1 || choice > MENU_SIZE) {
            printf("Invalid Item ID. Please choose between 1 and %d.\n", MENU_SIZE);
            continue;
        }

        printf("Enter quantity for %s: ", menu[choice - 1].name);
        if (scanf("%d", &qty) != 1 || qty <= 0) {
            printf("Invalid quantity. Must be at least 1.\n");
            while (getchar() != '\n');
            continue;
        }

        if (cartCount >= MAX_CART) {
            printf("Order limit reached!\n");
            break;
        }

        addToCart(cart, &cartCount, menu[choice - 1], qty);
        printf("Added %d x %s.\n", qty, menu[choice - 1].name);
    }

    if (cartCount == 0) {
        printf("\nNo items ordered. Exiting.\n");
        return 0;
    }

    calculateBill(cart, cartCount, &subtotal, &discount, &gst, &grandTotal);
    printBill(customer, token, cart, cartCount, subtotal, discount, gst, grandTotal);

    return 0;
}