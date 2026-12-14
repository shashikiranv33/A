1111111111111
#include <stdio.h>
#include <stdlib.h>
struct node {
    int data;
    struct node *next;
};
struct node *head = NULL;
// a) Insert node at a given position
void insert() {
    struct node *newnode, *temp;
    int pos, i;
    newnode = (struct node *)malloc(sizeof(struct node));
    printf("Enter data: ");
    scanf("%d", &newnode->data);
    newnode->next = NULL;
    printf("Enter position: ");
    scanf("%d", &pos);
    if (pos < 1) {
        printf("Invalid position\n");
        free(newnode);
        return;
    }
    if (pos == 1) {
        newnode->next = head;
        head = newnode;
    } else {
        temp = head;
        for (i = 1; i < pos - 1 && temp != NULL; i++)
            temp = temp->next;
        if (temp == NULL) {
            printf("Invalid position\n");
            free(newnode);
            return;
        }
        newnode->next = temp->next;
        temp->next = newnode;
    }
    printf("Node inserted successfully\n");
}
// b) Delete node from a given position
void deletePos() {
    struct node *temp, *del;
    int pos, i;
    printf("Enter position: ");
    scanf("%d", &pos);
    if (head == NULL || pos < 1) {
        printf("Invalid position or empty list\n");
        return;
    }
    temp = head;
    if (pos == 1) {
        head = head->next;
        free(temp);
    } else {
        for (i = 1; i < pos - 1 && temp != NULL; i++)
            temp = temp->next;
        if (temp == NULL || temp->next == NULL) {
            printf("Invalid position\n");
            return;
        }
        del = temp->next;
        temp->next = del->next;
        free(del);
    }
    printf("Node deleted successfully\n");
}
// c) Search for a given value
void search() {
    struct node *temp = head;
    int value, pos = 1;
    printf("Enter value to search: ");
    scanf("%d", &value);
    while (temp != NULL) {
        if (temp->data == value) {
            printf("Element found at position %d\n", pos);
            return;
        }
        temp = temp->next;
        pos++;
    }
    printf("Element not found\n");
}
// d) Delete first node containing a given value
void deleteValue() {
    struct node *temp = head, *prev = NULL;
    int value;
    printf("Enter value to delete: ");
    scanf("%d", &value);
    while (temp != NULL && temp->data != value) {
        prev = temp;
        temp = temp->next;
    }
    if (temp == NULL) {
        printf("Element not found\n");
        return;
    }
    if (prev == NULL)
        head = temp->next;
    else
        prev->next = temp->next;
    free(temp);
    printf("Node deleted successfully\n");
}
// e) Count total number of nodes
void count() {
    struct node *temp = head;
    int c = 0;
    while (temp != NULL) {
        c++;
        temp = temp->next;
    }
    printf("Total nodes = %d\n", c);
}
// f) Display all nodes
void display() {
    struct node *temp = head;
    if (head == NULL) {
        printf("List is empty\n");
        return;
    }
    printf("Linked List: ");
    while (temp != NULL) {
        printf("%d -> ", temp->data);
        temp = temp->next;
    }
    printf("NULL\n");
}
// g) Free all allocated memory
void exitList() {
    struct node *temp;
    while (head != NULL) {
        temp = head;
        head = head->next;
        free(temp);
    }
    printf("Memory released successfully\n");
}
int main() {
    int choice;
    while (1) {
        printf("\n--- SINGLY LINKED LIST ---\n");
        printf("1. Insert\n");
        printf("2. Delete at position\n");
        printf("3. Search\n");
        printf("4. Delete by value\n");
        printf("5. Count\n");
        printf("6. Display\n");
        printf("7. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        switch (choice) {
            case 1: insert(); break;
            case 2: deletePos(); break;
            case 3: search(); break;
            case 4: deleteValue(); break;
            case 5: count(); break;
            case 6: display(); break;
            case 7: exitList(); return 0;
            default: printf("Invalid choice\n");
        }
    }
    return 0;
}


2........
    #include <stdio.h>
#include <stdlib.h>
struct node {
    int data;
    struct node *prev, *next;
};
struct node *head = NULL;
// Insert node at given position
void insert(int value, int pos) {
    struct node *newnode, *temp;
    int i;
    newnode = (struct node*)malloc(sizeof(struct node));
    newnode->data = value;
    newnode->prev = NULL;
    newnode->next = NULL;
    if (pos < 1) {
        printf("Invalid position\n");
        free(newnode);
        return;
    }
    if (pos == 1) {
        newnode->next = head;
        if (head != NULL)
            head->prev = newnode;
        head = newnode;
    } else {
        temp = head;
        for (i = 1; i < pos - 1 && temp != NULL; i++)
            temp = temp->next;
        if (temp == NULL) {
            printf("Invalid position\n");
            free(newnode);
            return;
        }
        newnode->next = temp->next;
        newnode->prev = temp;
        if (temp->next != NULL)
            temp->next->prev = newnode;
        temp->next = newnode;
    }
    printf("Node inserted\n");
}
// Delete node at given position
void deletePos(int pos) {
    struct node *temp;
    int i;
    temp = head;
    if (pos < 1 || head == NULL) {
        printf("Invalid position or empty list\n");
        return;
    }
    for (i = 1; i < pos && temp != NULL; i++)
        temp = temp->next;
    if (temp == NULL) {
        printf("Invalid position\n");
        return;
    }
    if (temp->prev != NULL)
        temp->prev->next = temp->next;
    else
        head = temp->next;
    if (temp->next != NULL)
        temp->next->prev = temp->prev;
    free(temp);
    printf("Node deleted\n");
}
// Search an element
void search(int value) {
    struct node *temp = head;
    int pos = 1;
    while (temp != NULL) {
        if (temp->data == value) {
            printf("Found at position %d\n", pos);
            return;
        }
        temp = temp->next;
        pos++;
    }
    printf("Element not found\n");
}
// Delete first occurrence of a value
void deleteValue(int value) {
    struct node *temp = head;
    while (temp != NULL && temp->data != value)
        temp = temp->next;
    if (temp == NULL) {
        printf("Element not found\n");
        return;
    }
    if (temp->prev != NULL)
        temp->prev->next = temp->next;
    else
        head = temp->next;
    if (temp->next != NULL)
        temp->next->prev = temp->prev;
    free(temp);
    printf("Element deleted\n");
}
// Count nodes
void count() {
    struct node *temp = head;
    int c = 0;
    while (temp != NULL) {
        c++;
        temp = temp->next;
    }
    printf("Total nodes = %d\n", c);
}
// Display nodes
void display() {
    struct node *temp = head;
    if (head == NULL) {
        printf("List is empty\n");
        return;
    }
    printf("NULL <-> ");
    while (temp != NULL) {
        printf("%d <-> ", temp->data);
        temp = temp->next;
    }
    printf("NULL\n");
}
// Free memory
void freeList() {
    struct node *temp;
    while (head != NULL) {
        temp = head;
        head = head->next;
        free(temp);
    }
}
// Main function
int main() {
    int choice, value, pos;
    while (1) {
        printf("\n1.Insert\n2.Delete Position\n3.Search\n");
        printf("4.Delete Value\n5.Count\n6.Display\n7.Exit\n");
        printf("Enter choice: ");
        scanf("%d", &choice);
        switch (choice) {
            case 1:
                printf("Enter value and position: ");
                scanf("%d%d", &value, &pos);
                insert(value, pos); break;
            case 2:
                printf("Enter position: ");
                scanf("%d", &pos);
                deletePos(pos); break;
            case 3:
                printf("Enter value: ");
                scanf("%d", &value);
                search(value); break;
            case 4:
                printf("Enter value: ");
                scanf("%d", &value);
                deleteValue(value); break;
            case 5: count(); break;
            case 6: display(); break;
            case 7:
                freeList();
                printf("Memory released. Exiting...\n");
                return 0;
            default: printf("Invalid choice\n");
        }
    }
}


3.......
    #include <stdio.h>
#include <stdlib.h>
struct node {
    int row, col, value;
    struct node *next;
};
struct node *head = NULL;
int r, c;
// a) Create sparse matrix
void create() {
    int i, j, x;
    struct node *newnode, *temp;
    printf("Enter rows and columns: ");
    scanf("%d%d", &r, &c);
    printf("Enter matrix elements:\n");
    for(i = 0; i < r; i++) {
        for(j = 0; j < c; j++) {
            scanf("%d", &x);
            if(x != 0) {
                newnode = (struct node*)malloc(sizeof(struct node));
                newnode->row = i;
                newnode->col = j;
                newnode->value = x;
                newnode->next = NULL;
                if(head == NULL)
                    head = newnode;
                else {
                    temp = head;
                    while(temp->next != NULL)
                        temp = temp->next;
                    temp->next = newnode;
                }
            }
        }
    }
}
// b) Display linked list
void displayList() {
    struct node *temp = head;
    printf("HEAD -> ");
    while(temp != NULL) {
        printf("[%d | %d | %d] -> ",
        temp->row, temp->col, temp->value);
        temp = temp->next;
    }
    printf("NULL\n");
}
// c) Display original matrix
void displayMatrix() {
    int i, j;
    struct node *temp;
    for(i = 0; i < r; i++) {
        for(j = 0; j < c; j++) {
            temp = head;
            while(temp != NULL && (temp->row != i || temp->col != j)) {
                temp = temp->next;
            }
            if(temp != NULL)
                printf("%d\t", temp->value);
            else
                printf("0\t");
        }
        printf("\n");
    }
}
// d) Free allocated memory
void freeList() {
    struct node *temp;
    while(head != NULL) {
        temp = head;
        head = head->next;
        free(temp);
    }
    printf("Memory released successfully\n");
}
// Main function
int main() {
    int choice;
    while(1) {
        printf("\n1. Create Sparse Matrix");
        printf("\n2. Display Linked List");
        printf("\n3. Display Original Matrix");
        printf("\n4. Exit");
        printf("\nEnter your choice: ");
        scanf("%d", &choice);
        switch(choice) {
            case 1: create(); break;
            case 2: displayList(); break;
            case 3:
                if(r == 0 || c == 0)
                    printf("Create matrix first\n");
                else
                    displayMatrix();
                break;
            case 4: freeList(); return 0;
            default: printf("Invalid choice\n");
        }
    }
}
4.....#include <stdio.h>
#include <stdlib.h>
struct node {
    int info;
    struct node *lchild, *rchild;
};
typedef struct node *NODE;
NODE root = NULL;
NODE insert(NODE t, int x) {
    if (t == NULL) {
        t = (NODE)malloc(sizeof(struct node));
        t->info = x;
        t->lchild = t->rchild = NULL;
    } else if (x < t->info)
        t->lchild = insert(t->lchild, x);
    else
        t->rchild = insert(t->rchild, x);
    return t;
}
void inorder(NODE t) {
    if (t == NULL) return;
    inorder(t->lchild);
    printf("%d ", t->info);
    inorder(t->rchild);
}
void preorder(NODE t) {
    if (t == NULL) return;
    printf("%d ", t->info);
    preorder(t->lchild);
    preorder(t->rchild);
}
void postorder(NODE t) {
    if (t == NULL) return;
    postorder(t->lchild);
    postorder(t->rchild);
    printf("%d ", t->info);
}
int main() {
    int ch, n, x, i;
    while (1) {
        printf("\n1.Create  2.Traverse  3.Exit\n");
        printf("Enter choice: ");
        scanf("%d", &ch);
        switch (ch) {
            case 1:
                printf("Enter N: ");
                scanf("%d", &n);
                printf("Enter %d elements: ", n);
                for (i = 0; i < n; i++) {
                    scanf("%d", &x);
                    root = insert(root, x);
                }
                break;
            case 2:
                printf("Inorder  : ");
                inorder(root);
                printf("\nPreorder : ");
                preorder(root);
                printf("\nPostorder: ");
                postorder(root);
                printf("\n");
                break;
            case 3: return 0;
            default: printf("Invalid choice\n");
        }
    }
}
5.......
    #include <stdio.h>
#include <stdlib.h>
struct node {
    int info;
    struct node *lchild, *rchild;
};
typedef struct node *NODE;
NODE root = NULL;
NODE insert(NODE t, int x) {
    if (t == NULL) {
        t = (NODE)malloc(sizeof(struct node));
        t->info = x;
        t->lchild = t->rchild = NULL;
    } else if (x < t->info)
        t->lchild = insert(t->lchild, x);
    else
        t->rchild = insert(t->rchild, x);
    return t;
}
void search(int key) {
    NODE cur = root;
    while (cur != NULL) {
        if (key == cur->info) {
            printf("Search successful\n");
            return;
        }
        if (key < cur->info)
            cur = cur->lchild;
        else
            cur = cur->rchild;
    }
    printf("Search not successful\n");
}
int main() {
    int ch, n, x, i;
    while (1) {
        printf("\n1.Create  2.Search  3.Exit\nEnter choice: ");
        scanf("%d", &ch);
        switch (ch) {
            case 1:
                printf("Enter N: ");
                scanf("%d", &n);
                printf("Enter %d elements: ", n);
                for (i = 0; i < n; i++) {
                    scanf("%d", &x);
                    root = insert(root, x);
                }
                break;
            case 2:
                printf("Enter key: ");
                scanf("%d", &x);
                search(x);
                break;
            case 3: return 0;
            default: printf("Invalid choice\n");
        }
    }
}
6...
    #include <stdio.h>
#include <stdlib.h>
struct node {
    int info;
    struct node *lchild, *rchild;
};
typedef struct node *NODE;
NODE root = NULL;
// Function to insert elements into BST
NODE insert(NODE t, int x) {
    if (t == NULL) {
        t = (NODE)malloc(sizeof(struct node));
        t->info = x;
        t->lchild = t->rchild = NULL;
    } else if (x < t->info)
        t->lchild = insert(t->lchild, x);
    else
        t->rchild = insert(t->rchild, x);
    return t;
}
// Function to find minimum and maximum
void minMax() {
    NODE cur = root;
    if (root == NULL) {
        printf("Tree is empty\n");
        return;
    }
    // Find minimum element
    while (cur->lchild != NULL)
        cur = cur->lchild;
    printf("Minimum element = %d\n", cur->info);
    // Start again from root
    cur = root;
    // Find maximum element
    while (cur->rchild != NULL)
        cur = cur->rchild;
    printf("Maximum element = %d\n", cur->info);
}
int main() {
    int ch, n, x, i;
    while (1) {
        printf("\n1.Create  2.Find Min & Max  3.Exit\n");
        printf("Enter choice: ");
        scanf("%d", &ch);
        switch (ch) {
            case 1:
                printf("Enter N: ");
                scanf("%d", &n);
                printf("Enter %d elements: ", n);
                for (i = 0; i < n; i++) {
                    scanf("%d", &x);
                    root = insert(root, x);
                }
                break;
            case 2: minMax(); break;
            case 3: return 0;
            default: printf("Invalid choice\n");
        }
    }
}
77....
    #include <stdio.h>
void heapify(int a[], int n, int i) {
    int largest = i, l = 2 * i + 1, r = 2 * i + 2, t;
    if (l < n && a[l] > a[largest]) largest = l;
    if (r < n && a[r] > a[largest]) largest = r;
    if (largest != i) {
        t = a[i];
        a[i] = a[largest];
        a[largest] = t;
        heapify(a, n, largest);
    }
}
int main() {
    int a[50], n, i;
    printf("Enter n: ");
    scanf("%d", &n);
    printf("Enter %d elements: ", n);
    for (i = 0; i < n; i++)
        scanf("%d", &a[i]);
    for (i = n / 2 - 1; i >= 0; i--)
        heapify(a, n, i);
    printf("Max heap: ");
    for (i = 0; i < n; i++)
        printf("%d ", a[i]);
    printf("\n");
    return 0;
}
88....
    #include <stdio.h>
#include <string.h>
#define M 10
struct record {
    int id, flag;
    char name[20];
} ht[M];
int main() {
    FILE *in;
    int n, i, id, loc;
    char name[20];
    printf("Enter number of records (max 10): ");
    scanf("%d", &n);
    if (n < 0 || n > M) {
        printf("Cannot proceed\n");
        return 0;
    }
    in = fopen("Input.txt", "r");
    if (in == NULL) {
        printf("Cannot open file\n");
        return 0;
    }
    for (i = 0; i < n; i++) {
        if (fscanf(in, "%d %19s", &id, name) != 2) {
            printf("Invalid or insufficient records in file\n");
            break;
        }
        loc = id % M;
        while (ht[loc].flag == 1) {
            printf("Collision at %d\n", loc);
            loc = (loc + 1) % M;
        }
        ht[loc].id = id;
        strcpy(ht[loc].name, name);
        ht[loc].flag = 1;
        printf("The address of record %d is %02d\n", i + 1, loc);
    }
    fclose(in);
    printf("\nThe hash table contents are:\n");
    for (i = 0; i < M; i++) {
        if (ht[i].flag == 1)
            printf("%02d\t%d\t%s\n", i, ht[i].id, ht[i].name);
        else
            printf("%02d\t##\n", i);
    }
    return 0;
}


9.....#include <stdio.h>
void bfs(int a[10][10], int n, int u) {
    int f = 0, r = -1, q[10], s[10] = {0};
    q[++r] = u;
    s[u] = 1;
    printf("Nodes visited from %d: ", u);
    while (f <= r) {
        u = q[f++];
        printf("%d ", u);
        for (int v = 0; v < n; v++) {
            if (a[u][v] == 1 && s[v] == 0) {
                s[v] = 1;
                q[++r] = v;
            }
        }
    }
    printf("\n");
}
int main() {
    int a[10][10], n;
    printf("Enter no. of nodes: ");
    scanf("%d", &n);
    printf("Enter adjacency matrix:\n");
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            scanf("%d", &a[i][j]);
    for (int source = 0; source < n; source++)
        bfs(a, n, source);
    return 0;
}



10.....#include <stdio.h>
int a[10][10], s[10], n;
void dfs(int u) {
    s[u] = 1;
    printf("%d ", u);
    for (int v = 0; v < n; v++)
        if (a[u][v] == 1 && s[v] == 0)
            dfs(v);
}
int main() {
    printf("Enter no. of nodes: ");
    scanf("%d", &n);
    printf("Enter adjacency matrix:\n");
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            scanf("%d", &a[i][j]);
    for (int source = 0; source < n; source++) {
        for (int i = 0; i < n; i++)
            s[i] = 0;
        printf("Nodes visited from %d: ", source);
        dfs(source);
        printf("\n");
    }
    return 0;
}
