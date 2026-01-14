#ifndef BOOKS_H
#define BOOKS_H

#define MAX_BOOKS 100



typedef struct {
    int BookID;
    char title[100];
    char author[100];
    int year;
    char ISBN[14];
} Book;

void addBook();
void displayAllBooks();
void deleteBook();
void updateBook();
void saveToFile();
int findIndex(int idx);
void loadFromFile();
void searchBookByTitle();


#endif 
