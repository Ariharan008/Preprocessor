#include"header.h"

void make_out_name(char *in_file, char *out_file){
    int i=0,dot=-1;
    while(in_file[i] && i<250){
        out_file[i]=in_file[i];
        if(in_file[i]=='.')
            dot=i;
        i++;
    }
    out_file[i]='\0';

    if(dot!=-1){
        out_file[dot]='.';
        out_file[dot+1]='i';
        out_file[dot+2]='\0';
    }
    else{
        strcat(out_file,".i");
    }
}

int main(int argc, char *argv[]){
    if(argc!=2){
        printf("Usage: %s <inputfile.c>\n",argv[0]);
        return 1;
    }

    char out_file[256];
    char tmp1[]=".tmp_nc.c";
    char tmp2[]=".tmp_inc.c";
    macro *hptr=0;

    make_out_name(argv[1],out_file);

    if(remove_comments(argv[1],tmp1)!=0){
        return 1;
    }

    if(process_includes(tmp1,tmp2)!=0){
        remove(tmp1);
        return 1;
    }

    if(process_macros(tmp2,out_file,&hptr)!=0){
        remove(tmp1);
        remove(tmp2);
        free_list(&hptr);
        return 1;
    }

    remove(tmp1);
    remove(tmp2);
    free_list(&hptr);

    printf("Created %s\n",out_file);
    return 0;
}
