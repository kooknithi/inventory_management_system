#include <stdio.h>
#include <string.h>

#define MAX_ITEMS 100
#define ADMIN_USER "admin"
#define ADMIN_PASS "admin123"

typedef struct
{
    int itemId;
    char itemName[40];
    char itemCategory[35];
    char supplierName[50];
    int stockQuantity;
    float unitPrice;
} InventoryItem;

InventoryItem inventoryList[MAX_ITEMS];
int totalItems = 0;

void clearInputBuffer()
{
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF);
}

int getValidatedInt(const char *prompt, int minValue)
{
    int value, result;

    while (1)
    {
        printf("%s", prompt);
        result = scanf("%d", &value);
        clearInputBuffer();

        if (result == 1 && value >= minValue)
            return value;

        printf("Invalid input. Enter a number >= %d.\n", minValue);
    }
}

int authenticateUser()
{
    char username[20], password[20];

    printf("Username: ");
    fgets(username, sizeof(username), stdin);
    username[strcspn(username, "\n")] = '\0';

    printf("Password: ");
    fgets(password, sizeof(password), stdin);
    password[strcspn(password, "\n")] = '\0';

    if (strcmp(username, ADMIN_USER) == 0 &&
        strcmp(password, ADMIN_PASS) == 0)
    {
        printf("\nLogin successful. Welcome, %s!\n\n", username);
        return 1;
    }

    printf("Incorrect username or password.\n");
    return 0;
}

int findItemIndexById(int itemId)
{
    int i;
    for (i = 0; i < totalItems; i++)
    {
        if (inventoryList[i].itemId == itemId)
            return i;
    }
    return -1;
}

void displayAllItems()
{
    int i;

    if (totalItems == 0)
    {
        printf("No items available in inventory.\n");
        return;
    }

    printf("\n%-6s %-15s %-12s %-15s %-8s %-8s\n",
           "ID", "NAME", "CATEGORY", "SUPPLIER", "QTY", "PRICE");

    for (i = 0; i < totalItems; i++)
    {
        printf("%-6d %-15s %-12s %-15s %-8d %-8.2f\n",
               inventoryList[i].itemId,
               inventoryList[i].itemName,
               inventoryList[i].itemCategory,
               inventoryList[i].supplierName,
               inventoryList[i].stockQuantity,
               inventoryList[i].unitPrice);
    }
}

void addNewItem()
{
    InventoryItem newItem;

    if (totalItems >= MAX_ITEMS)
    {
        printf("Inventory is full. Cannot add more items.\n");
        return;
    }

    newItem.itemId = getValidatedInt("Enter Item ID: ", 1);

    if (findItemIndexById(newItem.itemId) != -1)
    {
        printf("Error: An item with this ID already exists.\n");
        return;
    }

    printf("Enter Item Name: ");
    fgets(newItem.itemName, sizeof(newItem.itemName), stdin);
    newItem.itemName[strcspn(newItem.itemName, "\n")] = '\0';

    printf("Enter Category: ");
    fgets(newItem.itemCategory, sizeof(newItem.itemCategory), stdin);
    newItem.itemCategory[strcspn(newItem.itemCategory, "\n")] = '\0';

    printf("Enter Supplier Name: ");
    fgets(newItem.supplierName, sizeof(newItem.supplierName), stdin);
    newItem.supplierName[strcspn(newItem.supplierName, "\n")] = '\0';

    newItem.stockQuantity = getValidatedInt("Enter Quantity: ", 1);

    while (1)
    {
        printf("Enter Price: ");
        if (scanf("%f", &newItem.unitPrice) == 1 && newItem.unitPrice > 0)
            break;

        printf("Invalid price.\n");
        clearInputBuffer();
    }
    clearInputBuffer();

    inventoryList[totalItems++] = newItem;

    printf("\nItem added successfully.\n");
}

void searchItemById()
{
    int itemId = getValidatedInt("Enter Item ID to search: ", 1);
    int index = findItemIndexById(itemId);

    if (index == -1)
    {
        printf("Item not found.\n");
        return;
    }

    printf("\n---------- ITEM DETAILS ----------\n");
    printf("ID       : %d\n", inventoryList[index].itemId);
    printf("Name     : %s\n", inventoryList[index].itemName);
    printf("Category : %s\n", inventoryList[index].itemCategory);
    printf("Supplier : %s\n", inventoryList[index].supplierName);
    printf("Quantity : %d\n", inventoryList[index].stockQuantity);
    printf("Price    : %.2f\n", inventoryList[index].unitPrice);
}

void issueItemStock()
{
    int itemId = getValidatedInt("Enter Item ID to issue: ", 1);
    int index = findItemIndexById(itemId);

    if (index == -1)
    {
        printf("Item not found.\n");
        return;
    }

    if (inventoryList[index].stockQuantity <= 0)
    {
        printf("Cannot issue. Item is out of stock.\n");
        return;
    }

    inventoryList[index].stockQuantity--;

    printf("Item issued. Remaining quantity: %d\n",
           inventoryList[index].stockQuantity);
}

void displayMenu()
{
    printf("\n===== INVENTORY MANAGEMENT SYSTEM =====\n");
    printf("1. Add Item\n");
    printf("2. View All Items\n");
    printf("3. Search Item\n");
    printf("4. Issue Item\n");
    printf("5. Exit\n");
}

int main()
{
    int userChoice;

    if (!authenticateUser())
        return 0;

    while (1)
    {
        displayMenu();

        userChoice = getValidatedInt("Enter your choice: ", 1);

        switch (userChoice)
        {
        case 1:
            addNewItem();
            break;

        case 2:
            displayAllItems();
            break;

        case 3:
            searchItemById();
            break;

        case 4:
            issueItemStock();
            break;

        case 5:
            printf("Goodbye!\n");
            return 0;

        default:
            printf("Invalid choice. Please select 1-5.\n");
        }
    }

    return 0;
}