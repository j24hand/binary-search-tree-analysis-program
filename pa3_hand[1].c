#include <stdio.h>
#include <stdlib.h>
#include "bst.h"
#define INPUT_FILE_NAME "pa3_data.txt"

// COP 3502C Summer 2025
// Student Name: TODO_Richard_Hand
// File Name: pa3_hand.c
// Note: Rename to use your actual surname. File name should be in lowercase.
// You must remove any whitespaces or dashes from your surname.
// Note: DO NOT modify or remove TODO comments as it will interfere
// with the grading system.


// function prototypes defined here
// the function definitions are located below the main function
int count_at_level(BSTNode* root, int level);
int sum_at_level(BSTNode* root, int level);
void solve_mystery(BSTNode* root, int level, char* str, int* pos);
void display_info(BSTree* tree, int level);
char ascii_to_char(int ascii);


int main(void) {
    // read the input file
    FILE* ifile = fopen(INPUT_FILE_NAME, "r");

    // check if the file was opened
    if(ifile == NULL) {
        // if there was a problem, simply return a 1
        printf("There was a problem opening the file. Abort!\n");
        return 1;
    }

    // read level information
    int level;
    fscanf(ifile, "%d", &level);

    // read number of nodes from file
    int node_count;
    fscanf(ifile, "%d", &node_count);

    // create a tree
    BSTree* tree = bst_create();
    int value;

    // iterate and process one node at a time
    for(int i = 0; i < node_count; i++) {
        fscanf(ifile, "%d", &value);

        // insert the value to the tree
        bst_insert(tree, value);
    }

    // close the input file
    fclose(ifile);

    // display info
    display_info(tree, level);

    // destroy the tree
    bst_destroy(tree);

    return 0;
}


int count_at_level(BSTNode* root, int level) {
    // TODO 1 START
    // TODO: Complete the recursive function that takes a pointer to the root
    // of a binary search tree (root) and non-negative integer (level).
    // This function returns the number of nodes at the specified level.

    // If the base case tree is empty, it would return 0
    if (root == NULL)
        return 0;

    // When level equals 0, returns 1 for the node
    if (level == 0)
        return 1;

    // Left and right subtrees will decreased by 1
    return count_at_level(root->left, level - 1) + count_at_level(root->right, level - 1);
    // TODO 1 END
}


int sum_at_level(BSTNode* root, int level) {
    // TODO 2 START
    // TODO: Complete the recursive function that takes a pointer to the root
    // of a binary search tree (root) and non-negative integer (level).
    // This function returns the sum of the values of all nodes at
    // the specified level.

    // If the base case tree is empty, it would return 0
    if (root == NULL)
        return 0;

     // When level equals 0, returns the root data
    if (level == 0)
        return root->data;

    // Left and right subtrees will decreased by 1
    return sum_at_level(root->left, level - 1) + sum_at_level(root->right, level - 1);
    // TODO 2 END
}


void solve_mystery(BSTNode* root, int level, char* str, int* pos) {
    // TODO 3 START
    // TODO: Implement a recursive function that visits nodes at the given level,
    // converts their integer values (ASCII codes) to characters,
    // and appends these characters to the string `str` starting at index `pos`.
    // Make sure to update `pos` as characters are added.
    // The resulting string should have the characters arranged in ascending order.

    // If the tree is empty, it returns nothing
    if (root == NULL)
        return;

    // When the specified level equals 0, convert data to character and insert it into a string
    if (level == 0) {
        char c = ascii_to_char(root->data); // Convert integer to ASCII character
        int i = *pos;

        // To keep the string sorted in ascending order shift characters to the right
        while (i > 0 && str[i - 1] > c) {
            str[i] = str[i - 1];
            i--;
        }

        // Insert characters
        str[i] = c;
        (*pos)++;
    } else {
        // Recursive (solve_mystery) left and right subtrees and decreases level
        solve_mystery(root->left, level - 1, str, pos);
        solve_mystery(root->right, level - 1, str, pos);
    }

    // TODO 3 END
}


void display_info(BSTree* tree, int level) {
    // helper function that prints all the
    // information derived from the function calls;
    // it also prints out the mystery word string

    // get the number of nodes at given level
    int nLevel = count_at_level(tree->root, level);

    // get the sum of nodes at given level
    int sLevel = sum_at_level(tree->root, level);

    // print all the computed info
    printf("Level: %d\n", level);
    printf("Node Count: %d\n", nLevel);
    printf("Node Sum: %d\n", sLevel);
    printf("Mystery Word: ");

    // check if there are nodes in the level
    if(nLevel > 0) {
        // build a dynamic string that will hold
        // the mystery word
        char* str = malloc( sizeof(char) * (nLevel + 1) );

        int pos = 0;
        solve_mystery(tree->root, level, str, &pos);
        str[pos] = '\0';        // null terminate the string
        printf("%s", str);

        // deallocate the string
        free(str);
    }
    else {
        // no nodes at this level
        printf("<None>");
    }

    // print a newline
    printf("\n");
}


char ascii_to_char(int ascii) {
    // helper function that converts an int
    // ascii into a char
    return (char)ascii;
}
