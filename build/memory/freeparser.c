#include "freeparser.h"
#include <unistd.h>
#include <stdlib.h>
#include <stdio.h>
#include <sys/wait.h>
#include <string.h>

#define parsestatusheader 0
#define parsestatusvalues 1
#define parsestatusfinished 2

#define freeparsepositionwhitespace 0
#define freeparsepositionword 1
#define freeparsepositioncolumn 2
#define freeparsepositionnewline 3
#define freeparsepositionskip 4

int valuestostore;
const char **headernamestostore;
int valueheaderindex[2] = {0,0};
long values[2] = {0,0};
int valuespos = 0;

long **valuesptr;
int headerindex=0;
char word[256];
int wordindex=0;
size_t position;
int status=parsestatusheader;
int parsingstatus=freeparsepositionwhitespace;

struct freeparseresults parsefree(const char** names){
  int length=0;
  while(names[length])length++;
  valuestostore=length;
  headernamestostore=names;
  valuesptr=malloc(sizeof(valuesptr)*length);

  int pipefd[2];
  if(pipe(pipefd)==-1){
    struct freeparseresults freeparsefail={1,NULL};
    return freeparsefail;
  }
  pid_t pid = fork();
  if(pid == -1){
    struct freeparseresults freeparsefail={1,NULL};
    return freeparsefail;
  }

  if(pid==0){
    close(pipefd[0]);
    dup2(pipefd[1],STDOUT_FILENO);
    close(pipefd[1]);

    char *args[] = {"free",NULL};
    execvp(args[0],args);
    exit(0);
  }else if(pid>0){
    //parent
    close(pipefd[1]);
    return parsefreestream(pipefd[0]);
  }
}
struct freeparseresults parsefreestream(int pipe){
    char buffer[256];
    while(1){
      int bytes_read = read(pipe, buffer, sizeof(buffer));
      if(bytes_read<=0) break;
      int index=0;
      while(index<bytes_read && status!=parsestatusfinished){
        if(status==parsestatusheader){
          if(parsingstatus==freeparsepositionwhitespace){
            while(index<bytes_read && buffer[index]==' ')
              index++;
            if(index<bytes_read){
              if(buffer[index]=='\n'){ status=parsestatusvalues;
                parsingstatus=freeparsepositioncolumn;
                index++;
              }else{ parsingstatus=freeparsepositionword;
                wordindex=0;
              }
            }
          }else if(parsingstatus==freeparsepositionword){
            while(index<bytes_read && buffer[index]!=' ' && buffer[index]!='\n')
              word[wordindex++]=buffer[index++];

            if(index<bytes_read){
              word[wordindex]='\0';
              if(buffer[index]=='\n'){
                status=parsestatusvalues;
                parsingstatus=freeparsepositioncolumn;
                index++;
              }else{
                parsingstatus=freeparsepositionwhitespace;
              }

              for(size_t i=0;i<valuestostore-valuespos;i++){
                if(strcmp(word,headernamestostore[i])==0){
                  
                  valueheaderindex[valuespos]=headerindex;
                  valuesptr[valuespos]=values+valuespos;
                  valuespos++;
                  headernamestostore[i]=headernamestostore[valuestostore-valuespos];
                  headernamestostore[valuestostore-valuespos]=NULL;
                  if(valuespos==valuestostore)
                    parsingstatus=freeparsepositionskip;
                  break;
                }
              }
              headerindex++;
            }
          }else if(parsingstatus==freeparsepositionskip){
            while(index<bytes_read && buffer[index]!='\n')
              index++;

            status=parsestatusvalues;
            parsingstatus=freeparsepositioncolumn;
            index++;
          }
        }else if(status==parsestatusvalues){
          if(parsingstatus==freeparsepositioncolumn){
            while(index<bytes_read && buffer[index]!=' ' && buffer[index]!='\n')
              index++;
            parsingstatus=freeparsepositionwhitespace;
            headerindex=0;
            valuespos=0;
          }else if(parsingstatus==freeparsepositionwhitespace){
            while(index<bytes_read && buffer[index]==' ')
              index++;
            if(index<bytes_read){
              if(buffer[index]!='\n'){
                parsingstatus=freeparsepositionword;
                wordindex=0;
              }
            }
          }else if(parsingstatus==freeparsepositionword){
            while(index<bytes_read && buffer[index]!=' ' && buffer[index]!='\n')
              word[wordindex++]=buffer[index++];

            if(index<bytes_read){
              word[wordindex]='\0';
              if(buffer[index]=='\n'){
                status=parsestatusvalues;
                parsingstatus=freeparsepositioncolumn;
                index++;
              }else{
                parsingstatus=freeparsepositionwhitespace;
              }
              if(headerindex==valueheaderindex[valuespos]){
                sscanf(word,"%ld",valuesptr[valuespos]);
                valuespos++;
              }
              headerindex++;
              if(headerindex==2)
                status=parsestatusfinished;
            }
          }
        }
      }
    }
    wait(NULL);
    struct freeparseresults results={0,values};
    return results;
}
