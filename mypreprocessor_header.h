#ifndef HEADER_H
#define HEADER_H

#include<stdio.h>
#include<stdlib.h>
#include<string.h>

typedef struct macro_node{
    char name[64];
    char val[256];
    int is_func;
    int arg_cnt;
    char args[16][64];
    struct macro_node *next;
}macro;

/* comment_removal.c */
int remove_comments(char *in_file, char *out_file);

/* file_inclusion.c */
int process_includes(char *in_file, char *out_file);

/* macro_handler.c */
int is_ident(char c);
int is_sp(char c);
void add_macro(macro **ptr, char *line);
macro *find_macro(macro *ptr, char *name);
void free_list(macro **ptr);
int process_macros(char *in_file, char *out_file, macro **hptr);

#endif
