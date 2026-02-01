#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>
#include "head.h"

Status create_database(hash_table *arr, f_list *head)           // function defination for creating database 
{
    f_list *temp = head;
    while (temp)
    {
        FILE *fptr = fopen(temp->file_name, "r");
        if (fptr == NULL)
            return failure;

        char word[20];

        while (fscanf(fptr, "%19s", word) != EOF)
        {
            int indx = get_index(word[0]);

            if (indx < 0 || indx > 26)
                continue;

            if (storing_word_in_hash_table(indx, word, arr, temp->file_name) == failure)
            {
                printf("Insertion failed for word: %s\n", word);
            }
        }
        fclose(fptr);
        temp = temp->link;
    }
    
    return success;
}


Status storing_word_in_hash_table(int indx, char *str, hash_table *arr, char *file)    // function defination for storing word in hash table
{
    m_node *temp = arr[indx].link;
    m_node *prev = NULL;

    if (temp == NULL)
    {
        m_node *new = malloc(sizeof(m_node));
        s_node *snew = malloc(sizeof(s_node));

        if (!new || !snew)
            return failure;

        strcpy(new->word, str);
        new->filecount = 1;
        new->mainlink = NULL;
        new->slink = snew;

        strcpy(snew->file_name, file);
        snew->wordcount = 1;
        snew->slink = NULL;

        arr[indx].link = new;
        return success;
    }

    while (temp)
    {
        if (strcasecmp(temp->word, str) == 0)
        {
            s_node *stemp = temp->slink;
            s_node *sprev = NULL;

            while (stemp)
            {
                if (strcmp(stemp->file_name, file) == 0)
                {
                    stemp->wordcount++;
                    return success;
                }
                sprev = stemp;
                stemp = stemp->slink;
            }

            s_node *snew = malloc(sizeof(s_node));
            if (!snew)
                return failure;

            strcpy(snew->file_name, file);
            snew->wordcount = 1;
            snew->slink = NULL;

            sprev->slink = snew;
            temp->filecount++;
            return success;
        }

        prev = temp;
        temp = temp->mainlink;
    }

    m_node *new = malloc(sizeof(m_node));
    s_node *snew = malloc(sizeof(s_node));

    if (!new || !snew)
        return failure;

    strcpy(new->word, str);
    new->filecount = 1;
    new->mainlink = NULL;
    new->slink = snew;

    strcpy(snew->file_name, file);
    snew->wordcount = 1;
    snew->slink = NULL;

    prev->mainlink = new;
    return success;
}


int get_index(char ch)      // function defination for geting the index value of given each word first letter
{
    if (isupper(ch))
        return ch - 'A';
    else if (islower(ch))
        return ch - 'a';
    else
        return 26;
}

Status display_database(hash_table *arr)        //function defination for displaying the database
{
    int flag = 0;
    printf("\n%-6s %-15s %-12s %-20s %-10s\n","Index", "Word", "FileCount", "FileName", "WordCount");
    printf("---------------------------------------------------------------------\n");
    for (int i = 0; i < 27; i++)
    {
        if (arr[i].link != NULL)
        {
            flag = 1;
            m_node *mtemp = arr[i].link;
            while (mtemp)
            {
                s_node *stemp = mtemp->slink;
                int first = 1;

                while (stemp)
                {
                    if (first)
                    {
                        printf("%-6d %-15s %-12d %-20s %-10d\n",i, mtemp->word, mtemp->filecount, stemp->file_name, stemp->wordcount);
                        first = 0;
                    }
                    else
                    {
                        printf("%-6s %-15s %-12s %-20s %-10d\n","" , "","", stemp->file_name, stemp->wordcount);
                    }
                    stemp = stemp->slink;
                }
                mtemp = mtemp->mainlink;
            }
        }
    }

    if (!flag)
        printf("Database is empty\n");
    printf("---------------------------------------------------------------------\n");
    return success;
}


Status search_word(hash_table *arr, char *word,int index)       // function defination for searching the word
{
    if (arr[index].link == NULL)
    {
        printf("Word '%s' not found in database\n", word);
        printf("---------------------------------------------------------------\n");
        return failure;
    }

    m_node *mtemp = arr[index].link;
    while (mtemp)
    {
        if (strcasecmp(mtemp->word, word) == 0)
        {
            printf("\n%-6s %-15s %-12s %-20s %-10s\n","Index", "Word", "FileCount", "FileName", "WordCount");
            printf("---------------------------------------------------------------\n");
            s_node *stemp = mtemp->slink;
            int first = 1;
            while (stemp)
            {
                if (first)
                {
                    printf("%-6d %-15s %-12d %-20s %-10d\n",index,mtemp->word,mtemp->filecount,stemp->file_name,stemp->wordcount);
                    first = 0;
                }
                else
                {
                    printf("%-6s %-15s %-12s %-20s %-10d\n","", "", "",stemp->file_name,stemp->wordcount);
                }
                stemp = stemp->slink;
            }
            printf("---------------------------------------------------------------\n");
            return success;
        }
        mtemp = mtemp->mainlink;
    }
}

Status save_database(hash_table *arr, FILE *fP)     // function defination for saving data base in the given file
{
    if (fP == NULL)
    {
        perror("File open failed");
        return failure;
    }

    for (int i = 0; i < 27; i++)
    {
        if (arr[i].link != NULL)
        {
            m_node *mtemp = arr[i].link;

            while (mtemp)
            {
                fprintf(fP, "# %d %s %d ", i, mtemp->word, mtemp->filecount);
                s_node *stemp = mtemp->slink;
                while (stemp)
                {
                    fprintf(fP, "%s %d ", stemp->file_name, stemp->wordcount);
                    stemp = stemp->slink;
                }
                fprintf(fP, "\n");
                mtemp = mtemp->mainlink;
            }
        }
    }
    return success;
}

Status is_file_indexed(hash_table *arr, char *fname)        // function defination check wether the file is alreaeady created data base or not
{
    for (int i = 0; i < 27; i++)
    {
        m_node *mtemp = arr[i].link;
        while (mtemp)
        {
            s_node *stemp = mtemp->slink;
            while (stemp)
            {
                if (strcmp(stemp->file_name, fname) == 0)
                    return failure;   
                stemp = stemp->slink;
            }
            mtemp = mtemp->mainlink;
        }
    }
    return success;
}

Status update_database(hash_table *arr, f_list **head)      // function defination for updating database
{
    char update_file[50];
    printf("Enter file name: ");
    scanf("%s", update_file);

    FILE *fp = fopen(update_file, "r");
    if (fp == NULL)
    {
        printf("ERROR: File not found\n");
        return failure;
    }

    if (is_file_indexed(arr, update_file))
    {
        printf("File already indexed\n");
        fclose(fp);
        return failure;
    }

    insert_at_last(update_file, head);

    char word[50];
    while (fscanf(fp, "%s", word) != EOF)
    {
        int index = get_index(word[0]);
        storing_word_in_hash_table(index, word, arr, update_file);
    }

    fclose(fp);
    return success;
}

void free_database(hash_table *arr, f_list *fhead)      // function defination for freeing the hash table
{
    for (int i = 0; i < 27; i++)
    {
        m_node *mtemp = arr[i].link;
        while (mtemp)
        {
            s_node *stemp = mtemp->slink;
            while (stemp)
            {
                s_node *snext = stemp->slink;
                free(stemp);
                stemp = snext;
            }
            m_node *mnext = mtemp->mainlink;
            free(mtemp);
            mtemp = mnext;
        }
        arr[i].link = NULL;
    }
    while (fhead)
    {
        f_list *fnext = fhead->link;
        free(fhead);
        fhead = fnext;
    }
}
