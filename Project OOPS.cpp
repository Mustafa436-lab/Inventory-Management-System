#include <iostream>
#include <vector>
#include <string>
using namespace std;
   
class Product {
protected:
    int id;
    string name;
    int quantity;
    float price;

public:
    Product(int i, string n, int q, float p) {
        id = i;
        name = n;
        quantity = q;
        price = p;
    }

   // Polymorphism 
	virtual void display() {  
        cout << "ID: " << id << endl;
        cout << "Name: " << name << endl;
        cout << "Quantity: " << quantity << endl;
        cout << "Price: " << price << endl;
        cout << "----------------------" << endl;
    }

    int getId() {
        return id;
    }

    virtual void update(string n, int q, float p) {
        name = n;
        quantity = q;
        price = p;
    }
};

   // Derived class

class SpecialProduct : public Product {
private:
    float discount;

public:
    SpecialProduct(int i, string n, int q, float p, float d)
        : Product(i, n, q, p) {
        discount = d;
    }
    
    void display() override { 
    
	// Polymorphism override
	
        cout << "ID: " << id << endl;
        cout << "Name: " << name << endl;
        cout << "Quantity: " << quantity << endl;
        cout << "Price: " << price << endl;
        cout << "Discount: " << discount << "%" << endl;
        cout << "Final Price: " << price - (price * discount / 100) << endl;
        cout << "----------------------" << endl;
    }
};
     // Abstraction Class

class Inventory {
private:
    vector<Product*> products;   

public:
    void addProduct(Product* p) {
        products.push_back(p);
        cout << "Product added!\n";
    }

    void showProducts() {
        if (products.empty()) {
            cout << "No products available!\n";
            return;
        }

        for (int i = 0; i < products.size(); i++) {
            products[i]->display();  
        }
    }

    void updateProduct(int id) {
        for (int i = 0; i < products.size(); i++) {
            if (products[i]->getId() == id) {
                string n;
                int q;
                float p;

                cout << "Enter new name: ";
                cin >> n;
                cout << "Enter new quantity: ";
                cin >> q;
                cout << "Enter new price: ";
                cin >> p;

                products[i]->update(n, q, p);
                cout << "Updated successfully!\n";
                return;
            }
        }
        cout << "Product not found!\n";
    }

    void deleteProduct(int id) {
        for (int i = 0; i < products.size(); i++) {
            if (products[i]->getId() == id) {
                delete products[i];
                products.erase(products.begin() + i);
                cout << "Deleted successfully!\n";
                return;
            }
        }
        cout << "Product not found!\n";
    }
};
      
    int main()
	{
        Inventory invent;
        int choice;
        
        while (true) 
		{	
            cout << "\n===== INVENTORY SYSTEM =====\n";
            cout << "1. Add Normal Product\n";
            cout << "2. Add Special Product\n";
            cout << "3. Show Products\n";
            cout << "4. Update Product\n";
            cout << "5. Delete Product\n";
            cout << "6. Exit\n";
            cout << "Enter choice: ";
            cin >> choice;
            
            

            if (choice == 1)
			{
                int	 id, q;
                string n;
                float p;

                cout << "Enter ID: ";
                cin >> id;
                cout << "Enter Name: ";
                cin >> n;
                cout << "Enter Quantity: ";
                cin >> q;
                cout << "Enter Price: ";
                cin >> p;
                
                invent.addProduct(new Product(id, n, q, p));
            }
            
            
        
            else if (choice == 2)
			{
				
                int id, q;
                string n;
                float p, d;
            
                cout << "Enter ID: ";
                cin >> id;
                cout << "Enter Name: ";
                cin >> n;
                cout << "Enter Quantity: ";
                cin >> q;
                cout << "Enter Price: ";
                cin >> p;
                cout << "Enter Discount: ";
                cin >> d;

                invent.addProduct(new SpecialProduct(id, n, q, p, d));
            }
            
            else if (choice == 3)
			{
				invent.showProducts();
            }
            else if (choice == 4) 
			{
                int id;
                cout << "Enter ID to update: ";
                cin >> id;
                invent.updateProduct(id);
            }
            else if (choice == 5)
			{
                int id;
                cout << "Enter ID to delete: ";
                cin >> id;
                invent.deleteProduct(id);
            }
            else if (choice == 6)
			{
                cout << "Exiting...\n";
                break;
            }
			            
            else
			{
				cout << "Invalid choice!\n";
            }
        }

    return 0;
   }

