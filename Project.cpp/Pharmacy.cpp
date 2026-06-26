#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PRODUCTS 100

typedef struct
{
    int id;
    char name[50];
    float price;
    int quantity;
} Product;

Product products[MAX_PRODUCTS];
int numProducts;
int user_login(void);
void addProduct(void);
void displayProducts(void);
void searchProduct(void);
void saveProductsToFile(void);
void loadProductsFromFile(void);

int main() {
    int choice;
    
    if (!user_login()) {
        printf("Exiting...... \v");
        return 0;
    }
   
    loadProductsFromFile(); // Load products from file
    
    while (1) {
        printf("\n-- Pharmacy Management System --\n");
        printf("*\n");
        printf("1. Add Product\n");
        printf("2. Display Products\n");
        printf("3. Search Product\n");
        printf("4. Save Products to File\n");
        printf("5. About us \n");
        printf("6. Exit\n");
        printf("*\n");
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
                saveProductsToFile();
                break;
            case 5:
                printf("Project Created by Our Team \n");
                printf("\t 1. Zain Irshad \n");
                printf("\t 2. Abdul Hadi \n");
                printf("\n");
                printf("      \tThank you ?? \n");
                break;
            case 6:
                printf("Exiting... Thank you!\n");
                saveProductsToFile(); // Save products to file before exiting
                exit(0);
            default:
                printf("\n");
                printf("Invalid choice! Please try again.\n");
                printf("Choose the correct option \n");
        }
    }

    return 0;
}

int user_login() {
    char username[30];
    char password[30];
    
    printf("Enter your username: ");
    scanf("%s", username);
    
    printf("Enter your password: ");
    scanf("%s", password);
    
    if (strcmp(username, "admin") == 0 && strcmp(password, "1234") == 0) {
        printf("You are successfully logged in!!!\n");
        return 1;
    }
    else {
        printf("Enter your correct username/password\n");
        return 0;
    }
}

void addProduct() {
    Product newProduct;

    printf("Enter product ID: ");
    scanf("%d", &newProduct.id);

    printf("Enter product name: ");
    scanf("%s", newProduct.name);

    printf("Enter product price: ");
    scanf("%f", &newProduct.price);

    printf("Enter product quantity: ");
    scanf("%d", &newProduct.quantity);

    products[numProducts++] = newProduct;
    
    printf("\n");

    printf("Product added successfully!\n");
}

void displayProducts() {
    printf("Product ID\t \t Name\t \t Price\t \t Quantity\n");
    for (int i = 0; i < numProducts; i++) {
        printf("%d\t \t %s\t \t %.2f\t \t %d\n",
               products[i].id,
               products[i].name,
               products[i].price,
               products[i].quantity);
    }
}

void searchProduct() {
    int searchId;
    printf("Enter product ID to search: ");
    scanf("%d", &searchId);

    for (int i = 0; i < numProducts; i++) {
        if (products[i].id == searchId) {
            printf("Product found!\n");
            printf("Product ID: %d\n", products[i].id);
            printf("Product name: %s\n", products[i].name);
            printf("Product price: %.2f\n", products[i].price);
            printf("Product quantity: %d\n", products[i].quantity);
            return;
        }
    }
    
    printf("\n");

    printf("Product not found!\n");
}

void saveProductsToFile() {
    FILE *file = fopen("products.txt", "w");
    if (file == NULL) {
        printf("Error opening file!\n");
        return;
    }
    
    for (int i = 0; i < numProducts; i++) {
        fprintf(file, "%d,%s,%.2f,%d\n",
                products[i].id,
                products[i].name,
                products[i].price,
                products[i].quantity);
    }
    
    fclose(file);
    
    printf("Products saved to file!\n");
}

void loadProductsFromFile() {
    FILE *file = fopen("products.txt", "r");
    if (file == NULL) {
        printf("No products file found.\n");
        return;
    }
    
    numProducts = 0;
    while (!feof(file) && numProducts < MAX_PRODUCTS) {
        fscanf(file, "%d,%[^,],%f,%d\n",
               &products[numProducts].id,
               products[numProducts].name,
               &products[numProducts].price,
               &products[numProducts].quantity);
        
        numProducts++;
    }    
    fclose(file);
    printf("Products loaded from file!\n");
}
