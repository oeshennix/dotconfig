#include <unistd.h>
#include <stdlib.h>
#include <sys/wait.h>
#include <stdio.h>
#include <string.h>

#define parsestatusheader 0
#define parsestatusvalues 1
#define parsestatusfinished 2

#define parsestatuswhitespace 0
#define parsestatuscolumn 4
#define parsestatusword 1
#define parsestatusnewline 2
#define parsestatusskip 3
int main(const int argc, const char** argv){
  int pipefd[2];
  char buffer[256];
  if(pipe(pipefd)==-1){
    return 1;
  }
  pid_t pid = fork();
  if(pid == -1){
    return 1;
  }

  if(pid==0){
    close(pipefd[0]);
    dup2(pipefd[1],STDOUT_FILENO);
    close(pipefd[1]);

    char *args[] = {"free",NULL};
    execvp(args[0],args);
    return -1;

  }else if(pid>0){
    //parent
    close(pipefd[1]);

    int valueheaderindex[2] = {0,0};
    int values[2] = {0,0};
    int valuespos = 0;
    int* valuesptr[2] = {};
    int headerindex=0;
    char word[256];
    int wordindex=0;
    char word2[256];
    size_t position;
    int status=parsestatusheader;
    int parsingstatus=parsestatuswhitespace;
    
    while(1){
      int bytes_read = read(pipefd[0], buffer, sizeof(buffer));
      if(bytes_read<=0) break;
      int index=0;
      //fwrite(buffer,1,255,stdout);
      while(index<bytes_read && status!=parsestatusfinished){
        if(status==parsestatusheader){
          if(parsingstatus==parsestatuswhitespace){
            while(index<bytes_read && buffer[index]==' ')
              index++;
            if(index<bytes_read){
              if(buffer[index]=='\n'){
                status=parsestatusvalues;
                parsingstatus=parsestatuscolumn;
                index++;
              }else{
                parsingstatus=parsestatusword;
                wordindex=0;
              }
            }
          }else if(parsingstatus==parsestatusword){
            while(index<bytes_read && buffer[index]!=' ' && buffer[index]!='\n')
              word[wordindex++]=buffer[index++];

            if(index<bytes_read){
              word[wordindex]='\0';
              if(buffer[index]=='\n'){
                status=parsestatusvalues;
                parsingstatus=parsestatuscolumn;
                index++;
              }else{
                parsingstatus=parsestatuswhitespace;
              }

              if(strcmp(word,"total")==0){
                valueheaderindex[valuespos]=headerindex;
                valuesptr[valuespos]=values;
                valuespos++;
              }else if(strcmp(word,"used")==0){
                valueheaderindex[valuespos]=headerindex;
                valuesptr[valuespos]=values+1;
                valuespos++;
              }
              headerindex++;
              if(headerindex==2)
                parsingstatus=parsestatusskip;
            }
          }else if(parsingstatus==parsestatusskip){
            while(index<bytes_read && buffer[index]!='\n')
              index++;

            status=parsestatusvalues;
            parsingstatus=parsestatuscolumn;
            index++;
          }
        }else if(status==parsestatusvalues){
          if(parsingstatus==parsestatuscolumn){
            while(index<bytes_read && buffer[index]!=' ' && buffer[index]!='\n')
              index++;
            parsingstatus=parsestatuswhitespace;
            headerindex=0;
            valuespos=0;
          }else if(parsingstatus==parsestatuswhitespace){
            while(index<bytes_read && buffer[index]==' ')
              index++;
            if(index<bytes_read){
              if(buffer[index]!='\n'){
                parsingstatus=parsestatusword;
                wordindex=0;
              }
            }
          }else if(parsingstatus==parsestatusword){
            while(index<bytes_read && buffer[index]!=' ' && buffer[index]!='\n')
              word[wordindex++]=buffer[index++];

            if(index<bytes_read){
              word[wordindex]='\0';
              if(buffer[index]=='\n'){
                status=parsestatusvalues;
                parsingstatus=parsestatuscolumn;
                index++;
              }else{
                parsingstatus=parsestatuswhitespace;
              }
              if(headerindex==valueheaderindex[valuespos]){
                sscanf(word,"%d",valuesptr[valuespos]);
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
    float value=((float)values[1]*100)/((float)values[0]);
    fprintf(stdout,"%.2f",value);
    fflush(stdout);
    }
  return 0;
}
