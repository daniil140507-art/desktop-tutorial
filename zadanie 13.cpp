#include <iostream>
#include <string>

using namespace std;

struct Book {
    string title;
    string author;
    int year;
    double price;
};

struct Node {
    Book data;
    Node* next;
};

void pushFront(Node*& head, const Book& book) {
    Node* newNode = new Node;
    newNode->data = book;
    newNode->next = head;
    head = newNode;
}

void printList(const Node* head) {
    if (head == nullptr) {
        cout << "Список пуст." << endl;
        return;
    }

    const Node* current = head;
    int index = 1;
    while (current != nullptr) {
        cout << index << ". \"" << current->data.title << "\" — "
             << current->data.author << " (" << current->data.year
             << " г.), Цена: " << current->data.price << " руб." << endl;
        current = current->next;
        index++;
    }
}

void findMostExpensive(const Node* head) {
    if (head == nullptr) {
        cout << "Список пуст, поиск невозможен." << endl;
        return;
    }

    const Node* mostExpensive = head;
    const Node* current = head->next;

    while (current != nullptr) {
        if (current->data.price > mostExpensive->data.price) {
            mostExpensive = current;
        }
        current = current->next;
    }

    cout << "\nСамая дорогая книга в списке:" << endl;
    cout << "\"" << mostExpensive->data.title << "\" — "
         << mostExpensive->data.author << " (" << mostExpensive->data.year
         << " г.), Цена: " << mostExpensive->data.price << " руб." << endl;
}

void deleteList(Node*& head) {
    while (head != nullptr) {
        Node* temp = head;
        head = head->next;
        delete temp;
    }
}

int main() {
    setlocale(LC_ALL, "Russian");

    Node* head = nullptr;

    pushFront(head, {"Мастер и Маргарита", "Михаил Булгаков", 1967, 1650.50});
    pushFront(head, {"Преступление и наказание", "Фёдор Достоевский", 1866, 520.00});
    pushFront(head, {"Война и мир", "Лев Толстой", 1869, 1250.90});
    pushFront(head, {"1984", "Джордж Оруэлл", 1949, 480.00});
    pushFront(head, {"Три товарища", "Эрих Мария Ремарк", 1936, 710.00});

    cout << "Список книг:" << endl;
    printList(head);

    findMostExpensive(head);

    deleteList(head);

    return 0;
}
