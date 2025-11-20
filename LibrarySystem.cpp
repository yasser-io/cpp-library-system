#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <iomanip>

using namespace std;

class Book {
private:
    string bookId;
    string title;
    string author;
    int publicationYear;
    double price;

public:
    Book(string id = "", string t = "", string a = "", int year = 0, double p = 0.0) 
        : bookId(id), title(t), author(a), publicationYear(year), price(p) {}
    
    string getBookId() const { return bookId; }
    string getTitle() const { return title; }
    string getAuthor() const { return author; }
    int getPublicationYear() const { return publicationYear; }
    double getPrice() const { return price; }
    
    void setBookId(string id) { bookId = id; }
    void setTitle(string t) { title = t; }
    void setAuthor(string a) { author = a; }
    void setPublicationYear(int year) { publicationYear = year; }
    void setPrice(double p) { price = p; }
    
    void displayInfo() const {
        cout << "Book ID: " << bookId << endl;
        cout << "Title: " << title << endl;
        cout << "Author: " << author << endl;
        cout << "Year: " << publicationYear << endl;
        cout << "Price: $" << price << endl;
        cout << "------------------------" << endl;
    }
    
    bool matchesSearch(const string& searchTerm) const {
        string lowerSearch = searchTerm;
        string lowerTitle = title;
        string lowerAuthor = author;
        
        transform(lowerSearch.begin(), lowerSearch.end(), lowerSearch.begin(), ::tolower);
        transform(lowerTitle.begin(), lowerTitle.end(), lowerTitle.begin(), ::tolower);
        transform(lowerAuthor.begin(), lowerAuthor.end(), lowerAuthor.begin(), ::tolower);
        
        return (lowerTitle.find(lowerSearch) != string::npos || 
                lowerAuthor.find(lowerSearch) != string::npos);
    }
};

class Library {
private:
    vector<Book> books;

public:
    void addBook(const Book& book) {
        books.push_back(book);
    }
    
    void displayAllBooks() const {
        if(books.empty()) {
            cout << "Library is empty!" << endl;
            return;
        }
        
        cout << "\n=== All Books in Library ===" << endl;
        for(const auto& book : books) {
            book.displayInfo();
        }
    }
    
    void searchBooks(const string& searchTerm) const {
        if(books.empty()) {
            cout << "Library is empty!" << endl;
            return;
        }
        
        cout << "\n=== Search Results ===" << endl;
        bool found = false;
        
        for(const auto& book : books) {
            if(book.matchesSearch(searchTerm)) {
                book.displayInfo();
                found = true;
            }
        }
        
        if(!found) {
            cout << "No books found matching your search." << endl;
        }
    }
    
    void deleteBook(const string& bookId) {
        auto it = find_if(books.begin(), books.end(), 
                         [&bookId](const Book& book) { 
                             return book.getBookId() == bookId; 
                         });
        
        if(it != books.end()) {
            books.erase(it);
            cout << "Book deleted successfully!" << endl;
        } else {
            cout << "Book not found!" << endl;
        }
    }
    
    void displayStatistics() const {
        cout << "\n=== Library Statistics ===" << endl;
        cout << "Total Books: " << getTotalBooks() << endl;
        cout << "Total Value: $" << fixed << setprecision(2) << getTotalValue() << endl;
        
        if(!books.empty()) {
            Book expensiveBook = getMostExpensiveBook();
            cout << "Most Expensive Book: " << expensiveBook.getTitle() << " ($" 
                 << expensiveBook.getPrice() << ")" << endl;
        }
    }
    
    int getTotalBooks() const {
        return books.size();
    }
    
    double getTotalValue() const {
        double total = 0.0;
        for(const auto& book : books) {
            total += book.getPrice();
        }
        return total;
    }
    
    Book getMostExpensiveBook() const {
        if(books.empty()) {
            return Book();
        }
        
        return *max_element(books.begin(), books.end(),
                           [](const Book& a, const Book& b) {
                               return a.getPrice() < b.getPrice();
                           });
    }
    
    Book* findBookById(const string& bookId) {
        for(auto& book : books) {
            if(book.getBookId() == bookId) {
                return &book;
            }
        }
        return nullptr;
    }
};

void displayMenu() {
    cout << "\n=== Library Management System ===" << endl;
    cout << "1. Add Book" << endl;
    cout << "2. Display All Books" << endl;
    cout << "3. Search Book" << endl;
    cout << "4. Delete Book" << endl;
    cout << "5. Library Statistics" << endl;
    cout << "6. Exit" << endl;
    cout << "Enter choice: ";
}

int main() {
    Library library;
    int choice;
    
    library.addBook(Book("101", "Learn C++ Programming", "John Smith", 2023, 29.99));
    library.addBook(Book("102", "Data Structures", "Maria Garcia", 2022, 35.50));
    library.addBook(Book("103", "Algorithms Guide", "David Lee", 2024, 42.00));
    
    do {
        displayMenu();
        cin >> choice;
        cin.ignore();
        
        switch(choice) {
            case 1: {
                string id, title, author;
                int year;
                double price;
                
                cout << "Book ID: ";
                getline(cin, id);
                cout << "Book Title: ";
                getline(cin, title);
                cout << "Author: ";
                getline(cin, author);
                cout << "Publication Year: ";
                cin >> year;
                cout << "Price: ";
                cin >> price;
                
                library.addBook(Book(id, title, author, year, price));
                cout << "Book added successfully!" << endl;
                break;
            }
            
            case 2:
                library.displayAllBooks();
                break;
                
            case 3: {
                string searchTerm;
                cout << "Enter search term (title or author): ";
                getline(cin, searchTerm);
                library.searchBooks(searchTerm);
                break;
            }
            
            case 4: {
                string bookId;
                cout << "Enter Book ID to delete: ";
                getline(cin, bookId);
                library.deleteBook(bookId);
                break;
            }
            
            case 5:
                library.displayStatistics();
                break;
                
            case 6:
                cout << "Thank you for using the system. Goodbye!" << endl;
                break;
                
            default:
                cout << "Invalid choice! Please try again." << endl;
        }
    } while(choice != 6);
    
    return 0;
}
