#include <iostream>
#include <iomanip>
#include <cstdlib>
#include <string>
using namespace std;

class Book {
public:
    string bookCode, bookName, authorName;
    double price;
};

class BookShop {
public:
    BookShop(); // Constructor to initialize with initial books
    void checkStatus();
    void controlPanel();
    void addBooks();
    void searchBooks();
    void updateBooks();
    void displayBooks();
    void deleteBooks();
    void report();
    void logo();
private:
    Book books[20];
    int bookCount;
    void initializeBooks(); // Method to initialize books
    int findBookByCode(const string& bookCode);
};

BookShop::BookShop() : bookCount(0) { // Constructor definition
    initializeBooks();
}

// Global variables for customer functions
string book1[4] = { "001", "Harry Potter and the Philosopher's Stone", "J. K. Rowling", "RM 59.90" };
const double priceBook1 = 59.90;
string book2[4] = { "002", "Sapiens: A Brief History of Humankind", "Yuval Noah Harari", "RM 19.00" };
const double priceBook2 = 19.00;
string book3[4] = { "003", "Thus Spoke Zarathustra", "Friedrich Nietzsche", "RM 57.95" };
const double priceBook3 = 57.95;

double purchase = 0, payAbleAmount = 0, paymentAmount;
int orderCount = 0, qty, customer = 0, Book1Qty = 0, Book2Qty = 0, Book3Qty = 0, AllQty, invoiceNum = 0;
int ttlBook1Qty = 0, ttlBook2Qty = 0, ttlBook3Qty = 0;
char membership, itemNum;
string payMethod;

/* Function prototypes for customer operations */
void bookList();
void orderPlcmt();
void orderList();
double calc_tax(double purchase);
double calc_serviceChrg(double purchase);
double calc_discount(double tax, double serviceCharge, char membership);
void purchaseList();
void receipt();
void payment();

void BookShop::initializeBooks() {
    // Example of initializing with some books
    books[0] = { "001", "Harry Potter and the Philosopher's Stone", "J. K. Rowling",  59.90 };
    books[1] = { "002", "Sapiens: A Brief History of Humankind", "Yuval Noah Harari",  19.00 };
    books[2] = { "003", "Thus Spoke Zarathustra", "Friedrich Nietzsche", 57.95 };
    bookCount = 3; // Update bookCount to reflect the number of initial books
}

void BookShop::checkStatus() {
    invoiceNum = rand() % 9000 + 1000; // Random number between 1000-9999
    char back{};
    string status, password;
    do {
        if (back == 'y') {
            system("CLS");
        }
        cout << "Are you a staff or user? (staff/user)\n";
        getline(cin, status);
        if (status == "staff") {
            system("cls"); // or system("clear") for Unix-based systems
            char staffChoice;
            do {
                cout << "Please enter password >"; getline(cin, password);
                cout << "\nIncorrect password.Please enter again.\n";
            } while (password != "admin");
            system("CLS");
            do {
                controlPanel();
                cout << "Enter your choice here: ";
                cin >> staffChoice;

                switch (staffChoice) {
                case '1':
                    addBooks();
                    break;
                case '2':
                    searchBooks();
                    break;
                case '3':
                    updateBooks();
                    break;
                case '4':
                    system("CLS");
                    displayBooks();
                    break;
                case '5':
                    deleteBooks();
                    break;
                case '6':
                    system("CLS");
                    report();
                    break;
                case '7':
                    cout << "\nDo you want to return? (Y = Yes or N = No)" << endl;
                    cin >> back;
                    system("CLS");
                    while (back != 'Y' && back != 'y' && back != 'N' && back != 'n') {
                        cout << "\nInvalid Input. Please enter Y = Yes or N = No" << endl;
                        cout << "\nDo you want to return ? (Y = Yes or N = No)" << endl;
                        cin >> back;
                    }
                    if (back == 'N' || back == 'n') {
                        cout << "Thanks for using our system! " << endl;
                    }
                    break;
                default:
                    cout << "Invalid choice. Please try again." << endl;
                    break;
                }
            } while (staffChoice != '7');
        }
        else if (status == "user") {
            char cont = 'Y';
            system("CLS");
            do {
                customer++;
                orderCount = 0; // Reset order count
                Book1Qty = 0; // Reset quantities
                Book2Qty = 0;
                Book3Qty = 0;
                AllQty = 0;
                paymentAmount = 0;

                logo();
                cout << "\nWelcome to Wisdom BookShop!" << endl;
                cout << "\nCustomer " << customer << endl;
                cout << "There are some functions here to help you while using this bookshop system." << endl;
                char action;
                do {
                    // Output main menu
                    cout << "\nMain Menu: \n1 | Book List \n2 | Order Placement \n3 | Order List \n4 | Payment \n5 | Exit";
                    cout << "\nEnter number 1 to 5 to choose an action: ";
                    cin >> action;

                    // Check value of action 
                    switch (action) {
                    case '1':
                        system("CLS");
                        bookList();
                        break;
                    case '2':
                        system("CLS");
                        bookList();
                        orderPlcmt();
                        system("CLS");
                        break;
                    case '3':
                        char confirm;
                        system("CLS");
                        cout << "\nOrder List: " << endl;
                        orderList();
                        do {
                            cout << "\nAny add on or edit orders? (A = add, E = edit, N = no): ";
                            cin >> confirm;
                            if (confirm != 'A' && confirm != 'a' && confirm != 'E' && confirm != 'e' && confirm != 'N' && confirm != 'n') {
                                cout << "\nInvalid Input. Please enter A = add, E = edit, N = no" << endl;
                            }
                            if (confirm == 'A' || confirm == 'a' || confirm == 'E' || confirm == 'e') {
                                orderPlcmt();
                            }
                        } while (confirm != 'A' && confirm != 'a' && confirm != 'E' && confirm != 'e' && confirm != 'N' && confirm != 'n');
                        system("CLS");
                        break;

                    case '4':
                        system("CLS");
                        if (Book1Qty > 0 || Book2Qty > 0 || Book3Qty > 0) {
                            payment();
                            cout << "\nContinue to next Customer (Y/N) ? > ";
                            cin >> cont;
                            system("CLS");

                            while (cont != 'Y' && cont != 'y' && cont != 'N' && cont != 'n') {
                                cout << "Invalid input. Please input Y or N" << endl;
                                cout << "Continue to next Customer (Y/N) ? > ";
                                cin >> cont;
                                system("CLS");
                            }
                            if (cont == 'N' || cont == 'n') {
                                cout << "\nDo you want to return? (Y = Yes or N = No)" << endl;
                                cin >> back;
                                system("CLS");
                                while (back != 'Y' && back != 'y' && back != 'N' && back != 'n') {
                                    cout << "\nInvalid Input. Please enter Y = Yes or N = No" << endl;
                                    cout << "\nDo you want to return? (Y = Yes or N = No)" << endl;
                                    cin >> back;
                                }
                                if (back == 'N' || back == 'n') {
                                    cout << "Thanks for using our system! " << endl;
                                    action = '5';
                                }
                                else if (back == 'Y' || back == 'y') {
                                    action = '5';
                                }
                            }
                            if (cont == 'Y' || cont == 'y') {
                                action = '5';
                            }
                        }
                        else {
                            cout << "You haven't placed any orders yet!" << endl;
                        }
                        break;
                    case '5':
                        if (AllQty == 0 && paymentAmount == 0) {
                            cout << "\nDo you want to return? (Y = Yes or N = No)" << endl;
                            cin >> back;
                            system("CLS");
                            while (back != 'Y' && back != 'y' && back != 'N' && back != 'n') {
                                cout << "\nInvalid Input. Please enter Y = Yes or N = No" << endl;
                                cout << "\nDo you want to return? (Y = Yes or N = No)" << endl;
                                cin >> back;
                            }
                            if (back == 'N' || back == 'n') {
                                cout << "Thanks for using our system! " << endl;
                                cont = 'N';
                            }
                            else if (back == 'Y' || back == 'y') {
                                cont = 'N';
                            }

                        }
                        else if (AllQty > 0 && paymentAmount == 0) {
                            cout << "\nPlease proceed to the payment\n\n";
                            action = '4';
                        }
                        break;
                    default:
                        cout << "\nPlease enter number 1 to 5 ! " << endl;

                    }
                } while (action != '5');
            } while (cont == 'Y' || cont == 'y');
        }
        else {
            cout << "\n\nInvalid input. Please input 'staff' or 'user'\n" << endl;
        }
    } while (status != "staff" && status != "user" || back == 'Y' || back == 'y');
}

void BookShop::logo() {
    cout << R"(
 __        ___         _                   ____              _     ____  _                 
 \ \      / (_)___  __| | ___  _ __ ___   | __ )  ___   ___ | | __/ ___|| |__   ___  _ __  
  \ \ /\ / /| / __|/ _` |/ _ \| '_ ` _ \  |  _ \ / _ \ / _ \| |/ /\___ \| '_ \ / _ \| '_ \ 
   \ V  V / | \__ \ (_| | (_) | | | | | | | |_) | (_) | (_) |   <  ___) | | | | (_) | |_) |
    \_/\_/  |_|___/\__,_|\___/|_| |_| |_| |____/ \___/ \___/|_|\_\|____/|_| |_|\___/| .__/ 
                                                                                    |_|                                                                                                                                               
)";
}
void BookShop::controlPanel() {
    logo();
    cout << "\nWelcome to Wisdom Bookshop" << endl;
    cout << "There are some functions here to help you while using this bookshop system." << endl;
    cout << "\n 1. ADD BOOK " << endl;
    cout << " 2. SEARCH BOOK" << endl;
    cout << " 3. UPDATE BOOK" << endl;
    cout << " 4. DISPLAY BOOK" << endl;
    cout << " 5. DELETE BOOK" << endl;
    cout << " 6. REPORT" << endl;
    cout << " 7. EXIT" << endl;
}

void BookShop::addBooks() {
    if (bookCount < 20) {
        cin.ignore();
        cout << "Enter book code: ";
        getline(cin, books[bookCount].bookCode);
        cout << "Enter book name: ";
        getline(cin, books[bookCount].bookName);
        cout << "Enter author name: ";
        getline(cin, books[bookCount].authorName);
        cout << "Enter price: RM ";
        cin >> books[bookCount].price;
        cin.ignore();
        bookCount++;
        system("CLS");
        cout << "Book added successfully." << endl;
    }
    else {
        cout << "Book storage is full!" << endl;
    }
}

// Find a book by its code and return its index in the books array
int BookShop::findBookByCode(const string& bookCode) {
    for (int i = 0; i < bookCount; i++) {
        if (books[i].bookCode == bookCode) {
            return i;   // Return the index of book if found
        }
    }
    return -1;  // Return -1 if no book with the given code
}

// Search for a book by its code and display details if found
// Ask user to input the book code and call findBookBycode function
void BookShop::searchBooks() {
    string code;
    cin.ignore();   // Clear the input buffer 
    cout << "Enter book code to search: ";
    getline(cin, code);
    int index = findBookByCode(code);   // Find the index of book with given code
    if (index != -1) {  // If the book is exist
        system("CLS");
        cout << "Book Code: " << books[index].bookCode << endl; // Print out book details
        cout << "Book Name: " << books[index].bookName << endl;
        cout << "Author Name: " << books[index].authorName << endl;
        cout << "Price: RM " << books[index].price << endl;
    }
    else {
        cout << "Book not found!" << endl;
    }
}

void BookShop::updateBooks() {
    string code;
    cin.ignore();
    cout << "Enter book code to update: ";
    getline(cin, code);
    int index = findBookByCode(code);
    if (index != -1) {
        cout << "Enter new book code: ";
        getline(cin, books[index].bookCode);
        cout << "Enter new book name: ";
        getline(cin, books[index].bookName);
        cout << "Enter new author name: ";
        getline(cin, books[index].authorName);
        cout << "Enter new price: RM ";
        cin >> books[index].price;
        cin.ignore();
        cout << "Book updated successfully." << endl;
    }
    else {
        cout << "No such book in book storage." << endl;
    }
}

void BookShop::displayBooks() {
    if (bookCount != 0) {
        cout << "Displaying " << bookCount << " books:" << endl;
        cout << left << setfill(' ') << setw(10) << "Book Code"
            << setw(35) << "Book Name"
            << setw(25) << "Author Name"
            << right << setw(10) << "\t   Price(RM)" << endl;
        cout << setfill('-') << setw(80) << "-" << endl;
        for (int i = 0; i < bookCount; i++) {
            cout << setfill(' ') << left << setw(10) << books[i].bookCode
                << setw(35) << books[i].bookName.substr(0, 33)  // Limit book name to 33 characters
                << setw(25) << books[i].authorName.substr(0, 23)  // Limit author name to 23 characters
                << right << setw(10) << fixed << setprecision(2) << books[i].price << endl;
        }
    }
    else {
        cout << "Book storage is empty. Please insert some books!" << endl;
    }
}

// Delete a book by its code from books array
// Ask the user to input the book code and call findBookByCode
void BookShop::deleteBooks() {
    string code;
    cin.ignore();
    cout << "Enter book code to delete: ";
    getline(cin, code);
    int index = findBookByCode(code);
    if (index != -1) {  // If book is found
        // Shift books after the found index to left by one position
        for (int i = index; i < bookCount - 1; i++) {
            books[i] = books[i + 1];    // Shift book at i + 1 to position i
        }
        bookCount--;
        system("CLS");
        cout << "Book deleted successfully!" << endl;
    }
    else {
        cout << "Book not found!" << endl;
    }
}

void BookShop::report() {
    char selection;
    do {
        cout << "REPORTS:" << endl;
        cout << "1. DAILY REPORT" << endl;
        cout << "2. MONTHLY REPORT" << endl;
        cout << "3. YEARLY REPORT" << endl;
        cout << "4. BACK" << endl;
        cout << "Enter your choice here: "; cin >> selection;
        switch (selection) {
        case '1':
            system("CLS");
            cout << "DAILY REPORT" << endl;

            cout << setfill(' ') << left << setw(12) << "Book Code"
                << left << setw(45) << "Title"
                << left << setw(20) << "Unit Price"
                << left << setw(15) << "Total Amount" << "Total Price" << endl;

            cout << left << setw(12) << "---------" << left << setw(45) << "---------"
                << left << setw(20) << "---------" << left << setw(15) << "---------" << "--------" << endl;
            cout << left << setw(12) << book1[0] << left << setw(45) << book1[1]
                << left << setw(20) << book1[3] << left << setw(15) << ttlBook1Qty
                << "RM " << fixed << setprecision(2) << priceBook1 * ttlBook1Qty << endl;
            cout << left << setw(12) << book2[0] << left << setw(45) << book2[1]
                << left << setw(20) << book2[3] << left << setw(15) << ttlBook2Qty
                << "RM " << fixed << setprecision(2) << priceBook2 * ttlBook2Qty << endl;
            cout << left << setw(12) << book3[0] << left << setw(45) << book3[1]
                << left << setw(20) << book3[3] << left << setw(15) << ttlBook3Qty
                << "RM " << fixed << setprecision(2) << priceBook3 * ttlBook3Qty << endl;
            break;
        case '2':
            system("CLS");
            cout << "MONTHLY REPORT" << endl;
            cout << setfill(' ') << left << setw(12) << "Book Code" << left << setw(45) << "Title"
                << left << setw(12) << "Unit Price" << left << setw(15) << "Total Amount" << "Total Price" << endl;
            cout << left << setw(12) << "---------" << left << setw(45) << "---------"
                << left << setw(12) << "---------" << left << setw(15) << "---------" << "--------" << endl;
            cout << left << setw(12) << book1[0] << left << setw(45) << book1[1] << left << setw(12) << book1[3]
                << left << setw(15) << 566 + ttlBook1Qty << "RM " << fixed << setprecision(2)
                << priceBook1 * (566 + ttlBook1Qty) << endl;
            cout << left << setw(12) << book2[0] << left << setw(45) << book2[1] << left << setw(12) << book2[3]
                << left << setw(15) << 770 + ttlBook2Qty << "RM " << fixed << setprecision(2)
                << priceBook2 * (770 + ttlBook2Qty) << endl;
            cout << left << setw(12) << book3[0] << left << setw(45) << book3[1] << left << setw(12) << book3[3]
                << left << setw(15) << 476 + ttlBook3Qty << "RM " << fixed << setprecision(2)
                << priceBook3 * (476 + ttlBook3Qty) << endl;
            break;
        case '3':
            system("CLS");
            cout << "YEARLY REPORT" << endl;
            cout << setfill(' ') << left << setw(12) << "Book Code" << left << setw(45) << "Title"
                << left << setw(12) << "Unit Price" << left << setw(15) << "Total Amount" << "Total Price" << endl;
            cout << left << setw(12) << "---------" << left << setw(45) << "---------" << left << setw(12) << "---------"
                << left << setw(15) << "---------" << "--------" << endl;
            cout << left << setw(12) << book1[0] << left << setw(45) << book1[1] << left << setw(12) << book1[3]
                << left << setw(15) << 6726 + ttlBook1Qty << "RM " << fixed << setprecision(2)
                << priceBook1 * (6726 + ttlBook1Qty) << endl;
            cout << left << setw(12) << book2[0] << left << setw(45) << book2[1] << left << setw(12) << book2[3]
                << left << setw(15) << 7366 + ttlBook2Qty << "RM " << fixed << setprecision(2)
                << priceBook2 * (7366 + ttlBook2Qty) << endl;
            cout << left << setw(12) << book3[0] << left << setw(45) << book3[1] << left << setw(12) << book3[3]
                << left << setw(15) << 6290 + ttlBook3Qty << "RM " << fixed << setprecision(2)
                << priceBook3 * (6290 + ttlBook3Qty) << endl;
            break;
        case '4':
            system("CLS");
            break;
        default:
            cout << "Invalid input. Please enter number 1 to 4" << endl;
        }
    } while (selection != '4');
}

void dailyTransCount() {
    ttlBook1Qty += Book1Qty;
    ttlBook2Qty += Book2Qty;
    ttlBook3Qty += Book3Qty;
}

void bookList() {
    cout << left << setw(15) << setfill(' ') << "Book Code"     // 15 characters for Book Code
        << setw(45) << "Book Title"            // 45 characters for Book Title
        << setw(30) << "Author"                // 30 characters for Author
        << right << setw(10) << "Price"    // 10 characters for Price, right-aligned
        << endl;
    cout << setfill(' ') << left << setw(15) << book1[0]
        << setw(45) << book1[1]
        << setw(30) << book1[2]
        << right << setw(13) << book1[3] << endl;

    cout << left << setw(15) << book2[0]
        << setw(45) << book2[1]
        << setw(30) << book2[2]
        << right << setw(13) << book2[3] << endl;

    cout << left << setw(15) << book3[0]
        << setw(45) << book3[1]
        << setw(30) << book3[2]
        << right << setw(13) << book3[3] << endl;
}

void orderPlcmt() {
    char confirm;
    do {
        do {
            orderCount++; // Increment order count
            cout << "\nOrder " << orderCount;

            // Get quantity user wants to purchase
            do {
                cout << "\nBook Code (1,2,3) :  ";
                cin >> itemNum;
                switch (itemNum) {
                case '1':
                    cout << "Quantity: "; cin >> qty;
                    Book1Qty += qty;// Accumulate quantities for the book
                    break;
                case '2':
                    cout << "Quantity: "; cin >> qty;
                    Book2Qty += qty;
                    break;
                case '3':
                    cout << "Quantity: "; cin >> qty;
                    Book3Qty += qty;
                    break;
                default:
                    cout << "Invalid Input. Please enter a valid book code " << endl;
                }
            } while (itemNum < '1' || itemNum > '3');
            do {
                cout << "Any add on or edit orders? (A = add, E = edit, N = no): ";
                cin >> confirm;
                if (confirm != 'A' && confirm != 'a' && confirm != 'E' && confirm != 'e' && confirm != 'N' && confirm != 'n') {
                    cout << "\nInvalid Input. Please enter A = add, E = edit, N = no" << endl;
                }
            } while (confirm != 'A' && confirm != 'a' && confirm != 'E' && confirm != 'e' && confirm != 'N' && confirm != 'n');
        } while (confirm == 'A' || confirm == 'a');

        do {
            if (confirm == 'E' || confirm == 'e') {
                // get qty user want to purchase
                do {
                    cout << "\nBook Code (1,2,3) :  "; cin >> itemNum;
                    switch (itemNum) {
                    case '1':
                        if (Book1Qty >= 1) {
                            cout << "New Quantity: "; cin >> Book1Qty;// Accumulate quantities for the book
                            break;
                        }
                        else {
                            cout << "Item not found in order" << endl;
                            break;
                        }
                    case '2':
                        if (Book2Qty >= 1) {
                            cout << "New Quantity: "; cin >> Book2Qty;
                            break;
                        }
                        else {
                            cout << "Item not found in order" << endl;
                            break;
                        }
                    case '3':
                        if (Book3Qty >= 1) {
                            cout << "New Quantity: "; cin >> Book3Qty;
                            break;
                        }
                        else {
                            cout << "Item not found in order" << endl;
                            break;
                        }
                    default:
                        cout << "Invalid Input. Please enter a valid book code " << endl;
                    }
                } while (itemNum < '1' || itemNum > '3');
                do {
                    cout << "Any add on or edit orders? (A = add, E = edit, N = no): ";
                    cin >> confirm;
                    if (confirm != 'A' && confirm != 'a' && confirm != 'E' && confirm != 'e' && confirm != 'N' && confirm != 'n') {
                        cout << "\nInvalid Input. Please enter A = add, E = edit, N = no" << endl;
                    }
                } while (confirm != 'A' && confirm != 'a' && confirm != 'E' && confirm != 'e' && confirm != 'N' && confirm != 'n');
            }

        } while (confirm == 'E' || confirm == 'e');
    } while (confirm == 'A' || confirm == 'a');
    AllQty = Book1Qty + Book2Qty + Book3Qty;
}

void orderList() {
    int purchaseIndex = 0;
    if (Book1Qty > 0 || Book2Qty > 0 || Book3Qty > 0) {
        cout << "Order Summary: " << endl;
        cout << left << setw(3) << "No\t"
            << left << setw(44) << "Book Title"
            << left << setw(15) << "Quantity"
            << left << setw(18) << "Unit Price"
            << left << setw(18) << "Total Price" << endl;
    }
    // Only output book(s) that user ordered
    if (Book1Qty > 0) {
        purchaseIndex++;
        cout << left << setw(2) << purchaseIndex << ".\t" << setw(44) << book1[1] << setw(15) << Book1Qty
            << fixed << setprecision(2) << "RM\t" << priceBook1 << "\t     RM" << right << setw(9)
            << fixed << setprecision(2) << Book1Qty * priceBook1 << endl;
    }
    if (Book2Qty > 0) {
        purchaseIndex++;
        cout << left << setw(2) << purchaseIndex << ".\t" << setw(44) << book2[1] << setw(15) << Book2Qty
            << fixed << setprecision(2) << "RM\t" << priceBook2 << "\t     RM" << right << setw(9)
            << fixed << setprecision(2) << Book2Qty * priceBook2 << endl;
    }
    if (Book3Qty > 0) {
        purchaseIndex++;
        cout << left << setw(2) << purchaseIndex << ".\t" << setw(44) << book3[1] << setw(15) << Book3Qty
            << fixed << setprecision(2) << "RM\t" << priceBook3 << "\t     RM" << right << setw(9)
            << fixed << setprecision(2) << Book3Qty * priceBook3 << endl;
    }
    if (Book1Qty < 1 && Book2Qty < 1 && Book3Qty < 1) {
        cout << "You haven't ordered anything yet! " << endl;
    }
}

double calc_tax(double purchase) {
    return purchase * 0.06;
}

double calc_serviceChrg(double purchase) {
    return purchase * 0.1;
}

double calc_discount(double tax, double serviceCharge, char membership) {
    if (membership == 'Y' || membership == 'y') {
        return tax + serviceCharge;
    }
    else
        return 0;
}

void purchaseList() {
    double  tax = 0, discountValue = 0, serviceCharge = 0;
    // Calculate purchase
    purchase = (Book1Qty * priceBook1) + (Book2Qty * priceBook2) + (Book3Qty * priceBook3);

    // Calculate tax & service charge & discount value by calling functions
    tax = calc_tax(purchase);
    serviceCharge = calc_serviceChrg(purchase);
    discountValue = calc_discount(tax, serviceCharge, membership);

    payAbleAmount = (purchase + tax + serviceCharge) - discountValue;
    payAbleAmount = round(payAbleAmount *= 100);
    payAbleAmount /= 100;

    cout << right << setw(96) << "-----------" << endl;
    cout << left << setw(80) << "Subtotal" << right << setw(8) << " RM "
        << right << setw(8) << fixed << setprecision(2) << purchase << endl;
    cout << left << setw(80) << "Tax (6%)" << right << setw(8) << " + RM "
        << right << setw(8) << fixed << setprecision(2) << tax << endl;
    cout << left << setw(80) << "Service Charge (10%)" << right << setw(8) << " + RM "
        << right << setw(8) << fixed << setprecision(2) << serviceCharge << endl;


    // Calculate discount if have membership
    if (discountValue > 0) {
        cout << left << setw(80) << "Discount (16%)" << right << setw(8) << " - RM "
            << right << setw(8) << fixed << setprecision(2) << discountValue << endl;
    }

    cout << right << setw(96) << "-----------" << endl;
    cout << left << setw(91) << "Total items\t: " << (Book1Qty + Book2Qty + Book3Qty) << endl;
    cout << left << setw(78) << "Total payable\t: " << right << setw(8) << "RM "
        << right << setw(8) << fixed << setprecision(2) << payAbleAmount << endl;
}

void receipt() {
    cout << "\nReceipt" << endl;
    cout << "\nInvoice No: " << invoiceNum << endl;
    orderList();
    purchaseList();
    cout << "\nPayment Method\t: " << payMethod << endl;
    cout << "Payment Amount\t: RM " << paymentAmount << endl;
    cout << "Change\t\t: RM " << fixed << setprecision(2) << (paymentAmount - payAbleAmount) << endl;
}
void payment() {
    invoiceNum++;
    cout << "Do you have a membership card? (Enter Y/N) > "; cin >> membership;
    while (membership != 'Y' && membership != 'y' && membership != 'N' && membership != 'n') {
        cout << "Invalid input. Please enter Y or N" << endl;
        cout << "Do you have a membership card? (Enter Y/N) > "; cin >> membership;
    }

    cout << "\nInvoice No: " << invoiceNum << endl;
    orderList();
    purchaseList();

    // Select payment method
    char inputPayMethod;
    do {
        cout << "\nPlease select payment method\n1 | eWallet\n2 | Credit Card\n3 | Debit Card\n4 | Cash\nPayment Method > ";
        cin >> inputPayMethod;
        switch (inputPayMethod) {
        case '1':
            payMethod = "eWallet";
            break;
        case '2':
            payMethod = "Credit Card";
            break;
        case '3':
            payMethod = "Debit Card";
            break;
        case '4':
            payMethod = "Cash";
            break;
        default:
            cout << "\nInvalid input. Please enter 1 to 4" << endl;
        }
    } while (inputPayMethod < '1' || inputPayMethod > '4');

    cout << "Payment Amount: RM "; cin >> paymentAmount;
    if (paymentAmount >= payAbleAmount) {
        cout << "Payment successful. We have received RM " << paymentAmount;
    }
    else {
        while (paymentAmount < payAbleAmount) {
            cout << "Payment amount is less than total amount. " << endl;
            cout << "Payment Amount: RM ";
            cin >> paymentAmount;
        }
        cout << "Payment successful. We have received RM " << paymentAmount;
    }

    receipt();
    dailyTransCount();

    // Reset quantities after processing payment
    Book1Qty = 0;
    Book2Qty = 0;
    Book3Qty = 0;
}

int main() {
    BookShop bookshop;
    bookshop.checkStatus();
    return 0;
}

