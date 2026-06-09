#include <iostream>

using namespace std;

struct Book {
    int id;
    char title[50];
    char author[50];
    bool isIssued;
};

struct Member {
    int id;
    char name[50];
};

Book books[100];
Member members[50];
int bookCount = 0;
int memberCount = 0;

// Dono strings ko lowercase me match karne ka simple human-style logic
bool isMatch(char str1[], char str2[]) {
    int i = 0;
    while (str1[i] != '\0' && str2[i] != '\0') {
        char c1 = str1[i];
        char c2 = str2[i];
        
        if (c1 >= 'A' && c1 <= 'Z') c1 = c1 + 32;
        if (c2 >= 'A' && c2 <= 'Z') c2 = c2 + 32;
        
        if (c1 != c2) return false;
        i++;
    }
    return (str1[i] == '\0' && str2[i] == '\0');
}

void addBook() {
    if(bookCount >= 100) {
        cout << "Library storage full!\n";
        return;
    }
    cout << "\nEnter Book ID: ";
    cin >> books[bookCount].id;
    cin.ignore();
    cout << "Enter Book Title: ";
    cin.getline(books[bookCount].title, 50);
    cout << "Enter Author Name: ";
    cin.getline(books[bookCount].author, 50);
    books[bookCount].isIssued = false;
    
    bookCount++;
    cout << "Book added successfully.\n";
}

void addMember() {
    if(memberCount >= 50) {
        cout << "Member limit reached!\n";
        return;
    }
    cout << "\nEnter Member ID: ";
    cin >> members[memberCount].id;
    cin.ignore();
    cout << "Enter Member Name: ";
    cin.getline(members[memberCount].name, 50);
    
    memberCount++;
    cout << "Member registered successfully.\n";
}

void searchBook() {
    if(bookCount == 0) {
        cout << "No books available in library.\n";
        return;
    }
    int choice;
    cout << "\nSearch by:\n1. Title\n2. Author\nChoice: ";
    cin >> choice;
    cin.ignore();

    char query[50];
    cout << "Enter search keyword: ";
    cin.getline(query, 50);

    bool found = false;
    cout << "\nID\tTitle\t\tAuthor\t\tStatus\n";
    cout << "--------------------------------------------\n";
    
    for(int i = 0; i < bookCount; i++) {
        if((choice == 1 && isMatch(books[i].title, query)) || 
           (choice == 2 && isMatch(books[i].author, query))) {
            
            cout << books[i].id << "\t" << books[i].title << "\t\t" << books[i].author << "\t\t";
            if(books[i].isIssued) cout << "Issued\n";
            else cout << "Available\n";
            found = true;
        }
    }
    if(!found) cout << "No book matches your search.\n";
}

void issueBook() {
    int bId, mId;
    cout << "\nEnter Book ID to issue: ";
    cin >> bId;
    cout << "Enter Member ID: ";
    cin >> mId;

    bool mFound = false;
    for(int i = 0; i < memberCount; i++) {
        if(members[i].id == mId) {
            mFound = true;
            break;
        }
    }

    if(!mFound) {
        cout << "Member not registered yet!\n";
        return;
    }

    for(int i = 0; i < bookCount; i++) {
        if(books[i].id == bId) {
            if(books[i].isIssued) {
                cout << "Book is already issued to someone else.\n";
                return;
            }
            books[i].isIssued = true;
            cout << "Book \"" << books[i].title << "\" issued successfully.\n";
            return;
        }
    }
    cout << "Book ID not found.\n";
}

void returnBook() {
    int bId;
    cout << "\nEnter Book ID to return: ";
    cin >> bId;

    for(int i = 0; i < bookCount; i++) {
        if(books[i].id == bId) {
            if(!books[i].isIssued) {
                cout << "This book was never issued.\n";
                return;
            }
            books[i].isIssued = false;
            cout << "Book \"" << books[i].title << "\" returned successfully.\n";
            return;
        }
    }
    cout << "Book ID not found.\n";
}

int main() {
    int choice;
    while(true) {
        cout << "\n*** LIBRARY MANAGEMENT MENU ***\n";
        cout << "1. Add Book\n";
        cout << "2. Register Member\n";
        cout << "3. Search Book\n";
        cout << "4. Issue Book\n";
        cout << "5. Return Book\n";
        cout << "6. Exit\n";
        cout << "Enter Choice: ";
        cin >> choice;

        if(choice == 1) addBook();
        else if(choice == 2) addMember();
        else if(choice == 3) searchBook();
        else if(choice == 4) issueBook();
        else if(choice == 5) returnBook();
        else if(choice == 6) {
            cout << "Exiting...\n";
            break;
        }
        else cout << "Invalid choice!\n";
    }
    return 0;
}