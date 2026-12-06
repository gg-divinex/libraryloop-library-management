#include <stdio.h>
#include <string.h>
#define MAX_BOOKS  100
#define MAX_ISSUES 200
#define LOAN_DAYS  14
#define FINE_PER_DAY 2
struct Book {
    int id;
    char title[50];
    char author[40];
    int total;
    int available;
};
struct Issue {
    int bookId;
    int memberId;
    int day, month, year;   /* issue date */
    int active;             /* 1 = not yet returned */
};
int isLeap(int y) {
    return (y % 4 == 0 && y % 100 != 0) || (y % 400 == 0);
}
int validDate(int d, int m, int y) {
    int dim[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    if (y < 1900 || y > 2100 || m < 1 || m > 12 || d < 1)
        return 0;
    if (m == 2 && isLeap(y))
        return d <= 29;
    return d <= dim[m - 1];
}
/* Converts a date into a running day count so that
   the difference of two dates gives the exact days between them. */
long dayNumber(int d, int m, int y) {
    int dim[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    long total = 0;
    int i;
    for (i = 1900; i < y; i++)
        total += isLeap(i) ? 366 : 365;
    for (i = 0; i < m - 1; i++) {
        total += dim[i];
        if (i == 1 && isLeap(y))
            total += 1;
    }
    return total + d;
}
int findBook(struct Book b[], int n, int id) {
    int i;
    for (i = 0; i < n; i++)
        if (b[i].id == id)
            return i;
    return -1;
}
void readDate(int *d, int *m, int *y) {
    do {
        printf("Enter date (DD MM YYYY): ");
        scanf("%d %d %d", d, m, y);
        if (!validDate(*d, *m, *y))
            printf("Invalid date. Try again.\n");
    } while (!validDate(*d, *m, *y));

}
void addBook(struct Book b[], int *n) {
    int id, copies;
    if (*n >= MAX_BOOKS) {
        printf("Book list is full!\n");
        return;
    }
    printf("Enter book ID: ");
    scanf("%d", &id);
    if (findBook(b, *n, id) != -1) {
        printf("A book with this ID already exists.\n");
        return;
    }
    printf("Enter number of copies: ");
    scanf("%d", &copies);
    if (copies <= 0) {
        printf("Copies must be greater than zero.\n");
        return;
    }
    b[*n].id = id;
    b[*n].total = copies;
    b[*n].available = copies;
    printf("Enter title: ");
    scanf(" %49[^\n]", b[*n].title);
    printf("Enter author: ");
    scanf(" %39[^\n]", b[*n].author);
    (*n)++;
    printf("Book added successfully.\n");
}
void displayBooks(struct Book b[], int n) {
    int i;
    if (n == 0) {
        printf("No books in the library.\n");
        return;
    }
    printf("\n%-5s %-24s %-18s %-6s %-9s\n",
           "ID", "Title", "Author", "Total", "Available");
    for (i = 0; i < n; i++)
        printf("%-5d %-24s %-18s %-6d %-9d\n",
               b[i].id, b[i].title, b[i].author,
               b[i].total, b[i].available);
}
void searchBook(struct Book b[], int n) {
    int id, pos;
    printf("Enter book ID to search: ");
    scanf("%d", &id);
    pos = findBook(b, n, id);
    if (pos == -1) {
        printf("Book not found.\n");
        return;
    }
    printf("Title    : %s\n", b[pos].title);
    printf("Author   : %s\n", b[pos].author);
    printf("Available: %d of %d copies\n", b[pos].available, b[pos].total);
}
void issueBook(struct Book b[], int n, struct Issue s[], int *k) {
    int id, member, pos, d, m, y, i;
    if (*k >= MAX_ISSUES) {
        printf("Issue register is full!\n");
        return;
    }
    printf("Enter book ID: ");
    scanf("%d", &id);
    pos = findBook(b, n, id);
    if (pos == -1) {
        printf("Book not found.\n");
        return;
    }
    if (b[pos].available == 0) {
        printf("No copies available right now.\n");

        return;
    }
    printf("Enter member ID: ");
    scanf("%d", &member);
    for (i = 0; i < *k; i++)
        if (s[i].active && s[i].bookId == id && s[i].memberId == member) {
            printf("This member already holds a copy of this book.\n");
            return;
        }
    readDate(&d, &m, &y);
    s[*k].bookId = id;
    s[*k].memberId = member;
    s[*k].day = d;
    s[*k].month = m;
    s[*k].year = y;
    s[*k].active = 1;
    (*k)++;
    b[pos].available--;
    printf("Book issued. Return within %d days.\n", LOAN_DAYS);
}
void returnBook(struct Book b[], int n, struct Issue s[], int k) {
    int id, member, i, pos, d, m, y;
    long held, late, fine;
    printf("Enter book ID: ");
    scanf("%d", &id);
    printf("Enter member ID: ");
    scanf("%d", &member);
    for (i = 0; i < k; i++) {
        if (s[i].active && s[i].bookId == id && s[i].memberId == member) {
            printf("Enter return date.\n");
            readDate(&d, &m, &y);
            held = dayNumber(d, m, y) - dayNumber(s[i].day, s[i].month, s[i].year);
            if (held < 0) {
                printf("Return date is before the issue date.\n");
                return;
            }
            late = held - LOAN_DAYS;
            fine = (late > 0) ? late * FINE_PER_DAY : 0;
            s[i].active = 0;
            pos = findBook(b, n, id);
            b[pos].available++;
            printf("Book returned after %ld days.\n", held);
            if (fine > 0)
                printf("Late by %ld days. Fine = Rs. %ld\n", late, fine);
            else
                printf("Returned on time. No fine.\n");
            return;
        }
    }
    printf("No matching issue record found.\n");
}
void overdueReport(struct Book b[], int n, struct Issue s[], int k) {
    int i, d, m, y, pos, shown = 0;
    long held, late;
    printf("Enter today's date.\n");
    readDate(&d, &m, &y);
    printf("\n--- ISSUED BOOKS REPORT ---\n");
    for (i = 0; i < k; i++) {
        if (!s[i].active)
            continue;
        pos = findBook(b, n, s[i].bookId);
        held = dayNumber(d, m, y) - dayNumber(s[i].day, s[i].month, s[i].year);
        late = held - LOAN_DAYS;
        printf("Member %d - %s: ", s[i].memberId, b[pos].title);
        if (late > 0)
            printf("OVERDUE by %ld days (fine so far Rs. %ld)\n",
                   late, late * FINE_PER_DAY);
        else
            printf("%ld day(s) left\n", -late);
        shown++;
    }
    if (shown == 0)

        printf("No books are currently issued.\n");
}
int main(void) {
    struct Book books[MAX_BOOKS];
    struct Issue issues[MAX_ISSUES];
    int bookCount = 0, issueCount = 0, choice;
    do {
        printf("\n--- LIBRARYLOOP SYSTEM ---\n");
        printf("1. Add Book\n");
        printf("2. View All Books\n");
        printf("3. Search Book\n");
        printf("4. Issue Book\n");
        printf("5. Return Book and Calculate Fine\n");
        printf("6. Issued Books / Overdue Report\n");
        printf("7. Exit\n");
        printf("Enter your choice: ");
        if (scanf("%d", &choice) != 1)
            break;
        switch (choice) {
            case 1: addBook(books, &bookCount); break;
            case 2: displayBooks(books, bookCount); break;
            case 3: searchBook(books, bookCount); break;
            case 4: issueBook(books, bookCount, issues, &issueCount); break;
            case 5: returnBook(books, bookCount, issues, issueCount); break;
            case 6: overdueReport(books, bookCount, issues, issueCount); break;
            case 7: printf("Exiting LibraryLoop. Thank you!\n"); break;
            default: printf("Invalid choice. Try again.\n");
        }
    } while (choice != 7);
    return 0;
}
