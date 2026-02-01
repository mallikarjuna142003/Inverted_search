#ifndef HEAD_H
#define HEAD_H

typedef struct Node
{
    char file_name[20];
    struct Node *link;
}f_list;

typedef struct snode
{
    int wordcount;
    char file_name[20];
    struct snode *slink;
}s_node;

typedef struct mnode
{
    char word[20];
    int filecount;
    s_node *slink;
    struct mnode *mainlink;
}m_node;

typedef struct hash
{
    int index;
    m_node *link;
}hash_table;

typedef enum
{
    success,
    failure
}Status;

Status validation(int argc, char *argv[], f_list **head);
Status file_extention(char *argv);
Status check_file_empty(FILE *file);
Status insert_at_last(char *argv, f_list **head);
Status create_database(hash_table *arr, f_list *head);
int get_index(char ch);
Status storing_word_in_hash_table(int indx, char *str, hash_table *arr, char *file);
Status display_database(hash_table *arr);
Status search_word(hash_table *arr, char *word,int index);
Status save_database(hash_table *arr, FILE *fP);
Status update_database(hash_table *arr, f_list **head);
Status is_file_indexed(hash_table *arr, char *fname);
void free_database(hash_table *arr, f_list *fhead);

#endif