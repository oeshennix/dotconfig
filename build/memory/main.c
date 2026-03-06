#include <stddef.h>
#include "freeparser.h"
#include <stdio.h>

const char* filled="\u2588\u2588\u2588\u2588\u2588\u2588\u2588\u2588\u2588\u2588";
const char* empty="\u2591\u2591\u2591\u2591\u2591\u2591\u2591\u2591\u2591\u2591";
int main(const int argc, const char** argv){
  const char* valuestoget[]={"total","used",NULL};
  struct freeparseresults parsedresults=parsefree(valuestoget);
  const long *values=parsedresults.values;
  int rep=(values[1]*10/values[0])*3;
  printf("%.*s",rep,filled);
  printf("%.*s ",30-rep,empty);

  float value=((float)values[1]*100)/((float)values[0]);
  float gigabyte_used =(float)values[1]/0x100000;
  float gigabyte_total=(float)values[0]/0x100000;
  
  fprintf(stdout,"%.0f",value);
  fprintf(stdout,"\n");
  fprintf(stdout,"Usage raw:\r\t%ld/%ld\r",values[1],values[0]);
  fprintf(stdout,"Usage (GB):\r\t%.2f/%.2f",gigabyte_used,gigabyte_total);
  fflush(stdout);
  return 0;
}
