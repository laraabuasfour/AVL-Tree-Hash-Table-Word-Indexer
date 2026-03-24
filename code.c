// Name : Lara Saleh Abu Asfour
// ID : 1221484
// Section : 1

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define INITIAL_TABLE_SIZE 10 // Initial size of the hash table
#define LOAD_FACTOR 0.7 // Load factor threshold for rehashing

typedef struct node* TNode; // Define a pointer to a node
struct node {
    char word[150]; // Character array to store the word
    TNode right;
    TNode left;
    int height; // Height of the node in the AVL tree
    int frequency; // Frequency of the word
};

// Hash table node
typedef struct hashNode {
    char word[150];
    int frequency;
    int isActive; // To indicate if the slot is active
} HashNode;

HashNode* hashTable = NULL;
int tableSize = INITIAL_TABLE_SIZE; // Current size of the hash table
int elementCount = 0; // Number of elements in the hash table

// Function prototypes
TNode makeEmpty(TNode T); // Initialize AVL tree
TNode find(char word[], TNode T);
TNode findMin(TNode T);
TNode insert(char word[], TNode T);
TNode deleteWord(char word[], TNode T);
TNode createNode(char word[]);
TNode RSR(TNode T);
TNode LSR(TNode T);
TNode LRDR(TNode T);
TNode RLDR(TNode T);
int max (int rightHeight, int leftHeight);
int getHeight(TNode T);
void printInOrder(TNode T);
int isalphabatical(char x);
char tolowercase(char x);
void displayMainMenu();

int hashFunction(char word[], int tableSize);
void createHashTable();
void insertHashTable(char word[]);
void deleteHashTable(char word[]);
HashNode* searchHashTable(char word[]);
void rehash();
void printWordStatistics();
void printMostFrequentWord();
void printWordsWithFrequencyOne();
void printWordsAboveFrequency(int threshold);
void createHashTableFromTree(TNode T);

int main() {
    TNode T = NULL; // Initialize AVL tree
    T = makeEmpty(T); // Make the AVL tree empty
    int operation = 0;
    char word[150]; // Array to store input word
    FILE* input;

    createHashTable(); // Initialize hash table

    while (operation != 11) {
        displayMainMenu();
        scanf("%d", &operation);
        switch (operation) {
            case 1:
                input = fopen("input.txt", "r");
                if (input == NULL) {
                    printf("The file does not open.\n\n");
                    break;
                }
                printf("The loading operation is successful.\n");
                while (fscanf(input, "%s", word) == 1) { // Read words from file
                    // Convert word to lowercase
                    for (int i = 0; word[i]; i++) {
                        word[i] = tolowercase(word[i]);
                    }
                    int word1 = 1; // To check if the word is alphabetic or not
                    for (int i = 0; word[i] != '\0'; i++) {
                        if (!isalphabatical(word[i])) { // Check if word is alphabetic
                            word1 = 0; // Set flag to indicate non-alphabetic word
                            break;
                        }
                    }
                    if (word1) { // If word is alphabetic
                        T = insert(word, T); // Insert word into AVL tree
                        insertHashTable(word); // Insert word into hash table
                    }
                }
                fclose(input);
                break;
            case 2:
                printf("The tree is created.\n");
                break;
            case 3:
                printf("Please enter the word to insert it into the tree: ");
                scanf("%s", word);
                // Convert word to lowercase
                for (int i = 0; word[i]; i++) {
                    word[i] = tolowercase(word[i]);
                }
                int word1 = 1;
                for (int i = 0; word[i] != '\0'; i++) {
                    if (!isalphabatical(word[i])) {
                        word1 = 0;
                        break;
                    }
                }
                if (word1) {
                    T = insert(word, T);
                    insertHashTable(word);
                    printf("The word is inserted.\n\n");
                } else {
                    printf("The word is not alphabetical.\n\n");
                }
                break;
            case 4:
                printf("Enter the word to delete it from the tree: ");
                scanf("%s", word);
                // Convert the word to lowercase
                for (int i = 0; word[i]; i++) {
                    word[i] = tolowercase(word[i]);
                }
                word1 = 1;
                for (int i = 0; word[i] != '\0'; i++) {
                    if (!isalphabatical(word[i])) {
                        word1 = 0;
                        break;
                    }
                }
                if (word1) {
                    T = deleteWord(word, T);
                    deleteHashTable(word);
                    printf("The word is deleted.\n\n");
                } else {
                    printf("The word is not alphabetical.\n\n");
                }
                break;
            case 5:
                printInOrder(T);
                printf("The words are sorted in the tree.\n\n");
                break;
            case 6:
                createHashTableFromTree(T); // Create hash table from AVL tree
                printf("The hash table is created from the AVL tree.\n");
                break;
            case 7:
                printf("Please enter the word to insert it into the hash table: ");
                scanf("%s", word);
                // Convert word to lowercase
                for (int i = 0; word[i]; i++) {
                    word[i] = tolowercase(word[i]);
                }
                word1 = 1;
                for (int i = 0; word[i] != '\0'; i++) {
                    if (!isalphabatical(word[i])) {
                        word1 = 0;
                        break;
                    }
                }
                if (word1) {
                    insertHashTable(word);
                    printf("The word is inserted into the hash table.\n\n");
                } else {
                    printf("The word is not alphabetical.\n\n");
                }
                break;
            case 8:
                printf("Enter the word to delete it from the hash table: ");
                scanf("%s", word);
                // Convert the word to lowercase
                for (int i = 0; word[i]; i++) {
                    word[i] = tolowercase(word[i]);
                }
                word1 = 1;
                for (int i = 0; word[i] != '\0'; i++) {
                    if (!isalphabatical(word[i])) {
                        word1 = 0;
                        break;
                    }
                }
                if (word1) {
                    deleteHashTable(word);
                    printf("The word is deleted from the hash table.\n\n");
                } else {
                    printf("The word is not alphabetical.\n\n");
                }
                break;
            case 9:
                printf("Enter the word to search for in the hash table: ");
                scanf("%s", word);
                // Convert the word to lowercase
                for (int i = 0; word[i]; i++) {
                    word[i] = tolowercase(word[i]);
                }
                word1 = 1;
                for (int i = 0; word[i] != '\0'; i++) {
                    if (!isalphabatical(word[i])) {
                        word1 = 0;
                        break;
                    }
                }
                if (word1) {
                    HashNode* result = searchHashTable(word);
                    if (result != NULL) {
                        printf("The word '%s' is found with frequency: %d\n\n", result->word, result->frequency);
                    } else {
                        printf("The word '%s' is not found in the hash table.\n\n", word);
                    }
                } else {
                    printf("The word is not alphabetical.\n\n");
                }
                break;
            case 10:
                printWordStatistics();
                break;
            case 11:
                break;
            default:
                printf("Please choose a valid operation from 1 to 11.\n\n");
        }
    }
    return 0;
}

void displayMainMenu() {
    printf("Please choose an operation from 1 to 11:\n");
    printf("1. Load data from the file.\n");
    printf("2. Create the AVL tree.\n");
    printf("3. Insert a word to the AVL tree.\n");
    printf("4. Delete a word from the AVL tree.\n");
    printf("5. Print the words as sorted in the AVL tree.\n");
    printf("6. Create the Hash Table.\n");
    printf("7. Insert a word to the Hash table.\n");
    printf("8. Delete a word from the hash table.\n");
    printf("9. Search for a word in the hash table and print its frequency.\n");
    printf("10. Print words statistics.\n");
    printf("11. Exit the application.\n");
}

int isalphabatical(char x) {
    return (x >= 'a' && x <= 'z') || (x >= 'A' && x <= 'Z');
}

char tolowercase(char x) {
    if (x >= 'A' && x <= 'Z') {
        return x + ('a' - 'A');
    }
    return x;
}

// Function to create a new node with the given word
TNode createNode(char word[]) {
    TNode myNode = (TNode) malloc(sizeof(struct node));
    if (myNode == NULL) {
        printf("Memory allocation failed.\n");
        return NULL;
    }
    myNode->left = myNode->right = NULL;
    strcpy(myNode->word, word); // Copy word to node
    myNode->height = 0;
    myNode->frequency = 1;
    return myNode; // Return pointer to the new node
}

// Function to make the AVL tree empty
TNode makeEmpty(TNode T) {
    if (T != NULL) {
        makeEmpty(T->left); // Recursively make left subtree empty
        makeEmpty(T->right);
        free(T);
    }
    return NULL;
}

// Function to find a word in the AVL tree
TNode find(char word[], TNode T) {
    if (T == NULL) {
        return NULL; // Return NULL if tree is empty
    } else if (strcmp(word, T->word) < 0) {
        return find(word, T->left); // Search in the left subtree
    } else if (strcmp(word, T->word) > 0) {
        return find(word, T->right); // Search in the right subtree
    } else {
        return T; // Return pointer to node if word is found
    }
}

// Function to find the node with minimum word in the AVL tree
TNode findMin(TNode T) {
    if (T == NULL) {
        return NULL; // Return NULL if tree is empty
    } else if (T->left == NULL) {
        return T; // Return pointer to current node if left child is NULL
    } else {
        return findMin(T->left); // Recursively search in left subtree
    }
}

// Function to find the maximum of two numbers
int max(int rightHeight, int leftHeight) {
    return (rightHeight > leftHeight) ? rightHeight : leftHeight; // Return maximum of two numbers
}

// Function to get the height of a node
int getHeight(TNode T) {
    if (T == NULL)
        return -1;
    else
        return T->height;
}

// Function to perform right rotation
TNode RSR(TNode T) {
    TNode newRoot = T->left; // Store left child of current node
    T->left = newRoot->right; // Set left child of current node to right child of new root
    newRoot->right = T; // Set right child of new root to current node
    newRoot->height = max(getHeight(newRoot->right), getHeight(newRoot->left)) + 1; // Update height of new root
    T->height = max(getHeight(T->right), getHeight(T->left)) + 1; // Update height of current node
    return newRoot; // Return pointer to new root
}

// Function to perform left rotation
TNode LSR(TNode T) {
    TNode newRoot = T->right;
    T->right = newRoot->left;
    newRoot->left = T;
    newRoot->height = max(getHeight(newRoot->right), getHeight(newRoot->left)) + 1;
    T->height = max(getHeight(T->right), getHeight(T->left)) + 1;
    return newRoot;
}

// Function to perform left rotation followed by right rotation
TNode LRDR(TNode T) {
    T->left = LSR(T->left); // Perform left rotation on left child
    T = RSR(T); // Perform right rotation on current node
    return T;
}

// Function to perform right rotation followed by left rotation
TNode RLDR(TNode T) {
    T->right = RSR(T->right);
    T = LSR(T);
    return T;
}

// Function to insert a word into the AVL tree
TNode insert(char word[], TNode T) {
    if (T == NULL) {
        return createNode(word); // Create new node if tree is empty
    } else {
        if (strcmp(word, T->word) < 0) { // If word is less than current node's word
            T->left = insert(word, T->left); // Insert into left subtree
            if (getHeight(T->left) - getHeight(T->right) == 2) { // Check if tree is unbalanced
                if (strcmp(word, T->left->word) < 0) { // Check for single rotation
                    T = RSR(T); // Single right rotation
                } else {
                    T = LRDR(T); // Perform left-right double rotation
                }
            }
        } else if (strcmp(word, T->word) > 0) { // If word is greater than current node's word
            T->right = insert(word, T->right); // Insert into right subtree
            if (getHeight(T->right) - getHeight(T->left) == 2) { // Check if tree is unbalanced
                if (strcmp(word, T->right->word) > 0) { // Check for single rotation
                    T = LSR(T);
                } else {
                    T = RLDR(T);
                }
            }
        } else {
            T->frequency++; // Increment frequency if word already exists
        }
        T->height = max(getHeight(T->left), getHeight(T->right)) + 1; // Update height of current node
        return T; // Return pointer to root of updated tree
    }
}

// Function to delete a word from the AVL tree
TNode deleteWord(char word[], TNode T) {
    if (T == NULL) {
        printf("The word does not exist in the tree.\n\n");
    } else {
        if (strcmp(word, T->word) < 0) { // If word is less than current node's word
            T->left = deleteWord(word, T->left); // Delete from left subtree
        } else if (strcmp(word, T->word) > 0) { // If word is greater than current node's word
            T->right = deleteWord(word, T->right); // Delete from right subtree
        } else {
            if (T->frequency > 1) { // If word has frequency greater than 1
                T->frequency--; // Decrement frequency
            } else {
                if (T->left != NULL && T->right != NULL) { // If node has two children
                    TNode minRight = findMin(T->right); // Find minimum word in right subtree
                    strcpy(T->word, minRight->word); // Copy minimum word to current node
                    T->frequency = minRight->frequency; // Update frequency
                    T->right = deleteWord(minRight->word, T->right); // Delete minimum word from right subtree
                } else { // If node has one or no children
                    TNode temp = T; // Store current node
                    if (T->left == NULL) { // If node has no left child
                        T = T->right; // Update current node to right child
                    } else if (T->right == NULL) { // If node has no right child
                        T = T->left; // Update current node to left child
                    }
                    free(temp);
                }
            }
        }
        if (T != NULL) { // If tree is not empty
            T->height = max(getHeight(T->left), getHeight(T->right)) + 1; // Update height of current node
            int balance = getHeight(T->left) - getHeight(T->right); // Calculate balance factor
            if (balance > 1) { // If left subtree is taller
                if (getHeight(T->left->left) >= getHeight(T->left->right)) { // If left-left case
                    T = RSR(T);
                } else {
                    T = LRDR(T);
                }
            } else if (balance < -1) { // If right subtree is taller
                if (getHeight(T->right->right) >= getHeight(T->right->left)) {
                    T = LSR(T);
                } else {
                    T = RLDR(T);
                }
            }
        }
    }
    return T;
}

// Function to perform in-order traversal of the AVL tree
void printInOrder(TNode T) {
    if (T != NULL) {
        printInOrder(T->left); // Traverse left subtree
        printf("%s with frequency: %d\n\n", T->word, T->frequency);
        printInOrder(T->right); // Traverse right subtree
    }
}

// Hash table function
int hashFunction(char word[], int tableSize) {
    int hash = 0;
    for (int i = 0; word[i] != '\0'; i++) {
        hash = (hash * 31 + word[i]) % tableSize;
    }
    return hash;
}

// Function to insert a word into the hash table
void insertHashTableDirect(char word[], int frequency) {
    int hash = hashFunction(word, tableSize);
    int i = 0;
    while (hashTable[(hash + i * i) % tableSize].isActive && strcmp(hashTable[(hash + i * i) % tableSize].word, word) != 0) {
        i++;
    }
    int index = (hash + i * i) % tableSize;
    if (!hashTable[index].isActive) {
        strcpy(hashTable[index].word, word);
        hashTable[index].frequency = frequency;
        hashTable[index].isActive = 1;
        elementCount++;
    } else {
        hashTable[index].frequency += frequency; // Update frequency if word already exists
    }
}

// Function to traverse AVL tree and insert each word into the hash table
void fillHashTableFromTree(TNode T) {
    if (T != NULL) {
        fillHashTableFromTree(T->left); // Traverse left subtree
        insertHashTableDirect(T->word, T->frequency); // Insert word into hash table
        fillHashTableFromTree(T->right); // Traverse right subtree
    }
}

// Function to create the hash table from the AVL tree
void createHashTableFromTree(TNode T) {
    if (hashTable != NULL) {
        free(hashTable); // Free existing hash table if any
    }
    tableSize = INITIAL_TABLE_SIZE; // Reset table size
    elementCount = 0; // Reset element count
    hashTable = (HashNode*)malloc(tableSize * sizeof(HashNode));
    for (int i = 0; i < tableSize; i++) {
        hashTable[i].isActive = 0; // Initialize all slots as inactive
    }
    fillHashTableFromTree(T); // Fill hash table from AVL tree
    while ((float)elementCount / tableSize > LOAD_FACTOR) {
        rehash(); // Rehash if load factor exceeds threshold
    }
}

// Function to create the hash table
void createHashTable() {
    hashTable = (HashNode*)malloc(tableSize * sizeof(HashNode));
    for (int i = 0; i < tableSize; i++) {
        hashTable[i].isActive = 0; // Initialize all slots as inactive
    }
}

// Function to insert a word into the hash table
void insertHashTable(char word[]) {
    int hash = hashFunction(word, tableSize);
    int i = 0;
    while (hashTable[(hash + i * i) % tableSize].isActive && strcmp(hashTable[(hash + i * i) % tableSize].word, word) != 0) {
        i++;
    }
    int index = (hash + i * i) % tableSize;
    if (!hashTable[index].isActive) {
        strcpy(hashTable[index].word, word);
        hashTable[index].frequency = 1;
        hashTable[index].isActive = 1;
        elementCount++;
        if ((float)elementCount / tableSize > LOAD_FACTOR) {
            rehash();
        }
    } else {
        hashTable[index].frequency++;
    }
}

// Function to delete a word from the hash table
void deleteHashTable(char word[]) {
    int hash = hashFunction(word, tableSize);
    int i = 0;
    while (hashTable[(hash + i * i) % tableSize].isActive && strcmp(hashTable[(hash + i * i) % tableSize].word, word) != 0) {
        i++;
    }
    int index = (hash + i * i) % tableSize;
    if (hashTable[index].isActive) {
        if (hashTable[index].frequency > 1) {
            hashTable[index].frequency--;
        } else {
            hashTable[index].isActive = 0;
            elementCount--;
        }
    } else {
        printf("The word does not exist in the hash table.\n\n");
    }
}

// Function to search for a word in the hash table
HashNode* searchHashTable(char word[]) {
    int hash = hashFunction(word, tableSize);
    int i = 0;
    while (hashTable[(hash + i * i) % tableSize].isActive && strcmp(hashTable[(hash + i * i) % tableSize].word, word) != 0) {
        i++;
    }
    int index = (hash + i * i) % tableSize;
    if (hashTable[index].isActive) {
        return &hashTable[index];
    }
    return NULL;
}

// Function to rehash the hash table when the load factor exceeds the threshold
void rehash() {
    int oldTableSize = tableSize;
    tableSize = oldTableSize * 2;
    HashNode* oldHashTable = hashTable;

    createHashTable();
    elementCount = 0;
    for (int i = 0; i < oldTableSize; i++) {
        if (oldHashTable[i].isActive) {
            insertHashTableDirect(oldHashTable[i].word, oldHashTable[i].frequency);
        }
    }
    free(oldHashTable);
}

// Function to print word statistics
void printWordStatistics() {
    printMostFrequentWord();
    printWordsWithFrequencyOne();
    int threshold;
    printf("Enter a frequency threshold: ");
    scanf("%d", &threshold);
    printWordsAboveFrequency(threshold);
}

// Function to print the most frequent word
void printMostFrequentWord() {
    int maxFrequency = 0;
    char mostFrequentWord[150];
    for (int i = 0; i < tableSize; i++) {
        if (hashTable[i].isActive && hashTable[i].frequency > maxFrequency) {
            maxFrequency = hashTable[i].frequency;
            strcpy(mostFrequentWord, hashTable[i].word);
        }
    }
    if (maxFrequency > 0) {
        printf("The most frequent word is '%s' with a frequency of %d\n\n", mostFrequentWord, maxFrequency);
    } else {
        printf("No words found in the hash table.\n\n");
    }
}

// Function to print words with a frequency of 1
void printWordsWithFrequencyOne() {
    printf("Words with frequency 1:\n");
    int found = 0;
    for (int i = 0; i < tableSize; i++) {
        if (hashTable[i].isActive && hashTable[i].frequency == 1) {
            printf("%s\n", hashTable[i].word);
            found = 1;
        }
    }
    if (!found) {
        printf("No words with frequency 1 found.\n\n");
    } else {
        printf("\n");
    }
}

// Function to print words with a frequency greater than the given threshold
void printWordsAboveFrequency(int threshold) {
    printf("Words with frequency greater than %d:\n", threshold);
    int found = 0;
    for (int i = 0; i < tableSize; i++) {
        if (hashTable[i].isActive && hashTable[i].frequency > threshold) {
            printf("%s with frequency %d\n", hashTable[i].word, hashTable[i].frequency);
            found = 1;
        }
    }
    if (!found) {
        printf("No words with frequency greater than %d found.\n\n", threshold);
    } else {
        printf("\n");
    }
}
