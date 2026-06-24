#include <iostream>
#include <string>
#include <vector>
#include <map>
#include <memory>
#include <thread>
#include <mutex>
#include <chrono>
#include <iomanip>

using namespace std;

// ==========================================
// 1. PRODUCT CLASS
// ==========================================
class Product {
private:
    string name;
    string description;
    double price;
    int stockQuantity;
    mutex productMutex; // Ensures thread safety for individual stock operations [cite: 16]

public:
    Product(string name, string desc, double price, int stock)
        : name(name), description(desc), price(price), stockQuantity(stock) {} // [cite: 4]

    // Getters
    string getName() const { return name; }
    string getDescription() const { return description; }
    double getPrice() const { return price; }
    
    int getStockQuantity() {
        lock_guard<mutex> lock(productMutex); // [cite: 16]
        return stockQuantity;
    }

    // Thread-safe stock update [cite: 16]
    bool reduceStock(int quantity) {
        lock_guard<mutex> lock(productMutex);
        if (stockQuantity >= quantity) {
            stockQuantity -= quantity; // [cite: 14]
            return true;
        }
        return false;
    }

    void updateProduct(string newDesc, double newPrice, int newStock) {
        lock_guard<mutex> lock(productMutex); // [cite: 5, 16]
        description = newDesc;
        price = newPrice;
        stockQuantity = newStock;
    }
};

// ==========================================
// 2. SHOPPING CART CLASS
// ==========================================
class ShoppingCart {
private:
    // Maps a shared pointer of a Product to the selected quantity [cite: 7]
    map<shared_ptr<Product>, int> items;

public:
    void addProduct(shared_ptr<Product> product, int quantity) {
        if (product && quantity > 0) {
            items[product] += quantity; // [cite: 7]
        }
    }

    void removeProduct(shared_ptr<Product> product) {
        items.erase(product); // [cite: 7]
    }

    void updateQuantity(shared_ptr<Product> product, int quantity) {
        if (quantity <= 0) {
            removeProduct(product);
        } else {
            items[product] = quantity; // [cite: 7]
        }
    }

    double calculateTotalCost() const {
        double total = 0.0;
        for (const auto& pair : items) {
            total += pair.first->getPrice() * pair.second;
        }
        return total; // [cite: 7]
    }

    const map<shared_ptr<Product>, int>& getItems() const {
        return items;
    }

    void clear() {
        items.clear();
    }
};

// ==========================================
// 3. USER CLASSES (Inheritance hierarchy)
// ==========================================
class User {
protected:
    string name;
    string email;
    string shippingAddress;
    ShoppingCart cart; // [cite: 8, 11]

public:
    User(string name, string email, string address)
        : name(name), email(email), shippingAddress(address) {} // [cite: 8]

    virtual ~User() = default;

    // Pure virtual function for polymorphic discount application [cite: 9, 10]
    virtual double getDiscountRate() const = 0;
    virtual string getMembershipTier() const = 0;

    // Getters and interactive methods
    string getName() const { return name; }
    string getEmail() const { return email; }
    ShoppingCart& getCart() { return cart; } // [cite: 8]

    double checkout() {
        double grossTotal = cart.calculateTotalCost();
        double discount = grossTotal * getDiscountRate(); // [cite: 10]
        return grossTotal - discount;
    }
};

class RegularUser : public User {
public:
    RegularUser(string n, string e, string a) : User(n, e, a) {} // [cite: 9]
    double getDiscountRate() const override { return 0.0; } // 0% Discount [cite: 10]
    string getMembershipTier() const override { return "Regular"; }
};

class PremiumUser : public User {
public:
    PremiumUser(string n, string e, string a) : User(n, e, a) {} // [cite: 9]
    double getDiscountRate() const override { return 0.10; } // 10% Discount [cite: 10]
    string getMembershipTier() const override { return "Premium"; }
};

class VIPUser : public User {
public:
    VIPUser(string n, string e, string a) : User(n, e, a) {} // [cite: 9]
    double getDiscountRate() const override { return 0.20; } // 20% Discount [cite: 10]
    string getMembershipTier() const override { return "VIP"; }
};

// ==========================================
// CONCURRENCY SIMULATION FUNCTIONS
// ==========================================
mutex consoleMutex; // Prevents garbled console outputs across threads [cite: 16]

void simulateUserSession(string threadName, shared_ptr<User> user, shared_ptr<Product> targetProd, int orderQty) {
    // 1. Browse & Add to Cart [cite: 15]
    user->getCart().addProduct(targetProd, orderQty);
    
    {
        lock_guard<mutex> lock(consoleMutex); // [cite: 16]
        cout << "[Thread: " << threadName << "] " << user->getName() 
             << " (" << user->getMembershipTier() << ") added " 
             << orderQty << " units of '" << targetProd->getName() << "' to cart.\n";
    }

    // Simulate think-time
    this_thread::sleep_for(chrono::milliseconds(100));

    // 2. Safe transaction processing [cite: 12, 17]
    double finalPrice = user->checkout();
    
    // Attempt stock deduction safely [cite: 16]
    if (targetProd->reduceStock(orderQty)) {
        lock_guard<mutex> lock(consoleMutex);
        cout << "\n========================================\n"
             << " ORDER CONFIRMED FOR: " << user->getName() << "\n"
             << " Tier: " << user->getMembershipTier() << "\n"
             << " Item: " << targetProd->getName() << " x " << orderQty << "\n"
             << " Total Paid (After Discount): $" << fixed << setprecision(2) << finalPrice << "\n" // [cite: 14]
             << " Remaining Stock: " << targetProd->getStockQuantity() << "\n" // [cite: 14]
             << "========================================\n";
    } else {
        lock_guard<mutex> lock(consoleMutex);
        cout << "\n[ALERT] Transaction Failed for " << user->getName() 
             << ". Stock insufficient for '" << targetProd->getName() 
             << "'. Available: " << targetProd->getStockQuantity() << "\n"; // [cite: 17]
    }
}

// ==========================================
// MAIN EXECUTION ENGINE
// ==========================================
int main() {
    cout << "Initializing Shared Central Product Catalog...\n";
    
    // Create shared high-demand product item
    auto laptop = make_shared<Product>("Framework 16 Laptop", "Modular high-performance laptop", 1500.00, 5);

    // Create a pool of distinct concurrent users [cite: 9]
    auto user1 = make_shared<RegularUser>("Alice Smith", "alice@example.com", "123 Main St");
    auto user2 = make_shared<PremiumUser>("Bob Jones", "bob@example.com", "456 Oak Rd");
    auto user3 = make_shared<VIPUser>("Charlie Brown", "charlie@example.com", "789 Pine Ave");

    cout << "Initial Stock for " << laptop->getName() << ": " << laptop->getStockQuantity() << "\n\n";
    cout << "--- Starting Concurrent Purchase Requests ---\n";

    // Launch multiple threads to simulate race conditions on inventory stock [cite: 3, 15]
    thread t1(simulateUserSession, "Worker_T1", user1, laptop, 2); 
    thread t2(simulateUserSession, "Worker_T2", user2, laptop, 2); 
    thread t3(simulateUserSession, "Worker_T3", user3, laptop, 2); // Total demand = 6, Stock = 5

    t1.join();
    t2.join();
    t3.join();

    cout << "\n--- All Concurrent Requests Finalized ---\n";
    cout << "Final remaining stock quantity: " << laptop->getStockQuantity() << "\n";

    // Interactive Demo Section to fulfill Console Checkout simulation requirements [cite: 13]
    cout << "\n--- Interactive Sandbox Session ---\n";
    auto interactiveUser = make_shared<VIPUser>("Abdulrahman", "abdulrahman@example.com", "Cairo, Egypt");
    auto keyboard = make_shared<Product>("Mechanical Keyboard", "Hot-swappable tactile keyboard", 120.00, 10);
    
    interactiveUser->getCart().addProduct(keyboard, 1);
    cout << "User: " << interactiveUser->getName() << " has 1 " << keyboard->getName() << " in cart.\n";
    cout << "Total Price with VIP 20% discount: $" << interactiveUser->checkout() << "\n";
    cout << "Proceed to complete purchase? (yes/no): "; // [cite: 13]
    
    string choice;
    cin >> choice;
    if (choice == "yes" || choice == "YES") { // [cite: 13]
        if (keyboard->reduceStock(1)) {
            cout << "Purchase successful! Final stock count: " << keyboard->getStockQuantity() << "\n"; // [cite: 14]
        } else {
            cout << "Out of stock!\n";
        }
    } else {
        cout << "Checkout cancelled.\n";
    }

    return 0;
}