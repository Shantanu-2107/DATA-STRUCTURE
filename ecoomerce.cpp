
#include <iostream>
#include <vector>
#include <list>
#include <string>
using namespace std;

const int SIZE = 10;

// Product node for Linked List
struct Product {
    int id;
    string name;
    float price;
    int quantity;
    Product* next;
};

// Linked List and Hash Table
Product* head = nullptr;
vector<list<Product*>> hashTable(SIZE);

// Hash Function
int hashFunction(int id) {
    return id % SIZE;
}

// Search Product using Hash Table
Product* searchProduct(int id) {
    int index = hashFunction(id);

    for (Product* p : hashTable[index]) {
        if (p->id == id)
            return p;
    }
    return nullptr;
}

// Add Product
void addProduct() {
    Product* p = new Product;

    cout << "Enter Product ID: ";
    cin >> p->id;

    if (searchProduct(p->id) != nullptr) {
        cout << "Product ID already exists!\n";
        delete p;
        return;
    }

    cout << "Enter Product Name: ";
    cin >> ws;
    getline(cin, p->name);

    cout << "Enter Price: ";
    cin >> p->price;

    cout << "Enter Quantity: ";
    cin >> p->quantity;

    p->next = head;
    head = p;

    int index = hashFunction(p->id);
    hashTable[index].push_back(p);

    cout << "Product added successfully!\n";
}

// Update Product
void updateProduct() {
    int id;

    cout << "Enter Product ID to update: ";
    cin >> id;

    Product* p = searchProduct(id);

    if (p == nullptr) {
        cout << "Product not found!\n";
        return;
    }

    cout << "Enter New Product Name: ";
    cin >> ws;
    getline(cin, p->name);

    cout << "Enter New Price: ";
    cin >> p->price;

    cout << "Enter New Quantity: ";
    cin >> p->quantity;

    cout << "Product updated successfully!\n";
}

// Remove Product
void removeProduct() {
    int id;

    cout << "Enter Product ID to remove: ";
    cin >> id;

    Product* p = searchProduct(id);

    if (p == nullptr) {
        cout << "Product not found!\n";
        return;
    }

    // Remove from Linked List
    if (head == p) {
        head = p->next;
    } else {
        Product* temp = head;

        while (temp->next != p)
            temp = temp->next;

        temp->next = p->next;
    }

    // Remove from Hash Table
    int index = hashFunction(id);
    hashTable[index].remove(p);

    delete p;

    cout << "Product removed successfully!\n";
}

// Display All Products
void displayProducts() {
    Product* temp = head;

    if (temp == nullptr) {
        cout << "No products available!\n";
        return;
    }

    cout << "\n--- Product Catalog ---\n";

    while (temp != nullptr) {
        cout << "\nProduct ID: " << temp->id;
        cout << "\nName: " << temp->name;
        cout << "\nPrice: " << temp->price;
        cout << "\nQuantity: " << temp->quantity;
        cout << "\n----------------------\n";

        temp = temp->next;
    }
}

// Main Function
int main() {
    int choice, id;

    do {
        cout << "\n===== E-COMMERCE INVENTORY SYSTEM =====";
        cout << "\n1. Add Product";
        cout << "\n2. Update Product";
        cout << "\n3. Remove Product";
        cout << "\n4. Display Products";
        cout << "\n5. Search Product";
        cout << "\n6. Exit";

        cout << "\nEnter your choice: ";
        cin >> choice;

        switch (choice) {
            case 1:
                addProduct();
                break;

            case 2:
                updateProduct();
                break;

            case 3:
                removeProduct();
                break;

            case 4:
                displayProducts();
                break;

            case 5:
                cout << "Enter Product ID: ";
                cin >> id;

                {
                    Product* p = searchProduct(id);

                    if (p != nullptr) {
                        cout << "Product Found!\n";
                        cout << "Name: " << p->name << endl;
                        cout << "Price: " << p->price << endl;
                        cout << "Quantity: " << p->quantity << endl;
                    } else {
                        cout << "Product not found!\n";
                    }
                }
                break;

            case 6:
                cout << "Exiting program...\n";
                break;

            default:
                cout << "Invalid choice!\n";
        }

    } while (choice != 6);

    return 0;
}
