#ifndef HELPERS_H
#define HELPERS_H

bool HASFLAG(int argc, char* argv[], char* flag);
bool HASFLAGS(int argc, char* argv[]);
short HOWMANYFLAGS(int argc, char* argv[]);
bool deletedir(const char* pathname);
bool WSHORT(const char* name, const char* dir);
#define historyMax 100
#typedef char command[30];
extern struct history {
  command histArr[historyMax];
  int size;
} history;
extern int headIndex;
command shift(command tail)
bool has(float val, float *arr, size_t size);

#endif
