/*
Step 1: Start 

Step 2: Validate Command Line Arguments
        Check argc < 2
        For each input file: 
            Check file extension is .txt.
            Check file can be opened.
            Avoid duplicate filenames.
            Store valid filenames in a file linked list.
        if non of the file is valid exit the program.

Step 3: Initialize Hash Table
        Create a hash table of size 27.
            Index 0–25 → letters a–z
            Index 26 → non-alphabet characters
            Initialize all hash table links to NULL.

Step 4: Create Database
        For each file in file list: Open file in read mode. Read words one by one from file.
        For each word: Convert word to lowercase. Find hash index using first character. Insert word into hash table.
        If word not present: Create main node (word, file count). Create sub node (filename, word count).
        If word present: 
        If file already exists:
            Increment word count.
        Else:
            Add new sub node. Increment file count.

Step 5: Display Database
        Traverse hash table from index 0 to 26.
        For each index: Traverse main nodes.
        For each main node: Print word and file count.
        Traverse and print sub nodes (filename, word count).

Step 6: Search Word 
        Read word from user.
        Convert to lowercase.
        Find hash index.
        Search main linked list: 
        If found: 
            Display files and word counts.
        Else:
            Print “Word not found”.

Step 7: Save Database
        Open output file.
        Traverse entire hash table.
        Write data in structured format:
        # index word filecount filename wordcount. Close file.

Step 8: Update Database
        Open saved database file.
        Read line by line.
        Extract index, word, file count, and sub-node details.
        Recreate hash table structure.

Step 9: Exit
        Free allocated memory.

Terminate program.
*/


#include <stdio.h>
#include "head.h"

int main(int argc, char *argv[])
{
    if(argc < 2)
    {
        printf("ERROR: Invalid command line argument\n");       // if arguments are less than 2 return failure
        return failure;
    }
    hash_table arr[27];
    f_list *head = NULL;        //has table link initilized with NULL address
    int create_count = 0;

    for (int i = 0; i < 27; i++)
    {
        arr[i].index = i;
        arr[i].link = NULL;
    }

    printf("----------------------------------------------------\n");
    printf("        WELCOME TO INVERTED SEARCH PROJECT\n");
    printf("----------------------------------------------------\n");

    if (validation(argc, argv, &head) == failure)
    {
        printf("Error: No valid files. Exiting\n"); // if validation fails non of the file is valid then terminate the program
        return failure;
    }
    printf("----------------------------------------------------\n");

    while (1)
    {
        int choice;
        printf("                ***** MENU *****\n");
        printf("1. Create Database\n");
        printf("2. Display Database\n");        //Menu
        printf("3. Search word\n");
        printf("4. Save Database\n");
        printf("5. Update Database\n");
        printf("6. Exit\n");
        printf("----------------------------------------------------\n");
        if (scanf("%d", &choice) != 1)
        {
            printf("Invalid input. Enter a number (1-6).\n");
            printf("----------------------------------------------------\n");
            while (getchar() != '\n');      // if the user by mistakenly enter any charactor we the code should not run infinetly.
            continue;
        }

        switch (choice)
        {
            case 1:
                if(create_count)        // for not creating multiple database
                {
                    printf("Database already created.\n");
                    printf("----------------------------------------------------\n");
                    break;
                }
                create_database(arr, head);   // function call for creating database
                create_count = 1;
                printf("Data base created successfully.\n");
                printf("----------------------------------------------------\n");
                break;

            case 2:
                display_database(arr);  // function call for displaying the database
                break;

            case 3:
            {
                char word[20];
                printf("Enter the word to search: ");
                scanf("%s", word);
                int index = get_index(word[0]);
                search_word(arr, word, index);      //function call for searching word
                printf("----------------------------------------------------\n");
                break;
            }

            case 4:
                char save_file[20];
                printf("Enter file name where you want to save the data: ");
                scanf("%s", save_file);
                if (file_extention(save_file) == failure)     // function call to check file extention with .txt or not
                {
                    printf("%s file is not with .txt extention\nSo, we are not saving database\n", save_file);
                    printf("----------------------------------------------------\n");
                    break;
                }
                FILE *fptr = fopen(save_file, "r");
                if (fptr != NULL)
                {
                    fseek(fptr, 0, SEEK_END);

                    if (ftell(fptr) != 0)       // function call to check wether the file is empty or not 
                    {
                        printf("ERROR: File is not empty\nSo, we are not saving database\n");
                        printf("----------------------------------------------------\n");
                        fclose(fptr);
                        break;
                    }
                    fclose(fptr);
                }
                fptr = fopen(save_file, "w");
                save_database(arr, fptr);    //function call for save database
                fclose(fptr);
                printf("Save database implemented successfully\n");
                printf("----------------------------------------------------\n");
                break;

            case 5:
                char update_file[20];
                if(update_database(arr, &head) == success)
                    printf("Update database implemented successfully\n");     //function call for update database
                else
                    printf("Update database un-successfull\n");
                printf("----------------------------------------------------\n");
                break;

            case 6:
                free_database(arr,head);            // free the database 
                printf("Exiting successfully.\n");
                return success;

            default:
                printf("Invalid option. Enter again.\n");                
                printf("----------------------------------------------------\n");
        }
    }
}