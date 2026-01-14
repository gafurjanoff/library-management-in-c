#include <stdio.h>
#include "headers.h"


int main(){

    int choice;
    loadFromFile();
    do
    {
        printf("\n===== LIBRARY MANAGEMENT SYSTEM =====");
        printf("\n=====================================");
        printf("\n1. Add Book");
        printf("\n2. Delete Book");
        printf("\n3. Update Book Details");
        printf("\n4. Search Book by Title");
        printf("\n5. Display All Books");
        printf("\n6. Save to File");
        printf("\n7. Exit");
        printf("\nEnter choice: ");
        scanf("%d", &choice);
        getchar();


        switch (choice)
        {
            case 1:
                addBook(); break;
            case 2:
                deleteBook(); break;
            case 3:
                updateBook(); break;
            case 4:
                searchBookByTitle(); break;
            case 5:
                displayAllBooks(); break;
            case 6:
                saveToFile();  break;
            case 7:
                printf("Exiting the program. Goodbye!\n"); break;
            default:
                printf("Invalid choice. Please try again.\n");
                break;
        }
    } while (choice!=7);
    
}


