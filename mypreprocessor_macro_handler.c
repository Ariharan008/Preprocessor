#include"header.h"

int is_sp(char c){
    if(c==' ' || c=='\t')
        return 1;
    return 0;
}

int is_ident(char c){
    if((c>='a' && c<='z') || (c>='A' && c<='Z') || (c>='0' && c<='9') || c=='_')
        return 1;
    return 0;
}

void add_macro(macro **ptr, char *line){
    int i=0,j=0,k=0;
    macro *new=(macro*)malloc(sizeof(macro));
    if(new==0){
        printf("Error: Memory allocation failed\n");
        return;
    }
    new->next=0;
    new->is_func=0;
    new->arg_cnt=0;
    new->name[0]='\0';
    new->val[0]='\0';

    while(line[i] && is_sp(line[i]))
        i++;
    if(strncmp(&line[i],"#define",7)!=0){
        free(new);
        return;
    }
    i+=7;

    while(line[i] && is_sp(line[i]))
        i++;
    if(line[i]=='\0' || line[i]=='\n'){
        free(new);
        return;
    }

    while(line[i] && is_ident(line[i]) && j<63){
        new->name[j++]=line[i++];
    }
    new->name[j]='\0';

    /* Function-like macro if '(' immediately follows name */
    if(line[i]=='('){
        new->is_func=1;
        i++;
        while(line[i] && line[i]!=')'){
            while(line[i] && is_sp(line[i]))
                i++;
            if(line[i]==')')
                break;

            if(new->arg_cnt<16){
                k=0;
                while(line[i] && is_ident(line[i]) && k<63){
                    new->args[new->arg_cnt][k++]=line[i++];
                }
                new->args[new->arg_cnt][k]='\0';
                if(k>0)
                    new->arg_cnt++;
            }

            while(line[i] && is_sp(line[i]))
                i++;
            if(line[i]==',')
                i++;
        }
        if(line[i]==')')
            i++;
    }

    while(line[i] && is_sp(line[i]))
        i++;

    j=0;
    while(line[i] && line[i]!='\n' && line[i]!='\r' && j<255){
        new->val[j++]=line[i++];
    }
    new->val[j]='\0';

    while(j>0 && is_sp(new->val[j-1])){
        new->val[--j]='\0';
    }

    /* Insert at head so latest #define wins */
    new->next=*ptr;
    *ptr=new;
}

macro *find_macro(macro *ptr, char *name){
    while(ptr){
        if(strcmp(ptr->name,name)==0)
            return ptr;
        ptr=ptr->next;
    }
    return 0;
}

void expand_func(macro *m, char actual[][64], char *dest){
    int i=0,j=0,k,found;
    char tok[64];

    while(m->val[i] && j<1023){
        if(is_ident(m->val[i])){
            k=0;
            while(m->val[i] && is_ident(m->val[i]) && k<63){
                tok[k++]=m->val[i++];
            }
            tok[k]='\0';

            found=0;
            for(k=0;k<m->arg_cnt;k++){
                if(strcmp(tok,m->args[k])==0){
                    int a=0;
                    while(actual[k][a] && j<1023)
                        dest[j++]=actual[k][a++];
                    found=1;
                    break;
                }
            }
            if(found==0){
                int a=0;
                while(tok[a] && j<1023)
                    dest[j++]=tok[a++];
            }
        }
        else{
            dest[j++]=m->val[i++];
        }
    }
    dest[j]='\0';
}

void sub_line(char *src, char *dest, macro *hptr){
    int i=0,j=0,k,a,c,depth;
    char ident[64],actual[16][64],exp[1024];
    macro *ptr;

    while(src[i] && j<1023){
        if(src[i]=='"'){
            dest[j++]=src[i++];
            while(src[i] && j<1023){
                dest[j++]=src[i];
                if(src[i]=='\\' && src[i+1]){
                    i++;
                    if(j<1023)
                        dest[j++]=src[i];
                }
                else if(src[i]=='"'){
                    i++;
                    break;
                }
                i++;
            }
            continue;
        }

        if((src[i]>='a' && src[i]<='z') || (src[i]>='A' && src[i]<='Z') || src[i]=='_'){
            k=0;
            while(src[i] && is_ident(src[i]) && k<63){
                ident[k++]=src[i++];
            }
            ident[k]='\0';

            ptr=find_macro(hptr,ident);
            if(ptr!=0 && ptr->is_func==0){
                k=0;
                while(ptr->val[k] && j<1023)
                    dest[j++]=ptr->val[k++];
            }
            else if(ptr!=0 && ptr->is_func==1 && src[i]=='('){
                i++;
                for(a=0;a<16;a++)
                    actual[a][0]='\0';
                a=0;
                c=0;
                depth=0;

                while(src[i] && !(depth==0 && src[i]==')')){
                    if(src[i]=='('){
                        depth++;
                        if(c<63)
                            actual[a][c++]=src[i];
                    }
                    else if(src[i]==')'){
                        depth--;
                        if(c<63)
                            actual[a][c++]=src[i];
                    }
                    else if(src[i]==',' && depth==0){
                        actual[a][c]='\0';
                        if(a<15)
                            a++;
                        c=0;
                    }
                    else{
                        if(c<63)
                            actual[a][c++]=src[i];
                    }
                    i++;
                }
                actual[a][c]='\0';
                if(src[i]==')')
                    i++;

                expand_func(ptr,actual,exp);
                k=0;
                while(exp[k] && j<1023)
                    dest[j++]=exp[k++];
            }
            else{
                k=0;
                while(ident[k] && j<1023)
                    dest[j++]=ident[k++];
            }
        }
        else{
            dest[j++]=src[i++];
        }
    }
    dest[j]='\0';
}

void free_list(macro **ptr){
    macro *del;
    while(*ptr){
        del=*ptr;
        *ptr=(*ptr)->next;
        free(del);
    }
}

int process_macros(char *in_file, char *out_file, macro **hptr){
    FILE *fp1=fopen(in_file,"r");
    if(fp1==0){
        printf("Error: Cannot open %s\n",in_file);
        return -1;
    }

    FILE *fp2=fopen(out_file,"w");
    if(fp2==0){
        printf("Error: Cannot create %s\n",out_file);
        fclose(fp1);
        return -1;
    }

    char line[1024],out[1024];
    int i;

    while(fgets(line,sizeof(line),fp1)!=0){
        i=0;
        while(line[i] && is_sp(line[i]))
            i++;

        if(strncmp(&line[i],"#define",7)==0){
            add_macro(hptr,line);
            continue;
        }

        sub_line(line,out,*hptr);
        fputs(out,fp2);
    }

    fclose(fp1);
    fclose(fp2);
    return 0;
}
