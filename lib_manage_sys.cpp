#include <iostream>
#include <string>
#include <unordered_map>
#include <queue>
#include <stack>
using namespace std;

struct Book
{
    int id;
    string title;
    string author;
    bool isAvailable;
    string currentBorrower;
    queue<string> reservationQueue;
};

struct Node
{
    Book book;
    Node *prev;
    Node *next;
};

class Catalog
{
public:
    Node *head;
    Node *tail;

    Catalog()
    {
        head = nullptr;
        tail = nullptr;
    }

    Node *addBook(int id, string title, string author)
    {
        Node *newNode = new Node();
        newNode->book.id = id;
        newNode->book.title = title;
        newNode->book.author = author;
        newNode->book.isAvailable = true;
        newNode->book.currentBorrower = "";
        newNode->prev = nullptr;
        newNode->next = nullptr;

        if (tail == nullptr)
        {
            head = tail = newNode;
        }
        else
        {
            tail->next = newNode;
            newNode->prev = tail;
            tail = newNode;
        }

        return newNode;
    }

    void displayAll()
    {
        if (head == nullptr)
        {
            cout << "Catalog is empty.\n";
            return;
        }
        Node *curr = head;
        cout << "\n===== BOOK CATALOG =====\n";
        while (curr != nullptr)
        {
            cout << "ID: " << curr->book.id
                 << " | Title: " << curr->book.title
                 << " | Author: " << curr->book.author
                 << " | Status: " << (curr->book.isAvailable ? "Available" : "Borrowed");
            if (!curr->book.isAvailable)
                cout << " (by " << curr->book.currentBorrower << ")";
            cout << "\n";
            curr = curr->next;
        }
        cout << "========================\n";
    }

    void deleteBook(int id, unordered_map<int, Node *> &bookMap)
    {
        if (bookMap.find(id) == bookMap.end())
        {
            cout << "Book ID " << id << " not found.\n";
            return;
        }
        Node *target = bookMap[id];

        if (target->prev)
            target->prev->next = target->next;
        else
            head = target->next;

        if (target->next)
            target->next->prev = target->prev;
        else
            tail = target->prev;

        bookMap.erase(id);
        delete target;
        cout << "Book ID " << id << " removed from catalog.\n";
    }
};

class Library
{
private:
    Catalog catalog;
    unordered_map<int, Node *> bookMap;
    stack<string> history;

public:
    void addBook(int id, string title, string author)
    {
        if (bookMap.find(id) != bookMap.end())
        {
            cout << "Error: Book ID " << id << " already exists.\n";
            return;
        }
        Node *newNode = catalog.addBook(id, title, author);
        bookMap[id] = newNode;
        cout << "Book added: [" << id << "] " << title << " by " << author << "\n";
        history.push("ADDED book ID " + to_string(id) + ": " + title);
    }

    void deleteBook(int id)
    {
        catalog.deleteBook(id, bookMap);
    }

    void displayAll()
    {
        catalog.displayAll();
    }

    void searchBook(int id)
    {
        if (bookMap.find(id) == bookMap.end())
        {
            cout << "Book ID " << id << " not found.\n";
            return;
        }
        Node *node = bookMap[id];
        cout << "\n── Search Result ──\n";
        cout << "ID     : " << node->book.id << "\n";
        cout << "Title  : " << node->book.title << "\n";
        cout << "Author : " << node->book.author << "\n";
        cout << "Status : " << (node->book.isAvailable ? "Available" : "Borrowed");
        if (!node->book.isAvailable)
            cout << " (by " << node->book.currentBorrower << ")";
        cout << "\n";
        int qSize = node->book.reservationQueue.size();
        cout << "Queue  : " << qSize << " user(s) waiting\n";
        cout << "───────────────────\n";
    }

    void borrowBook(int id, string userName)
    {
        if (bookMap.find(id) == bookMap.end())
        {
            cout << "Book ID " << id << " not found.\n";
            return;
        }
        Node *node = bookMap[id];
        if (node->book.isAvailable)
        {
            node->book.isAvailable = false;
            node->book.currentBorrower = userName;
            cout << "Book [" << node->book.title << "] borrowed by " << userName << ".\n";
            history.push("BORROWED book ID " + to_string(id) + " by " + userName);
        }
        else
        {
            node->book.reservationQueue.push(userName);
            cout << "Book unavailable. " << userName
                 << " added to reservation queue. Position: "
                 << node->book.reservationQueue.size() << "\n";
            history.push("QUEUED " + userName + " for book ID " + to_string(id));
        }
    }

    void returnBook(int id)
    {
        if (bookMap.find(id) == bookMap.end())
        {
            cout << "Book ID " << id << " not found.\n";
            return;
        }
        Node *node = bookMap[id];
        if (node->book.isAvailable)
        {
            cout << "Book ID " << id << " was not marked as borrowed.\n";
            return;
        }
        string prevBorrower = node->book.currentBorrower;
        history.push("RETURNED book ID " + to_string(id) + " by " + prevBorrower);

        if (node->book.reservationQueue.empty())
        {
            node->book.isAvailable = true;
            node->book.currentBorrower = "";
            cout << "Book [" << node->book.title << "] returned by "
                 << prevBorrower << ". Now available.\n";
        }
        else
        {
            string nextUser = node->book.reservationQueue.front();
            node->book.reservationQueue.pop();
            node->book.currentBorrower = nextUser;
            cout << "Book [" << node->book.title << "] returned by "
                 << prevBorrower << ". Auto-assigned to next in queue: "
                 << nextUser << "\n";
            history.push("AUTO-ASSIGNED book ID " + to_string(id) + " to " + nextUser);
        }
    }

    void viewHistory()
    {
        if (history.empty())
        {
            cout << "No history recorded.\n";
            return;
        }
        stack<string> temp = history;
        cout << "\n===== ACTION HISTORY (most recent first) =====\n";
        int i = 1;
        while (!temp.empty())
        {
            cout << i++ << ". " << temp.top() << "\n";
            temp.pop();
        }
        cout << "==============================================\n";
    }

    void undoLast()
    {
        if (history.empty())
        {
            cout << "Nothing to undo.\n";
            return;
        }
        cout << "Undone (record removed): " << history.top() << "\n";
        history.pop();
        cout << "Note: Undo removes the history record. "
             << "Full state-reversal undo requires additional implementation.\n";
    }
};

int main()
{
    Library lib;
    int choice;

    cout << "===== LIBRARY BOOK BORROWING & RESERVATION SYSTEM =====\n";

    while (true)
    {
        cout << "\n--- MENU ---\n";
        cout << "1. Add Book\n";
        cout << "2. Display All Books\n";
        cout << "3. Search Book by ID\n";
        cout << "4. Borrow Book\n";
        cout << "5. Return Book\n";
        cout << "6. Delete Book\n";
        cout << "7. View History\n";
        cout << "8. Undo Last Action\n";
        cout << "9. Exit\n";
        cout << "Choice: ";
        cin >> choice;
        cin.ignore();

        if (choice == 1)
        {
            int id;
            string title, author;
            cout << "Enter Book ID: ";
            cin >> id;
            cin.ignore();
            cout << "Enter Title: ";
            getline(cin, title);
            cout << "Enter Author: ";
            getline(cin, author);
            lib.addBook(id, title, author);
        }
        else if (choice == 2)
        {
            lib.displayAll();
        }
        else if (choice == 3)
        {
            int id;
            cout << "Enter Book ID: ";
            cin >> id;
            lib.searchBook(id);
        }
        else if (choice == 4)
        {
            int id;
            string user;
            cout << "Enter Book ID: ";
            cin >> id;
            cin.ignore();
            cout << "Enter Your Name: ";
            getline(cin, user);
            lib.borrowBook(id, user);
        }
        else if (choice == 5)
        {
            int id;
            cout << "Enter Book ID to Return: ";
            cin >> id;
            lib.returnBook(id);
        }
        else if (choice == 6)
        {
            int id;
            cout << "Enter Book ID to Delete: ";
            cin >> id;
            lib.deleteBook(id);
        }
        else if (choice == 7)
        {
            lib.viewHistory();
        }
        else if (choice == 8)
        {
            lib.undoLast();
        }
        else if (choice == 9)
        {
            cout << "Exiting system.\n";
            break;
        }
        else
        {
            cout << "Invalid choice. Try again.\n";
        }
    }

    return 0;
}