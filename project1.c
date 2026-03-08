//sereen hassan karakra 12222377 sec1
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Constant to specify the current tree structure for further operations to maintain the BST structure.
#define SORT_BY_ID 1
#define SORT_BY_NAME 2
#define SORT_BY_DATE 3
#define SORT_BY_DURATION 4
int sortingCriterion = SORT_BY_ID; // GLOBAL varabel

// Step 1: Pointer type for Task
typedef struct Task* TaskPtr;

// Step 2: Task struct
struct Task {
    int id;
    char name[100];
    char date[20];
    float duration;
    char status[20];
    TaskPtr left, right;  //Left & right child
};

// Step 3: BST type(pointer)
typedef TaskPtr BST;

//***********************************************************************************************
// Function Declarations
void displayMenu();
BST createTask(int id, const char* name, const char* date, float duration);
BST insertByID(BST root, BST newTask);
BST loadTasksFromFile(BST root, const char* filename);
void printTasksInTree(BST root) ;
BST addNewTask(BST root);
BST deleteTask(BST root, int id);
BST searchByName(BST root, const char* name);//search by using the name
void performTask(BST root, int id);
void viewUnperformedTasks(BST root);
void viewPerformedTasks(BST root);
BST restructureTree(BST root, int criterion);
void collectTasksToArray(BST root, BST* taskArray, int* index);
int compareTasks(BST a, BST b);
BST insertByAttribute(BST root, BST newNode);
void freeTree(BST root);
int treeSize(BST root) ;
//void viewTreeInfo(BST root);*/
//**********************************************************************************************
// main function
int main() {
    BST root = NULL;
    int choice;

    do {
        displayMenu();
        printf("Enter your choice (1-10) please ^-^: ");
        scanf("%d", &choice);
        getchar();  // To consume the newline after the integer input

        switch (choice) {
            case 1:
                root = loadTasksFromFile(root, "tasks.txt");
                printTasksInTree( root) ;
                break;
            case 2:
                root = addNewTask(root);
                 printTasksInTree( root) ;


                break;
           case 3: {
                int id;
                printf("Enter Task ID to delete: ");
                scanf("%d", &id);
                root = deleteTask(root, id);
                break;
            }
        case 4: {
    char name[100];
    printf("Enter Task Name to search: ");
    fgets(name, sizeof(name), stdin);
    name[strcspn(name, "\n")] = '\0';  // إزالة \n

    BST found = searchByName(root, name);
    if (found) {
        printf("Task found: ID: %d, Name: %s, Date: %s, Duration: %.2f, Status: %s\n",
               found->id, found->name, found->date, found->duration, found->status);
    } else {
        printf("Task not found.\n");
    }}

    break;

            case 5: {
                int id;
                printf("Enter Task ID to mark as performed: ");
                scanf("%d", &id);
                performTask(root, id);
                break;
            }
            case 6:
                printf("Unperformed Tasks:\n");
                viewUnperformedTasks(root);
                break;
            case 7:
                printf("Performed Tasks:\n");
                viewPerformedTasks(root);
                break;
          case 8: {
    int attr;
    printf("Restructure by:\n1. Task Name\n2. Task Date\n3. Task Duration\nEnter choice: ");
    scanf("%d", &attr);

    switch (attr) {
        case 1: root = restructureTree(root, SORT_BY_NAME); break;
        case 2: root = restructureTree(root, SORT_BY_DATE); break;
        case 3: root = restructureTree(root, SORT_BY_DURATION); break;
        default: printf("Invalid choice.\n");
    }
    break;
}
            case 9:
               // viewTreeInfo(root);
                break;
            case 10:
                printf("Exiting program.\n");
                break;
            default:
                printf("Invalid choice. Please try again.\n");
        }
    }   while (choice != 10);

    return 0;

}



//***********************************************************************************
// Function to display the menu to the user

void displayMenu() {
    printf("\nTask Management System (BST Version)\n");
    printf("1. Load Tasks File\n");
    printf("2. Add a New Task\n");
    printf("3. Delete a Task\n");
    printf("4. Search for a Task\n");
    printf("5. Perform a Task\n");
    printf("6. View Unperformed Tasks\n");
    printf("7. View Performed Tasks\n");
    printf("8. Restructure the Tasks BST\n");
    printf("9. View the tasks BST info\n");
    printf("10. Exit\n");
}
// function to generate a new node
BST createTask(int id, const char* name, const char* date, float duration) {
    BST newTask = (BST) malloc(sizeof(struct Task));  // Allocate memory for the new task
    if (newTask == NULL) {
        printf("Memory allocation failed!\n");
        exit(1);  // Exit if memory allocation fails
    }

    newTask->id = id;
    strcpy(newTask->name, name);  // Copy the name to the task
    strcpy(newTask->date, date);  // Copy the date to the task
    newTask->duration = duration;  // Set the task duration
    strcpy(newTask->status, "unperformed");  // Default status is "unperformed"
    newTask->left = newTask->right = NULL;  // Left and right children are NULL initially

    return newTask;
}





// Function to insert a new task into the BST by Task ID in order to insert it from the file
BST insertByID(BST root, BST newTask) {
    // If the tree is empty, return new task as the root
    if (root == NULL) {
        return newTask;
    }

    // If the new task's ID is smaller then insert  in the left
    if (newTask->id < root->id) {
        root->left = insertByID(root->left, newTask);
    }
    // If the new task's ID is larger then insert  in the right
    else if (newTask->id > root->id) {
        root->right = insertByID(root->right, newTask);
    }

    // Return the unchanged root if the task is exists
    return root;
}

//function to read from file
BST loadTasksFromFile(BST root, const char* filename) {
    if (sortingCriterion != SORT_BY_ID) {
root = restructureTree(root, SORT_BY_ID); // rebuild by ID
sortingCriterion = SORT_BY_ID;
if (root != NULL)
printf(" The system rebuild the tree by id if you want to rebuild it in other way chose\n 8. Restructure the Tasks BST please ");
}
    // Open the file in read mode
    FILE* file = fopen(filename, "r");
    if (!file) {
        // Error message if the file could not be opened
        printf("Error opening file: %s\n", filename);
        return root;  // Return the current root if file cannot be opened
    }

    int id;
    char name[100];
    char date[20];
    float duration;

    // Read tasks from the file and insert them into the tree
    while (fscanf(file, "%d#%99[^#]#%19[^#]#%f\n", &id, name, date, &duration) == 4) {
        // Create a new task node
        BST newTask = createTask(id, name, date, duration);
        // Insert the new task into the BST
        root = insertByID(root, newTask);
    }

    // Close the file after reading
    fclose(file);
    // Success message after tasks have been loaded from the file
    printf("Tasks loaded successfully from file.\n");
    return root;  // Return the updated tree with the new tasks
}
void printTasksInTree(BST root) {
    if (root != NULL) {
        // Print the current node's data
        printf("ID: %d, Name: %s, Date: %s, Duration: %.2f, Status: %s\n",
               root->id, root->name, root->date, root->duration, root->status);
        // Recursively print left and right subtrees
        printTasksInTree(root->left);
        printTasksInTree(root->right);
    }
}
 // Function to add a new task to the BST by the user
BST addNewTask(BST root) {
    if (sortingCriterion != SORT_BY_ID) {
        root = restructureTree(root, SORT_BY_ID); // rebuild by ID
        sortingCriterion = SORT_BY_ID;
if (root != NULL)
printf(" The system rebuild the tree by id if you want to rebuild it in other way chose\n 8. Restructure the Tasks BST please ");
}
    int id;
    char name[100], date[20];
    float duration;

    // Get user input for task details
    printf("Enter Task ID: ");
    scanf("%d", &id);
    getchar();  // Consume the newline character after integer input

    printf("Enter Task Name: ");
    fgets(name, sizeof(name), stdin);
    name[strcspn(name, "\n")] = '\0';  // Remove the newline character at the end of the string

    printf("Enter Task Date (DD/MM/YYYY): ");
    fgets(date, sizeof(date), stdin);
    date[strcspn(date, "\n")] = '\0';  // Remove the newline character at the end of the string

    printf("Enter Task Duration (in hours): ");
    scanf("%f", &duration);

    // Create the new task
    TaskPtr newTask = createTask(id, name, date, duration);
    root = insertByID(root, newTask);  // Insert the new task into the BST

    printf("New task added successfully!\n");
    return root;
}
// function to delete task
BST deleteTask(BST root, int id) {
    if (sortingCriterion != SORT_BY_ID) {
        root = restructureTree(root, SORT_BY_ID);
        sortingCriterion = SORT_BY_ID;
        if (root != NULL)
            printf("The system rebuilt the tree by ID. If you want to rebuild it in another way, choose option 8.\n");
    }

    if (root == NULL) return NULL;

    if (id < root->id) {
        root->left = deleteTask(root->left, id);
    } else if (id > root->id) {
        root->right = deleteTask(root->right, id);
    } else {
        // Found node to delete
        printf("Task with ID %d found and will be deleted.\n", id);
        if (root->left == NULL) {
            BST temp = root->right;
            free(root);
            return temp;
        } else if (root->right == NULL) {
            BST temp = root->left;
            free(root);
            return temp;
        } else {
            // Node has two children
            BST successor = root->right;
            while (successor->left != NULL) {
                successor = successor->left;
            }
            root->id = successor->id;
            strcpy(root->name, successor->name);
            strcpy(root->date, successor->date);
            root->duration = successor->duration;
            strcpy(root->status, successor->status);
            root->right = deleteTask(root->right, successor->id);
        }
    }

    return root;
}



// function to search  By Name
BST searchByName(BST root, const char* name) {
    if (sortingCriterion != SORT_BY_NAME) {
        root = restructureTree(root, SORT_BY_NAME);
        sortingCriterion = SORT_BY_NAME;
    }

    BST current = root;
    while (current != NULL) {
        int cmp = strcmp(name, current->name);
        if (cmp < 0) {
            current = current->left;
        } else if (cmp > 0) {
            current = current->right;
        } else {
            return current;
        }
    }

    return NULL;
}


//function  to change the task to perform
void performTask(BST root, int id) {
    if (sortingCriterion != SORT_BY_ID) {
root = restructureTree(root, SORT_BY_ID); // rebuild by ID
sortingCriterion = SORT_BY_ID;
if (root != NULL)
printf(" The system rebuild the tree by id if you want to rebuild it in other way chose\n 8. Restructure the Tasks BST please ");
}

    if (root == NULL) return;

    if (id < root->id)
        performTask(root->left, id);
    else if (id > root->id)
        performTask(root->right, id);
    else
        strcpy(root->status, "performed");
}
// function to view performed Tasks
void viewPerformedTasks(BST root) {
    if (sortingCriterion != SORT_BY_ID) {
root = restructureTree(root, SORT_BY_ID); // rebuild by ID
sortingCriterion = SORT_BY_ID;
if (root != NULL)
printf(" The system rebuild the tree by id if you want to rebuild it in other way chose\n 8. Restructure the Tasks BST please ");
}

    if (root == NULL) return;

    viewPerformedTasks(root->left);
    if (strcmp(root->status, "performed") == 0) {
        printf("ID: %d | Name: %s | Date: %s | Duration: %.2f | Status: %s\n",
               root->id, root->name, root->date, root->duration, root->status);
    }
    viewPerformedTasks(root->right);
}

// function to view Unperformed Tasks

void viewUnperformedTasks(BST root) {
   if (sortingCriterion != SORT_BY_ID) {
root = restructureTree(root, SORT_BY_ID); // rebuild by ID
sortingCriterion = SORT_BY_ID;
if (root != NULL)
printf(" The system rebuild the tree by id if you want to rebuild it in other way chose\n 8. Restructure the Tasks BST please  ");
}

    if (root == NULL) return;

    viewUnperformedTasks(root->left);
    if (strcmp(root->status, "unperformed") == 0) {
        printf("ID: %d | Name: %s | Date: %s | Duration: %.2f | Status: %s\n",
               root->id, root->name, root->date, root->duration, root->status);
    }
    viewUnperformedTasks(root->right);
}
// function to rebuild
BST restructureTree(BST root, int criterion) {
    sortingCriterion = criterion;

    // Step 1: Count number of tasks
    int size = treeSize(root);
    if (size == 0) return NULL;

    // Step 2: Copy pointers to array
    BST* taskArray = (BST*)malloc(sizeof(BST) * size);
    if (!taskArray) {
        printf("Memory allocation failed.\n");
        return root;
    }

    int index = 0;
    collectTasksToArray(root, taskArray, &index);

    // Step 3: Free old tree
    freeTree(root);
    // Step 4: Build new tree based on selected attribute
    BST newRoot = NULL;
    int i =0 ;
    for (i; i < size; i++) {
        taskArray[i]->left = taskArray[i]->right = NULL; // reset children
        newRoot = insertByAttribute(newRoot, taskArray[i]);
    }

    free(taskArray);
    printf("Tree restructured based on selected attribute.\n");
    return newRoot;
}

void collectTasksToArray(BST root, BST* taskArray, int* index) {
    if (root == NULL) return;
    collectTasksToArray(root->left, taskArray, index);
    taskArray[*index] = root;
    (*index)++;
    collectTasksToArray(root->right, taskArray, index);
}
//ccccccccccccccccccccccccc
int compareTasks(BST a, BST b) {
    switch (sortingCriterion) {
        case SORT_BY_ID:
            return a->id - b->id;
        case SORT_BY_NAME:
            return strcmp(a->name, b->name);
        case SORT_BY_DATE:
            return strcmp(a->date, b->date);
        case SORT_BY_DURATION:
            if (a->duration < b->duration) return -1;
            else if (a->duration > b->duration) return 1;
            else return 0;
        default:
            return 0;
    }
}
BST insertByAttribute(BST root, BST newNode) {
    if (root == NULL) return newNode;

    if (compareTasks(newNode, root) < 0)
        root->left = insertByAttribute(root->left, newNode);
    else
        root->right = insertByAttribute(root->right, newNode);

    return root;
}
void freeTree(BST root) {
    if (root == NULL) return;

    freeTree(root->left);
    freeTree(root->right);
    free(root);
}
//
int treeSize(BST root) {
    if (root == NULL) return 0;
    return 1 + treeSize(root->left) + treeSize(root->right);
}
