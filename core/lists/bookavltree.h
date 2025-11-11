#ifndef BOOKAVLTREE_H
#define BOOKAVLTREE_H

#include <QList>
#include <QMap>
#include <QString>

struct Book {
    QString code;  // "NNN.MMM"
    int genreid;
    QString author;
    QString title;
    QString publisher;
    int year;
    int copyStock;
    int copy;

    Book() {}
    Book(const QString& code, int genreid, const QString& author, const QString& title, const QString& publisher,
         int year, int copyStock, int copy)
        : code(code),
          genreid(genreid),
          author(author),
          title(title),
          publisher(publisher),
          year(year),
          copyStock(copyStock),
          copy(copy) {}
};

class BookAVLTree {
   public:
    struct Node {
        QString key;  // шифр: "NNN.MMM"
        Book* value;
        Node* left;
        Node* right;
        int height;
        Node(const QString& k, Book* v);
        ~Node();
    };

    BookAVLTree();
    ~BookAVLTree();

    void insert(const QString& key, const Book& value);
    void remove(const QString& key);
    Book* find(const QString& key);
    void clear();
    int size() const;
    void inOrder(std::function<void(Book&)> func);
    QList<Book*> searchByAuthorOrTitleBM(const QString& pattern) const;

   private:
    Node* root;
    int count;

    Node* insert(Node* n, const QString& key, const Book& value);
    Node* remove(Node* n, const QString& key, bool& found);
    Node* minValueNode(Node* n);
    Node* balance(Node* n);
    int height(Node* n) const;
    int getBalance(Node* n) const;
    void updateHeight(Node* n);
    void clear(Node* n);
    void inOrder(Node* n, std::function<void(Book&)> func);
    Node* rotateRight(Node* y);
    Node* rotateLeft(Node* x);
    bool boyerMooreSearch(const QString& text, const QString& pattern) const;
};

#endif  // BOOKAVLTREE_H
