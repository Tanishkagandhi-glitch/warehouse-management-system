
#include <stdio.h>
#include <stdlib.h>


struct Node {
    int id, quantity;
    char name[30];
    struct Node *next;
};

struct Tree {
    int id;
    struct Tree *left, *right;
};

struct Node *head = NULL;
struct Tree *root = NULL;

// BST insertion
struct Tree* insert(struct Tree *r, int id) {
    if (r == NULL) {
        r = malloc(sizeof(struct Tree));
        r->id = id;
        r->left = r->right = NULL;
        return r;
    }

    if (id < r->id)
        r->left = insert(r->left, id);
    else if (id > r->id)
        r->right = insert(r->right, id);

    return r;
}

// Add product
void addProduct() {
    struct Node *n = malloc(sizeof(struct Node));

    printf("Enter ID: ");
    scanf("%d", &n->id);
    struct Node *temp=head;
    while(temp!=NULL)
    {
        if(temp->id==n->id)
        {
            printf("Product is already exists!\n");
            free(n);
            return;
        }
        temp=temp->next;
    }
    printf("Enter Name: ");
    scanf("%29s", n->name);

    printf("Enter Quantity: ");
    scanf("%d", &n->quantity);

    n->next = head;
    head = n;

    root = insert(root, n->id);

    printf("Product Added!\n");
}

// Display products
void display() {
    struct Node *temp = head;

    while (temp != NULL) {
        printf("%d  %s  %d\n",
        temp->id, temp->name, temp->quantity);

        temp = temp->next;
    }
}

// Search using Linked List
void searchProduct() {
    int id;
    struct Node *temp = head;

    printf("Enter ID: ");
    scanf("%d", &id);

    while (temp != NULL) {
        if (temp->id == id) {
            printf("Found: %s\n", temp->name);
            printf("Quantity: %d\n", temp->quantity);
            return;
        }
        temp = temp->next;
    }

    printf("Product Not Found\n");
}

// Search using BST
int searchBST(struct Tree *r, int id) {
    if (r == NULL)
        return 0;

    if (r->id == id)
        return 1;

    if (id < r->id)
        return searchBST(r->left, id);

    return searchBST(r->right, id);
}

// Update quantity
void update() {
    int id, qty;
    struct Node *temp = head;

    printf("Enter ID: ");
    scanf("%d", &id);

    while (temp != NULL) {
        if (temp->id == id) {
            printf("Enter New Quantity: ");
            scanf("%d", &qty);

            temp->quantity = qty;
            printf("Stock Updated!\n");
            return;
        }
        temp = temp->next;
    }

    printf("Product Not Found\n");
}

int main() {
    int choice, id;

    do {
        printf("\n--- WAREHOUSE STOCK ---\n");
        printf("1. Add Product\n");
        printf("2. Display Products\n");
        printf("3. Search Product\n");
        printf("4. Search Using BST\n");
        printf("5. Update Quantity\n");
        printf("6. Exit\n");

        printf("Enter Choice: ");
        scanf("%d", &choice);

        switch(choice) {
            case 1:
                addProduct();
                break;

            case 2:
                display();
                break;

            case 3:
                searchProduct();
                break;

            case 4:
                printf("Enter ID: ");
                scanf("%d", &id);

                if (searchBST(root, id))
                    printf("ID Found\n");
                else
                    printf("ID Not Found\n");
                break;

            case 5:
                update();
                break;

            case 6:
                printf("Thank You!");
                break;

            default:
                printf("Invalid Choice\n");
        }

    } while(choice != 6);

    return 0;
}
