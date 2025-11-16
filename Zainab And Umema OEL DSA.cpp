#include <iostream>
#include <sstream>
using namespace std;

string intToStr(int n) {
    stringstream ss;
    ss << n;
    return ss.str();
}

struct Book {
    int id;
    string title;
    string author;
    string isbn;
    bool isBorrowed;
    Book* next;

    Book(int id, string t, string a, string i) {
        this->id = id;
        title = t;
        author = a;
        isbn = i;
        isBorrowed = false;
        next = NULL;
    }
};

struct User {
    int id;
    string name;
    string contact;
    User* next;

    User(int i, string n, string c) {
        id = i;
        name = n;
        contact = c;
        next = NULL;
    }
};

struct StackNode {
    Book* book;
    StackNode* next;
    StackNode(Book* b) {
        book = b;
        next = NULL;
    }
};

class Stack {
private:
    StackNode* topNode;
public:
    Stack() { topNode = NULL; }

    void push(Book* b) {
        StackNode* node = new StackNode(b);
        node->next = topNode;
        topNode = node;
    }

    Book* pop() {
        if(topNode == NULL) return NULL;
        StackNode* temp = topNode;
        Book* b = temp->book;
        topNode = topNode->next;
        delete temp;
        return b;
    }

    void display() {
        if(topNode == NULL) {
            cout << "No books in stack" << endl;
            return;
        }
        StackNode* temp = topNode;
        cout << endl << "Issued Books (Stack):" << endl;
        while(temp != NULL) {
            cout << "- " << temp->book->title << " (ID: " << temp->book->id << ")" << endl;
            temp = temp->next;
        }
    }
};

struct History {
    string action;
    History* next;
    History(string a) {
        action = a;
        next = NULL;
    }
};

class Library {
private:
    Book* head;
    User* userHead;
    Stack issued;
    History* hHead;

public:
    Library() {
        head = NULL;
        userHead = NULL;
        hHead = NULL;
    }

    void addHistory(string text) {
        History* h = new History(text);
        if(hHead == NULL) {
            hHead = h;
            return;
        }
        History* temp = hHead;
        while(temp->next != NULL) temp = temp->next;
        temp->next = h;
    }

    void addBook(Book* b) {
        if(head == NULL) {
            head = b;
            return;
        }
        Book* temp = head;
        while(temp->next != NULL) temp = temp->next;
        temp->next = b;
    }

    void loadSampleBooks() {
        for(int i = 1; i <= 50; i++) {
            string t = "Book " + intToStr(i);
            string a = "Author " + intToStr(i);
            string is = "ISBN-" + intToStr(100 + i);
            Book* b = new Book(i, t, a, is);
            addBook(b);
        }
        cout << "50 Books Loaded Successfully!" << endl;
    }

    void displayBooks() {
        Book* temp = head;
        if(temp == NULL) {
            cout << "No books available!" << endl;
            return;
        }
        cout << endl << "---- BOOK LIST ----" << endl;
        while(temp != NULL) {
            cout << "ID: " << temp->id
                 << " | Title: " << temp->title
                 << " | Author: " << temp->author
                 << " | ISBN: " << temp->isbn
                 << " | Status: " << (temp->isBorrowed ? "Borrowed" : "Available")
                 << endl;
            temp = temp->next;
        }
    }

    void addUser() {
        int id;
        string name, contact;

        cout << "Enter User ID: ";
        cin >> id;
        cout << "Enter Name: ";
        cin >> name;
        cout << "Enter Contact: ";
        cin >> contact;

        User* u = new User(id, name, contact);

        if(userHead == NULL) {
            userHead = u;
            cout << "User added!" << endl;
            return;
        }

        User* temp = userHead;
        while(temp->next != NULL) temp = temp->next;
        temp->next = u;
        cout << "User added!" << endl;
    }

    void displayUsers() {
        if(userHead == NULL) {
            cout << "No Users Found!" << endl;
            return;
        }
        User* temp = userHead;
        cout << endl << "---- USER LIST ----" << endl;
        while(temp != NULL) {
            cout << "ID: " << temp->id << " | Name: " << temp->name << " | Contact: " << temp->contact << endl;
            temp = temp->next;
        }
    }

    User* findUser(int id) {
        User* temp = userHead;
        while(temp != NULL) {
            if(temp->id == id) return temp;
            temp = temp->next;
        }
        return NULL;
    }

    void issueBook(int bookID, int userID) {
        Book* temp = head;
        User* u = findUser(userID);

        if(u == NULL) {
            cout << "User Not Found!" << endl;
            return;
        }

        while(temp != NULL) {
            if(temp->id == bookID) {
                if(temp->isBorrowed) {
                    cout << "Book already issued!" << endl;
                    return;
                }
                temp->isBorrowed = true;
                issued.push(temp);
                addHistory("User " + intToStr(userID) + " issued Book " + intToStr(bookID));
                cout << "Book Issued!" << endl;
                return;
            }
            temp = temp->next;
        }
        cout << "Book Not Found!" << endl;
    }

    void returnBook() {
        Book* b = issued.pop();
        if(b == NULL) {
            cout << "No books to return!" << endl;
            return;
        }
        b->isBorrowed = false;
        addHistory("Book " + intToStr(b->id) + " returned");
        cout << "Returned: " << b->title << endl;
    }

    void showIssuedStack() {
        issued.display();
    }

    void showHistory() {
        if(hHead == NULL) {
            cout << "No transactions yet!" << endl;
            return;
        }
        History* temp = hHead;
        cout << endl << "---- TRANSACTION HISTORY ----" << endl;
        while(temp != NULL) {
            cout << temp->action << endl;
            temp = temp->next;
        }
    }
};

int main() {
    Library lib;
    lib.loadSampleBooks();

    int choice, bookID, userID;

    while(true) {
        cout << endl;
        cout << "====== LIBRARY MENU ======" << endl;
        cout << "1. Display All Books" << endl;
        cout << "2. Add User" << endl;
        cout << "3. Display Users" << endl;
        cout << "4. Issue Book (Push Stack)" << endl;
        cout << "5. Return Book (Pop Stack)" << endl;
        cout << "6. Show Issued Stack" << endl;
        cout << "7. Show Transaction History" << endl;
        cout << "8. Exit" << endl;
        cout << "Enter choice: ";
        cin >> choice;

        if(choice == 1) lib.displayBooks();
        else if(choice == 2) lib.addUser();
        else if(choice == 3) lib.displayUsers();
        else if(choice == 4) {
            cout << "Enter User ID: ";
            cin >> userID;
            cout << "Enter Book ID: ";
            cin >> bookID;
            lib.issueBook(bookID, userID);
        }
        else if(choice == 5) lib.returnBook();
        else if(choice == 6) lib.showIssuedStack();
        else if(choice == 7) lib.showHistory();
        else if(choice == 8) break;
        else cout << "Invalid Choice!" << endl;
    }

    return 0;
}

