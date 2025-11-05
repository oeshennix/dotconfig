#define FREEPARSESUCCESS 0
#define FREEPARSEFAILED 1

struct freeparseresults{
  int status;
  const long *values;
};

struct freeparseresults parsefree(const char**);

struct freeparseresults parsefreestream(int pipe);
