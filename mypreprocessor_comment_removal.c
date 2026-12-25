#include"header.h"

int remove_comments(char *in_file, char *out_file){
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

    int c,nxt,prev;
    while((c=fgetc(fp1))!=EOF){
        if(c=='"'){
            fputc(c,fp2);
            while((c=fgetc(fp1))!=EOF){
                fputc(c,fp2);
                if(c=='\\'){
                    nxt=fgetc(fp1);
                    if(nxt!=EOF)
                        fputc(nxt,fp2);
                }
                else if(c=='"'){
                    break;
                }
            }
            continue;
        }

        if(c=='\''){
            fputc(c,fp2);
            while((c=fgetc(fp1))!=EOF){
                fputc(c,fp2);
                if(c=='\\'){
                    nxt=fgetc(fp1);
                    if(nxt!=EOF)
                        fputc(nxt,fp2);
                }
                else if(c=='\''){
                    break;
                }
            }
            continue;
        }

        if(c=='/'){
            nxt=fgetc(fp1);
            if(nxt=='/'){
                while((c=fgetc(fp1))!=EOF && c!='\n');
                if(c=='\n')
                    fputc('\n',fp2);
            }
            else if(nxt=='*'){
                prev=0;
                while((c=fgetc(fp1))!=EOF){
                    if(c=='\n')
                        fputc('\n',fp2);
                    if(prev=='*' && c=='/')
                        break;
                    prev=c;
                }
            }
            else{
                fputc(c,fp2);
                if(nxt!=EOF)
                    ungetc(nxt,fp1);
            }
        }
        else{
            fputc(c,fp2);
        }
    }

    fclose(fp1);
    fclose(fp2);
    return 0;
}
