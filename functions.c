#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <ctype.h>

#include "headers.h"


Book database[MAX_BOOKS];

int bookCount = 0;


// Function to add a new book
void addBook() {

    if(bookCount >= MAX_BOOKS)
    {
        printf("Database is full. Cannot add more books.\n");
        return;
    }

    Book newBook;

    newBook.BookID = bookCount + 1;

    printf("Enter Book Title: ");
    fgets(newBook.title, sizeof(newBook.title), stdin);
    newBook.title[strcspn(newBook.title, "\n")] = 0;


    printf("Enter Book Author: ");
    fgets(newBook.author, sizeof(newBook.author), stdin);
    newBook.author[strcspn(newBook.author, "\n")]=0;

    printf("Enter Book Year: ");
    scanf("%d", &newBook.year);
    getchar();

    printf("Enter Book ISBN(only numbers): ");
    fgets(newBook.ISBN, sizeof(newBook.ISBN), stdin);
    newBook.ISBN[strcspn(newBook.ISBN, "\n")]=0;
  


    database[bookCount++] = newBook;
    printf("New Book Has Been Added To Library Successfull!✅");
}


// Helper Function findIndex()
int findIndex(int idx)
{

    for(int i=0; i<bookCount; i++){

        if(database[i].BookID == idx)
            return i;

    }
    return -1;

}


void deleteBook()
{
    int id, idx;
    printf("Enter Book ID To Delete: ");
    scanf("%d", &id);

    idx = findIndex(id);
    int deletedID = database[idx].BookID;
    if(idx!=-1){

        for(int i = idx; i<bookCount-1; i++){
            database[i]=database[i+1];  
        }
        bookCount--;
        printf("Booke With ID (%d) Deleted❌", deletedID);
    }

    else
    {
        printf("Book Not Found\n");

    }

}


int isYes(char *input)
{

    for(int i=0; input[i]; i++)
    {
        input[i] = tolower(input[i]);

    }

    return (strcmp(input, "y") == 0 || strcmp(input, "yes") == 0 );

}



void updateBook()
{

    int id, idx;
    char choice[10];

    printf("\nEnter Book ID to update: "); 
    scanf("%d", &id);
    getchar(); 
    idx = findIndex(id);

    if (idx == -1) {
        printf("Student ID not found.\n");
        return;
    }


    printf("\nUpdating record for: %s\n", database[idx].title);


    printf("Update Book Title? (y/n): ");
    fgets(choice, sizeof(choice), stdin);
    choice[strcspn(choice, "\n")] = 0;
    if(isYes(choice)){
        printf("Enter Book Title: ");
        fgets(database[idx].title, sizeof(database[idx].title), stdin);
        database[idx].title[strcspn(database[idx].title, "\n")] = 0;
    }

    printf("Update Book Author? (y/n): ");
    fgets(choice, sizeof(choice), stdin);
    choice[strcspn(choice, "\n")] = 0;

    if(isYes(choice)){
        printf("Enter Book Author: ");
        fgets(database[idx].author, sizeof(database[idx].author), stdin);
        database[idx].author[strcspn(database[idx].author, "\n")]=0;
    }

    printf("Update Book Year? (y/n): ");
    fgets(choice, sizeof(choice), stdin);
    choice[strcspn(choice, "\n")] = 0;
    if(isYes(choice)){
        printf("Enter Book Year: ");
        scanf("%d", &database[idx].year);
        getchar();
    }



    printf("Update Book ISBN? (y/n): ");
    fgets(choice, sizeof(choice), stdin);
    choice[strcspn(choice, "\n")] = 0;

    if(isYes(choice)){
        printf("Enter Book ISBN(only numbers): ");
        fgets(database[idx].ISBN, sizeof(database[idx].ISBN), stdin);
        database[idx].ISBN[strcspn(database[idx].ISBN, "\n")]=0;
    }
    
    printf("\nBook updated successfully! ✅\n");

}


void displayAllBooks(){

    if(bookCount==0)
    {
        printf("No Books to Display! ☹️😍");
        return;

    }

    printf("\n%-10s %-20s %-30s %-10s %-10s\n", "BookID", "Title", "Author", "Year", "ISBN");
    printf("------------------------------------------------------------------------------------------\n");
    for(int i=0; i<bookCount; i++){

        printf("%-10d %-20s  %-30s %-10d %-10s\n",
        database[i].BookID,database[i].title,database[i].author,
        database[i].year,database[i].ISBN);

    }

}



void saveToFile()
{
    FILE *file = fopen("books.txt", "w");

    if(!file) return;


    for(int i=0; i<bookCount; i++)
    {
                fprintf(file, "%d|%s|%s|%d|%s\n",                 
                database[i].BookID, database[i].title, database[i].author,
                database[i].year, database[i].ISBN);
    }

    fclose(file);
    printf("Books have been saved successfully✅");

}


void loadFromFile()
{

    FILE *file = fopen("books.txt", "r");

    if(!file) return;


    while (bookCount < MAX_BOOKS &&
        fscanf(file, "%d|%[^|]|%[^|]|%d|%[^\n]\n",
                &database[bookCount].BookID,
                database[bookCount].title,
                database[bookCount].author,
                &database[bookCount].year,
                database[bookCount].ISBN) == 5)
    {
        bookCount++;

    }

    fclose(file);



}


void toLowerCase(char *str)
{
    for (int i = 0; str[i]; i++)
        str[i] = tolower((unsigned char)str[i]);
}


void searchBookByTitle()
{
    char bookTitle[100];
    char tempTitle[100];
    
    
    bool found = false;
    printf("Enter Book Title You Are Looking For....🔍🙂 -->  ");
    fgets(bookTitle, sizeof(bookTitle), stdin);
    bookTitle[strcspn(bookTitle, "\n")] = 0;

    toLowerCase(bookTitle);
    
    for (int i = 0; i < bookCount; i++)
    {

        strcpy(tempTitle, database[i].title);
        toLowerCase(tempTitle);

        if (strcmp(tempTitle, bookTitle) == 0)
        {
            printf("\n=========================================\n");
            printf("|            📘 BOOK FOUND 📘            |\n");
            printf("=========================================\n");
            printf("| ID     : %-28d |\n", database[i].BookID);
            printf("| Title  : %-28s |\n", database[i].title);
            printf("| Author : %-28s |\n", database[i].author);
            printf("| Year   : %-28d |\n", database[i].year);
            printf("| ISBN   : %-28s |\n", database[i].ISBN);
            printf("=========================================\n");
            found = 1;
            break;
        }
    }

    if (!found)
        printf("\nNo book with that title was found.\n");



}



