#include <stdbool.h>
#include <stdio.h>
#include <unistd.h>
#include <sys/stat.h>
#include <string.h>
#include <dirent.h>
#include <limits.h>
#include <stdlib.h>
#include "helpers.h"
#include "commands.h"

bool cmd_makef(int argc, char* argv[]) {
  if (argc != 2) {
    printf("Error: Expected 1 argument, got %d\n", argc - 1);
    return false;
  }

  FILE* file = fopen(argv[1], "w");

  if (file == NULL) {
    printf("Unknown error creating file\n");
    return false;
  } else {
    fclose(file);
    printf("Successfully created '%s'\n", argv[1]);
    return true;
  }

  return false;
}

bool cmd_showdir(int argc, char* argv[]) {
  char cwd[512];

  if (getcwd(cwd, sizeof(cwd)) != NULL) {
    printf("Current directory: %s\n", cwd);
    return true;
  } else {
    printf("Error: Could not retrieve current working directory\n");
    return false;
  }
}

bool cmd_ndir(int argc, char* argv[]) {
  if (argc != 2) {
    printf("Error: Expected 1 argument, got %d\n", argc - 1);
    return false;
  }

  int result = mkdir(argv[1], 0755);
  if (result != 0) {
    printf("Error: Could not create specified directory\n");
    return false;
  } else {
    printf("Sucessfully created directory '%s'\n", argv[1]);
    return true;
  }
}

bool cmd_del(int argc, char* argv[]) {
  if (HASFLAG(argc, argv, "+dir")) {
    if (argc != 3) {
      printf("Error: Expected 'del +dir <directory>'\n");
      return false;
    }

    if (!deletedir(argv[2]))
      return false;

    printf("Successfully deleted directory '%s'\n", argv[2]);
    return true;
  }

  if (argc != 2) {
    printf("Error: Expected 1 argument, got %d\n", argc - 1);
    return false;
  }

  if (remove(argv[1]) != 0) {
    printf("Error: could not delete specified file:\n");
    perror(NULL);
    return false;
  }

  printf("Successfully deleted '%s'\n", argv[1]);
  return true;
}

bool cmd_peek(int argc, char *argv[]) {
  if (argc < 2) {
    printf("Error: Expected 1 argument, got %d\n", argc - 1);
    return false;
  }

  //printf("DEBUG-1: argc =%d\n", argc);

  bool hasflags = HASFLAGS(argc,argv);
  bool flagLONG = HASFLAG(argc,argv,"+long");
  bool flagDIR = HASFLAG(argc,argv,"+dir");
  short flagCOUNT = HOWMANYFLAGS(argc,argv);
  DIR *dir = NULL;

  if (flagCOUNT == 0) {
    dir = opendir(argv[1]);
  } else if (flagCOUNT == 1 && argc != 3) {
    //puts("DEBUG-3 : in that one else if block");
    //printf("DEBUG-4: argc =%d\n", argc);
    printf("Error: Expected 2 arguments, got %d\n", argc-1);
    return false;
  } else if (flagCOUNT == 1) {
    dir = opendir(argv[2]);
  } else if (flagCOUNT >= 2){
    puts("Error: Too many flags");
    return false;
  }

  if (!dir) {
    printf("Error: could not peek inside '%s'\n", argv[1]);
    perror(NULL);
    return false;
  }

  if (flagCOUNT == 1 && argc == 3) {
    //printf("DEBUG-2: argc =%d\n", argc);
    printf("Showing contents of '%s'\n", argv[2]);
  } else if (flagCOUNT == 0) {
     printf("Showing contents of '%s'\n", argv[1]);
  } else if (flagCOUNT > 1) {
    puts("Error: Too many flags");
    return false;
  }

  struct dirent *entry;
  int i = 0;
  if (flagLONG) {
    while ((entry = readdir(dir)) != NULL) {
      if (strcmp(entry->d_name, ".") == 0 || strcmp(entry->d_name, "..") == 0)
        continue;
      printf("%s\n", entry->d_name);
    } 

    return true;
  } else if (flagDIR) {
    char path[PATH_MAX];

    while ((entry = readdir(dir)) != NULL) 
    {
      struct stat sb;
      if (strcmp(entry->d_name, ".") == 0 || strcmp(entry->d_name, "..") == 0)
        continue;

      snprintf(path, sizeof path, "%s/%s", argv[2], entry->d_name);
      if (stat(entry->d_name, &sb) == -1) {
        continue;
      }

      if (!S_ISDIR(sb.st_mode))
        continue;

      printf("%s\n", entry->d_name);
    }
  } else {
    while ((entry = readdir(dir)) != NULL) {
      if (strcmp(entry->d_name, ".") == 0 || strcmp(entry->d_name, "..") == 0)
        continue;

      printf("%s", entry->d_name);
      i++;

      if (i % 6 != 0)
        printf("  ");
      else
        printf("\n");
    }

    printf("\n");
    closedir(dir);

    return true;
  }

  closedir(dir);
  return true; /* I assume this function is meant to return true by default?
                    - Bl0xxy */
}

bool cmd_goto_(int argc, char* argv[]) {
  if (argc != 2) {
    printf("Error: Expected 1 argument, got %d\n", argc - 1);
    return false;
  }

  if (chdir(argv[1]) != 0) {
    printf("Error: could not go to directory %s", argv[1]);
    return false;
  }

  return true;
}

bool cmd_sdir(int argc, char* argv[]) {
  if (argc != 2) {
    printf("Error: Expected 1 argument, got %d\n", argc - 1);
    return false;
  }

  if (!cmd_ndir(argc, argv)) {
    printf("Something went wrong while making the new directory.\n");
    return false;
  }

  if (!cmd_goto_(argc, argv)) {
    printf("Something went wrong while trying to access the new directory.\n");
    return false;
  }

  return true;
}

bool cmd_cmdlst(int argc, char* argv[]) {
  if (argc != 1)
    return true;

  for (int i = 0; i < 9; i++)
    printf("%s: %s\n", builtin_commands[i].name, builtin_commands[i].help);

  return true;
}

bool cmd_shortcut(int argc, char* argv[]) {
  // ---- syntax: shortcut define name dirpath | shortcut list 
  bool define;
  bool list;
  
  if (argc == 3 && strcmp(argv[1], "define")) { 
    define = true;
  } else if (argc == 2 && strcmp(argv[2], "list")) {
    FILE* tuvieja = fopen("./data/shrx.bvs", "r");
    if (tuvieja == NULL) {
      printf("Error: No shortcuts saved yet.\n");
      return false;
    }

    char line[4100];
    while (fgets(line, sizeof line, tuvieja) != NULL)
      printf("%s\n", line);

    fclose(tuvieja);
  }

  if (define) {
    bool succeeded = WSHORT(argv[2], argv[3]);
    if (!succeeded) {
      puts("Something went wrong trying to save your shortcut");
      return false;
    }
  }
  return true; /* I assume this function is meant to return true by default?
                    - Bl0xxy */
}

}

bool hist (int argc, char* argv[])
{
  int cmdc = 15;
  if (argc == 1) {
    if (argv[1] == "all") {
      cmdc = -1;
    } else if (argv[1] > 0) {
      cmdc = argv[1];
    } else {
      printf("Error: Argument not recognized");
      return false;
    }
    if (history.size = 0) {
      printf("No commands used yet - use some to get started with bachav!");
    } else {
      for (int i = 0; i < history.size; i++) {
        puts(history.histArr[i]);
      }
    }
  } else {
    printf("Error: Expected one argument, got %d\n", argc - 1);
    return false;
  }
}

bool cmd_ver(int argc, char* argv[]) {
  if (argc == 1) {
    puts("v1.2.0 (indev)");
    return true;
  } else if (argc > 2) {
    printf("Error: Expected 1 argument, got %d\n", argc - 1);
    return false;
  } else {
    char* arg = argv[1];
    if (arg[0] != '+') {
      printf("Error: expected a flag\n");
      return false;
    } else {
      const unsigned short G       = 3;
      const unsigned short year    = 2026;
      const unsigned short month   = 12;
      const unsigned short release = 2;
      const char*          state   = "indev";
      const char*          tag     = "feat";

      printf("%hu_%hu.%hu_r%hu-%s.%s\n",
        G,  year, month, release,
        state, tag);

      return true;
    }
  }
}

bool cmd_close(int argc, char* argv[]) {
  exit(EXIT_SUCCESS);
  return true;
}

// bool cmd_wipe(int argc, char* argv[]) {
//   printf("\033[2J\033[H");
//   return true;
// }


