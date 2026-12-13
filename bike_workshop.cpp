#include <fstream>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>

// List of services packages mention in the Assignment question statement 
enum Servicetype {
    INSPECTION = 1,
    BRAKE_SERVICE = 2,
    GEAR_ADJUSTMENT = 3,
    WHEEL_TRUING = 4
};


// helper function to retreive the price of service Package
double getServicePrice(Servicetype type) {
    switch (type) {
        case INSPECTION:      return 49.00;
        case BRAKE_SERVICE:   return 35.00;
        case GEAR_ADJUSTMENT: return 29.00;
        case WHEEL_TRUING:    return 25.00;
        default:
            throw std::invalid_argument("Unknown service package.");
    }
}
// function to map the name of the service
std::string getServiceName(Servicetype type) {
    switch (type) {
        case INSPECTION:      return "Inspection";
        case BRAKE_SERVICE:   return "Brake service";
        case GEAR_ADJUSTMENT: return "Gear adjustment";
        case WHEEL_TRUING:    return "Wheel truing";
        default:              return "Unknown";
    }
}

// this function is used to read the integer input from the user
int readIntInput(std::istream& in, const std::string& prompt) {
    std::cout << prompt;
    int value = 0;
    if (!(in >> value)) {
        in.clear();
        in.ignore(10000, '\n');
        throw std::invalid_argument("Invalid number entered.");
    }
    in.ignore(10000, '\n');
    return value;
}

// This function below is used to read the text input from the user
std::string readTextInput(std::istream& in, const std::string& prompt, bool allowEmpty = false) {
    std::cout << prompt;
    std::string line;
    std::getline(in, line);
    if (line.find('|') != std::string::npos) {
        throw std::invalid_argument("Input cannot contain '|'.");
    }
    if (!allowEmpty && line.empty()) {
        throw std::invalid_argument("Field must not be empty.");
    }
    return line;
}

class Customer {
private:
    int customerNumber;
    std::string firstName;
    std::string lastName;
    std::string street;
    std::string houseNumber;
    std::string postalCode;
    std::string city;
    int birthYear;
    std::string phone;

public:
    Customer() : customerNumber(0), birthYear(0) {}


    Customer(int nr, const std::string& fn, const std::string& ln,
             const std::string& str, const std::string& hnr,
             const std::string& zip, const std::string& ct,
             int year, const std::string& tel)
        : customerNumber(nr), firstName(fn), lastName(ln),
          street(str), houseNumber(hnr), postalCode(zip),
          city(ct), birthYear(year), phone(tel) {}

    int getCustomerNumber() const { return customerNumber; }

    std::string getFirstName() const { return firstName; }
    std::string getLastName() const { return lastName; }
    std::string getStreet() const { return street; }
    std::string getHouseNumber() const { return houseNumber; }
    std::string getPostalCode() const { return postalCode; }
    std::string getCity() const { return city; }
    int getBirthYear() const { return birthYear; }
    std::string getPhone() const { return phone; }

    // Capture customer data via overloaded >> operator
    friend std::istream& operator>>(std::istream& in, Customer& c) {
        Customer temp;

        temp.customerNumber = readIntInput(in, "Customer number: ");
        if (temp.customerNumber <= 0) {
            throw std::invalid_argument("Customer number must be positive.");
        }

        temp.firstName   = readTextInput(in, "First name: ");
        temp.lastName    = readTextInput(in, "Last name: ");
        temp.street      = readTextInput(in, "Street: ");
        temp.houseNumber = readTextInput(in, "House number: ");
        temp.postalCode  = readTextInput(in, "Postal code: ");
        temp.city        = readTextInput(in, "City: ");

        temp.birthYear = readIntInput(in, "Year of birth: ");


        if (temp.birthYear < 1900 || temp.birthYear > 2026) {
            throw std::invalid_argument("Please enter a valid birth year please (1900-2026).");
        }

        temp.phone = readTextInput(in, "mobile number: ");

        c = temp;
        return in;
    }

    // This is used to display customer data via overloaded << operator
    friend std::ostream& operator<<(std::ostream& out, const Customer& c) {
        out << "[" << c.customerNumber << "] "
            << c.firstName << " " << c.lastName
            << " (Birth year: " << c.birthYear << "), "
            << c.street << " " << c.houseNumber << ", "
            << c.postalCode << " " << c.city
            << ", Phone: " << c.phone;
        return out;
    }
};



//
class Customerlist {
private:
    Customer* list;
    int size;
    int capacity;

    void resize() {
        int newcap = (capacity == 0) ? 8 : capacity * 2;
        Customer* nextlist = new Customer[newcap];
        for (int i = 0; i < size; ++i) {
            nextlist[i] = list[i];
        }
        delete[] list;
        list = nextlist;
        capacity = newcap;
    }

public:
    Customerlist() : list(nullptr), size(0), capacity(0) {}

    ~Customerlist() {
        delete[] list;
    }

    Customer* findbyNumber(int nr) const {
        for (int i = 0; i < size; ++i) {
            if (list[i].getCustomerNumber() == nr) {
                return &list[i];
            }
        }
        return nullptr;
    }

    void addCustomer(const Customer& c) {
        if (findbyNumber(c.getCustomerNumber()) != nullptr) {
            throw std::runtime_error("Customer number already exists.");
        }
        if (size == capacity) {
            resize();
        }
        list[size++] = c;
    }

    void showAll() const {
        if (size == 0) {
            std::cout << "No customers registered.\n";
            return;
        }
        std::cout << "\n--- Customers ---\n";
        for (int i = 0; i < size; ++i) {
            std::cout << list[i] << "\n";
        }
    }

    // Details of the customer are to be saved to customers.txt
    void saveToFile(const std::string& filename) const {
        std::ofstream out(filename.c_str(), std::ios::out | std::ios::trunc);
        if (!out.is_open()) {
            throw std::runtime_error("Cannot open " + filename + " for writing.");
        }
        for (int i = 0; i < size; ++i) {
            out << list[i].getCustomerNumber() << "|"
                << list[i].getFirstName() << "|"
                << list[i].getLastName() << "|"
                << list[i].getStreet() << "|"
                << list[i].getHouseNumber() << "|"
                << list[i].getPostalCode() << "|"
                << list[i].getCity() << "|"
                << list[i].getBirthYear() << "|"
                << list[i].getPhone() << "\n";
        }
        out.close();
    }


// Loads the customers detail from customers.txt file at startup (creates the file if missing)    
    void loadFromFile(const std::string& filename) {
        std::ifstream check(filename.c_str());
        if (!check.good()) {
            check.close();
            std::ofstream create(filename.c_str());
            if (!create.is_open()) {
                throw std::runtime_error("Cannot create " + filename + ".");
            }
            create.close();
            return;
        }
        check.close();

        std::ifstream in(filename.c_str());
        if (!in.is_open()) {
            throw std::runtime_error("Cannot open " + filename + " for reading.");
        }

        size = 0;
        std::string line;
        while (std::getline(in, line)) {
            if (line.empty()) {
                continue;
            }
            std::stringstream ss(line);
            std::string fields[9];
            int idx = 0;
            while (idx < 9 && std::getline(ss, fields[idx], '|')) {
                idx++;
            }
            if (idx < 9) {
                throw std::runtime_error("Invalid customer record in " + filename + ".");
            }

            int nr = std::stoi(fields[0]);
            int year = std::stoi(fields[7]);
            Customer c(nr, fields[1], fields[2], fields[3], fields[4],
                       fields[5], fields[6], year, fields[8]);
            addCustomer(c);
        }
        in.close();
    }
};

// Node for the singly linked list of open repair orders
struct OrderNode {
    int bay;
    Customer customer;
    Servicetype service;
    double price;
    std::string bikeNote;  // additional note about the bike
    OrderNode* next;

    OrderNode(int b, const Customer& c, Servicetype  s, const std::string& note)
        : bay(b), customer(c), service(s), price(getServicePrice(s)),
          bikeNote(note), next(nullptr) {}
};

class RepairOrderList {
private:
    OrderNode* head;
    static const int NUM_BAYS = 4;

public:
    RepairOrderList() : head(nullptr) {}

    ~RepairOrderList() {
        clear();
    }

    void clear() {
        OrderNode* current = head;
        while (current != nullptr) {
            OrderNode* temp = current->next;
            delete current;
            current = temp;
        }
        head = nullptr;
    }

    bool isBayBusy(int bay) const {
        OrderNode* current = head;
        while (current != nullptr) {
            if (current->bay == bay) {
                return true;
            }
            current = current->next;
        }
        return false;
    }

    int getFreeBay() const {
        for (int b = 1; b <= NUM_BAYS; ++b) {
            if (!isBayBusy(b)) {
                return b;
            }
        }
        return -1;
    }

    bool customerHasOpenOrder(int custNr) const {
        OrderNode* current = head;
        while (current != nullptr) {
            if (current->customer.getCustomerNumber() == custNr) {
                return true;
            }
            current = current->next;
        }
        return false;
    }

    int countOrdersByName(const std::string& first, const std::string& last) const {
        int matches = 0;
        OrderNode* current = head;
        while (current != nullptr) {
            if (current->customer.getFirstName() == first &&
                current->customer.getLastName() == last) {
                matches++;
            }
            current = current->next;
        }
        return matches;
    }

    // Appends a new order node to the end of the linked list
    void addOrder(int bay, const Customer& c, Servicetype s, const std::string& note) {
        if (bay < 1 || bay > NUM_BAYS) {
            throw std::out_of_range("Repair bay must be between 1 and 4.");
        }
        if (isBayBusy(bay)) {
            throw std::runtime_error("This repair bay is already occupied.");
        }
        if (customerHasOpenOrder(c.getCustomerNumber())) {
            throw std::runtime_error("This customer already has an open repair order.");
        }

        OrderNode* newNode = new OrderNode(bay, c, s, note);
        if (head == nullptr) {
            head = newNode;
        } else {
            OrderNode* current = head;
            while (current->next != nullptr) {
                current = current->next;
            }
            current->next = newNode;
        }
    }

    // Closes order by customer number and frees the bay
    int closeByNumber(int custNr) {
        OrderNode* prev = nullptr;
        OrderNode* current = head;

        while (current != nullptr) {
            if (current->customer.getCustomerNumber() == custNr) {
                int freedBay = current->bay;
                if (prev == nullptr) {
                    head = current->next;
                } else {
                    prev->next = current->next;
                }
                delete current;
                return freedBay;
            }
            prev = current;
            current = current->next;
        }
        return -1;
    }

    // Closes order by first and last name and frees the bay
    int closeByName(const std::string& first, const std::string& last) {
        OrderNode* prev = nullptr;
        OrderNode* current = head;

        while (current != nullptr) {
            if (current->customer.getFirstName() == first &&
                current->customer.getLastName() == last) {
                int freedBay = current->bay;
                if (prev == nullptr) {
                    head = current->next;
                } else {
                    prev->next = current->next;
                }
                delete current;
                return freedBay;
            }
            prev = current;
            current = current->next;
        }
        return -1;
    }

    // Registers all customers from loaded open orders into the CustomerList
    void syncCustomersTo(Customerlist& customers) const {
        OrderNode* current = head;
        while (current != nullptr) {
            if (customers.findByNumber(current->customer.getCustomerNumber()) == nullptr) {
                customers.addCustomer(current->customer);
            }
            current = current->next;
        }
    }

    void printBays() const {
        std::cout << "Repair bays: ";
        for (int b = 1; b <= NUM_BAYS; ++b) {
            std::cout << "[" << b << ": " << (isBayBusy(b) ? "Occupied" : "Free") << "] ";
        }
        std::cout << "\n";
    }

    void printAllOrders() const {
        std::cout << std::fixed << std::setprecision(2);
        double totalValue = 0.0;

        if (head == nullptr) {
            std::cout << "No open repair orders.\n";
        } else {
            std::cout << "\n--- Open Repair Orders ---\n";
            OrderNode* current = head;
            while (current != nullptr) {
                std::cout << "Bay " << current->bay
                          << " | Customer #" << current->customer.getCustomerNumber()
                          << " (" << current->customer.getFirstName() << " "
                          << current->customer.getLastName() << ")"
                          << " | Service: " << getServiceName(current->service)
                          << " | EUR " << current->price;
                if (!current->bikeNote.empty()) {
                    std::cout << " | Note: " << current->bikeNote;
                }
                std::cout << "\n";
                totalValue += current->price;
                current = current->next;
            }
            std::cout << "--------------------------\n";
        }
        std::cout << "Total value of open orders: EUR " << totalValue << "\n";
    }

    // Overwrites repairs.txt with all currently open orders
    void saveToFile(const std::string& filename) const {
        std::ofstream out(filename.c_str(), std::ios::out | std::ios::trunc);
        if (!out.is_open()) {
            throw std::runtime_error("Cannot open " + filename + " for writing.");
        }

        OrderNode* current = head;
        while (current != nullptr) {
            out << current->bay << "|"
                << static_cast<int>(current->service) << "|"
                << current->customer.getCustomerNumber() << "|"
                << current->customer.getFirstName() << "|"
                << current->customer.getLastName() << "|"
                << current->customer.getStreet() << "|"
                << current->customer.getHouseNumber() << "|"
                << current->customer.getPostalCode() << "|"
                << current->customer.getCity() << "|"
                << current->customer.getBirthYear() << "|"
                << current->customer.getPhone() << "|"
                << current->bikeNote << "\n";
            current = current->next;
        }
        out.close();
    }

    // Reads repairs.txt on startup and fills the linked list
    void loadFromFile(const std::string& filename) {
        std::ifstream check(filename.c_str());
        if (!check.good()) {
            check.close();
            std::ofstream create(filename.c_str());
            if (!create.is_open()) {
                throw std::runtime_error("Cannot create " + filename + ".");
            }
            create.close();
            std::cout << filename << " did not exist and was created.\n";
            return;
        }
        check.close();

        std::ifstream in(filename.c_str());
        if (!in.is_open()) {
            throw std::runtime_error("Cannot open " + filename + " for reading.");
        }

        clear();
        std::string line;
        int loadedCount = 0;

        while (std::getline(in, line)) {
            if (line.empty()) {
                continue;
            }

            std::stringstream ss(line);
            std::string fields[12];
            int index = 0;
            while (index < 12 && std::getline(ss, fields[index], '|')) {
                index++;
            }

            if (index < 11) {
                throw std::runtime_error("Invalid record format in " + filename + ".");
            }

            int bay = std::stoi(fields[0]);
            ServiceType srv = static_cast<ServiceType>(std::stoi(fields[1]));
            int custNr = std::stoi(fields[2]);
            int birthYear = std::stoi(fields[9]);
            std::string note = (index == 12) ? fields[11] : "";

            Customer c(custNr, fields[3], fields[4], fields[5], fields[6],
                       fields[7], fields[8], birthYear, fields[10]);
            addOrder(bay, c, srv, note);
            loadedCount++;
        }

        in.close();
        std::cout << "Loaded " << loadedCount << " open order(s) from " << filename << ".\n";
    }
};

class Workshop {
private:
    CustomerList customers;
    RepairOrderList orders;
    std::string fileName;
    std::string customerFile;

public:
    Workshop(const std::string& file, const std::string& custFile = "customers.txt")
        : fileName(file), customerFile(custFile) {
        customers.loadFromFile(customerFile);
        orders.loadFromFile(fileName);
        orders.syncCustomersTo(customers);
        customers.saveToFile(customerFile);
    }

    void addCustomer() {
        Customer c;
        std::cin >> c;
        customers.addCustomer(c);
        customers.saveToFile(customerFile);
        std::cout << "Customer added.\n";
    }

    void showCustomers() const {
        customers.showAll();
    }

    void createOrder() {
        orders.printBays();
        int freeBay = orders.getFreeBay();
        if (freeBay == -1) {
            throw std::runtime_error("All 4 repair bays are currently occupied.");
        }

        int custNr = readIntInput(std::cin, "Customer number: ");
        Customer* cust = customers.findByNumber(custNr);
        if (cust == nullptr) {
            throw std::runtime_error("Unknown customer number. Please register the customer first.");
        }
        if (orders.customerHasOpenOrder(custNr)) {
            throw std::runtime_error("This customer already has an open repair order.");
        }

        int bay = readIntInput(std::cin, "Select repair bay (1-4, next free is " +
                                          std::to_string(freeBay) + "): ");

        std::cout << "Service packages:\n"
                  << "  1) Inspection (EUR 49.00)\n"
                  << "  2) Brake service (EUR 35.00)\n"
                  << "  3) Gear adjustment (EUR 29.00)\n"
                  << "  4] Wheel truing (EUR 25.00)\n";
        int pkg = readIntInput(std::cin, "Package choice (1-4): ");
        if (pkg < 1 || pkg > 4) {
            throw std::invalid_argument("Please select a valid package (1-4).");
        }

        std::string note = readTextInput(std::cin, "Note (bike model/defect, optional): ", true);

        orders.addOrder(bay, *cust, static_cast<Servicetype>(pkg), note);
        orders.saveToFile(fileName);
        std::cout << "Repair order created on bay " << bay << " and saved.\n";
    }

    void handBackBike() {
        std::cout << "Find order by:\n"
                  << "  1) Customer number\n"
                  << "  2) First and last name\n";
        int option = readIntInput(std::cin, "Choice: ");

        int freedBay = -1;
        if (option == 1) {
            int nr = readIntInput(std::cin, "Customer number: ");
            freedBay = orders.closeByNumber(nr);
        } else if (option == 2) {
            std::string fn = readTextInput(std::cin, "First name: ");
            std::string ln = readTextInput(std::cin, "Last name: ");
            if (orders.countOrdersByName(fn, ln) > 1) {
                throw std::runtime_error("Multiple open orders found for this name. Use customer number.");
            }
            freedBay = orders.closeByName(fn, ln);
        } else {
            throw std::invalid_argument("Invalid selection.");
        }

        if (freedBay == -1) {
            throw std::runtime_error("No matching open repair order found.");
        }

        orders.saveToFile(fileName);
        std::cout << "Bicycle handed back. Bay " << freedBay << " is free again.\n";
    }

    void showOpenOrders() const {
        orders.printAllOrders();
    }
};

int main() {
    try {
        Workshop shop("repairs.txt");
        int choice = -1;

        while (choice != 0) {
            std::cout << "\n=== Bicycle Workshop ===\n"
                      << "1. Register new customer\n"
                      << "2. Display all customers\n"
                      << "3. Create repair order\n"
                      << "4. Hand back bicycle\n"
                      << "5. Display open repair orders\n"
                      << "0. Exit\n";

            try {
                choice = readIntInput(std::cin, "Menu choice: ");
                switch (choice) {
                    case 1: shop.addCustomer(); break;
                    case 2: shop.showCustomers(); break;
                    case 3: shop.createOrder(); break;
                    case 4: shop.handBackBike(); break;
                    case 5: shop.showOpenOrders(); break;
                    case 0: std::cout << "Program terminated.\n"; break;
                    default: std::cout << "Invalid menu option.\n"; break;
                }
            } catch (const std::exception& e) {
                std::cout << "Error: " << e.what() << "\n";
            }
        }
    } catch (const std::exception& e) {
        std::cerr << "Fatal error: " << e.what() << "\n";
        return 1;
    }

    return 0;
}
