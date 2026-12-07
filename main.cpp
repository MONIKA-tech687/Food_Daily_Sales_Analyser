#include <iostream>
#include <iomanip>
#include <fstream>
#include <string>
using namespace std;

struct Sale {
    string itemName;
    int quantity;
    double unitPrice;
    double totalAmount;
};

class Item {
private:
    Sale sale;

public:
    void inputSale() {
        cout << "Enter food item name: ";
        getline(cin >> ws, sale.itemName);

        cout << "Enter quantity sold: ";
        cin >> sale.quantity;
        while (sale.quantity <= 0) {
            cout << "Quantity must be positive. Enter again: ";
            cin >> sale.quantity;
        }

        cout << "Enter price per item (Rs.): ";
        cin >> sale.unitPrice;
        while (sale.unitPrice <= 0) {
            cout << "Price must be positive. Enter again: ";
            cin >> sale.unitPrice;
        }

        sale.totalAmount = sale.quantity * sale.unitPrice;
    }

    Sale getSale() const {
        return sale;
    }

    void display() const {
        cout << left << setw(22) << sale.itemName
             << right << setw(10) << sale.quantity
             << setw(14) << fixed << setprecision(2) << sale.unitPrice
             << setw(16) << sale.totalAmount << '\n';
    }
};

template <class T>
T findBest(T values[], int size) {
    T best = values[0];
    for (int i = 1; i < size; i++)
        if (values[i] > best) best = values[i];
    return best;
}

template <class T>
T findWorst(T values[], int size) {
    T worst = values[0];
    for (int i = 1; i < size; i++)
        if (values[i] < worst) worst = values[i];
    return worst;
}

template <class T>
double findAverage(T values[], int size) {
    double sum = 0;
    for (int i = 0; i < size; i++)
        sum += values[i];
    return sum / size;
}

class TruckAnalyzer {
private:
    Item* items;
    int capacity;
    int count;
    const string fileName;

public:
    TruckAnalyzer(int size, string file)
        : capacity(size), count(0), fileName(file) {
        items = new Item[capacity];
    }

    ~TruckAnalyzer() {
        delete[] items;
    }

    void recordSales() {
        if (count == capacity) {
            cout << "Memory capacity reached. Restart with a larger capacity.\n";
            return;
        }

        cout << "\n--- ENTER SALE DETAILS ---\n";
        items[count].inputSale();

        Sale s = items[count].getSale();

        ofstream fout(fileName.c_str(), ios::app);
        if (!fout) {
            cout << "Error: Could not open sales file.\n";
            return;
        }

        fout << s.itemName << '|'
             << s.quantity << '|'
             << fixed << setprecision(2) << s.unitPrice << '|'
             << s.totalAmount << '\n';
        fout.close();

        count++;
        cout << "Sale recorded successfully!\n";
        cout << "Sale amount: Rs. " << fixed << setprecision(2)
             << s.totalAmount << '\n';
    }

    void showSavedSales() {
        ifstream fin(fileName.c_str());
        if (!fin) {
            cout << "\nNo sales file found. Record a sale first.\n";
            return;
        }

        cout << "\n================ SAVED SALES ================\n";
        cout << left << setw(22) << "Food Item"
             << right << setw(10) << "Quantity"
             << setw(14) << "Unit Price"
             << setw(16) << "Total (Rs.)" << '\n';
        cout << string(62, '-') << '\n';

        string name, quantityText, priceText, totalText;
        int rows = 0;
        double grandTotal = 0;

        while (getline(fin, name, '|')) {
            if (!getline(fin, quantityText, '|')) break;
            if (!getline(fin, priceText, '|')) break;
            if (!getline(fin, totalText)) break;

            int quantity = 0;
            double price = 0, total = 0;

            try {
                quantity = stoi(quantityText);
                price = stod(priceText);
                total = stod(totalText);
            } catch (...) {
                continue;
            }

            cout << left << setw(22) << name
                 << right << setw(10) << quantity
                 << setw(14) << fixed << setprecision(2) << price
                 << setw(16) << total << '\n';

            grandTotal += total;
            rows++;
        }
        fin.close();

        cout << string(62, '-') << '\n';
        cout << "Number of sale records: " << rows << '\n';
        cout << "Total revenue: Rs. " << fixed << setprecision(2)
             << grandTotal << '\n';
    }

    void generateReport() {
        ifstream fin(fileName.c_str());
        if (!fin) {
            cout << "\nNo sales data available. Record a sale first.\n";
            return;
        }

        // Dynamic arrays hold the data read from the file.
        int maxRecords = 1000;
        double* amounts = new double[maxRecords];
        string* names = new string[maxRecords];
        int size = 0;

        string name, quantityText, priceText, totalText;
        while (getline(fin, name, '|')) {
            if (!getline(fin, quantityText, '|')) break;
            if (!getline(fin, priceText, '|')) break;
            if (!getline(fin, totalText)) break;

            double total = 0;
            try {
                total = stod(totalText);
            } catch (...) {
                continue;
            }

            if (size == maxRecords) break;
            names[size] = name;
            amounts[size] = total;
            size++;
        }
        fin.close();

        if (size == 0) {
            cout << "\nNo valid sales records found.\n";
            delete[] amounts;
            delete[] names;
            return;
        }

        double best = findBest(amounts, size);
        double worst = findWorst(amounts, size);
        double average = findAverage(amounts, size);

        cout << "\n============= FOOD TRUCK SALES REPORT =============\n";
        cout << "Total sale entries : " << size << '\n';
        cout << "Best sale amount   : Rs. " << fixed << setprecision(2)
             << best << '\n';
        cout << "Worst sale amount  : Rs. " << worst << '\n';
        cout << "Average sale amount: Rs. " << average << '\n';

        cout << "\nBest-selling entry by sale value:\n";
        for (int i = 0; i < size; i++) {
            if (amounts[i] == best)
                cout << "  " << names[i] << " - Rs. " << amounts[i] << '\n';
        }

        cout << "Lowest sale entry by sale value:\n";
        for (int i = 0; i < size; i++) {
            if (amounts[i] == worst)
                cout << "  " << names[i] << " - Rs. " << amounts[i] << '\n';
        }

        cout << "====================================================\n";

        delete[] amounts;
        delete[] names;
    }
};

int main() {
    int capacity;
    cout << "=====================================\n";
    cout << "   FOOD TRUCK DAILY SALES ANALYZER\n";
    cout << "=====================================\n";
    cout << "Enter maximum number of sales to record in this session: ";
    cin >> capacity;

    while (capacity <= 0) {
        cout << "Enter a positive capacity: ";
        cin >> capacity;
    }

    TruckAnalyzer truck(capacity, "sales.txt");

    int choice;
    do {
        cout << "\n------------- MAIN MENU -------------\n";
        cout << "1. Record a new sale\n";
        cout << "2. Display all saved sales\n";
        cout << "3. Generate sales analysis report\n";
        cout << "4. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice) {
        case 1:
            truck.recordSales();
            break;
        case 2:
            truck.showSavedSales();
            break;
        case 3:
            truck.generateReport();
            break;
        case 4:
            cout << "Thank you for using Food Truck Daily Sales Analyzer!\n";
            break;
        default:
            cout << "Invalid choice. Please select 1 to 4.\n";
        }
    } while (choice != 4);

    return 0;
}