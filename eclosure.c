#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<ctype.h>

int main(){
    char states[100][10];
    char from[100][10],sym[100][10],to[100][100];
    int closure[100][100] = {0};
    int ns = 0, n = 0;
    int i,j,k,changed,found;

    FILE *fp = fopen("states.txt","r");
    if(fp == NULL){
        printf("File not found.\n");
        return 1;
    }

    while(fscanf(fp,"%s %s %s",from[n],sym[n],to[n])==3){
        found = 0;
        for(i = 0; i < ns; i++){
            if(strcmp(states[i],from[n])==0){
                found = 1;
            }
        }
        if(!found){
            strcpy(states[ns++],from[n]);
        }
        found = 0;
        for(i=0;i<ns;i++){
            if(strcmp(states[i],to[n])==0){
                found = 1;
            }
        }
        if(!found){
            strcpy(states[ns++],to[n]);
        }
        n++;
    }
    fclose(fp);

    for(i=0;i<ns;i++){
        closure[i][i] = 1;
    }

    do{
        changed = 0;
        for(i=0;i<ns;i++){
            if(strcmp(sym[i],"e")==0){
                int a=-1,b=-1;
                for(j=0;j<ns;j++){
                    if(strcmp(states[j],from[i])==0){
                        a = j;
                    }
                    if(strcmp(states[j],to[i])==0){
                        b = j;
                    }
                }

                for(k=0;k<ns;k++){
                    if(closure[k][a] && !closure[k][b]){
                        closure[k][b] = 1;
                        changed = 1;
                    }
                }
            }
        }
    }while(changed);

    printf("Epsilon Closures: \n");
    for(i=0;i<ns;i++){
        printf("e-closure(%s) = {",states[i]);
        for(j=0;j<ns;j++){
            if(closure[i][j]){
                printf("%s,",states[j]);
            }
        }
        printf("}\n");
    }
    return 0;
}