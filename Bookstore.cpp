#include <iostream>
#include <string>
#include <algorithm>
#include <vector>

using namespace std;

struct Book {
    long long isbn;
    string title;
    string author;
    
    Book(long long i = 0, string t = "", string a = "")
        : isbn(i), title(t), author(a) {}
};

struct AVLNode {
    Book book;
    AVLNode* left;
    AVLNode* right;
    int height;
    
    AVLNode(Book b) : book(b), left(nullptr), right(nullptr), height(1) {}
};

class Bookstore {
private:
    AVLNode* root;
    
    // Get height of a node
    int getHeight(AVLNode* node) {
        return node ? node->height : 0;
    }
    
    // Get balance factor
    int getBalance(AVLNode* node) {
        return node ? (getHeight(node->left) - getHeight(node->right)) : 0;
    }
    
    // Update node height
    void updateHeight(AVLNode* node) {
        if (node) {
            node->height = 1 + max(getHeight(node->left), getHeight(node->right));
        }
    }
    
    // Right rotation
    AVLNode* rotateRight(AVLNode* oldRoot) {
        AVLNode* newRoot = oldRoot->left;
        AVLNode* subtree = newRoot->right;
        
        newRoot->right = oldRoot;
        oldRoot->left = subtree;
        
        updateHeight(oldRoot);
        updateHeight(newRoot);
        
        return newRoot;
    }
    
    // Left rotation
    AVLNode* rotateLeft(AVLNode* oldRoot) {
        AVLNode* newRoot = oldRoot->right;
        AVLNode* subtree = newRoot->left;
        
        newRoot->left = oldRoot;
        oldRoot->right = subtree;
        
        updateHeight(oldRoot);
        updateHeight(newRoot);
        
        return newRoot;
    }
    
    // Insert helper (recursive)
    AVLNode* insert(AVLNode* node, Book book) {
        if (!node) {
            return new AVLNode(book);
        }
        
        if (book.isbn < node->book.isbn) {
            node->left = insert(node->left, book);
        } else if (book.isbn > node->book.isbn) {
            node->right = insert(node->right, book);
        } else {
            // Duplicate ISBN - update book details
            node->book = book;
            return node;
        }
        
        updateHeight(node);
        
        // Get balance factor
        int balance = getBalance(node);
        
        // Left-Left case
        if (balance > 1 && book.isbn < node->left->book.isbn) {
            return rotateRight(node);
        }
        
        // Right-Right case
        if (balance < -1 && book.isbn > node->right->book.isbn) {
            return rotateLeft(node);
        }
        
        // Left-Right case
        if (balance > 1 && book.isbn > node->left->book.isbn) {
            node->left = rotateLeft(node->left);
            return rotateRight(node);
        }
        
        // Right-Left case
        if (balance < -1 && book.isbn < node->right->book.isbn) {
            node->right = rotateRight(node->right);
            return rotateLeft(node);
        }
        
        return node;
    }
    
    // Find minimum node in subtree
    AVLNode* findMin(AVLNode* node) {
        while (node->left) {
            node = node->left;
        }
        return node;
    }
    
    // Remove helper (recursive)
    AVLNode* remove(AVLNode* node, long long isbn) {
        if (!node) {
            return nullptr;
        }
        
        if (isbn < node->book.isbn) {
            node->left = remove(node->left, isbn);
        } else if (isbn > node->book.isbn) {
            node->right = remove(node->right, isbn);
        } else {
            // Node found - remove it
            
            // Case 1: No children
            if (!node->left && !node->right) {
                delete node;
                return nullptr;
            }
            
            // Case 2: One child
            if (!node->left) {
                AVLNode* temp = node->right;
                delete node;
                return temp;
            }
            if (!node->right) {
                AVLNode* temp = node->left;
                delete node;
                return temp;
            }
            
            // Case 3: Two children
            AVLNode* minNode = findMin(node->right);
            node->book = minNode->book;
            node->right = remove(node->right, minNode->book.isbn);
        }
        
        if (!node) return nullptr;
        
        updateHeight(node);
        
        // Rebalance after deletion
        int balance = getBalance(node);
        
        // Left-Left case
        if (balance > 1 && getBalance(node->left) >= 0) {
            return rotateRight(node);
        }
        
        // Left-Right case
        if (balance > 1 && getBalance(node->left) < 0) {
            node->left = rotateLeft(node->left);
            return rotateRight(node);
        }
        
        // Right-Right case
        if (balance < -1 && getBalance(node->right) <= 0) {
            return rotateLeft(node);
        }
        
        // Right-Left case
        if (balance < -1 && getBalance(node->right) > 0) {
            node->right = rotateRight(node->right);
            return rotateLeft(node);
        }
        
        return node;
    }
    
    // Search helper (recursive)
    AVLNode* search(AVLNode* node, long long isbn) {
        if (!node) {
            return nullptr;
        }
        
        if (isbn < node->book.isbn) {
            return search(node->left, isbn);
        } else if (isbn > node->book.isbn) {
            return search(node->right, isbn);
        } else {
            return node;
        }
    }
    
    // Inorder traversal (sorted)
    void inorderTraversal(AVLNode* node) {
        if (!node) return;
        
        inorderTraversal(node->left);
        cout << "  ISBN: " << node->book.isbn << " | Title: " << node->book.title 
             << " | Author: " << node->book.author << endl;
        inorderTraversal(node->right);
    }
    
    // Range search helper (recursive)
    void rangeSearch(AVLNode* node, long long minISBN, long long maxISBN, vector<Book>& results) {
        if (!node) return;
        
        // Search left subtree if min is in left range
        if (minISBN < node->book.isbn) {
            rangeSearch(node->left, minISBN, maxISBN, results);
        }
        
        // Check if current node is in range
        if (node->book.isbn >= minISBN && node->book.isbn <= maxISBN) {
            results.push_back(node->book);
        }
        
        // Search right subtree if max is in right range
        if (maxISBN > node->book.isbn) {
            rangeSearch(node->right, minISBN, maxISBN, results);
        }
    }
    
    // Cleanup helper
    void cleanup(AVLNode* node) {
        if (!node) return;
        cleanup(node->left);
        cleanup(node->right);
        delete node;
    }
    
public:
    Bookstore() : root(nullptr) {}
    
    ~Bookstore() {
        cleanup(root);
    }
    
    // Add a book
    void addBook(long long isbn, string title, string author) {
        if (isbn <= 0) {
            cout << "ERROR: ISBN must be positive!" << endl;
            return;
        }
        if (title.empty() || author.empty()) {
            cout << "ERROR: Title and author cannot be empty!" << endl;
            return;
        }
        
        // Check if book with same ISBN already exists
        AVLNode* existing = search(root, isbn);
        if (existing) {
            cout << "Book has modified!" << endl;
        } else {
            cout << "Book added successfully!" << endl;
        }
        
        Book book(isbn, title, author);
        root = insert(root, book);
    }
    
    // Remove a book
    void removeBook(long long isbn) {
        if (isbn <= 0) {
            cout << "ERROR: Invalid ISBN!" << endl;
            return;
        }
        
        AVLNode* found = search(root, isbn);
        if (!found) {
            cout << "ERROR: Book with ISBN " << isbn << " not found!" << endl;
            return;
        }
        
        root = remove(root, isbn);
        cout << "Book removed successfully!" << endl;
    }
    
    // Search for a book
    void findBook(long long isbn) {
        if (isbn <= 0) {
            cout << "ERROR: Invalid ISBN!" << endl;
            return;
        }
        
        AVLNode* found = search(root, isbn);
        if (!found) {
            cout << "ERROR: Book with ISBN " << isbn << " not found!" << endl;
            return;
        }
        
        cout << "\n===== BOOK FOUND =====" << endl;
        cout << "ISBN: " << found->book.isbn << endl;
        cout << "Title: " << found->book.title << endl;
        cout << "Author: " << found->book.author << endl;
        cout << "=====================\n" << endl;
    }
    
    // Display all books (sorted)
    void displayAllBooks() {
        if (!root) {
            cout << "Bookshelf is empty!" << endl;
            return;
        }
        
        cout << "\n===== ALL BOOKS (SORTED BY ISBN) =====" << endl;
        inorderTraversal(root);
        cout << "=====================================\n" << endl;
    }
    
    // Display books in range
    void displayBooksInRange(long long minISBN, long long maxISBN) {
        if (minISBN > maxISBN) {
            cout << "ERROR: Min ISBN cannot be greater than Max ISBN!" << endl;
            return;
        }
        if (minISBN <= 0 || maxISBN <= 0) {
            cout << "ERROR: ISBN values must be positive!" << endl;
            return;
        }
        
        vector<Book> results;
        rangeSearch(root, minISBN, maxISBN, results);
        
        if (results.empty()) {
            cout << "No books found in range [" << minISBN << " - " << maxISBN << "]" << endl;
            return;
        }
        
        cout << "\n===== BOOKS IN RANGE [" << minISBN << " - " << maxISBN << "] =====" << endl;
        for (const auto& book : results) {
            cout << "  ISBN: " << book.isbn << " | Title: " << book.title 
                 << " | Author: " << book.author << endl;
        }
        cout << "===========================================\n" << endl;
    }
};

int main() {
    Bookstore store;
    
    cout << "===== ONLINE BOOKSTORE (AVL TREE) =====" << endl << endl;
    
    int choice;
    long long isbn, minISBN, maxISBN;
    string title, author;
    
    while (true) {
        try {
            cout << "\n===== MENU =====" << endl;
            cout << "1. Add a book" << endl;
            cout << "2. Remove a book" << endl;
            cout << "3. Search for a book" << endl;
            cout << "4. Display all books (sorted by ISBN)" << endl;
            cout << "5. Display books in ISBN range" << endl;
            cout << "6. Exit" << endl;
            cout << "Enter your choice (1-6): ";
            
            if (!(cin >> choice)) {
                cin.clear();
                cin.ignore(10000, '\n');
                cout << "ERROR: Invalid input! Please enter a number between 1 and 6." << endl;
                continue;
            }
            cin.ignore();
            
            if (choice < 1 || choice > 6) {
                cout << "ERROR: Choice must be between 1 and 6. Please try again." << endl;
                continue;
            }
            
            switch(choice) {
                case 1: {
                    cout << "Enter ISBN: ";
                    if (!(cin >> isbn)) {
                        cin.clear();
                        cin.ignore(10000, '\n');
                        cout << "ERROR: Invalid ISBN format!" << endl;
                        break;
                    }
                    cin.ignore();
                    
                    cout << "Enter title: ";
                    getline(cin, title);
                    
                    cout << "Enter author: ";
                    getline(cin, author);
                    
                    store.addBook(isbn, title, author);
                    break;
                }
                case 2: {
                    cout << "Enter ISBN to remove: ";
                    if (!(cin >> isbn)) {
                        cin.clear();
                        cin.ignore(10000, '\n');
                        cout << "ERROR: Invalid ISBN format!" << endl;
                        break;
                    }
                    cin.ignore();
                    
                    store.removeBook(isbn);
                    break;
                }
                case 3: {
                    cout << "Enter ISBN to search: ";
                    if (!(cin >> isbn)) {
                        cin.clear();
                        cin.ignore(10000, '\n');
                        cout << "ERROR: Invalid ISBN format!" << endl;
                        break;
                    }
                    cin.ignore();
                    
                    store.findBook(isbn);
                    break;
                }
                case 4: {
                    store.displayAllBooks();
                    break;
                }
                case 5: {
                    cout << "Enter minimum ISBN: ";
                    if (!(cin >> minISBN)) {
                        cin.clear();
                        cin.ignore(10000, '\n');
                        cout << "ERROR: Invalid ISBN format!" << endl;
                        break;
                    }
                    
                    cout << "Enter maximum ISBN: ";
                    if (!(cin >> maxISBN)) {
                        cin.clear();
                        cin.ignore(10000, '\n');
                        cout << "ERROR: Invalid ISBN format!" << endl;
                        break;
                    }
                    cin.ignore();
                    
                    store.displayBooksInRange(minISBN, maxISBN);
                    break;
                }
                case 6: {
                    cout << "Thank you for using Online Bookstore!" << endl;
                    return 0;
                }
            }
        } catch (const exception& e) {
            cout << "ERROR: An unexpected error occurred: " << e.what() << endl;
            cin.clear();
            cin.ignore(10000, '\n');
        }
    }
    
    return 0;
}
