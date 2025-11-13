#include <stdio.h>
#include <string.h>
#include <stdlib.h> // For exit()

// Define a structure for a book
struct Book {
    int id;
    char title[100];
    char author[100];
    int is_issued; // 0 for Available, 1 for Issued
};

// --- Global Variables ---
#define MAX_BOOKS 100 // Maximum number of books in the library
#define FILENAME "library.dat" // The file to store our data

struct Book library[MAX_BOOKS]; // Array of Book structs to act as the library
int book_count = 0; // Counter for the number of books currently in the library

// --- Function Prototypes ---
void add_book();
void display_books();
void issue_book();
void return_book();
int find_book_by_id(int id);
void save_books_to_file(); // NEW Function
void load_books_from_file(); // NEW Function

// --- Main Function (Menu Driver) ---
int main() {
    int choice;
    
    // Load existing data from the file when the program starts
    load_books_from_file();

    while (1) { // Infinite loop for the menu
        printf("\n--- Library Management System ---\n");
        printf("1. Add a new book\n");
        printf("2. Display all books\n");
        printf("3. Issue a book\n");
        printf("4. Return a book\n");
        printf("5. Exit\n");
        printf("----------------------------------\n");
        printf("Enter your choice: ");
        
        if (scanf("%d", &choice) != 1) {
            printf("Error: Please enter a number.\n");
            // Clear the invalid input from the buffer
            while (getchar() != '\n');
            continue; // Skip the rest of the loop
        }

        switch (choice) {
            case 1:
                add_book();
                break;
            case 2:
                display_books();
                break;
            case 3:
                issue_book();
                break;
            case 4:
                return_book();
                break;
            case 5:
                // Save all data to the file before exiting
                save_books_to_file(); 
                printf("Data saved. Exiting the program. Goodbye!\n");
                exit(0); // Exit the program
            default:
                printf("Invalid choice. Please try again.\n");
        }
    }

    return 0;
}

/**
 * @brief Saves the current library state (the array and count) to a file.
 */
void save_books_to_file() {
    FILE *file = fopen(FILENAME, "wb"); // Open in "write binary" mode
    
    if (file == NULL) {
        printf("Error: Could not open file %s for writing.\n", FILENAME);
        return;
    }
    
    // Write the number of books first
    fwrite(&book_count, sizeof(int), 1, file);
    
    // Write the entire library array
    fwrite(library, sizeof(struct Book), book_count, file);
    
    fclose(file);
}

/**
 * @brief Loads the library state from a file at program start.
 */
void load_books_from_file() {
    FILE *file = fopen(FILENAME, "rb"); // Open in "read binary" mode
    
    // If the file doesn't exist (e.g., first time running), just return.
    if (file == NULL) {
        printf("No existing data file found. Starting a new library.\n");
        return;
    }
    
    // Read the number of books
    if (fread(&book_count, sizeof(int), 1, file) != 1) {
        printf("Error reading book count from file. Starting fresh.\n");
        fclose(file);
        return;
    }
    
    // Read the entire library array
    if (fread(library, sizeof(struct Book), book_count, file) != book_count) {
        printf("Error reading book data from file. Data may be incomplete.\n");
    }
    
    fclose(file);
    printf("Successfully loaded %d book(s) from %s.\n", book_count, FILENAME);
}


// --- (All other functions remain exactly the same as before) ---

/**
 * @brief Adds a new book to the library.
 */
void add_book() {
    if (book_count >= MAX_BOOKS) {
        printf("Error: Library is full. Cannot add more books.\n");
        return;
    }
    printf("\nEnter details for the new book:\n");
    printf("Book ID: ");
    scanf("%d", &library[book_count].id);
    while (getchar() != '\n'); // Clear buffer
    printf("Title: ");
    fgets(library[book_count].title, 100, stdin);
    library[book_count].title[strcspn(library[book_count].title, "\n")] = 0; 
    printf("Author: ");
    fgets(library[book_count].author, 100, stdin);
    library[book_count].author[strcspn(library[book_count].author, "\n")] = 0; 
    library[book_count].is_issued = 0; 
    printf("Book '%s' added successfully.\n", library[book_count].title);
    book_count++;
}

/**
 * @brief Displays a list of all books in the library.
 */
void display_books() {
    if (book_count == 0) {
        printf("\nThe library is empty.\n");
        return;
    }
    printf("\n--- List of All Books ---\n");
    printf("ID\tTitle\t\t\tAuthor\t\t\tStatus\n");
    printf("------------------------------------------------------------------------\n");
    for (int i = 0; i < book_count; i++) {
        printf("%d\t%-20s\t%-20s\t%s\n",
               library[i].id,
               library[i].title,
               library[i].author,
               library[i].is_issued ? "Issued" : "Available");
    }
}

/**
 * @brief Finds a book in the library by its ID.
 */
int find_book_by_id(int id) {
    for (int i = 0; i < book_count; i++) {
        if (library[i].id == id) {
            return i; // Return the index
        }
    }
    return -1; // Not found
}

/**
 * @brief Issues a book to a user.
 */
void issue_book() {
    int book_id;
    printf("Enter Book ID to issue: ");
    scanf("%d", &book_id);
    int index = find_book_by_id(book_id);
    if (index == -1) {
        printf("Error: Book with ID %d not found.\n", book_id);
    } else if (library[index].is_issued == 1) {
        printf("Error: Book '%s' is already issued.\n", library[index].title);
    } else {
        library[index].is_issued = 1;
        printf("Book '%s' issued successfully.\n", library[index].title);
    }
}

/**
 * @brief Returns a book to the library.
 */
void return_book() {
    int book_id;
    printf("Enter Book ID to return: ");
    scanf("%d", &book_id);
    int index = find_book_by_id(book_id);
    if (index == -1) {
        printf("Error: Book with ID %d not found.\n", book_id);
    } else if (library[index].is_issued == 0) {
        printf("Error: Book '%s' is already available (was not issued).\n", library[index].title);
    } else {
        library[index].is_issued = 0;
        printf("Book '%s' returned successfully.\n", library[index].title);
    }
}
