#include <stdio.h>
#include <string.h>

#define FILE_NAME "contacts.txt"
#define MAX_CONTACTS 12
#define NAME_LENGTH 50
#define PHONE_LENGTH 15

typedef struct {
    char firstName[NAME_LENGTH];
    char lastName[NAME_LENGTH];
    char phoneNumber[PHONE_LENGTH];
} Contact;

Contact contacts[MAX_CONTACTS];
int contactCount = 0;

// SAVE TO FILE
void saveToFile() {
    FILE *file = fopen(FILE_NAME, "w");

    if (file == NULL) {
        printf("Error opening file for writing.\n");
        return;
    }

    for (int i = 0; i < contactCount; i++) {
        fprintf(file, "%s %s %s\n",
                contacts[i].firstName,
                contacts[i].lastName,
                contacts[i].phoneNumber);
    }

    fclose(file);
}

// LOAD FROM FILE
void loadFromFile() {
    FILE *file = fopen(FILE_NAME, "r");

    if (file == NULL) {
        return;
    }

    while (contactCount < MAX_CONTACTS &&
           fscanf(file, "%49s %49s %14s",
                  contacts[contactCount].firstName,
                  contacts[contactCount].lastName,
                  contacts[contactCount].phoneNumber) != EOF) {
        contactCount++;
    }

    fclose(file);
}

// ADD CONTACT
void addContact() {
    if (contactCount >= MAX_CONTACTS) {
        printf("Contact list is full.\n");
        return;
    }

    Contact newContact;

    printf("Enter first name: ");
    scanf("%49s", newContact.firstName);

    printf("Enter last name: ");
    scanf("%49s", newContact.lastName);

    printf("Enter phone number: ");
    scanf("%14s", newContact.phoneNumber);

    contacts[contactCount++] = newContact;

    saveToFile(); // ✅ SAVE

    printf("Contact added successfully.\n");
}

// DELETE CONTACT
void deleteContact() {
    char firstName[NAME_LENGTH], lastName[NAME_LENGTH];

    printf("Enter first name of the contact to delete: ");
    scanf("%49s", firstName);

    printf("Enter last name of the contact to delete: ");
    scanf("%49s", lastName);

    for (int i = 0; i < contactCount; i++) {
        if (strcmp(contacts[i].firstName, firstName) == 0 &&
            strcmp(contacts[i].lastName, lastName) == 0) {

            for (int j = i; j < contactCount - 1; j++) {
                contacts[j] = contacts[j + 1];
            }

            contactCount--;

            saveToFile(); // ✅ SAVE

            printf("Contact deleted successfully.\n");
            return;
        }
    }

    printf("Contact not found.\n");
}

// UPDATE CONTACT
void updateContact() {
    char firstName[NAME_LENGTH], lastName[NAME_LENGTH];

    printf("Enter first name of the contact to update: ");
    scanf("%49s", firstName);

    printf("Enter last name of the contact to update: ");
    scanf("%49s", lastName);

    for (int i = 0; i < contactCount; i++) {
        if (strcmp(contacts[i].firstName, firstName) == 0 &&
            strcmp(contacts[i].lastName, lastName) == 0) {

            printf("Enter new first name: ");
            scanf("%49s", contacts[i].firstName);

            printf("Enter new last name: ");
            scanf("%49s", contacts[i].lastName);

            printf("Enter new phone number: ");
            scanf("%14s", contacts[i].phoneNumber);

            saveToFile(); // ✅ SAVE

            printf("Contact updated successfully.\n");
            return;
        }
    }

    printf("Contact not found.\n");
}

// SEARCH CONTACT
void searchContact() {
    if (contactCount == 0) {
        printf("No contacts to search.\n");
        return;
    }

    char searchTerm[NAME_LENGTH];
    printf("Enter search term (first name, last name, or phone): ");
    scanf("%49s", searchTerm);

    int found = 0;
    printf("\n--- Search Results ---\n");
    for (int i = 0; i < contactCount; i++) {
        // Using strstr to find the search term as a substring
        if (strstr(contacts[i].firstName, searchTerm) != NULL ||
            strstr(contacts[i].lastName, searchTerm) != NULL ||
            strstr(contacts[i].phoneNumber, searchTerm) != NULL) {
            printf("\nContact %d:\n", i + 1);
            printf("First Name: %s\n", contacts[i].firstName);
            printf("Last Name: %s\n", contacts[i].lastName);
            printf("Phone Number: %s\n", contacts[i].phoneNumber);
            found = 1;
        }
    }

    if (!found) {
        printf("No contacts found matching '%s'.\n", searchTerm);
    }
}

// DISPLAY CONTACTS
void displayContacts() {
    if (contactCount == 0) {
        printf("No contacts to display.\n");
        return;
    }

    for (int i = 0; i < contactCount; i++) {
        printf("\nContact %d:\n", i + 1);
        printf("First Name: %s\n", contacts[i].firstName);
        printf("Last Name: %s\n", contacts[i].lastName);
        printf("Phone Number: %s\n", contacts[i].phoneNumber);
    }
}

// MENU
void displayMenu() {
    printf("\n=== Contact Management System ===\n");
    printf("1. Add Contact\n");
    printf("2. Delete Contact\n");
    printf("3. Update Contact\n");
    printf("4. Search Contacts\n");
    printf("5. Display All Contacts\n");
    printf("6. Exit\n");
}

// MAIN
int main() {
    loadFromFile();

    int choice;

    while (1) {
        displayMenu();

        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: addContact(); break;
            case 2: deleteContact(); break;
            case 3: updateContact(); break;
            case 4: searchContact(); break;
            case 5: displayContacts(); break;
            case 6: return 0;
            default: printf("Invalid choice. Try again.\n");
        }
    }

    return 0;
}