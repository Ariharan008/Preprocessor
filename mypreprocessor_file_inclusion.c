#include"header.h"

int get_inc_name(char *line, char *fname){
    int i=0,j=0;
    char op,cl;

    while(line[i] && is_sp(line[i]))
        i++;

    if(strncmp(&line[i],"#include",8)!=0)
        return 0;
    i+=8;

    while(line[i] && is_sp(line[i]))
        i++;

    op=line[i];
    if(op=='<')
        cl='>';
    else if(op=='"')
        cl='"';
    else
        return 0;

    i++;
    while(line[i] && line[i]!=cl && j<255){
        fname[j++]=line[i++];
    }
    fname[j]='\0';

    if(line[i]==cl && j>0)
        return 1;
    return 0;
}

int include_rec(char *in_file, FILE *fp2, int depth){
    if(depth>16){
        printf("Error: Include depth limit exceeded\n");
        return -1;
    }

    FILE *fp1=fopen(in_file,"r");
    if(fp1==0){
        printf("Error: Cannot open %s\n",in_file);
        return -1;
    }

    char line[1024],fname[256];
    FILE *t;

    while(fgets(line,sizeof(line),fp1)!=0){
        if(get_inc_name(line,fname)){
            t=fopen(fname,"r");
            if(t!=0){
                fclose(t);
                include_rec(fname,fp2,depth+1);
                fputc('\n',fp2);
            }
            else{
                fputs(line,fp2);
            }
        }
        else{
            fputs(line,fp2);
        }
    }

    fclose(fp1);
    return 0;
}

int process_includes(char *in_file, char *out_file){
    FILE *fp2=fopen(out_file,"w");
    if(fp2==0){
        printf("Error: Cannot create %s\n",out_file);
        return -1;
    }

    int ret=include_rec(in_file,fp2,0);
    fclose(fp2);
    return ret;
}
