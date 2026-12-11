#include <stdbool.h>
#include <stdio.h>
#include <sys/stat.h>
#include <dirent.h>
#include <unistd.h>
#include <string.h>
#include <limits.h>

bool HASFLAG(int argc, char* argv[], char* flag) {
  for (int i = 0; i < argc; i++)
    if (strcmp(flag, argv[i]) == 0)
      return true;

  return false;
}

bool HASFLAGS(int argc, char* argv[]) {
  char* current;

  for (int i = 0; i < argc; i++) {
    current = argv[i];
    if (current[0] == '+')
      return true;
  } 

  return false;
}

short HOWMANYFLAGS(int argc, char* argv[]) {
  short count = 0;
  char* current;

  for (int i = 0; i < argc; i++) {
    current = argv[i];
    if (current[0] == '+')
      count++;
  } 

  return count;
}

bool deletedir(const char* pathname) {
  DIR* dir = opendir(pathname);
  if (!dir) {
    printf("Error: could not open directory '%s':\n", pathname);
    perror(NULL);
    return false;
  }

  struct dirent* entry;
  while ((entry = readdir(dir)) != NULL) {
    const char* name = entry->d_name;
    if (strcmp(name, ".") == 0 || strcmp(name, "..") == 0)
      continue;

    char path[PATH_MAX];
    snprintf(path, sizeof(path), "%s/%s", pathname, name);

    struct stat sb;
    if (lstat(path, &sb) != 0) {
      printf("Error: could not stat '%s':\n", path);
      perror(NULL);
      closedir(dir);
      return false;
    }

    if (S_ISDIR(sb.st_mode)) {
      if (!deletedir(path)) {
        closedir(dir);
        return false;
      }
    } else if (remove(path) != 0) {
      printf("Error: could not delete '%s':\n", path);
      perror(NULL);
      closedir(dir);
      return false;
    }
  }

  closedir(dir);

  if (rmdir(pathname) != 0) {
    printf("Error: could not remove directory '%s':\n", pathname);
    perror(NULL);
    return false;
  }

  return true;
}

bool WSHORT(const char* name, const char* dir) {
  FILE* f = fopen("./data/shrx.bvs", "a");

  if (f == NULL) {
    printf("Something went wrong trying to save your shortcut.\n");
    return false;
  }

  fprintf(f, "%s>%s\n", name, dir);
  fclose(f);

  return true;
}

int headIndex = 0;
command shift(command tail) {
  command head = history.histArr[headIndex];
  history.histArr[headIndex] = tail;
  headIndex = (headIndex + 1) % historyMax; 
  return head;
}

bool has(float val, float *arr, size_t size) {
  for(size_t i = 0; i < size / sizeof(*arr); i++) {
    if(arr[i] == val)
      return true;
  }
  return false;
}
