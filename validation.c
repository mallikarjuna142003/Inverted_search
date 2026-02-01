#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "head.h"

Status validation(int argc, char *argv[], f_list **head)       // function defination for validation
{
    int flag = 0;
    for(int i=1; i<argc; i++)
    {
        if(file_extention(argv[i]) == failure)
        {
            printf("%s file is not with .txt extention\nSo, we are skiping this file\n",argv[i]);
            continue;
        }
        FILE *fptr = fopen(argv[i],"r");
        if(fptr == NULL)
        {
            printf("%s file is not present / this file is unable to open\nSo, we are skiping this file_name\n",argv[i]);
            continue;
        }
        if(check_file_empty(fptr) == failure)
        {
            printf("%s file is empty\nSo, we are skiping this file\n",argv[i]);
            continue;
        }
        flag = 1;
        if(insert_at_last(argv[i], head) == failure)
        {
            printf("%s file insertion Un-successfully\n",argv[i]);
        }
        else
        {
            printf("%s file insertion successfully\n",argv[i]);
        }
        fclose(fptr);
    }
    if(!flag)
        return failure;
    return success;
}

Status file_extention(char *argv)       // function defination for file extention with .txt or not
{
    if(strstr(argv, ".txt") == NULL)
        return failure;
    return success;
}

Status check_file_empty(FILE *file)     // function defination for chekcing wether the file is not empty or empty
{
    fseek(file, 0, SEEK_END);
    if(ftell(file) == 0)
        return failure;
    else
        return success;
}

Status insert_at_last(char *argv, f_list **head)        // function defination to insert the given file names in linked list
{
    f_list *temp = *head;

    while (temp)
    {
        if (strcmp(temp->file_name, argv) == 0)
        {
            printf("%s file is already present\nSo, we are skipping this file name\n", argv);
            return failure;
        }
        temp = temp->link;
    }

    f_list *new = malloc(sizeof(f_list));
    if (!new)
        return failure;

    strcpy(new->file_name, argv);
    new->link = NULL;

    if (*head == NULL)
    {
        *head = new;
    }
    else
    {
        temp = *head;
        while (temp->link)
            temp = temp->link;
        temp->link = new;
    }

    return success;
}