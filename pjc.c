#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define structure to hold product details
struct Product {
    int id;
    char name[50];
    float price;
    int quantity;
};

// Function prototypes
void addProduct();
void displayProducts();
void searchProduct();
void updateProduct();
void deleteProduct();
void saveToFile();
void loadFromFile();

#define MAX_PRODUCTS 100
struct Product products[MAX_PRODUCTS];  // Array to store products
int productCount = 0;                   // Number of products

// Main menu
int main() {
    int choice;

    // Load inventory data from file
    loadFromFile();

    do {
        printf("\n--- Inventory Management System ---\n");
        printf("1. Add Product\n");
        printf("2. Display All Products\n");
        printf("3. Search Product\n");
        printf("4. Update Product\n");
        printf("5. Delete Product\n");
        printf("6. Save & Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                addProduct();
                break;
            case 2:
                displayProducts();
                break;
            case 3:
                searchProduct();
                break;
            case 4:
                updateProduct();
                break;
            case 5:
                deleteProduct();
                break;
            case 6:
                saveToFile();
                printf("Data saved successfully. Exiting...\n");
                break;
            default:
                printf("Invalid choice! Please try again.\n");
        }
    } while (choice != 6);

    return 0;
}

// Function to add a new product
void addProduct() {
    if (productCount >= MAX_PRODUCTS) {
        printf("Inventory is full! Cannot add more products.\n");
        return;
    }

    struct Product newProduct;

    printf("Enter Product ID: ");
    scanf("%d", &newProduct.id);
    printf("Enter Product Name: ");
    getchar();  
    fgets(newProduct.name, 50, stdin);
    printf("Enter Product Price: ");
    scanf("%f", &newProduct.price);
    printf("Enter Product Quantity: ");
    scanf("%d", &newProduct.quantity);

    products[productCount++] = newProduct;
    printf("Product added successfully!\n");
}

// Function to display all products
void displayProducts() {
    if (productCount == 0) {
        printf("No products in the inventory.\n");
        return;
    }

    printf("\n--- Inventory List ---\n");
    printf("%-10s %-20s %-10s %-10s\n", "ID", "Name", "Price", "Quantity");
    for (int i = 0; i < productCount; i++) {
        printf("%-10d %-20s %-10.2f %-10d\n", products[i].id, products[i].name, products[i].price, products[i].quantity);
    }
}

// Function to search for a product by ID
void searchProduct() {
    int id, found = 0;
    printf("Enter Product ID to search: ");
    scanf("%d", &id);

    for (int i = 0; i < productCount; i++) {
        if (products[i].id == id) {
            printf("\nProduct Found:\n");
            printf("ID: %d\n", products[i].id);
            printf("Name: %s\n", products[i].name);
            printf("Price: %.2f\n", products[i].price);
            printf("Quantity: %d\n", products[i].quantity);
            found = 1;
            break;
        }
    }

    if (!found) {
        printf("Product with ID %d not found.\n", id);
    }
}

// Function to update product details
void updateProduct() {
    int id, found = 0;
    printf("Enter Product ID to update: ");
    scanf("%d", &id);

    for (int i = 0; i < productCount; i++) {
        if (products[i].id == id) {
            printf("\nProduct Found. Enter new details:\n");
            printf("Enter New Name: ");
            getchar();  // to clear the newline character from buffer
            fgets(products[i].name, 50, stdin);
            products[i].name[strcspn(products[i].name, "\n")] = 0;  // Remove newline character
            printf("Enter New Price: ");
            scanf("%f", &products[i].price);
            printf("Enter New Quantity: ");
            scanf("%d", &products[i].quantity);
            found = 1;
            printf("Product updated successfully!\n");
            break;
        }
    }

    if (!found) {
        printf("Product with ID %d not found.\n", id);
    }
}

// Function to delete a product
void deleteProduct() {
    int id, found = 0;
    printf("Enter Product ID to delete: ");
    scanf("%d", &id);

    for (int i = 0; i < productCount; i++) {
        if (products[i].id == id) {
            for (int j = i; j < productCount - 1; j++) {
                products[j] = products[j + 1];  // Shift remaining products left
            }
            productCount--;
            found = 1;
            printf("Product deleted successfully!\n");
            break;
        }
    }

    if (!found) {
        printf("Product with ID %d not found.\n", id);
    }
}

// Function to save products to a file
void saveToFile() {
    FILE *file = fopen("inventory.dat", "wb");
    if (file == NULL) {
        printf("Error opening file for saving.\n");
        return;
    }

    fwrite(&productCount, sizeof(int), 1, file);  // Save product count
    fwrite(products, sizeof(struct Product), productCount, file);  // Save all products
    fclose(file);
}

// Function to load products from a file
void loadFromFile() {
    FILE *file = fopen("inventory.dat", "rb");
    if (file == NULL) {
        printf("No previous data found. Starting fresh.\n");
        return;
    }

    fread(&productCount, sizeof(int), 1, file);  // Load product count
    fread(products, sizeof(struct Product), productCount, file);  // Load all products
    fclose(file);
    printf("Data loaded successfully!\n");
}
