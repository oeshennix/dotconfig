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
  
  fprintf(stdout,"%.0f",value);
  fflush(stdout);
  return 0;
}
