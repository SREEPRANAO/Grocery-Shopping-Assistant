/*
 * Grocery Shopping Assistant
 * Team Errorcode - Dept. of CSE (AIML), KPR Institute of Engineering and Technology
 * Maintains a grocery list, accepts quantities and prices, calculates the bill.
 */
#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define MAX_ITEMS 50 /* maximum items in the list */
#define NAME_LEN 30  /* maximum characters in a name */
#define BUF_LEN 100  /* input buffer size */
/* Structure that represents one grocery item */
struct Item {
    char name[NAME_LEN];
    int qty;
    float price; /* price per unit in rupees */
};
struct Item list[MAX_ITEMS];
int count = 0;
/* ---------- Input helper functions ---------- */
/* Reads a line safely and removes the trailing newline */
void readLine(char *buf, int size) {
    if (fgets(buf, size, stdin) == NULL) {
        buf[0] = '\0';
        return;
    }
    if (strchr(buf, '\n') == NULL) { /* line longer than buffer: */
        int ch;                      /* discard the extra input */
        while ((ch = getchar()) != '\n' && ch != EOF)
            ;
    }
    buf[strcspn(buf, "\n")] = '\0';
}
/* Keeps asking until a whole number in [min, max] is entered */
int getInt(const char *prompt, int min, int max) {
    char buf[BUF_LEN], *end;
    long v;
    while (1) {
        printf("%s", prompt);
        readLine(buf, BUF_LEN);
        v = strtol(buf, &end, 10);
        if (end == buf || *end != '\0')
            printf(" Invalid input! Please enter a whole number.\n");
        else if (v < min || v > max)
            printf(" Value must be between %d and %d.\n", min, max);
        else
            return (int)v;
    }
}
/* Keeps asking until a positive price is entered */
float getPrice(const char *prompt) {
    char buf[BUF_LEN], *end;
    float v;
    while (1) {
        printf("%s", prompt);
        readLine(buf, BUF_LEN);
        v = strtof(buf, &end);
        if (end == buf || *end != '\0')
            printf(" Invalid input! Please enter a number.\n");
        else if (!(v > 0 && v <= 100000))
            printf(" Price must be greater than 0 and at most 100000.\n");
        else
            return v;
    }
}
/* Reads a non-empty item name */
void getName(char *name) {
    while (1) {
        printf("Enter item name : ");
        readLine(name, NAME_LEN);
        if (strlen(name) > 0)
            return;
        printf(" Name cannot be empty.\n");
    }
}
/* ---------- Core modules ---------- */
/* Case-insensitive string comparison (portable); returns 1 if equal */
int sameName(const char *a, const char *b) {
    while (*a && *b) {
        if (tolower((unsigned char)*a) != tolower((unsigned char)*b))
            return 0;
        a++;
        b++;
    }
    return *a == *b;
}
/* Finds an item by name (case-insensitive); returns index or -1 */
int findItem(const char *name) {
    int i;
    for (i = 0; i < count; i++)
        if (sameName(list[i].name, name))
            return i;
    return -1;
}
void addItem(void) {
    struct Item it;
    if (count == MAX_ITEMS) {
        printf("List is full! Maximum %d items allowed.\n", MAX_ITEMS);
        return;
    }
    getName(it.name);
    if (findItem(it.name) != -1) {
        printf("'%s' is already in the list. Use Update option.\n", it.name);
        return;
    }
    it.qty = getInt("Enter quantity : ", 1, 1000);
    it.price = getPrice("Enter price per unit : Rs. ");
    list[count++] = it;
    printf("Item added successfully.\n");
}
void viewList(void) {
    int i;
    if (count == 0) {
        printf("The grocery list is empty.\n");
        return;
    }
    printf("\n%-4s %-20s %5s %10s %12s\n", "No.", "Item", "Qty", "Price", "Amount");
    printf("-------------------------------------------------------\n");
    for (i = 0; i < count; i++)
        printf("%-4d %-20s %5d %10.2f %12.2f\n", i + 1, list[i].name, list[i].qty, list[i].price,
               list[i].qty * list[i].price);
    printf("-------------------------------------------------------\n");
}
void updateItem(void) {
    char name[NAME_LEN];
    int idx;
    if (count == 0) {
        printf("The grocery list is empty.\n");
        return;
    }
    getName(name);
    idx = findItem(name);
    if (idx == -1) {
        printf("Item '%s' not found.\n", name);
        return;
    }
    list[idx].qty = getInt("Enter new quantity : ", 1, 1000);
    list[idx].price = getPrice("Enter new price : Rs. ");
    printf("Item updated successfully.\n");
}
void removeItem(void) {
    char name[NAME_LEN];
    int idx, i;
    if (count == 0) {
        printf("The grocery list is empty.\n");
        return;
    }
    getName(name);
    idx = findItem(name);
    if (idx == -1) {
        printf("Item '%s' not found.\n", name);
        return;
    }
    for (i = idx; i < count - 1; i++) /* shift items left */
        list[i] = list[i + 1];
    count--;
    printf("Item removed successfully.\n");
}
/* Calculates the total bill */
float calculateTotal(void) {
    float total = 0;
    int i;
    for (i = 0; i < count; i++)
        total += list[i].qty * list[i].price;
    return total;
}
/* Prints the final bill and saves it to bill.txt */
void generateBill(void) {
    FILE *fp;
    int i;
    float total;
    if (count == 0)
	{
        printf("Nothing to bill. Add items first.\n");
        return;
    }
    viewList();
    total = calculateTotal();
    printf("%-4s %-20s %5s %10s %12.2f\n", "", "TOTAL BILL", "", "", total);
    fp = fopen("bill.txt", "w");
    if (fp == NULL) {
        printf("Could not save bill to file.\n");
        return;
    }
    fprintf(fp, "GROCERY BILL\n");
    for (i = 0; i < count; i++)
        fprintf(fp, "%-20s %3d x %8.2f = %10.2f\n", list[i].name, list[i].qty, list[i].price,
                list[i].qty * list[i].price);
    fprintf(fp, "TOTAL = Rs. %.2f\n", total);
    fclose(fp);
    printf("Bill saved to bill.txt\n");
}
int main(void) {
    int choice;
    printf("====== GROCERY SHOPPING ASSISTANT ======\n");
    do {
        printf("\n1. Add item\n2. View list\n3. Update item\n");
        printf("4. Remove item\n5. Calculate total bill\n6. Exit\n");
        choice = getInt("Enter your choice (1-6): ", 1, 6);
        switch (choice) {
        case 1:
            addItem();
            break;
        case 2:
            viewList();
            break;
        case 3:
            updateItem();
            break;
        case 4:
            removeItem();
            break;
        case 5:
            generateBill();
            break;
        case 6:
            printf("Thank you for using the assistant. Goodbye!\n");
            break;
        }
    } while (choice != 6);
    return 0;
}
