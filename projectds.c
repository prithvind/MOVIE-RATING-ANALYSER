#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct node {
    int movieID;
    char title[50];
    char genre[30];
    int year;
    float rating;
    struct node *next;
};

struct node *head = NULL, *newnode, *temp;

void addMovie() {
    newnode = (struct node*)malloc(sizeof(struct node));
    printf("\nEnter Movie ID: ");
    scanf("%d", &newnode->movieID);
    printf("Enter Movie Title: ");
    getchar(); // clear newline from buffer
    gets(newnode->title);
    printf("Enter Genre: ");
    gets(newnode->genre);
    printf("Enter Release Year: ");
    scanf("%d", &newnode->year);
    printf("Enter Rating (out of 10): ");
    scanf("%f", &newnode->rating);
    newnode->next = NULL;

    if (head == NULL) {
        head = newnode;
    } else {
        temp = head;
        while (temp->next != NULL)
            temp = temp->next;
        temp->next = newnode;
    }
    printf("\nMovie added successfully!\n");
}

void displayMovies() {
    if (head == NULL) {
        printf("\nNo movies to display.\n");
        return;
    }
    temp = head;
    printf("\n--- Movie List ---\n");
    while (temp != NULL) {
        printf("ID: %d\nTitle: %s\nGenre: %s\nYear: %d\nRating: %.1f\n\n",
               temp->movieID, temp->title, temp->genre, temp->year, temp->rating);
        temp = temp->next;
    }
}

void updateRating() {
    int id;
    float newRating;
    int found = 0;
    if (head == NULL) {
        printf("\nNo movies available.\n");
        return;
    }
    printf("\nEnter Movie ID to update rating: ");
    scanf("%d", &id);
    temp = head;
    while (temp != NULL) {
        if (temp->movieID == id) {
            printf("Enter new rating: ");
            scanf("%f", &newRating);
            temp->rating = newRating;
            printf("\nRating updated successfully!\n");
            found = 1;
            break;
        }
        temp = temp->next;
    }
    if (!found)
        printf("\nMovie not found.\n");
}

void sortByRating() {
    struct node *i, *j;
    float tempRating;
    int tempID, tempYear;
    char tempTitle[50], tempGenre[30];

    if (head == NULL) {
        printf("\nNo movies to sort.\n");
        return;
    }

    for (i = head; i->next != NULL; i = i->next) {
        for (j = i->next; j != NULL; j = j->next) {
            if (i->rating < j->rating) { // Descending order
                tempRating = i->rating;
                i->rating = j->rating;
                j->rating = tempRating;

                tempID = i->movieID;
                i->movieID = j->movieID;
                j->movieID = tempID;

                tempYear = i->year;
                i->year = j->year;
                j->year = tempYear;

                strcpy(tempTitle, i->title);
                strcpy(i->title, j->title);
                strcpy(j->title, tempTitle);

                strcpy(tempGenre, i->genre);
                strcpy(i->genre, j->genre);
                strcpy(j->genre, tempGenre);
            }
        }
    }
    printf("\nMovies sorted by rating (descending)!\n");
}

void findTopRated() {
    float max = 0.0;
    if (head == NULL) {
        printf("\nNo movies available.\n");
        return;
    }
    temp = head;
    while (temp != NULL) {
        if (temp->rating > max)
            max = temp->rating;
        temp = temp->next;
    }

    printf("\n--- Top Rated Movie(s) ---\n");
    temp = head;
    while (temp != NULL) {
        if (temp->rating == max)
            printf("ID: %d | Title: %s | Rating: %.1f\n", temp->movieID, temp->title, temp->rating);
        temp = temp->next;
    }
}

void searchMovie() {
    int id, found = 0;
    char searchTitle[50];
    int choice;
    if (head == NULL) {
        printf("\nNo movies available.\n");
        return;
    }
    printf("\nSearch by:\n1. Movie ID\n2. Movie Title\nEnter choice: ");
    scanf("%d", &choice);

    if (choice == 1) {
        printf("Enter Movie ID: ");
        scanf("%d", &id);
        temp = head;
        while (temp != NULL) {
            if (temp->movieID == id) {
                printf("\nMovie Found:\nID: %d\nTitle: %s\nGenre: %s\nYear: %d\nRating: %.1f\n",
                       temp->movieID, temp->title, temp->genre, temp->year, temp->rating);
                found = 1;
                break;
            }
            temp = temp->next;
        }
    } else if (choice == 2) {
        printf("Enter Movie Title: ");
        getchar();
        gets(searchTitle);
        temp = head;
        while (temp != NULL) {
            if (strcmp(temp->title, searchTitle) == 0) {
                printf("\nMovie Found:\nID: %d\nTitle: %s\nGenre: %s\nYear: %d\nRating: %.1f\n",
                       temp->movieID, temp->title, temp->genre, temp->year, temp->rating);
                found = 1;
                break;
            }
            temp = temp->next;
        }
    }
    if (!found)
        printf("\nMovie not found.\n");
}

void deleteMovie() {
    int id;
    struct node *prev;
    if (head == NULL) {
        printf("\nNo movies to delete.\n");
        return;
    }
    printf("\nEnter Movie ID to delete: ");
    scanf("%d", &id);

    temp = head;
    prev = NULL;

    while (temp != NULL && temp->movieID != id) {
        prev = temp;
        temp = temp->next;
    }

    if (temp == NULL) {
        printf("\nMovie not found.\n");
        return;
    }

    if (prev == NULL) {
        head = temp->next;
    } else {
        prev->next = temp->next;
    }
    free(temp);
    printf("\nMovie deleted successfully!\n");
}

int main() {
    int choice;
    int x = 1;

    while (x == 1) {
        printf("\n--- Movie Rating Analyzer ---\n");
        printf("1. Add New Movie\n");
        printf("2. Display All Movies\n");
        printf("3. Update Movie Rating\n");
        printf("4. Sort Movies by Rating\n");
        printf("5. Find Top Rated Movie\n");
        printf("6. Search Movie\n");
        printf("7. Delete Movie\n");
        printf("8. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                addMovie();
                break;
            case 2:
                displayMovies();
                break;
            case 3:
                updateRating();
                break;
            case 4:
                sortByRating();
                break;
            case 5:
                findTopRated();
                break;
            case 6:
                searchMovie();
                break;
            case 7:
                deleteMovie();
                break;
            case 8:
                printf("\nExiting program...\n");
                x = 0;
                break;
            default:
                printf("\nInvalid choice.\n");
        }
    }
    return 0;
}

